#include "SceneGpu.h"

#include "Dds.h"
#include "core/Bvh.h"
#include "core/Paths.h"
#include "core/SunVisibility.h"

#include <DirectXPackedVector.h>

#include <algorithm>
#include <bit>
#include <chrono>
#include <filesystem>
#include <cstddef>
#include <cstdio>
#include <cstring>
#include <format>
#include <unordered_map>

namespace {

// A transform as the rows of its matrix.
GpuBoneMatrix BoneMatrix(const Transform& transform) {
    float4x4 m = RotationMatrix(transform.rotation);
    auto row = [&](int i, float translation) {
        return float4{m.m[i][0] * transform.scale, m.m[i][1] * transform.scale, m.m[i][2] * transform.scale, translation};
    };
    return {row(0, transform.position.x), row(1, transform.position.y), row(2, transform.position.z)};
}

// Brick slices a frame sorts while a bake is pending (a distance per brick), and bricks it then bakes (shadow rays from
// most of their samples): few enough that the frame stays quick.
constexpr uint32_t kBakeClassifySlicesPerFrame = 32;
constexpr uint32_t kBakeBricksPerFrame = 2048;
// And bricks a frame searches for emitter patches (a distance and a material per sample), when the scene has any.
constexpr uint32_t kBakeFindBricksPerFrame = 8192;

// The sun visibility's state when shading reads it.
constexpr D3D12_RESOURCE_STATES kSunVisibilityReadState = D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE;

// The box around a shape's local box placed by world: scaled, then turned, then moved.
Aabb WorldBox(const Aabb& local, const Transform& world) { return local.Scale(world.scale).Rotate(world.rotation).Translate(world.position); }

// The CPU learns a dynamic Object's local box a few frames after the GPU does, so the box it works with is grown
// by this much of its size, plus a little, for what the shape may have grown since.
constexpr float kLateBoundsGrowth = 0.1f;
constexpr float kLateBoundsMargin = 0.05f;

Aabb Grown(const Aabb& box) { return box.Expand(box.HalfSize() * kLateBoundsGrowth + float3{kLateBoundsMargin, kLateBoundsMargin, kLateBoundsMargin}); }

// The box a spawned Object is drawn within, in its own space, until the GPU has measured its shape: around its
// colliders, or a meter across.
Aabb SpawnBounds(const Object& object) {
    Aabb box = Aabb::FromCenter({}, {0.5f, 0.5f, 0.5f});
    for (size_t i = 0; i < object.colliders.size(); ++i) {
        const Collider& collider = object.colliders[i];
        Aabb around = Aabb::FromCenter({}, collider.size * 0.5f).Rotate(collider.rotation).Translate(collider.center);
        box = i == 0 ? around : box.Union(around);
    }
    return box;
}

// The light an Object lets through in shadows (Scene::ShadowTint), 8 bits a channel.
uint32_t PackTint(float3 tint) {
    auto channel = [](float c) { return (uint32_t)std::lround(std::clamp(c, 0.0f, 1.0f) * 255.0f); };
    return channel(tint.x) | channel(tint.y) << 8 | channel(tint.z) << 16;
}

}  // namespace

void SceneGpu::Init(ID3D12Device* device, DescriptorHeap& heap, DescriptorHeap& samplerHeap, Uploader& uploader,
                    PipelineCache& pipelines, const Scene& scene, const std::vector<ShapeLayout>& layouts, const std::string& textureDir,
                    const std::string& cacheDir, bool validateBvh, const std::function<void(const std::string&)>& progress) {
    auto report = [&](const std::string& step) {
        if (progress) progress(step);
    };
    m_device = device;
    m_samplerHeap = &samplerHeap;
    m_validateBvh = validateBvh;
    m_heap = &heap;
    m_uploader = &uploader;
    m_environment = scene.environment;
    m_shapeCount = (uint32_t)scene.shapes.size();
    m_layouts = layouts;

    std::vector<std::string> problems = scene.Validate();
    if (!problems.empty()) Fatal("Invalid scene: %s", problems[0].c_str());
    m_spawnFirst = (uint32_t)scene.objects.size();

    // The sky, whose sun the scene's own (Scene::AddSun) replaces.
    report("Loading the sky...");
    LoadSky(m_environment.sky.empty() ? std::string() : textureDir + "/" + m_environment.sky);

    // Materials, loading each texture once.
    std::unordered_map<std::string, uint32_t> textures;
    auto textureIndex = [&](const std::string& stem) {
        if (stem.empty()) return kInvalidIndex;
        auto [it, inserted] = textures.try_emplace(stem, 0);
        if (inserted) {
            // The example's own textures, else the object library's (<object>/<stem>).
            std::string path = textureDir + "/" + stem + ".dds";
            if (!std::filesystem::exists(path)) path = ObjectTextureDir() + "/" + stem + ".dds";
            it->second = LoadTexture(path);
        }
        return it->second;
    };
    std::vector<GpuMaterial> materials;
    for (const Material& material : scene.materials) {
        report(std::format("Loading materials... ({}/{})", materials.size() + 1, scene.materials.size()));
        GpuMaterial gpu = {};
        // A transparent material lets through transmission of what it does not reflect, tinted by its base color, and
        // scatters back the rest.
        gpu.baseColor = material.baseColor * (1.0f - material.transmission);
        gpu.transmission = material.baseColor * material.transmission;
        gpu.baseColorTexture = textureIndex(material.baseColorTexture);
        gpu.ormTexture = textureIndex(material.ormTexture);
        gpu.normalTexture = textureIndex(material.normalTexture);
        gpu.emissive = material.emissive;
        gpu.textureScale = material.textureScale;
        gpu.metallic = material.metallic;
        gpu.roughness = material.roughness;
        // glTF's attenuation as a coefficient: the light keeps attenuationColor of itself over attenuationDistance.
        if (material.attenuationDistance > 0.0f) {
            auto coefficient = [&](float kept) { return -std::log(std::max(kept, 1e-4f)) / material.attenuationDistance; };
            gpu.absorption = {coefficient(material.attenuationColor.x), coefficient(material.attenuationColor.y),
                              coefficient(material.attenuationColor.z)};
        }
        materials.push_back(gpu);
    }

    // Objects with shapes, then lights.
    // Where each Object's entries go, one per part of its shape, one after the other: the static ones first, then the
    // dynamic ones, as built below. A dynamic Object whose shape has a shadow shape has its shadow entry after its parts.
    auto drawn = [](const Object& object) { return object.shape && object.visible; };
    auto hasShadowEntry = [&](const Object& object) { return object.dynamic && m_layouts[object.shapeIndex].shadow; };
    uint32_t staticCount = 0;
    for (const Object& object : scene.objects)
        if (drawn(object) && !object.dynamic) staticCount += m_layouts[object.shapeIndex].PartCount();
    m_gpuIndex.assign(scene.objects.size(), kInvalidIndex);
    m_partCount.assign(scene.objects.size(), 0);
    uint32_t nextStatic = 0, nextDynamic = staticCount;
    m_drawnObjectCount = 0;
    for (size_t i = 0; i < scene.objects.size(); ++i) {
        const Object& object = scene.objects[i];
        if (!drawn(object)) continue;
        uint32_t& next = object.dynamic ? nextDynamic : nextStatic;
        m_gpuIndex[i] = next;
        m_partCount[i] = m_layouts[object.shapeIndex].PartCount() + (hasShadowEntry(object) ? 1 : 0);
        next += m_partCount[i];
        ++m_drawnObjectCount;
    }

    std::vector<Transform> world = scene.WorldTransforms();
    std::vector<GpuObject> staticGpu, dynamicGpu;  // the BVH holds the static ones; the dynamic ones are listed
    std::vector<uint32_t> objectMaterials;
    std::vector<GpuLight> lights;
    std::vector<GpuBoneMatrix> poses;
    m_rigIndex.assign(scene.objects.size(), kInvalidIndex);
    m_world.assign(nextDynamic, Transform{});
    for (size_t i = 0; i < scene.objects.size(); ++i) {
        const Object& object = scene.objects[i];
        const Transform& transform = world[i];
        if (drawn(object)) {
            GpuObject gpu = {};
            gpu.position = transform.position;
            gpu.scale = transform.scale;
            gpu.rotation = {transform.rotation.x, transform.rotation.y, transform.rotation.z, transform.rotation.w};
            // Its box comes from the GPU, which calls the shape's bounds function (ComputeBounds).
            gpu.shape = object.shapeIndex;
            gpu.materialsOffset = (uint32_t)objectMaterials.size();
            gpu.materialCount = (uint32_t)object.materials.size();
            gpu.poseOffset = gpu.paramsOffset = kInvalidIndex;
            if (object.rig) {
                // At rest until it is posed: identity matrices, for this frame and the last. Then the rest pose.
                RigSpan rig;
                rig.offset = (uint32_t)poses.size();
                rig.jointCount = (uint32_t)object.rig->asset->skeleton.joints.size();
                rig.matrices.assign(2 * rig.jointCount, BoneMatrix(Transform{}));
                poses.insert(poses.end(), rig.matrices.begin(), rig.matrices.end());
                for (const Transform& rest : object.rig->asset->skeleton.RestWorld()) poses.push_back(BoneMatrix(rest));
                gpu.poseOffset = rig.offset;
                gpu.jointCount = rig.jointCount;
                m_rigIndex[i] = (uint32_t)m_rigs.size();
                m_rigs.push_back(std::move(rig));
            }
            objectMaterials.insert(objectMaterials.end(), object.materials.begin(), object.materials.end());
            gpu.object = m_gpuIndex[i];
            gpu.shadowTint = PackTint(scene.ShadowTint(object));
            uint32_t parts = m_layouts[object.shapeIndex].PartCount();
            uint32_t tinted = gpu.shadowTint;
            for (uint32_t part = 0; part < m_partCount[i]; ++part) {
                gpu.part = part < parts ? part : kShadowPart;
                // A shadow shape casts its shadow whole: it is the transparent Object's way to have a live shadow.
                gpu.shadowTint = part < parts ? tinted : 0;
                m_world[m_gpuIndex[i] + part] = transform;
                (object.dynamic ? dynamicGpu : staticGpu).push_back(gpu);
            }
        }
    }
    // The live lights, which shading lights with, and the baked ones, which only the bake reads.
    std::vector<GpuBakedLight> bakedLights;
    std::vector<GpuDirectionalLight> directionalLights, bakedDirectionalLights;
    std::vector<uint32_t> slots = BakedLightSlots(scene);
    for (const Light& light : scene.lights) {
        if (light.type == Light::Type::Directional) {
            GpuDirectionalLight gpu = {};
            gpu.towardLight = -Normalize(light.direction);
            gpu.castsShadows = light.castsShadows ? 1 : 0;
            gpu.color = light.color;
            (light.baked ? bakedDirectionalLights : directionalLights).push_back(gpu);
        } else {
            GpuLight gpu = {};
            gpu.position = light.position;
            gpu.range = light.range;
            gpu.color = light.color;
            gpu.bulbRadius = light.castsShadows ? light.bulbRadius : -1.0f;
            if (!light.baked) {
                lights.push_back(gpu);
                continue;
            }
            GpuBakedLight baked = {};
            baked.position = gpu.position;
            baked.range = gpu.range;
            baked.color = gpu.color;
            baked.bulbRadius = gpu.bulbRadius;
            baked.slot = slots[bakedLights.size()];
            bakedLights.push_back(baked);
        }
    }
    if (bakedDirectionalLights.size() > 1) Fatal("Invalid scene: %zu baked directional lights, one at most", bakedDirectionalLights.size());
    // Static Objects first: the BVH covers the first m_bvhCount, and the dynamic ones follow them.
    std::vector<GpuObject> objects = staticGpu;
    objects.insert(objects.end(), dynamicGpu.begin(), dynamicGpu.end());
    m_bvhCount = (uint32_t)staticGpu.size();
    m_objectCount = (uint32_t)objects.size();
    // Shadow entries are only for shadows and occlusion: what the dynamic Objects cast them with is each one's shadow
    // entry when it has one, else its parts.
    std::vector<uint32_t> staticObjects, dynamicObjects, shadowObjects;
    for (uint32_t i = 0; i < m_bvhCount; ++i) staticObjects.push_back(i);
    for (uint32_t i = m_bvhCount; i < m_objectCount; ++i)
        if (objects[i].part != kShadowPart) dynamicObjects.push_back(i);
    for (size_t i = 0; i < scene.objects.size(); ++i) {
        if (m_gpuIndex[i] == kInvalidIndex || !scene.objects[i].dynamic) continue;
        uint32_t first = m_gpuIndex[i], end = first + m_partCount[i];
        if (hasShadowEntry(scene.objects[i])) first = end - 1;
        for (uint32_t index = first; index < end; ++index) shadowObjects.push_back(index);
    }
    m_objectsCpu = objects;
    try {
        LayOutParams(scene);
    } catch (const ShapeError& error) {
        Fatal("Invalid scene: %s", error.what());
    }
    objects = m_objectsCpu;
    m_placed.assign(dynamicGpu.size(), false);
    m_placedBounds.assign(dynamicGpu.size(), Aabb{});
    m_lightCount = (uint32_t)lights.size();
    m_directionalLightCount = (uint32_t)directionalLights.size();
    m_bakedPointLightCount = (uint32_t)bakedLights.size();
    m_bakedDirectionalLightCount = (uint32_t)bakedDirectionalLights.size();

    m_objectsSrv = CreateStructuredBuffer(objects, m_objects, D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS);
    m_previousObjectsSrv = CreateStructuredBuffer(objects, m_previousObjects);
    m_objectsUav = m_heap->Allocate();
    CreateStructuredUav(m_device, m_objects.Get(), std::max(m_objectCount, 1u), sizeof(GpuObject), m_heap->Cpu(m_objectsUav));
    m_localBoundsUav = CreateUavBuffer(m_objectCount, sizeof(GpuLocalBounds), m_localBoundsBuffer);
    m_localBoundsReadback = CreateBuffer(m_device, (uint64_t)std::max(m_objectCount, 1u) * sizeof(GpuLocalBounds), D3D12_HEAP_TYPE_READBACK);
    m_localBounds.assign(m_objectCount, Aabb{});
    m_objectMaterialsCpu = objectMaterials;
    m_objectMaterialsSrv = CreateStructuredBuffer(objectMaterials, m_objectMaterials);
    m_materialsSrv = CreateStructuredBuffer(materials, m_materials);
    m_lightsSrv = CreateStructuredBuffer(lights, m_lights);
    m_directionalLightsSrv = CreateStructuredBuffer(directionalLights, m_directionalLights);
    m_bakedPointLightsSrv = CreateStructuredBuffer(bakedLights, m_bakedPointLights);
    m_bakedDirectionalLightsSrv = CreateStructuredBuffer(bakedDirectionalLights, m_bakedDirectionalLights);
    m_posesSrv = CreateStructuredBuffer(poses, m_poses);
    m_paramsSrv = CreateStructuredBuffer(m_paramsCpu, m_params);
    m_previousParamsSrv = CreateStructuredBuffer(m_paramsCpu, m_previousParams);
    m_staticObjectsSrv = CreateStructuredBuffer(staticObjects, m_staticObjects);
    m_dynamicObjectsSrv = CreateStructuredBuffer(dynamicObjects, m_dynamicObjects);
    m_shadowObjectsSrv = CreateStructuredBuffer(shadowObjects, m_shadowObjects);
    m_dynamicObjectsCpu = dynamicObjects;
    m_shadowObjectsCpu = shadowObjects;
    m_staticObjectCount = (uint32_t)staticObjects.size();
    m_dynamicObjectCount = (uint32_t)dynamicObjects.size();
    m_shadowObjectCount = (uint32_t)shadowObjects.size();
    report("Measuring the shapes...");
    ComputeBounds(pipelines);
    CreateBvhBuffers();
    InitSunVisibility(scene, cacheDir, progress);

    printf("Scene: %u objects in %u entries, %u shapes, %zu materials, %u textures, %u point lights\n", m_drawnObjectCount,
           m_objectCount, m_shapeCount, materials.size(), (uint32_t)m_textures.size(), m_lightCount);
}

