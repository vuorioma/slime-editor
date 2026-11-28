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

uint32_t Scene::IndexOf(const ShapeComponent& component) {
    if (component.file) {
        for (uint32_t i = 0; i < files.size(); ++i)
            if (files[i].Path() == component.file->Path()) return i;
        files.push_back(*component.file);
        return (uint32_t)files.size() - 1;
    }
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

Object::Object(std::string name, const SlangShape& file, std::vector<uint32_t> materials, ShapeParams params, const Aabb& bounds)
    : name(std::move(name)),
      shape(ShapeComponent{Sdf::Box(bounds.max - bounds.min).Move(bounds.Center()), std::move(materials), 0, file, std::move(params)}) {}

Object Object::At(float3 position, float yawDegrees) const {
    Object placed = *this;
    placed.local = {position, AxisAngle({0, 1, 0}, Radians(yawDegrees)), 1.0f};
    return placed;
}

uint32_t Scene::Add(Object object) {
    FitClipBounds(object);
    objects.push_back(std::move(object));
    uint32_t index = (uint32_t)objects.size() - 1;
    if (objects[index].shape) objects[index].shape->index = IndexOf(*objects[index].shape);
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
        if (object.shape->index >= (object.shape->file ? files.size() : shapes.size())) {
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

void Scene::ReloadFiles() {
    for (SlangShape& file : files) file = SlangShape::Load(file.Path());
    for (Object& object : objects)
        if (object.shape && object.shape->file) object.shape->file = files[object.shape->index];
}
