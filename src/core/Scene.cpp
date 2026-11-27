#include "core/Scene.h"

#include <format>

Transform Transform::operator*(const Transform& child) const {
    return {Apply(child.position), Normalize(rotation * child.rotation), scale * child.scale};
}

uint32_t Scene::AddTree(const SdfShape& shape) {
    trees.push_back(SdfTree::FromShape(shape));
    return (uint32_t)trees.size() - 1;
}

uint32_t Scene::AddMaterial(Material material) {
    materials.push_back(std::move(material));
    return (uint32_t)materials.size() - 1;
}

uint32_t Scene::AddObject(Object object) {
    objects.push_back(std::move(object));
    return (uint32_t)objects.size() - 1;
}

uint32_t Scene::AddShape(std::string name, uint32_t tree, Transform placement, std::vector<uint32_t> materialIds) {
    Object object;
    object.name = std::move(name);
    object.local = placement;
    object.shape = ShapeComponent{tree, std::move(materialIds)};
    return AddObject(std::move(object));
}

uint32_t Scene::AddPointLight(float3 position, float3 color, float range, float bulbRadius) {
    Object object;
    object.name = "Light";
    object.local.position = position;
    object.light = LightComponent{LightComponent::Type::Point, color, range, bulbRadius, true};
    return AddObject(std::move(object));
}

uint32_t Scene::AddSun(float3 towardSun, float3 color) {
    Object object;
    object.name = "Sun";
    // The light shines along -Z, so +Z points at the sun.
    object.local.rotation = RotationBetween({0, 0, 1}, Normalize(towardSun));
    object.light = LightComponent{LightComponent::Type::Directional, color, 0.0f, 0.0f, true};
    return AddObject(std::move(object));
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
    return trees[object.shape->tree].Bounds().Scale(world.scale).Rotate(world.rotation).Translate(world.position);
}

std::vector<std::string> Scene::Validate() const {
    std::vector<std::string> problems;
    if (materials.size() > kMaxMaterials) problems.push_back(std::format("{} materials, at most {}", materials.size(), kMaxMaterials));
    for (size_t i = 0; i < objects.size(); ++i) {
        const Object& object = objects[i];
        if (object.parent >= (int32_t)i) problems.push_back(std::format("object {} ({}) has parent {} after it", i, object.name, object.parent));
        if (!object.shape) continue;
        if (object.shape->tree >= trees.size()) {
            problems.push_back(std::format("object {} ({}) uses missing tree {}", i, object.name, object.shape->tree));
            continue;
        }
        for (uint32_t slot : trees[object.shape->tree].Slots()) {
            if (slot >= object.shape->materials.size())
                problems.push_back(std::format("object {} ({}) has no material for slot {}", i, object.name, slot));
            else if (object.shape->materials[slot] >= materials.size())
                problems.push_back(std::format("object {} ({}) uses missing material {}", i, object.name, object.shape->materials[slot]));
        }
    }
    return problems;
}