void SceneGpu::PlaceObject(uint32_t sceneObject, const Transform& world) {
    uint32_t first = sceneObject < m_gpuIndex.size() ? m_gpuIndex[sceneObject] : kInvalidIndex;
    if (first == kInvalidIndex || first < m_bvhCount) throw std::invalid_argument("only a dynamic Object with a shape can be placed");
    for (uint32_t index = first; index < first + m_partCount[sceneObject]; ++index) {
        GpuObject& gpu = m_objectsCpu[index];
        if (!m_placed[index - m_bvhCount]) m_appearedObjects.push_back(index);
        gpu.position = world.position;
        gpu.scale = world.scale;
        gpu.rotation = {world.rotation.x, world.rotation.y, world.rotation.z, world.rotation.w};
        // The box is the GPU's to give: the bounds pass writes it into the frame's entry, and the CPU works with the
        // last one it read back, placed where the Object is now.
        Aabb box = Grown(WorldBox(m_localBounds[index], world));
        gpu.boundsCenter = box.Center();
        gpu.boundsHalfSize = box.HalfSize();
        m_world[index] = world;
        m_movedObjects.push_back(index);
        m_placed[index - m_bvhCount] = true;
        m_placedBounds[index - m_bvhCount] = box;
    }
}

void SceneGpu::HideObject(uint32_t sceneObject) {
    Transform farAway = {{0, -1e5f, 0}, quat{}, 1.0f};
    PlaceObject(sceneObject, farAway);
    uint32_t first = m_gpuIndex[sceneObject];
    for (uint32_t index = first; index < first + m_partCount[sceneObject]; ++index) m_placed[index - m_bvhCount] = false;
}

void SceneGpu::AddSpawnSlots(uint32_t count) {
    // Each one entry, hidden far below the scene, with room for kSpawnMaterialSlots materials and the values of any
    // shape. Until an Object is spawned into it, its shape is the scene's first, with its values all zero.
    Transform farAway = {{0, -1e5f, 0}, quat{}, 1.0f};
    uint32_t slotSize = SpawnSlotSize();
    for (uint32_t i = 0; i < count; ++i) {
        uint32_t index = m_objectCount++;
        m_gpuIndex.push_back(index);
        m_partCount.push_back(1);
        m_rigIndex.push_back(kInvalidIndex);
        m_paramsOffset.push_back((uint32_t)m_paramsCpu.size());
        m_paramsCpu.resize(m_paramsCpu.size() + slotSize, 0);
        GpuObject gpu = {};
        gpu.position = farAway.position;
        gpu.scale = farAway.scale;
        gpu.rotation = {farAway.rotation.x, farAway.rotation.y, farAway.rotation.z, farAway.rotation.w};
        gpu.materialsOffset = (uint32_t)m_objectMaterialsCpu.size();
        m_objectMaterialsCpu.resize(m_objectMaterialsCpu.size() + kSpawnMaterialSlots, 0);
        gpu.paramsOffset = m_paramsOffset.back();
        gpu.poseOffset = kInvalidIndex;
        gpu.object = index;
        m_objectsCpu.push_back(gpu);
        m_world.push_back(farAway);
        m_localBounds.push_back({});
        m_placed.push_back(false);
        m_placedBounds.push_back({});
        m_dynamicObjectsCpu.push_back(index);
        m_shadowObjectsCpu.push_back(index);
    }

    // Every buffer the entries size, made again at the new size. Last frame's table and values are this frame's
    // before it changes them: the CPU's copies, as WriteMovedObjects has not run yet.
    for (uint32_t descriptor : {m_objectsSrv, m_previousObjectsSrv, m_objectsUav, m_localBoundsUav, m_objectMaterialsSrv, m_paramsSrv,
                                m_previousParamsSrv, m_dynamicObjectsSrv, m_shadowObjectsSrv})
        m_heap->Free(descriptor);
    FreeBvhTree(m_dynamicBvh);
    FreeBvhTree(m_shadowBvh);
    m_objectsSrv = CreateStructuredBuffer(m_objectsCpu, m_objects, D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS);
    m_previousObjectsSrv = CreateStructuredBuffer(m_objectsCpu, m_previousObjects);
    m_objectsUav = m_heap->Allocate();
    CreateStructuredUav(m_device, m_objects.Get(), m_objectCount, sizeof(GpuObject), m_heap->Cpu(m_objectsUav));
    m_localBoundsUav = CreateUavBuffer(m_objectCount, sizeof(GpuLocalBounds), m_localBoundsBuffer);
    m_localBoundsReadback = CreateBuffer(m_device, (uint64_t)m_objectCount * sizeof(GpuLocalBounds), D3D12_HEAP_TYPE_READBACK);
    m_dynamicReadback.clear();  // made at the new size by the next frames; the boxes read before stay
    m_objectMaterialsSrv = CreateStructuredBuffer(m_objectMaterialsCpu, m_objectMaterials);
    m_objectMaterialsChanged = false;
    m_paramsSrv = CreateStructuredBuffer(m_paramsCpu, m_params);
    m_previousParamsSrv = CreateStructuredBuffer(m_paramsCpu, m_previousParams);
    m_dynamicObjectsSrv = CreateStructuredBuffer(m_dynamicObjectsCpu, m_dynamicObjects);
    m_shadowObjectsSrv = CreateStructuredBuffer(m_shadowObjectsCpu, m_shadowObjects);
    m_dynamicObjectCount = (uint32_t)m_dynamicObjectsCpu.size();
    m_shadowObjectCount = (uint32_t)m_shadowObjectsCpu.size();
    CreateBvhTree(m_dynamicBvh, m_dynamicObjectCount, m_dynamicObjectsSrv);
    CreateBvhTree(m_shadowBvh, m_shadowObjectCount, m_shadowObjectsSrv);
}

