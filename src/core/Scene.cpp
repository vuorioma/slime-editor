#include "core/Scene.h"

#include <format>

Transform Transform::operator*(const Transform& child) const {
    return {Apply(child.position), Normalize(rotation * child.rotation), scale * child.scale};
}

uint32_t Scene::IndexOf(const Shape& shape) {
    for (uint32_t i = 0; i < shapes.size(); ++i)
        if (shapes[i].Id() == shape.Id()) return i;
    shapes.push_back(shape);
    return (uint32_t)shapes.size() - 1;
}

uint32_t Scene::AddMaterial(Material material) {
    materials.push_back(std::move(material));
    return (uint32_t)materials.size() - 1;
}

Object::Object(std::string name, Shape shape, std::vector<uint32_t> materials)
    : name(std::move(name)), shape(ShapeComponent{std::move(shape), std::move(materials)}) {}

Object Object::At(float3 position, float yawDegrees) const {
    Object placed = *this;
    placed.local = {position, AxisAngle({0, 1, 0}, Radians(yawDegrees)), 1.0f};
    return placed;
}

uint32_t Scene::Add(Object object) {
    if (object.shape) object.shape->index = IndexOf(object.shape->shape);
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
    return object.shape->shape.Bounds().Scale(world.scale).Rotate(world.rotation).Translate(world.position);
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
        if (!object.shape) continue;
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
