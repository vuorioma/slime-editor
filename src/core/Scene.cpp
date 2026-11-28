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

}  // namespace

// Shapes from the same object file with the same parameters share an entry, as copies of one Shape do.
uint32_t Scene::IndexOf(const ShapeComponent& component) {
    if (!component.file.empty())
        for (const Object& object : objects)
            if (object.shape && object.shape->file == component.file && object.shape->params == component.params) return object.shape->index;
    for (uint32_t i = 0; i < shapes.size(); ++i)
        if (shapes[i].Id() == component.shape.Id()) return i;
    shapes.push_back(component.shape);
    return (uint32_t)shapes.size() - 1;
}

uint32_t Scene::AddMaterial(Material material) {
    materials.push_back(std::move(material));
    return (uint32_t)materials.size() - 1;
}

Object::Object(std::string name, Shape shape, std::vector<uint32_t> materials)
    : name(std::move(name)), shape(ShapeComponent{std::move(shape), std::move(materials)}) {}

Object::Object(std::string name, const ShapeFile& file, std::vector<uint32_t> materials, ShapeParams params)
    : name(std::move(name)), shape(ShapeComponent{file.Build(params), std::move(materials), 0, file.Name(), std::move(params)}) {}

Object Object::At(float3 position, float yawDegrees) const {
    Object placed = *this;
    placed.local = {position, AxisAngle({0, 1, 0}, Radians(yawDegrees)), 1.0f};
    return placed;
}

uint32_t Scene::Add(Object object) {
    if (object.shape) object.shape->index = IndexOf(*object.shape);
    FitClipBounds(object);
    objects.push_back(std::move(object));
    return (uint32_t)objects.size() - 1;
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
        if (object.shape && !object.shape->file.empty() && std::find(files.begin(), files.end(), object.shape->file) == files.end())
            files.push_back(object.shape->file);
    return files;
}

Scene Scene::Reloaded(const std::string& file, const ShapeFile& contents) const {
    Scene scene = *this;
    std::unordered_map<uint32_t, Shape> built;  // per shape entry: its Objects share one build
    for (Object& object : scene.objects) {
        if (!object.shape || object.shape->file != file) continue;
        ShapeComponent& component = *object.shape;
        auto it = built.find(component.index);
        if (it == built.end()) {
            it = built.emplace(component.index, contents.Build(component.params)).first;
            scene.shapes[component.index] = it->second;
        }
        component.shape = it->second;
        FitClipBounds(object);
    }
    std::vector<std::string> problems = scene.Validate();
    if (!problems.empty()) throw ShapeFileError(file, 0, 0, problems[0]);
    return scene;
}