void SceneGpu::Spawn(const Scene& scene, uint32_t sceneObject) {
    if (sceneObject < m_spawnFirst || sceneObject >= m_gpuIndex.size()) throw std::invalid_argument("not a spawn slot");
    const Object& object = scene.objects.at(sceneObject);
    if (!object.shape) throw std::invalid_argument("a spawned Object needs a shape");
    const ShapeLayout& layout = m_layouts.at(object.shapeIndex);
    if (layout.PartCount() != 1 || layout.shadow) throw std::invalid_argument("a spawned Object's shape is one part, without a shadow shape");
    if (object.rig) throw std::invalid_argument("a spawned Object has no rig");
    if (object.materials.size() > kSpawnMaterialSlots)
        throw std::invalid_argument(std::format("a spawned Object has {} materials at most", kSpawnMaterialSlots));
    std::vector<uint32_t> packed = PackParams(layout, object.params, object.bones, nullptr);
    uint32_t index = m_gpuIndex[sceneObject];
    GpuObject& gpu = m_objectsCpu[index];
    gpu.shape = object.shapeIndex;
    std::copy(packed.begin(), packed.end(), m_paramsCpu.begin() + m_paramsOffset[sceneObject]);
    m_paramsChanged = true;
    m_paramsChangedObjects.push_back(index);
    gpu.materialCount = (uint32_t)object.materials.size();
    std::copy(object.materials.begin(), object.materials.end(), m_objectMaterialsCpu.begin() + gpu.materialsOffset);
    m_objectMaterialsChanged = true;
    gpu.shadowTint = PackTint(scene.ShadowTint(object));
    m_localBounds[index] = SpawnBounds(object);
    m_movedObjects.push_back(index);
}

void SceneGpu::PoseObject(uint32_t sceneObject, const Transform& world, Pose pose) {
    uint32_t index = sceneObject < m_rigIndex.size() ? m_rigIndex[sceneObject] : kInvalidIndex;
    if (index == kInvalidIndex) throw std::invalid_argument("only an Object with a rig can be posed");
    RigSpan& rig = m_rigs[index];
    if (pose.size() != rig.jointCount) throw std::invalid_argument("the pose does not have the rig's joints");
    uint32_t first = m_gpuIndex[sceneObject];
    bool appearing = first == kInvalidIndex || first < m_bvhCount || !m_placed[first - m_bvhCount];
    PlaceObject(sceneObject, world);

    // Before the first pose, and when the Object comes back into view, there is no last frame: the surface was
    // where it is.
    if (!rig.posed || appearing) rig.pose.assign(pose.begin(), pose.end());
    // Last frame's bones are in the Object's space of last frame: the march places them with last frame's entry.
    for (uint32_t joint = 0; joint < rig.jointCount; ++joint) {
        rig.matrices[joint] = BoneMatrix(pose[joint]);
        rig.matrices[rig.jointCount + joint] = BoneMatrix(rig.pose[joint]);
    }
    rig.pose.assign(pose.begin(), pose.end());
    rig.posed = true;
    rig.changed = true;
}

bool SceneGpu::LayOutParams(const Scene& scene) {
    std::vector<uint32_t> before = m_paramsOffset;
    // The spawn slots added since scene was copied (a reload's is from when the reload began) are empty in it.
    Object empty;
    size_t count = std::max(scene.objects.size(), m_gpuIndex.size());
    std::vector<uint32_t> values, offsets(count, kInvalidIndex);
    uint32_t slotSize = SpawnSlotSize();
    for (size_t i = 0; i < count; ++i) {
        const Object& object = i < scene.objects.size() ? scene.objects[i] : empty;
        bool slot = i >= m_spawnFirst;
        if (!object.shape && !slot) continue;
        std::vector<uint32_t> packed;
        try {
            if (object.shape)
                packed = PackParams(m_layouts[object.shapeIndex], object.params, object.bones,
                                    object.rig && object.rig->asset ? &object.rig->asset->skeleton : nullptr);
        } catch (const ShapeError& error) {
            throw ShapeError(std::format("{}: object {} ({}): {}", object.shape->Path(), i, object.name, error.what()));
        }
        if (slot) packed.resize(slotSize, 0);
        if (packed.empty()) continue;
        offsets[i] = (uint32_t)values.size();
        values.insert(values.end(), packed.begin(), packed.end());
    }
    m_paramsCpu = std::move(values);
    m_paramsOffset = std::move(offsets);
    for (size_t i = 0; i < count; ++i) {
        const Object& object = i < scene.objects.size() ? scene.objects[i] : empty;
        if (m_gpuIndex[i] == kInvalidIndex || (!object.shape && i < m_spawnFirst)) continue;
        for (uint32_t part = 0; part < m_partCount[i]; ++part) {
            GpuObject& gpu = m_objectsCpu[m_gpuIndex[i] + part];
            gpu.shape = object.shape ? object.shapeIndex : 0;
            gpu.paramsOffset = m_paramsOffset[i];
        }
    }
    return m_paramsOffset != before;
}

void SceneGpu::SetParams(uint32_t sceneObject, const Object& object) {
    if (!object.shape) return;
    std::vector<uint32_t> packed = PackParams(m_layouts[object.shapeIndex], object.params, object.bones,
                                              object.rig && object.rig->asset ? &object.rig->asset->skeleton : nullptr);
    if (packed.empty()) return;
    std::copy(packed.begin(), packed.end(), m_paramsCpu.begin() + m_paramsOffset[sceneObject]);
    m_paramsChanged = true;
    // A static Object's box, and the BVH with it, follow before the next frame. A dynamic one's is measured every frame.
    uint32_t index = m_gpuIndex[sceneObject];
    if (index != kInvalidIndex && index < m_bvhCount) m_boundsStale = true;
    if (index != kInvalidIndex)
        for (uint32_t entry = index; entry < index + m_partCount[sceneObject]; ++entry) m_paramsChangedObjects.push_back(entry);
}

void SceneGpu::UpdateShapes(const Scene& scene, const std::vector<ShapeLayout>& layouts, PipelineCache& pipelines) {
    m_layouts = layouts;
    // A new layout needs a buffer of its own; the frames before still read the old one. Last frame's values in the
    // old layout mean nothing in the new one: the shapes start without motion.
    if (LayOutParams(scene)) {
        m_heap->Free(m_paramsSrv);
        m_heap->Free(m_previousParamsSrv);
        m_paramsSrv = CreateStructuredBuffer(m_paramsCpu, m_params);
        m_previousParamsSrv = CreateStructuredBuffer(m_paramsCpu, m_previousParams);
    } else {
        m_paramsChanged = true;
    }
    m_shapeCount = (uint32_t)scene.shapes.size();
    ComputeBounds(pipelines);
}

void SceneGpu::RebuildStaticBounds() {
    m_leafBounds.clear();
    m_bounds = {{Aabb::kHuge, Aabb::kHuge, Aabb::kHuge}, {-Aabb::kHuge, -Aabb::kHuge, -Aabb::kHuge}};
    for (uint32_t i = 0; i < m_bvhCount; ++i) {
        // The box the BVH build makes of the Object, with the same arithmetic.
        Aabb box = Aabb::FromCenter(m_objectsCpu[i].boundsCenter, m_objectsCpu[i].boundsHalfSize);
        m_leafBounds.push_back(box);
        m_bounds = m_bounds.Union(box);
    }
    if (m_objectCount == 0) m_bounds = {};
    MortonFrame frame = MortonFrameOf(m_leafBounds);
    m_bvh.build.centerMin = frame.min;
    m_bvh.build.centerScale = frame.scale;
    m_bvhDirty = true;
}

void SceneGpu::DispatchBounds(ID3D12GraphicsCommandList* cmd, ID3D12PipelineState* pipeline, uint32_t first, uint32_t count) {
    Barriers()
        .Transition(m_objects.Get(), D3D12_RESOURCE_STATE_COMMON, D3D12_RESOURCE_STATE_UNORDERED_ACCESS)
        .Transition(m_localBoundsBuffer.Get(), D3D12_RESOURCE_STATE_COMMON, D3D12_RESOURCE_STATE_UNORDERED_ACCESS)
        .Flush(cmd);
    BoundsConstants pass = {};
    pass.objectsIndex = m_objectsUav;
    pass.localBoundsIndex = m_localBoundsUav;
    pass.posesIndex = m_posesSrv;
    pass.paramsIndex = m_paramsSrv;
    pass.first = first;
    pass.count = count;
    cmd->SetComputeRoot32BitConstants(PipelineCache::kRootConstants, sizeof(pass) / 4, &pass, 0);
    cmd->SetPipelineState(pipeline);
    cmd->Dispatch((count + 63) / 64, 1, 1);
    Barriers()
        .Transition(m_objects.Get(), D3D12_RESOURCE_STATE_UNORDERED_ACCESS, D3D12_RESOURCE_STATE_COMMON)
        .Transition(m_localBoundsBuffer.Get(), D3D12_RESOURCE_STATE_UNORDERED_ACCESS, D3D12_RESOURCE_STATE_COPY_SOURCE)
        .Flush(cmd);
}

void SceneGpu::ReadLocalBounds(ID3D12Resource* readback, uint32_t first, uint32_t count) {
    GpuLocalBounds* boxes = nullptr;
    D3D12_RANGE range = {0, (SIZE_T)count * sizeof(GpuLocalBounds)};
    CHECK_HR(readback->Map(0, &range, (void**)&boxes));
    for (uint32_t i = 0; i < count; ++i) m_localBounds[first + i] = {boxes[i].lo, boxes[i].hi};
    D3D12_RANGE noWrite = {};
    readback->Unmap(0, &noWrite);
}

