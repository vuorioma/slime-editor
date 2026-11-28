#include "core/Scene.h"

#include <algorithm>
#include <format>
#include <unordered_map>

namespace {

// The boxes a rigged Object is placed with, one per clip, so a frame's bounds need no work.
void FitClipBounds(Object& object) {
    if (!object.shape || !object.rig || !object.rig->asset) return;
    object.rig->clipBounds.clear();
    for (uint32_t clip = 0; clip < object.rig->asset->clips.size(); ++clip)
        object.rig->clipBounds.push_back(ClipBounds(object.shape->shape, *object.rig->asset, clip));
}

// The entry of an Object whose shape is being placed (EntryFor), so no other Object shares it.
constexpr uint32_t kNoEntry = 0xFFFFFFFF;

// The values of a shape's compiled-in parameters.
std::vector<float> BakedValues(const LiveLayout& layout, const ShapeParams& params) {
    std::vector<float> values;
    for (const std::string& param : layout.baked) values.push_back(params.at(param));
    return values;
}

}  // namespace

uint32_t Scene::IndexOf(const ShapeComponent& component) {
    for (uint32_t i = 0; i < shapes.size(); ++i)
        if (shapes[i].Id() == component.shape.Id()) return i;
    shapes.push_back(component.shape);
    live.emplace_back();
    return (uint32_t)shapes.size() - 1;
}

// Two Objects of one file share an entry when the same parameters are live for both and the compiled-in ones agree.
// Otherwise the Object takes an entry no other Object uses, or a new one.
uint32_t Scene::EntryFor(uint32_t objectIndex, const LiveLayout& layout) {
    const ShapeComponent& component = *objects[objectIndex].shape;
    std::vector<float> baked = BakedValues(layout, component.params);
    std::vector<uint32_t> users(shapes.size(), 0);
    for (uint32_t i = 0; i < objects.size(); ++i) {
        const Object& other = objects[i];
        if (i == objectIndex || !other.shape || other.shape->index == kNoEntry) continue;
        ++users[other.shape->index];
        if (!other.shape->source || other.shape->source->Name() != component.source->Name()) continue;
        const LiveLayout& theirs = live[other.shape->index];
        if (theirs.params == layout.params && theirs.baked == layout.baked && BakedValues(theirs, other.shape->params) == baked)
            return other.shape->index;
    }
    uint32_t entry = (uint32_t)shapes.size();
    for (uint32_t i = 0; entry == shapes.size() && i < shapes.size(); ++i)
        if (users[i] == 0) entry = i;
    if (entry == shapes.size()) {
        shapes.push_back(component.shape);
        live.emplace_back();
    }
    shapes[entry] = component.shape;
    live[entry] = layout;
    return entry;
}

uint32_t Scene::AddMaterial(Material material) {
    materials.push_back(std::move(material));
    return (uint32_t)materials.size() - 1;
}

Object::Object(std::string name, Shape shape, std::vector<uint32_t> materials)
    : name(std::move(name)), shape(ShapeComponent{std::move(shape), std::move(materials)}) {}

Object::Object(std::string name, const ShapeFile& file, std::vector<uint32_t> materials, ShapeParams params)
    : name(std::move(name)), shape(ShapeComponent{file.Build(params), std::move(materials), 0, file, std::move(params)}) {}

Object Object::At(float3 position, float yawDegrees) const {
    Object placed = *this;
    placed.local = {position, AxisAngle({0, 1, 0}, Radians(yawDegrees)), 1.0f};
    return placed;
}

uint32_t Scene::Add(Object object) {
    FitClipBounds(object);
    objects.push_back(std::move(object));
    uint32_t index = (uint32_t)objects.size() - 1;
    ShapeComponent* component = objects[index].shape ? &*objects[index].shape : nullptr;
    if (component && component->source) {
        component->index = kNoEntry;
        component->index = EntryFor(index, AnalyzeParams(*component->source, component->params));
    } else if (component) {
        component->index = IndexOf(*component);
    }
    return index;
}

uint32_t Scene::AddPointLight(float3 position, float3 color, float range, float bulbRadius) {
    Object object;
    object.name = "Light";
    object.local.position = position;
    object.light = LightComponent{LightComponent::Type::Point, color, range, bulbRadius, true};
    return Add(std::move(object));
}

uint32_t Scene::AddSun(float3 towardSun, float3 color) {
    Object object;
    object.name = "Sun";
    // The light shines along -Z, so +Z points at the sun.
    object.local.rotation = RotationBetween({0, 0, 1}, Normalize(towardSun));
    object.light = LightComponent{LightComponent::Type::Directional, color, 0.0f, 0.0f, true};
    return Add(std::move(object));
}

uint32_t Scene::AddCamera(float3 position, float3 target) {
    Object object;
    object.name = "Camera";
    object.local.position = position;
    // Yaw, then pitch, as Camera::Orientation turns it, so the camera starts level.
    float3 forward = Normalize(target - position);
    float yaw = std::atan2(-forward.x, -forward.z);
    object.local.rotation = AxisAngle({0, 1, 0}, yaw) * AxisAngle({1, 0, 0}, std::asin(forward.y));
    object.camera = CameraComponent{};
    return Add(std::move(object));
}

std::vector<Transform> Scene::WorldTransforms() const {
    std::vector<Transform> world(objects.size());
    for (size_t i = 0; i < objects.size(); ++i) {
        const Object& object = objects[i];
        world[i] = object.parent >= 0 ? world[object.parent] * object.local : object.local;
    }
    return world;
}

