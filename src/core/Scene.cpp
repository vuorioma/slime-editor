#include "core/Scene.h"

#include <algorithm>
#include <format>
#include <unordered_map>

uint32_t Scene::IndexOf(const ShapeComponent& component) {
    for (uint32_t i = 0; i < shapes.size(); ++i)
        if (shapes[i].Path() == component.shape.Path()) return i;
    shapes.push_back(component.shape);
    return (uint32_t)shapes.size() - 1;
}

uint32_t Scene::AddMaterial(Material material) {
    materials.push_back(std::move(material));
    return (uint32_t)materials.size() - 1;
}

Object::Object(std::string name, ShapeComponent component, std::vector<uint32_t> materials) : name(std::move(name)), shape(std::move(component)) {
    shape->materials = std::move(materials);
}

Object Object::At(float3 position, float yawDegrees) const {
    Object placed = *this;
    placed.local = {position, AxisAngle({0, 1, 0}, Radians(yawDegrees)), 1.0f};
    return placed;
}

uint32_t Scene::Add(Object object) {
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

std::vector<std::string> Scene::Validate() const {
    std::vector<std::string> problems;
    if (materials.size() > kMaxMaterials) problems.push_back(std::format("{} materials, at most {}", materials.size(), kMaxMaterials));
    for (size_t i = 0; i < objects.size(); ++i) {
        const Object& object = objects[i];
        if (object.parent >= (int32_t)i) problems.push_back(std::format("object {} ({}) has parent {} after it", i, object.name, object.parent));
        if (!object.colliders.empty() && object.movable)
            problems.push_back(std::format("object {} ({}) is movable and has colliders; only static collision is supported", i, object.name));
        if (object.rig) {
            const Rig& rig = *object.rig;
            if (!object.shape) problems.push_back(std::format("object {} ({}) has a rig but no shape", i, object.name));
            if (!object.movable) problems.push_back(std::format("object {} ({}) has a rig but is not movable", i, object.name));
            if (!rig.asset) problems.push_back(std::format("object {} ({}) has a rig without an asset", i, object.name));
            else if (rig.clip >= rig.asset->clips.size())
                problems.push_back(std::format("object {} ({}) plays missing clip {}", i, object.name, rig.clip));
        }
        if (!object.shape) continue;
        if (!object.shape->bones.empty() && !object.rig)
            problems.push_back(std::format("object {} ({}) binds bones but has no rig", i, object.name));
        if (object.shape->index >= shapes.size()) {
            problems.push_back(std::format("object {} ({}) uses missing shape {}", i, object.name, object.shape->index));
            continue;
        }
        if (!object.visible) continue;  // an invisible Object is never drawn, so it needs no materials
        // Which slots a shape paints with is in its code: the scene only knows that it needs one material at least,
        // and a slot past the Object's list shows its last material.
        if (object.shape->materials.empty()) problems.push_back(std::format("object {} ({}) has no materials", i, object.name));
        for (uint32_t material : object.shape->materials)
            if (material >= materials.size()) problems.push_back(std::format("object {} ({}) uses missing material {}", i, object.name, material));
    }
    return problems;
}

void Scene::ReloadFiles() {
    for (Shape& shape : shapes)
        if (!shape.IsBuiltin()) shape = Shape::Load(shape.Path());
    for (Object& object : objects)
        if (object.shape) object.shape->shape = shapes[object.shape->index];
}