void SceneGpu::ComputeBounds(PipelineCache& pipelines) {
    m_boundsStale = false;
    if (m_objectCount > 0) {
        // The pass reads each Object's entry and values as they are now.
        m_uploader->UploadBuffer(m_objects.Get(), m_objectsCpu.data(), m_objectsCpu.size() * sizeof(GpuObject));
        if (!m_paramsCpu.empty()) m_uploader->UploadBuffer(m_params.Get(), m_paramsCpu.data(), m_paramsCpu.size() * sizeof(uint32_t));
        m_paramsChanged = false;
        ID3D12PipelineState* pipeline = pipelines.Compute("accel/bounds", "csMain");
        m_uploader->Run([&](ID3D12GraphicsCommandList* cmd) {
            ID3D12DescriptorHeap* heaps[] = {m_heap->Get(), m_samplerHeap->Get()};
            cmd->SetDescriptorHeaps(2, heaps);
            cmd->SetComputeRootSignature(pipelines.RootSignature());
            DispatchBounds(cmd, pipeline, 0, m_objectCount);
            cmd->CopyBufferRegion(m_localBoundsReadback.Get(), 0, m_localBoundsBuffer.Get(), 0, (uint64_t)m_objectCount * sizeof(GpuLocalBounds));
        });
        ReadLocalBounds(m_localBoundsReadback.Get(), 0, m_objectCount);

        // The static Objects' boxes in the world are the CPU's: the BVH is checked against them. A dynamic Object's
        // is the GPU's every frame, and this one serves until then.
        for (uint32_t i = 0; i < m_objectCount; ++i) {
            Aabb box = WorldBox(m_localBounds[i], m_world[i]);
            if (i >= m_bvhCount) {
                box = Grown(box);
                m_placedBounds[i - m_bvhCount] = box;
            }
            m_objectsCpu[i].boundsCenter = box.Center();
            m_objectsCpu[i].boundsHalfSize = box.HalfSize();
        }
        m_uploader->UploadBuffer(m_objects.Get(), m_objectsCpu.data(), m_objectsCpu.size() * sizeof(GpuObject));
    }
    RebuildStaticBounds();
}

void SceneGpu::RecordDynamicBounds(ID3D12GraphicsCommandList* cmd, PipelineCache& pipelines, GpuProfiler& profiler, uint32_t frameSlot) {
    uint32_t dynamic = m_objectCount - m_bvhCount;
    if (dynamic == 0) return;
    GpuScope scope(profiler, cmd, "Bounds");
    DispatchBounds(cmd, pipelines.Compute("accel/bounds", "csMain"), m_bvhCount, dynamic);

    // Copied back for the CPU, which reads it once this frame is done on the GPU (ReadDynamicBounds).
    if (frameSlot >= m_dynamicReadback.size()) m_dynamicReadback.resize(frameSlot + 1);
    DynamicReadback& readback = m_dynamicReadback[frameSlot];
    if (!readback.buffer) readback.buffer = CreateBuffer(m_device, (uint64_t)dynamic * sizeof(GpuLocalBounds), D3D12_HEAP_TYPE_READBACK);
    cmd->CopyBufferRegion(readback.buffer.Get(), 0, m_localBoundsBuffer.Get(), (uint64_t)m_bvhCount * sizeof(GpuLocalBounds),
                          (uint64_t)dynamic * sizeof(GpuLocalBounds));
    readback.written = true;
    Barriers().Transition(m_localBoundsBuffer.Get(), D3D12_RESOURCE_STATE_COPY_SOURCE, D3D12_RESOURCE_STATE_COMMON).Flush(cmd);
}

void SceneGpu::ReadDynamicBounds(uint32_t frameSlot) {
    if (frameSlot >= m_dynamicReadback.size() || !m_dynamicReadback[frameSlot].written) return;
    m_dynamicReadback[frameSlot].written = false;
    ReadLocalBounds(m_dynamicReadback[frameSlot].buffer.Get(), m_bvhCount, m_objectCount - m_bvhCount);
}

Aabb SceneGpu::WorldBounds(uint32_t sceneObject) const {
    uint32_t first = sceneObject < m_gpuIndex.size() ? m_gpuIndex[sceneObject] : kInvalidIndex;
    if (first == kInvalidIndex) return {};
    Aabb box = Aabb::FromCenter(m_objectsCpu[first].boundsCenter, m_objectsCpu[first].boundsHalfSize);
    for (uint32_t index = first + 1; index < first + m_partCount[sceneObject]; ++index)
        box = box.Union(Aabb::FromCenter(m_objectsCpu[index].boundsCenter, m_objectsCpu[index].boundsHalfSize));
    return box;
}

void SceneGpu::WriteMovedObjects(ID3D12GraphicsCommandList* cmd, UploadRing& ring) {
    // The entries whose values changed are flagged for this frame only: by the next, last frame's values are theirs.
    for (uint32_t index : m_paramsChangedBefore) {
        m_objectsCpu[index].paramsChanged = 0;
        m_movedObjects.push_back(index);
    }
    for (uint32_t index : m_paramsChangedObjects) {
        m_objectsCpu[index].paramsChanged = 1;
        m_movedObjects.push_back(index);
    }
    m_paramsChangedBefore.swap(m_paramsChangedObjects);
    m_paramsChangedObjects.clear();

    // Buffers are in COMMON between command lists, and the frame's passes read them from there.
    uint32_t dynamic = m_objectCount - m_bvhCount;
    if (dynamic > 0 || !m_movedObjects.empty()) {
        // Last frame's placements are the table before this frame's: the dynamic entries, as static ones never move.
        uint64_t offset = (uint64_t)m_bvhCount * sizeof(GpuObject);
        Barriers()
            .Transition(m_objects.Get(), D3D12_RESOURCE_STATE_COMMON, D3D12_RESOURCE_STATE_COPY_SOURCE)
            .Transition(m_previousObjects.Get(), D3D12_RESOURCE_STATE_COMMON, D3D12_RESOURCE_STATE_COPY_DEST)
            .Flush(cmd);
        if (dynamic > 0)
            cmd->CopyBufferRegion(m_previousObjects.Get(), offset, m_objects.Get(), offset, (uint64_t)dynamic * sizeof(GpuObject));
        Barriers().Transition(m_objects.Get(), D3D12_RESOURCE_STATE_COPY_SOURCE, D3D12_RESOURCE_STATE_COPY_DEST).Flush(cmd);
        for (uint32_t index : m_movedObjects) {
            UploadRing::Allocation upload = ring.Allocate(sizeof(GpuObject));
            memcpy(upload.cpu, &m_objectsCpu[index], sizeof(GpuObject));
            cmd->CopyBufferRegion(m_objects.Get(), (uint64_t)index * sizeof(GpuObject), upload.resource, upload.offset, sizeof(GpuObject));
        }
        // An Object that appears has no last frame: it was where it is.
        for (uint32_t index : m_appearedObjects) {
            UploadRing::Allocation upload = ring.Allocate(sizeof(GpuObject));
            memcpy(upload.cpu, &m_objectsCpu[index], sizeof(GpuObject));
            cmd->CopyBufferRegion(m_previousObjects.Get(), (uint64_t)index * sizeof(GpuObject), upload.resource, upload.offset,
                                  sizeof(GpuObject));
        }
        Barriers()
            .Transition(m_objects.Get(), D3D12_RESOURCE_STATE_COPY_DEST, D3D12_RESOURCE_STATE_COMMON)
            .Transition(m_previousObjects.Get(), D3D12_RESOURCE_STATE_COPY_DEST, D3D12_RESOURCE_STATE_COMMON)
            .Flush(cmd);
    }
    m_movedObjects.clear();
    m_appearedObjects.clear();

    // The spawned Objects' materials.
    if (m_objectMaterialsChanged) {
        uint64_t size = m_objectMaterialsCpu.size() * sizeof(uint32_t);
        UploadRing::Allocation upload = ring.Allocate(size);
        memcpy(upload.cpu, m_objectMaterialsCpu.data(), size);
        Barriers().Transition(m_objectMaterials.Get(), D3D12_RESOURCE_STATE_COMMON, D3D12_RESOURCE_STATE_COPY_DEST).Flush(cmd);
        cmd->CopyBufferRegion(m_objectMaterials.Get(), 0, upload.resource, upload.offset, size);
        Barriers().Transition(m_objectMaterials.Get(), D3D12_RESOURCE_STATE_COPY_DEST, D3D12_RESOURCE_STATE_COMMON).Flush(cmd);
        m_objectMaterialsChanged = false;
    }

    if (!m_paramsCpu.empty()) {
        // Last frame's values, like last frame's placements, are the buffer before this frame's.
        uint64_t size = m_paramsCpu.size() * sizeof(uint32_t);
        Barriers()
            .Transition(m_params.Get(), D3D12_RESOURCE_STATE_COMMON, D3D12_RESOURCE_STATE_COPY_SOURCE)
            .Transition(m_previousParams.Get(), D3D12_RESOURCE_STATE_COMMON, D3D12_RESOURCE_STATE_COPY_DEST)
            .Flush(cmd);
        cmd->CopyBufferRegion(m_previousParams.Get(), 0, m_params.Get(), 0, size);
        Barriers().Transition(m_params.Get(), D3D12_RESOURCE_STATE_COPY_SOURCE, D3D12_RESOURCE_STATE_COPY_DEST).Flush(cmd);
        if (m_paramsChanged) {
            UploadRing::Allocation upload = ring.Allocate(size);
            memcpy(upload.cpu, m_paramsCpu.data(), size);
            cmd->CopyBufferRegion(m_params.Get(), 0, upload.resource, upload.offset, size);
        }
        Barriers()
            .Transition(m_params.Get(), D3D12_RESOURCE_STATE_COPY_DEST, D3D12_RESOURCE_STATE_COMMON)
            .Transition(m_previousParams.Get(), D3D12_RESOURCE_STATE_COPY_DEST, D3D12_RESOURCE_STATE_COMMON)
            .Flush(cmd);
    }
    m_paramsChanged = false;

    bool posed = false;
    for (const RigSpan& rig : m_rigs) posed = posed || rig.changed;
    if (!posed) return;
    Barriers().Transition(m_poses.Get(), D3D12_RESOURCE_STATE_COMMON, D3D12_RESOURCE_STATE_COPY_DEST).Flush(cmd);
    for (RigSpan& rig : m_rigs) {
        if (!rig.changed) continue;
        rig.changed = false;
        uint64_t size = rig.matrices.size() * sizeof(GpuBoneMatrix);  // this frame's and last frame's; the rest pose stays
        UploadRing::Allocation upload = ring.Allocate(size);
        memcpy(upload.cpu, rig.matrices.data(), size);
        cmd->CopyBufferRegion(m_poses.Get(), (uint64_t)rig.offset * sizeof(GpuBoneMatrix), upload.resource, upload.offset, size);
    }
    Barriers().Transition(m_poses.Get(), D3D12_RESOURCE_STATE_COPY_DEST, D3D12_RESOURCE_STATE_COMMON).Flush(cmd);
}