Aabb Scene::WorldBounds(const Object& object, const Transform& world) const {
    if (!object.shape) return {world.position, world.position};
    const Aabb& local = object.rig && object.rig->clip < object.rig->clipBounds.size() ? object.rig->clipBounds[object.rig->clip]
                                                                                     : object.shape->shape.Bounds();
    return local.Scale(world.scale).Rotate(world.rotation).Translate(world.position);
}

std::vector<std::string> Scene::Validate() const {
    std::vector<std::string> problems;
    if (materials.size() > kMaxMaterials) problems.push_back(std::format("{} materials, at most {}", materials.size(), kMaxMaterials));
    for (size_t i = 0; i < objects.size(); ++i) {
        const Object& object = objects[i];
        if (object.parent >= (int32_t)i) problems.push_back(std::format("object {} ({}) has parent {} after it", i, object.name, object.parent));
        if (object.collision && !object.shape) problems.push_back(std::format("object {} ({}) collides but has no shape", i, object.name));
        if (object.collision && object.movable)
            problems.push_back(std::format("object {} ({}) is movable and collides; only static collision is supported", i, object.name));
        if (object.rig) {
            const Rig& rig = *object.rig;
            if (!object.shape) problems.push_back(std::format("object {} ({}) has a rig but no shape", i, object.name));
            if (!object.movable) problems.push_back(std::format("object {} ({}) has a rig but is not movable", i, object.name));
            if (!rig.asset) problems.push_back(std::format("object {} ({}) has a rig without an asset", i, object.name));
            else if (rig.clip >= rig.asset->clips.size())
                problems.push_back(std::format("object {} ({}) plays missing clip {}", i, object.name, rig.clip));
            else if (object.shape && rig.clipBounds.size() != rig.asset->clips.size())
                problems.push_back(std::format("object {} ({}) got its rig after Scene::Add; set it before", i, object.name));
        }
        if (!object.shape) continue;
        std::vector<uint32_t> bones = object.shape->shape.Bones();
        if (!bones.empty() && !object.rig) problems.push_back(std::format("object {} ({}) has bone parts but no rig", i, object.name));
        if (!bones.empty() && object.rig && object.rig->asset && bones.back() >= object.rig->asset->skeleton.joints.size())
            problems.push_back(std::format("object {} ({}) uses missing bone {}", i, object.name, bones.back()));
        if (object.shape->index >= shapes.size()) {
            problems.push_back(std::format("object {} ({}) uses missing shape {}", i, object.name, object.shape->index));
            continue;
        }
        if (!object.visible) continue;  // an invisible Object is never drawn, so it needs no materials
        for (uint32_t slot : object.shape->shape.Slots()) {
            if (slot >= object.shape->materials.size())
                problems.push_back(std::format("object {} ({}) has no material for slot {}", i, object.name, slot));
            else if (object.shape->materials[slot] >= materials.size())
                problems.push_back(std::format("object {} ({}) uses missing material {}", i, object.name, object.shape->materials[slot]));
        }
    }
    return problems;
}

std::vector<std::string> Scene::ShapeFiles() const {
    std::vector<std::string> files;
    for (const Object& object : objects)
        if (object.shape && object.shape->source && std::find(files.begin(), files.end(), object.shape->source->Name()) == files.end())
            files.push_back(object.shape->source->Name());
    return files;
}

Scene Scene::Reloaded(const std::string& file, const ShapeFile& contents) const {
    Scene scene = *this;
    std::vector<uint32_t> changed;
    for (uint32_t i = 0; i < scene.objects.size(); ++i) {
        std::optional<ShapeComponent>& component = scene.objects[i].shape;
        if (!component || !component->source || component->source->Name() != file) continue;
        component->source = contents;
        changed.push_back(i);
    }
    return scene.Rebuilt(changed);
}

Scene Scene::Rebuilt(const std::vector<uint32_t>& objectIndices) const {
    Scene scene = *this;
    // They leave their entries first, so none is shared with an Object whose shape is from before.
    for (uint32_t i : objectIndices) scene.objects[i].shape->index = kNoEntry;
    for (uint32_t i : objectIndices) {
        Object& object = scene.objects[i];
        ShapeComponent& component = *object.shape;
        component.shape = component.source->Build(component.params);
        component.index = scene.EntryFor(i, AnalyzeParams(*component.source, component.params));
        FitClipBounds(object);
    }
    std::vector<std::string> problems = scene.Validate();
    if (!problems.empty())
        throw ShapeFileError(objectIndices.empty() ? "" : scene.objects[objectIndices[0]].shape->source->Name(), 0, 0, problems[0]);
    return scene;
}

bool Scene::ChangesCode(uint32_t object, const ShapeParams& before) const {
    const ShapeComponent& component = *objects[object].shape;
    const LiveLayout& layout = live[component.index];
    for (const auto& [param, value] : component.params) {
        auto it = before.find(param);
        bool changed = it == before.end() || it->second != value;
        if (changed && std::find(layout.params.begin(), layout.params.end(), param) == layout.params.end()) return true;
    }
    return component.params.size() != before.size();
}

void Scene::RebuildLive(uint32_t object) {
    ShapeComponent& component = *objects[object].shape;
    component.shape = component.source->Build(component.params);
    FitClipBounds(objects[object]);
}