template <class T>
uint32_t SceneGpu::CreateStructuredBuffer(const std::vector<T>& elements, ComPtr<ID3D12Resource>& buffer, D3D12_RESOURCE_FLAGS flags) {
    std::vector<T> data = elements;
    if (data.empty()) data.push_back(T{});
    uint64_t size = data.size() * sizeof(T);
    buffer = CreateBuffer(m_device, size, D3D12_HEAP_TYPE_DEFAULT, flags);
    m_uploader->UploadBuffer(buffer.Get(), data.data(), size);
    uint32_t srv = m_heap->Allocate();
    CreateStructuredSrv(m_device, buffer.Get(), (uint32_t)data.size(), sizeof(T), m_heap->Cpu(srv));
    return srv;
}

uint32_t SceneGpu::CreateUavBuffer(uint32_t elementCount, uint32_t stride, ComPtr<ID3D12Resource>& buffer) {
    elementCount = std::max(elementCount, 1u);
    buffer = CreateBuffer(m_device, (uint64_t)elementCount * stride, D3D12_HEAP_TYPE_DEFAULT, D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS);
    uint32_t uav = m_heap->Allocate();
    CreateStructuredUav(m_device, buffer.Get(), elementCount, stride, m_heap->Cpu(uav));
    return uav;
}

void SceneGpu::CreateBvhTree(BvhTree& tree, uint32_t count, uint32_t leavesSrv) {
    uint32_t nodeCount = std::max(2 * count, 2u) - 1;
    uint32_t padded = std::bit_ceil(std::max(count, 1u));

    BvhBuildConstants& build = tree.build;
    build.count = count;
    build.paddedCount = padded;
    build.leavesIndex = leavesSrv;
    build.keysIndex = CreateUavBuffer(padded, 4, tree.keys);
    build.valuesIndex = CreateUavBuffer(padded, 4, tree.values);
    build.nodesIndex = CreateUavBuffer(nodeCount, sizeof(GpuBvhNode), tree.nodes);
    build.parentsIndex = CreateUavBuffer(nodeCount, 4, tree.parents);
    build.countersIndex = CreateUavBuffer(std::max(count, 2u) - 1, 4, tree.counters);

    build.nodesRawIndex = m_heap->Allocate();
    CreateRawUav(m_device, tree.nodes.Get(), m_heap->Cpu(build.nodesRawIndex));
    tree.nodesSrv = m_heap->Allocate();
    CreateStructuredSrv(m_device, tree.nodes.Get(), nodeCount, sizeof(GpuBvhNode), m_heap->Cpu(tree.nodesSrv));
}

void SceneGpu::FreeBvhTree(BvhTree& tree) {
    const BvhBuildConstants& build = tree.build;
    for (uint32_t descriptor : {build.keysIndex, build.valuesIndex, build.nodesIndex, build.parentsIndex, build.countersIndex,
                                build.nodesRawIndex, tree.nodesSrv})
        m_heap->Free(descriptor);
}

uint32_t SceneGpu::SpawnSlotSize() const {
    uint32_t size = 1;
    for (const ShapeLayout& layout : m_layouts) size = std::max(size, layout.Size());
    return size;
}

void SceneGpu::CreateBvhBuffers() {
    CreateBvhTree(m_bvh, m_bvhCount, kInvalidIndex);
    MortonFrame frame = MortonFrameOf(m_leafBounds);
    m_bvh.build.centerMin = frame.min;
    m_bvh.build.centerScale = frame.scale;
    if (m_validateBvh) m_bvhReadback = CreateBuffer(m_device, (uint64_t)(std::max(2 * m_bvhCount, 2u) - 1) * sizeof(GpuBvhNode), D3D12_HEAP_TYPE_READBACK);

    CreateBvhTree(m_dynamicBvh, m_dynamicObjectCount, m_dynamicObjectsSrv);
    CreateBvhTree(m_shadowBvh, m_shadowObjectCount, m_shadowObjectsSrv);
}

void SceneGpu::RecordBvhBuild(ID3D12GraphicsCommandList* cmd, PipelineCache& pipelines, BvhTree& tree) {
    // Buffers decay to COMMON after every command list.
    Barriers toUav;
    for (ID3D12Resource* buffer : {tree.nodes.Get(), tree.keys.Get(), tree.values.Get(), tree.parents.Get(), tree.counters.Get()})
        toUav.Transition(buffer, D3D12_RESOURCE_STATE_COMMON, D3D12_RESOURCE_STATE_UNORDERED_ACCESS);
    toUav.Flush(cmd);

    auto dispatch = [&](uint32_t threads) {
        cmd->Dispatch((threads + 63) / 64, 1, 1);
        Barriers().Uav(nullptr).Flush(cmd);
    };
    const BvhBuildConstants& build = tree.build;
    cmd->SetComputeRoot32BitConstants(PipelineCache::kRootConstants, sizeof(build) / 4, &build, 0);
    cmd->SetPipelineState(pipelines.Compute("accel/bvh", "csMortonCodes"));
    dispatch(build.paddedCount);

    cmd->SetPipelineState(pipelines.Compute("accel/bvh", "csSortStep"));
    for (uint32_t block = 2; block <= build.paddedCount; block *= 2) {
        for (uint32_t stride = block / 2; stride > 0; stride /= 2) {
            uint32_t step[2] = {block, stride};
            cmd->SetComputeRoot32BitConstants(PipelineCache::kRootConstants, 2, step, offsetof(BvhBuildConstants, sortBlock) / 4);
            dispatch(build.paddedCount);
        }
    }

    cmd->SetPipelineState(pipelines.Compute("accel/bvh", "csHierarchy"));
    dispatch(build.count);
    cmd->SetPipelineState(pipelines.Compute("accel/bvh", "csRefit"));
    dispatch(build.count);
}

void SceneGpu::BuildBvh(ID3D12GraphicsCommandList* cmd, PipelineCache& pipelines, GpuProfiler& profiler) {
    D3D12_RESOURCE_STATES after = D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE;
    if (m_bvhDirty && m_bvhCount > 0) {
        GpuScope scope(profiler, cmd, "BVH build");
        RecordBvhBuild(cmd, pipelines, m_bvh);
        if (m_validateBvh) {
            Barriers().Transition(m_bvh.nodes.Get(), D3D12_RESOURCE_STATE_UNORDERED_ACCESS, D3D12_RESOURCE_STATE_COPY_SOURCE).Flush(cmd);
            cmd->CopyResource(m_bvhReadback.Get(), m_bvh.nodes.Get());
            Barriers().Transition(m_bvh.nodes.Get(), D3D12_RESOURCE_STATE_COPY_SOURCE, after).Flush(cmd);
            m_bvhCheckPending = true;
        } else {
            Barriers().Transition(m_bvh.nodes.Get(), D3D12_RESOURCE_STATE_UNORDERED_ACCESS, after).Flush(cmd);
        }
    }
    m_bvhDirty = false;
    if (m_dynamicObjectCount == 0) return;

    // The dynamic Objects' trees, over this frame's boxes. Their Morton codes quantize within the box around where
    // the CPU last had the placed ones: a few frames late, which only makes the tree a little less tight.
    GpuScope scope(profiler, cmd, "Dynamic BVH build");
    std::vector<Aabb> placed;
    for (size_t i = 0; i < m_placed.size(); ++i)
        if (m_placed[i]) placed.push_back(m_placedBounds[i]);
    MortonFrame frame = MortonFrameOf(placed.empty() ? m_placedBounds : placed);
    for (BvhTree* tree : {&m_dynamicBvh, &m_shadowBvh}) {
        if (tree->build.count == 0) continue;
        tree->build.centerMin = frame.min;
        tree->build.centerScale = frame.scale;
        RecordBvhBuild(cmd, pipelines, *tree);
        Barriers().Transition(tree->nodes.Get(), D3D12_RESOURCE_STATE_UNORDERED_ACCESS, after).Flush(cmd);
    }
}

void SceneGpu::CheckBvh() {
    m_bvhCheckPending = false;
    if (m_bvhCount == 0) return;
    std::vector<GpuBvhNode> nodes(2 * m_bvhCount - 1);
    void* data = nullptr;
    D3D12_RANGE range = {0, nodes.size() * sizeof(GpuBvhNode)};
    CHECK_HR(m_bvhReadback->Map(0, &range, &data));
    memcpy(nodes.data(), data, range.End);
    D3D12_RANGE noWrite = {};
    m_bvhReadback->Unmap(0, &noWrite);

    std::vector<std::string> problems = ValidateBvh(nodes, m_leafBounds);
    if (!problems.empty()) Fatal("GPU BVH is wrong (%zu problems), first: %s", problems.size(), problems[0].c_str());
    printf("BVH: %zu nodes over %u objects, checked\n", nodes.size(), m_bvhCount);
}

Aabb SceneGpu::FiniteStaticBounds() const {
    Aabb bounds = {{Aabb::kHuge, Aabb::kHuge, Aabb::kHuge}, {-Aabb::kHuge, -Aabb::kHuge, -Aabb::kHuge}};
    for (const Aabb& box : m_leafBounds)
        if (box.IsFinite()) bounds = bounds.Union(box);
    return bounds;
}

namespace {

// The first atlas's format: sun visibility and AO distance, or the AO distance alone without a sun
// (core/SunVisibility.h).
DXGI_FORMAT SunVisibilityFormat(bool sun) { return sun ? DXGI_FORMAT_R8G8_UNORM : DXGI_FORMAT_R8_UNORM; }

// The channels beside the first atlas, for the log.
std::string ChannelNames(const BakeChannels& channels) {
    std::string names;
    if (channels.sun) names += " with sun";
    if (channels.tint) names += " with tint";
    if (channels.pointVisibility) names += " with point visibility";
    if (channels.directionalVisibility) names += " with directional visibility";
    if (channels.light) names += " with light";
    return names;
}

}  // namespace

void SceneGpu::InitSunVisibility(const Scene& scene, const std::string& cacheDir, const std::function<void(const std::string&)>& progress) {
    auto report = [&](const std::string& step) {
        if (progress) progress(step);
    };
    // Ambient occlusion reads the bake as well, so it is made without a sun too.
    if (m_staticObjectCount == 0) return;
    bool sun = m_sunColor.x > 0.0f || m_sunColor.y > 0.0f || m_sunColor.z > 0.0f;
    BakeChannels channels = BakeChannelsFor(scene, sun);
    uint64_t key = SunVisibilityKey(scene, m_sunDirection, kSunVisibilityVoxelSize);
    char name[48];
    snprintf(name, sizeof(name), "/sun_%016llx.vis", (unsigned long long)key);
    std::string path = cacheDir + name;

    SunVisibility visibility;
    std::string error;
    report("Reading baked sun visibility...");
    if (ReadSunVisibility(path, key, visibility, error) && visibility.voxels.size() == visibility.grid.AtlasSamples() * SunVisibilityChannels(sun) &&
        visibility.tintVoxels.empty() != channels.tint && visibility.pointVisibilityVoxels.empty() != channels.pointVisibility &&
        visibility.directionalVisibilityVoxels.empty() != channels.directionalVisibility &&
        visibility.bakedLightVoxels.empty() != channels.light) {
        const SunVisibilityGrid& grid = visibility.grid;
        m_bakeGrid = grid;
        m_bakeMap = CreateTexture3D(m_device, grid.bricks.x, grid.bricks.y, grid.bricks.z, DXGI_FORMAT_R32_UINT, D3D12_RESOURCE_STATE_COPY_DEST);
        m_uploader->UploadTexture(m_bakeMap.Get(), {{(const uint8_t*)visibility.map.data(), grid.bricks.x * 4, grid.bricks.y, grid.bricks.z}},
                                  kSunVisibilityReadState);
        uint3 atlas = grid.AtlasSize();
        auto upload = [&](ComPtr<ID3D12Resource>& texture, DXGI_FORMAT format, const std::vector<uint8_t>& samples, uint32_t bytes) {
            texture = CreateTexture3D(m_device, atlas.x, atlas.y, atlas.z, format, D3D12_RESOURCE_STATE_COPY_DEST);
            m_uploader->UploadTexture(texture.Get(), {{samples.data(), atlas.x * bytes, atlas.y, atlas.z}}, kSunVisibilityReadState);
        };
        upload(m_sunVisibility, SunVisibilityFormat(sun), visibility.voxels, SunVisibilityChannels(sun));
        if (channels.tint) upload(m_tintVisibility, DXGI_FORMAT_R8G8B8A8_UNORM, visibility.tintVoxels, kSunTintChannels);
        if (channels.pointVisibility)
            upload(m_pointVisibility, DXGI_FORMAT_R8G8B8A8_UNORM, visibility.pointVisibilityVoxels, kPointVisibilityBytes);
        if (channels.directionalVisibility)
            upload(m_directionalVisibility, DXGI_FORMAT_R8_UNORM, visibility.directionalVisibilityVoxels, kDirectionalVisibilityBytes);
        if (channels.light) {
            upload(m_bakedLight, DXGI_FORMAT_R11G11B10_FLOAT, visibility.bakedLightVoxels, kBakedLightBytes);
            upload(m_bakedDirection, DXGI_FORMAT_R10G10B10A2_UNORM, visibility.bakedDirectionVoxels, kBakedDirectionBytes);
        }
        printf("Sun visibility: %u of %llu bricks at %.1f cm%s read from the cache\n", grid.brickCount, (unsigned long long)grid.MapEntries(),
               grid.voxelSize * 100.0f, ChannelNames(channels).c_str());
        UseSunVisibility();
        return;
    }

    // Not cached: sorted and baked over the first frames (ContinueBake), which shade without it meanwhile.
    m_bake = {};
    m_bake.pending = true;
    m_bake.channels = channels;
    m_bake.emitters = BakesEmitters(scene);
    m_bake.bounds = FiniteStaticBounds();
    m_bake.key = key;
    m_bake.cacheDir = cacheDir;
    m_bake.path = path;
    m_bake.start = std::chrono::steady_clock::now();
    StartBakeClassify(SunVisibilityGridWithin(m_bake.bounds, kSunVisibilityVoxelSize));
}

void SceneGpu::StartBakeClassify(const SunVisibilityGrid& grid) {
    FreeBakeDescriptors();
    m_bake.phase = BakePhase::Classify;
    m_bake.next = 0;
    m_bakeGrid = grid;
    m_bakeMap = CreateTexture3D(m_device, grid.bricks.x, grid.bricks.y, grid.bricks.z, DXGI_FORMAT_R32_UINT, D3D12_RESOURCE_STATE_UNORDERED_ACCESS,
                                D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS);
    m_bake.mapUav = m_heap->Allocate();
    CreateTexture3DUav(m_device, m_bakeMap.Get(), m_heap->Cpu(m_bake.mapUav));
    // A new buffer starts zeroed, as the count must. The list holds as many bricks as the budget could: past that, they
    // are only counted, and the grid gets coarser.
    m_bake.countUav = CreateUavBuffer(1, 4, m_bake.count);
    uint64_t brickBytes = (uint64_t)kBakeBrickSamples * kBakeBrickSamples * kBakeBrickSamples *
                          m_bake.channels.BytesPerVoxel();
    uint64_t room = (kSunVisibilityMaxBytes - std::min(grid.MapBytes(), kSunVisibilityMaxBytes)) / brickBytes;
    m_bake.bricksUav = CreateUavBuffer((uint32_t)std::min(grid.MapEntries(), room + 1), 16, m_bake.bricks);
    m_bake.countReadback = CreateBuffer(m_device, 4, D3D12_HEAP_TYPE_READBACK);
    printf("Sun visibility: sorting %ux%ux%u bricks of %.1f cm voxels\n", grid.bricks.x, grid.bricks.y, grid.bricks.z, grid.voxelSize * 100.0f);
}

void SceneGpu::FreeBakeDescriptors() {
    for (uint32_t* descriptor : {&m_bake.mapUav, &m_bake.uav, &m_bake.tintUav, &m_bake.pointVisibilityUav, &m_bake.directionalVisibilityUav, &m_bake.bakedLightUav, &m_bake.bakedDirectionUav,
                                 &m_bake.countUav, &m_bake.bricksUav, &m_bake.foundEmittersUav, &m_emittersSrv, &m_emitterGroupsSrv}) {
        if (*descriptor != kInvalidIndex) m_heap->Free(*descriptor);
        *descriptor = kInvalidIndex;
    }
    m_emitterCount = m_emitterGroupCount = 0;
}

void SceneGpu::RecordBakeReadback(ID3D12GraphicsCommandList* cmd, ID3D12Resource* texture, BakeReadback& readback) {
    D3D12_RESOURCE_DESC desc = texture->GetDesc();
    m_device->GetCopyableFootprints(&desc, 0, 1, 0, &readback.footprint, &readback.rows, nullptr, &readback.bytes);
    readback.buffer = CreateBuffer(m_device, readback.bytes, D3D12_HEAP_TYPE_READBACK);
    Barriers().Transition(texture, D3D12_RESOURCE_STATE_UNORDERED_ACCESS, D3D12_RESOURCE_STATE_COPY_SOURCE).Flush(cmd);
    D3D12_TEXTURE_COPY_LOCATION dst = {readback.buffer.Get(), D3D12_TEXTURE_COPY_TYPE_PLACED_FOOTPRINT};
    dst.PlacedFootprint = readback.footprint;
    D3D12_TEXTURE_COPY_LOCATION src = {texture, D3D12_TEXTURE_COPY_TYPE_SUBRESOURCE_INDEX};
    cmd->CopyTextureRegion(&dst, 0, 0, 0, &src, nullptr);
    Barriers().Transition(texture, D3D12_RESOURCE_STATE_COPY_SOURCE, kSunVisibilityReadState).Flush(cmd);
}

std::vector<uint8_t> SceneGpu::ReadBakeReadback(const BakeReadback& readback, uint3 size, uint32_t bytesPerTexel) {
    std::vector<uint8_t> texels((size_t)size.x * size.y * size.z * bytesPerTexel);
    uint8_t* data = nullptr;
    D3D12_RANGE range = {0, (SIZE_T)readback.bytes};
    CHECK_HR(readback.buffer->Map(0, &range, (void**)&data));
    for (uint32_t z = 0; z < size.z; ++z)
        for (uint32_t y = 0; y < size.y; ++y)
            memcpy(&texels[((size_t)z * size.y + y) * size.x * bytesPerTexel],
                   data + readback.footprint.Offset + ((UINT64)z * readback.rows + y) * readback.footprint.Footprint.RowPitch,
                   (size_t)size.x * bytesPerTexel);
    D3D12_RANGE noWrite = {};
    readback.buffer->Unmap(0, &noWrite);
    return texels;
}

bool SceneGpu::ContinueBake(ID3D12GraphicsCommandList* cmd, PipelineCache& pipelines, GpuProfiler& profiler) {
    if (!m_bake.pending || m_bake.waiting) return false;
    const SunVisibilityGrid& grid = m_bakeGrid;
    MarchConstants pass = {};
    pass.bakeMapUavIndex = m_bake.mapUav;
    pass.bakeCountIndex = m_bake.countUav;
    pass.bakeBricksIndex = m_bake.bricksUav;
    pass.sunBakeIndex = m_bake.uav;
    pass.tintBakeIndex = m_bake.tintUav;
    pass.pointVisibilityBakeIndex = m_bake.pointVisibilityUav;
    pass.directionalVisibilityBakeIndex = m_bake.directionalVisibilityUav;
    pass.bakedLightBakeIndex = m_bake.bakedLightUav;
    pass.bakedDirectionBakeIndex = m_bake.bakedDirectionUav;
    pass.emittersUavIndex = m_bake.foundEmittersUav;
    pass.bakeFirst = m_bake.next;
    // Buffers decay to COMMON after every command list.
    Barriers toUav;
    for (ID3D12Resource* buffer : {m_bake.count.Get(), m_bake.bricks.Get(), m_bake.foundEmitters.Get()})
        if (buffer) toUav.Transition(buffer, D3D12_RESOURCE_STATE_COMMON, D3D12_RESOURCE_STATE_UNORDERED_ACCESS);
    toUav.Flush(cmd);
    cmd->SetComputeRoot32BitConstants(PipelineCache::kRootConstants, sizeof(pass) / 4, &pass, 0);

    if (m_bake.phase == BakePhase::Classify) {
        {
            GpuScope scope(profiler, cmd, "Bake sort");
            cmd->SetPipelineState(pipelines.Compute("march/march", "csClassifyBakeBricks"));
            uint32_t slices = std::min(kBakeClassifySlicesPerFrame, grid.bricks.z - m_bake.next);
            cmd->Dispatch((grid.bricks.x + 7) / 8, (grid.bricks.y + 7) / 8, slices);
            m_bake.next += slices;
        }
        if (m_bake.next < grid.bricks.z) return false;
        // Every brick sorted: the count back, for FinishBake to size the atlases by.
        Barriers().Transition(m_bake.count.Get(), D3D12_RESOURCE_STATE_UNORDERED_ACCESS, D3D12_RESOURCE_STATE_COPY_SOURCE).Flush(cmd);
        cmd->CopyBufferRegion(m_bake.countReadback.Get(), 0, m_bake.count.Get(), 0, 4);
        m_bake.waiting = true;
        return true;
    }

    if (m_bake.phase == BakePhase::FindEmitters) {
        {
            GpuScope scope(profiler, cmd, "Bake emitters");
            uint32_t bricks = std::min(kBakeFindBricksPerFrame, grid.brickCount - m_bake.next);
            if (bricks > 0) {
                cmd->SetPipelineState(pipelines.Compute("march/march", "csFindEmitters"));
                cmd->Dispatch(bricks, 1, 1);
            }
            m_bake.next += bricks;
        }
        if (m_bake.next < grid.brickCount) return false;
        // Every listed brick searched: the patches back, for FinishBake to group.
        Barriers()
            .Transition(m_bake.count.Get(), D3D12_RESOURCE_STATE_UNORDERED_ACCESS, D3D12_RESOURCE_STATE_COPY_SOURCE)
            .Transition(m_bake.foundEmitters.Get(), D3D12_RESOURCE_STATE_UNORDERED_ACCESS, D3D12_RESOURCE_STATE_COPY_SOURCE)
            .Flush(cmd);
        cmd->CopyBufferRegion(m_bake.countReadback.Get(), 0, m_bake.count.Get(), 0, 4);
        cmd->CopyResource(m_bake.emittersReadback.Get(), m_bake.foundEmitters.Get());
        m_bake.waiting = true;
        return true;
    }

    {
        GpuScope scope(profiler, cmd, "Sun bake");
        uint32_t bricks = std::min(kBakeBricksPerFrame, grid.brickCount - m_bake.next);
        if (bricks > 0) {
            cmd->SetPipelineState(pipelines.Compute("march/march", "csBakeSunVisibility"));
            cmd->Dispatch(bricks, 1, 1);
        }
        m_bake.next += bricks;
    }
    std::vector<ID3D12Resource*> atlases;
    for (ID3D12Resource* texture : {m_sunVisibility.Get(), m_tintVisibility.Get(), m_pointVisibility.Get(), m_directionalVisibility.Get(), m_bakedLight.Get(),
                                    m_bakedDirection.Get()})
        if (texture) atlases.push_back(texture);
    if (m_bake.next < grid.brickCount) {
        Barriers barriers;
        for (ID3D12Resource* texture : atlases) barriers.Uav(texture);
        barriers.Flush(cmd);
        return false;
    }

    // The last bricks: copy it all back for the cache, and leave it ready to read.
    RecordBakeReadback(cmd, m_bakeMap.Get(), m_bake.mapReadback);
    RecordBakeReadback(cmd, m_sunVisibility.Get(), m_bake.readback);
    if (m_tintVisibility) RecordBakeReadback(cmd, m_tintVisibility.Get(), m_bake.tintReadback);
    if (m_pointVisibility) RecordBakeReadback(cmd, m_pointVisibility.Get(), m_bake.pointVisibilityReadback);
    if (m_directionalVisibility) RecordBakeReadback(cmd, m_directionalVisibility.Get(), m_bake.directionalVisibilityReadback);
    if (m_bakedLight) {
        RecordBakeReadback(cmd, m_bakedLight.Get(), m_bake.bakedLightReadback);
        RecordBakeReadback(cmd, m_bakedDirection.Get(), m_bake.bakedDirectionReadback);
    }
    m_bake.waiting = true;
    return true;
}

void SceneGpu::UseFoundEmitters() {
    uint32_t* count = nullptr;
    D3D12_RANGE range = {0, 4};
    CHECK_HR(m_bake.countReadback->Map(0, &range, (void**)&count));
    uint32_t found = *count;
    D3D12_RANGE noWrite = {};
    m_bake.countReadback->Unmap(0, &noWrite);
    if (found > kMaxEmitters) printf("Sun visibility: %u emitter patches, of which only %u give light\n", found, kMaxEmitters);

    std::vector<GpuEmitter> emitters(std::min(found, kMaxEmitters));
    GpuEmitter* data = nullptr;
    range = {0, emitters.size() * sizeof(GpuEmitter)};
    CHECK_HR(m_bake.emittersReadback->Map(0, &range, (void**)&data));
    memcpy(emitters.data(), data, range.End);
    m_bake.emittersReadback->Unmap(0, &noWrite);

    std::vector<GpuEmitterGroup> groups = GroupEmitters(emitters);
    m_emitterCount = (uint32_t)emitters.size();
    m_emitterGroupCount = (uint32_t)groups.size();
    m_emittersSrv = CreateStructuredBuffer(emitters, m_emitters);
    m_emitterGroupsSrv = CreateStructuredBuffer(groups, m_emitterGroups);
    printf("Sun visibility: %u emitter patches on %u Objects\n", m_emitterCount, m_emitterGroupCount);
    m_heap->Free(m_bake.foundEmittersUav);
    m_bake.foundEmittersUav = kInvalidIndex;
    m_bake.foundEmitters.Reset();
    m_bake.emittersReadback.Reset();
}

void SceneGpu::FinishBake() {
    m_bake.waiting = false;
    SunVisibilityGrid& grid = m_bakeGrid;
    uint32_t bytesPerVoxel = m_bake.channels.BytesPerVoxel();
    if (m_bake.phase == BakePhase::Classify) {
        uint32_t* count = nullptr;
        D3D12_RANGE range = {0, 4};
        CHECK_HR(m_bake.countReadback->Map(0, &range, (void**)&count));
        grid.brickCount = *count;
        D3D12_RANGE noWrite = {};
        m_bake.countReadback->Unmap(0, &noWrite);
        if (grid.Bytes(bytesPerVoxel) > kSunVisibilityMaxBytes) {
            float voxelSize = CoarserSunVisibilityVoxelSize(grid, bytesPerVoxel);
            printf("Sun visibility: %u bricks of %.1f cm voxels would take %.1f MB, sorting again\n", grid.brickCount,
                   grid.voxelSize * 100.0f, grid.Bytes(bytesPerVoxel) / 1048576.0);
            StartBakeClassify(SunVisibilityGridWithin(m_bake.bounds, voxelSize));
            return;
        }
        // The atlases, for the bricks counted.
        m_bake.next = 0;
        uint3 atlas = grid.AtlasSize();
        auto create = [&](ComPtr<ID3D12Resource>& texture, uint32_t& uav, DXGI_FORMAT format) {
            texture = CreateTexture3D(m_device, atlas.x, atlas.y, atlas.z, format, D3D12_RESOURCE_STATE_UNORDERED_ACCESS,
                                      D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS);
            uav = m_heap->Allocate();
            CreateTexture3DUav(m_device, texture.Get(), m_heap->Cpu(uav));
        };
        const BakeChannels& channels = m_bake.channels;
        create(m_sunVisibility, m_bake.uav, SunVisibilityFormat(channels.sun));
        if (channels.tint) create(m_tintVisibility, m_bake.tintUav, DXGI_FORMAT_R8G8B8A8_UNORM);
        if (channels.pointVisibility) create(m_pointVisibility, m_bake.pointVisibilityUav, DXGI_FORMAT_R8G8B8A8_UNORM);
        if (channels.directionalVisibility) create(m_directionalVisibility, m_bake.directionalVisibilityUav, DXGI_FORMAT_R8_UNORM);
        if (channels.light) {
            create(m_bakedLight, m_bake.bakedLightUav, DXGI_FORMAT_R11G11B10_FLOAT);
            create(m_bakedDirection, m_bake.bakedDirectionUav, DXGI_FORMAT_R10G10B10A2_UNORM);
        }
        if (m_bake.emitters) {
            // A new count, zeroed, for the patches.
            m_heap->Free(m_bake.countUav);
            m_bake.countUav = CreateUavBuffer(1, 4, m_bake.count);
            m_bake.foundEmittersUav = CreateUavBuffer(kMaxEmitters, sizeof(GpuEmitter), m_bake.foundEmitters);
            m_bake.emittersReadback = CreateBuffer(m_device, (uint64_t)kMaxEmitters * sizeof(GpuEmitter), D3D12_HEAP_TYPE_READBACK);
            m_bake.phase = BakePhase::FindEmitters;
        } else {
            m_bake.phase = BakePhase::Bake;
        }
        printf("Sun visibility: baking %u of %llu bricks at %.1f cm%s while rendering\n", grid.brickCount,
               (unsigned long long)grid.MapEntries(), grid.voxelSize * 100.0f, ChannelNames(channels).c_str());
        return;
    }
    if (m_bake.phase == BakePhase::FindEmitters) {
        UseFoundEmitters();
        m_bake.next = 0;
        m_bake.phase = BakePhase::Bake;
        return;
    }

    double seconds = std::chrono::duration<double>(std::chrono::steady_clock::now() - m_bake.start).count();
    printf("Sun visibility: baked %u bricks in %.2f s\n", grid.brickCount, seconds);
    FreeBakeDescriptors();
    m_emitters.Reset();
    m_emitterGroups.Reset();
    UseSunVisibility();

    SunVisibility visibility;
    visibility.grid = grid;
    std::vector<uint8_t> map = ReadBakeReadback(m_bake.mapReadback, grid.bricks, 4);
    visibility.map.resize(grid.MapEntries());
    memcpy(visibility.map.data(), map.data(), map.size());
    uint3 atlas = grid.AtlasSize();
    visibility.voxels = ReadBakeReadback(m_bake.readback, atlas, SunVisibilityChannels(m_bake.channels.sun));
    if (m_bake.tintReadback.buffer) visibility.tintVoxels = ReadBakeReadback(m_bake.tintReadback, atlas, kSunTintChannels);
    if (m_bake.pointVisibilityReadback.buffer)
        visibility.pointVisibilityVoxels = ReadBakeReadback(m_bake.pointVisibilityReadback, atlas, kPointVisibilityBytes);
    if (m_bake.directionalVisibilityReadback.buffer)
        visibility.directionalVisibilityVoxels = ReadBakeReadback(m_bake.directionalVisibilityReadback, atlas, kDirectionalVisibilityBytes);
    if (m_bake.bakedLightReadback.buffer) {
        visibility.bakedLightVoxels = ReadBakeReadback(m_bake.bakedLightReadback, atlas, kBakedLightBytes);
        visibility.bakedDirectionVoxels = ReadBakeReadback(m_bake.bakedDirectionReadback, atlas, kBakedDirectionBytes);
    }

    // Written on a thread of its own: hundreds of megabytes would stall a frame.
    if (m_cacheWriter.joinable()) m_cacheWriter.join();
    m_cacheWriter = std::thread([visibility = std::move(visibility), cacheDir = m_bake.cacheDir, path = m_bake.path, key = m_bake.key] {
        std::error_code ignored;
        std::filesystem::create_directories(cacheDir, ignored);
        if (!WriteSunVisibility(path, visibility, key)) Fatal("Cannot write %s", path.c_str());
        printf("Sun visibility: cached\n");
    });
    m_bake = {};
}

void SceneGpu::UseSunVisibility() {
    m_sunVisibilityBytes = 0;
    auto use = [&](ID3D12Resource* texture, uint32_t& srv) {
        if (!texture) return;
        srv = m_heap->Allocate();
        CreateTextureSrv(m_device, texture, m_heap->Cpu(srv));
        D3D12_RESOURCE_DESC desc = texture->GetDesc();
        m_sunVisibilityBytes += m_device->GetResourceAllocationInfo(0, 1, &desc).SizeInBytes;
    };
    use(m_bakeMap.Get(), m_bakeMapSrv);
    use(m_sunVisibility.Get(), m_sunVisibilitySrv);
    use(m_tintVisibility.Get(), m_tintVisibilitySrv);
    use(m_pointVisibility.Get(), m_pointVisibilitySrv);
    use(m_directionalVisibility.Get(), m_directionalVisibilitySrv);
    use(m_bakedLight.Get(), m_bakedLightSrv);
    use(m_bakedDirection.Get(), m_bakedDirectionSrv);
    printf("Sun visibility: %.1f MB\n", m_sunVisibilityBytes / 1048576.0);
}

SceneGpu::~SceneGpu() {
    if (m_cacheWriter.joinable()) m_cacheWriter.join();
    if (!m_heap) return;  // never loaded
    for (uint32_t srv : m_textureSrvs) m_heap->Free(srv);
    for (uint32_t descriptor : {m_objectsSrv, m_previousObjectsSrv, m_objectsUav, m_localBoundsUav, m_objectMaterialsSrv, m_materialsSrv,
                                m_lightsSrv, m_directionalLightsSrv, m_bakedPointLightsSrv, m_bakedDirectionalLightsSrv, m_posesSrv, m_paramsSrv, m_previousParamsSrv, m_staticObjectsSrv, m_dynamicObjectsSrv,
                                m_shadowObjectsSrv})
        m_heap->Free(descriptor);
    FreeBvhTree(m_bvh);
    FreeBvhTree(m_dynamicBvh);
    FreeBvhTree(m_shadowBvh);
    // The sun visibility's, once there is one, or a bake's still under way.
    for (uint32_t descriptor : {m_bakeMapSrv, m_sunVisibilitySrv, m_tintVisibilitySrv, m_pointVisibilitySrv, m_directionalVisibilitySrv, m_bakedLightSrv, m_bakedDirectionSrv})
        if (descriptor != kInvalidIndex) m_heap->Free(descriptor);
    FreeBakeDescriptors();
}

uint32_t SceneGpu::LoadTexture(const std::string& path) {
    DdsImage image;
    std::string error;
    if (!LoadDds(path, image, error)) Fatal("Texture: %s", error.c_str());

    ComPtr<ID3D12Resource> texture = CreateTexture2D(m_device, image.width, image.height, image.format, D3D12_RESOURCE_FLAG_NONE,
                                                     D3D12_RESOURCE_STATE_COPY_DEST, (uint16_t)image.mips.size());
    std::vector<Uploader::Subresource> subresources;
    for (const DdsImage::Mip& mip : image.mips) subresources.push_back({image.data.data() + mip.offset, mip.rowPitch, mip.rows});
    m_uploader->UploadTexture(texture.Get(), subresources,
                              D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE | D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE);

    uint32_t srv = m_heap->Allocate();
    CreateTextureSrv(m_device, texture.Get(), m_heap->Cpu(srv));
    m_textures.push_back(texture);
    m_textureSrvs.push_back(srv);
    return srv;
}

void SceneGpu::LoadSky(const std::string& path) {
    SkyMap sky;
    if (path.empty()) {
        // No sky: a small black one, which the ambient light below fills.
        sky.width = 64;
        sky.height = 32;
        sky.texels.assign((size_t)sky.width * sky.height, float3{});
    } else {
        std::string error;
        if (!LoadSkyMap(path, sky, error)) Fatal("Sky: %s", error.c_str());
        for (float3& texel : sky.texels) texel = texel * m_environment.skyIntensity;
    }

    // The sky's sun is taken out of it either way: a sun the scene sets replaces it.
    SkySun sun = ExtractSun(sky, m_environment.sunThreshold);
    m_sunDirection = sun.direction;
    m_sunColor = sun.color;
    float3 sunColor = m_environment.sunColor;
    if (sunColor.x > 0.0f || sunColor.y > 0.0f || sunColor.z > 0.0f) {
        m_sunDirection = Normalize(m_environment.towardSun);
        m_sunColor = sunColor;
    }
    // The ambient light lights as a uniform sky of its radiance would, which only shifts the constant term
    // (SkyIrradiance), but it is not drawn: where the sky shows, or is reflected, it stays as it is.
    m_skyIrradiance = SkyIrradiance(sky);
    m_skyIrradiance[0] += m_environment.ambient;

    // Every mip down to 1x1, as half floats.
    std::vector<SkyMap> mips = {std::move(sky)};
    while (mips.back().width > 1 || mips.back().height > 1) mips.push_back(Downsample(mips.back()));
    std::vector<std::vector<uint16_t>> halves;
    std::vector<Uploader::Subresource> subresources;
    for (const SkyMap& mip : mips) {
        std::vector<uint16_t>& texels = halves.emplace_back();
        texels.reserve(mip.texels.size() * 4);
        for (float3 t : mip.texels) {
            for (float c : {t.x, t.y, t.z, 1.0f}) texels.push_back(DirectX::PackedVector::XMConvertFloatToHalf(std::fmin(c, 65504.0f)));
        }
        subresources.push_back({(const uint8_t*)texels.data(), mip.width * 8, mip.height});
    }

    ComPtr<ID3D12Resource> texture = CreateTexture2D(m_device, mips[0].width, mips[0].height, DXGI_FORMAT_R16G16B16A16_FLOAT,
                                                     D3D12_RESOURCE_FLAG_NONE, D3D12_RESOURCE_STATE_COPY_DEST, (uint16_t)mips.size());
    m_uploader->UploadTexture(texture.Get(), subresources,
                              D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE | D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE);
    m_skySrv = m_heap->Allocate();
    CreateTextureSrv(m_device, texture.Get(), m_heap->Cpu(m_skySrv));
    m_textures.push_back(texture);
    m_textureSrvs.push_back(m_skySrv);
    printf("Sky: %ux%u, sun (%.2f, %.2f, %.2f) towards (%.2f, %.2f, %.2f)\n", mips[0].width, mips[0].height, m_sunColor.x,
           m_sunColor.y, m_sunColor.z, m_sunDirection.x, m_sunDirection.y, m_sunDirection.z);
}

void SceneGpu::FillFrameConstants(FrameConstants& constants) const {
    constants.sunDirection = m_sunDirection;
    constants.sunColor = m_sunColor;
    constants.fogDensity = m_environment.fogDensity;
    constants.skyIndex = m_skySrv;
    constants.background = m_environment.background ? float4{m_environment.background->x, m_environment.background->y, m_environment.background->z, 1.0f} : float4{};
    for (int i = 0; i < 9; ++i) constants.skyIrradiance[i] = {m_skyIrradiance[i].x, m_skyIrradiance[i].y, m_skyIrradiance[i].z, 0.0f};
    constants.lightCount = m_lightCount;
    constants.objectCount = m_bvhCount;
    constants.objectsIndex = m_objectsSrv;
    constants.previousObjectsIndex = m_previousObjectsSrv;
    constants.objectMaterialsIndex = m_objectMaterialsSrv;
    constants.materialsIndex = m_materialsSrv;
    constants.lightsIndex = m_lightsSrv;
    constants.directionalLightsIndex = m_directionalLightsSrv;
    constants.directionalLightCount = m_directionalLightCount;
    constants.bvhNodesIndex = m_bvh.nodesSrv;
    constants.dynamicBvhNodesIndex = m_dynamicBvh.nodesSrv;
    constants.shadowBvhNodesIndex = m_shadowBvh.nodesSrv;
    constants.posesIndex = m_posesSrv;
    constants.paramsIndex = m_paramsSrv;
    constants.previousParamsIndex = m_previousParamsSrv;
    constants.staticObjectsIndex = m_staticObjectsSrv;
    constants.staticObjectCount = m_staticObjectCount;
    constants.dynamicObjectsIndex = m_dynamicObjectsSrv;
    constants.dynamicObjectCount = m_dynamicObjectCount;
    constants.shadowObjectsIndex = m_shadowObjectsSrv;
    constants.shadowObjectCount = m_shadowObjectCount;
    constants.sunVisibilityIndex = m_sunVisibilitySrv;
    constants.sunTintIndex = m_tintVisibilitySrv;
    constants.pointVisibilityIndex = m_pointVisibilitySrv;
    constants.directionalVisibilityIndex = m_directionalVisibilitySrv;
    // The grid is there while a bake is under way as well, for the bake's passes.
    const SunVisibilityGrid& grid = m_bakeGrid;
    constants.bakeMapIndex = m_bakeMapSrv;
    constants.sunVisibilityOrigin = grid.origin;
    constants.bakeInvVoxelSize = grid.voxelSize > 0.0f ? 1.0f / grid.voxelSize : 0.0f;
    constants.bakeSampleMax = {(float)(grid.bricks.x * kBakeBrickCells), (float)(grid.bricks.y * kBakeBrickCells),
                               (float)(grid.bricks.z * kBakeBrickCells)};
    uint3 atlas = grid.AtlasSize();
    constants.bakeAtlasScale = {1.0f / atlas.x, 1.0f / atlas.y, 1.0f / atlas.z};
    constants.bakedLightIndex = m_bakedLightSrv;
    constants.bakedDirectionIndex = m_bakedDirectionSrv;
    constants.bakedPointLightsIndex = m_bakedPointLightsSrv;
    constants.bakedPointLightCount = m_bakedPointLightCount;
    constants.bakedDirectionalLightsIndex = m_bakedDirectionalLightsSrv;
    constants.bakedDirectionalLightCount = m_bakedDirectionalLightCount;
    constants.emittersIndex = m_emittersSrv;
    constants.emitterCount = m_emitterCount;
    constants.emitterGroupsIndex = m_emitterGroupsSrv;
    constants.emitterGroupCount = m_emitterGroupCount;
    // The static scene plus the dynamic Objects placed this frame: rays are only marched inside these bounds.
    Aabb bounds = m_bounds;
    for (size_t i = 0; i < m_placed.size(); ++i)
        if (m_placed[i]) bounds = bounds.Union(m_placedBounds[i]);
    constants.sceneMin = bounds.min;
    constants.sceneMax = bounds.max;
}
