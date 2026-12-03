#include "core/Scene.h"

#include <algorithm>
#include <format>
#include <unordered_map>

uint32_t Scene::AddShape(const Shape& shape) {
    for (uint32_t i = 0; i < shapes.size(); ++i)
        if (shapes[i].Path() == shape.Path() && shapes[i].Module() == shape.Module()) return i;
    shapes.push_back(shape);
    return (uint32_t)shapes.size() - 1;
}

uint32_t Scene::AddMaterial(Material material) {
    materials.push_back(std::move(material));
    return (uint32_t)materials.size() - 1;
}

Object::Object(std::string name, Shape shape, std::vector<uint32_t> materials)
    : name(std::move(name)), shape(std::move(shape)), materials(std::move(materials)) {}

Object::Object(std::string name, Shape shape, ShapeParams params, std::vector<uint32_t> materials)
    : name(std::move(name)), shape(std::move(shape)), params(std::move(params)), materials(std::move(materials)) {}

Object::Object(std::string name, ShapeWithParams shape, std::vector<uint32_t> materials)
    : Object(std::move(name), std::move(shape.shape), std::move(shape.params), std::move(materials)) {}

Object::Object(std::string name, Shape shape, MaterialNames materials)
    : name(std::move(name)), shape(std::move(shape)), materialNames(std::move(materials)) {}

Object::Object(std::string name, Shape shape, ShapeParams params, MaterialNames materials)
    : name(std::move(name)), shape(std::move(shape)), params(std::move(params)), materialNames(std::move(materials)) {}

Object::Object(std::string name, ShapeWithParams shape, MaterialNames materials)
    : Object(std::move(name), std::move(shape.shape), std::move(shape.params), std::move(materials)) {}

namespace {

// An Object's materials by slot, from the names its SEAL shape gives its slots. The fallback, slot 0 ("default"), is
// needed only if the shape paints with it; otherwise it takes one of the Object's materials, as every Object has one.
void NameMaterials(Object& object) {
    if (object.materialNames.empty() || !object.shape) return;
    const std::vector<std::string>& slots = object.shape->MaterialSlots();
    if (slots.empty())
        throw ShapeError(std::format("{}: {} names no material slots, so its materials are a list, not names", object.name,
                                     object.shape->Path()));
    object.materials.clear();
    for (const std::string& slot : slots) {
        auto it = object.materialNames.byName.find(slot);
        if (it == object.materialNames.byName.end() && object.materials.empty() && !object.shape->PaintsFallback()) {
            object.materials.push_back(object.materialNames.byName.begin()->second);
            continue;
        }
        if (it == object.materialNames.byName.end())
            throw ShapeError(std::format("{}: {} paints with \"{}\", which the Object gives no material", object.name,
                                         object.shape->Path(), slot));
        object.materials.push_back(it->second);
    }
    for (const auto& [slot, material] : object.materialNames.byName)
        if (std::find(slots.begin(), slots.end(), slot) == slots.end())
            throw ShapeError(std::format("{}: a material for \"{}\", which {} does not paint with", object.name, slot, object.shape->Path()));
}

}  // namespace

Object Object::At(float3 position, float yawDegrees) const {
    Object placed = *this;
    placed.local = {position, AxisAngle({0, 1, 0}, Radians(yawDegrees)), 1.0f};
    return placed;
}

float3 Scene::ShadowTint(const Object& object) const {
    float3 tint = {};
    for (uint32_t id : object.materials) {
        const Material& m = materials[id];
        if (m.transmission <= 0.0f) continue;
        float3 absorbed = m.attenuationDistance > 0.0f ? m.attenuationColor : float3{1, 1, 1};
        tint = Max(tint, m.transmission * m.baseColor * absorbed);
    }
    return tint;
}

uint32_t Scene::Add(Object object) {
    // The variant its defconsts make: one the scene has already, or loaded.
    if (object.shape && object.shape->Constants() != object.constants) {
        auto same = std::find_if(shapes.begin(), shapes.end(), [&](const Shape& s) {
            return s.Path() == object.shape->Path() && s.Constants() == object.constants;
        });
        object.shape = same != shapes.end() ? *same : Shape::Load(object.shape->Path(), object.constants);
    }
    // A SEAL shape's defaults, for the parameters the Object gives no value.
    if (object.shape)
        for (const auto& [field, value] : object.shape->ParamDefaults()) object.params.try_emplace(field, value);
    NameMaterials(object);
    objects.push_back(std::move(object));
    uint32_t index = (uint32_t)objects.size() - 1;
    if (objects[index].shape) objects[index].shapeIndex = AddShape(*objects[index].shape);
    return index;
}

uint32_t Scene::AddPointLight(float3 position, float3 color, float range, float bulbRadius) {
    Light light;
    light.type = Light::Type::Point;
    light.position = position;
    light.color = color;
    light.range = range;
    light.bulbRadius = bulbRadius;
    lights.push_back(light);
    return (uint32_t)lights.size() - 1;
}

uint32_t Scene::AddDirectionalLight(float3 direction, float3 color) {
    Light light;
    light.type = Light::Type::Directional;
    light.direction = Normalize(direction);
    light.color = color;
    lights.push_back(light);
    return (uint32_t)lights.size() - 1;
}

void Scene::AddSun(float3 towardSun, float3 color) {
    environment.towardSun = Normalize(towardSun);
    environment.sunColor = color;
}

uint32_t Scene::AddCamera(float3 position, float3 target) {
    Camera camera;
    camera.position = position;
    float3 forward = Normalize(target - position);
    camera.yaw = std::atan2(-forward.x, -forward.z);
    camera.pitch = std::asin(forward.y);
    cameras.push_back(camera);
    return (uint32_t)cameras.size() - 1;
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
        if (object.kinematic && !object.dynamic)
            problems.push_back(std::format("object {} ({}) is kinematic but not dynamic", i, object.name));
        if (object.kinematic && object.colliders.empty())
            problems.push_back(std::format("object {} ({}) is kinematic but has no colliders", i, object.name));
        if (object.kinematic && object.parent >= 0)
            problems.push_back(std::format("object {} ({}) is kinematic but has a parent", i, object.name));
        for (const Sound& sound : object.sounds) {
            if (sound.file.empty()) problems.push_back(std::format("object {} ({}) has a sound without a file", i, object.name));
            if (!(sound.reference > 0 && sound.range > sound.reference))
                problems.push_back(std::format("object {} ({}) sound {} needs 0 < reference < range", i, object.name, sound.file));
            if (!(sound.pitch > 0 && sound.pitch <= 4))
                problems.push_back(std::format("object {} ({}) sound {} has pitch {}, not in (0, 4]", i, object.name, sound.file, sound.pitch));
        }
        if (object.rig) {
            const Rig& rig = *object.rig;
            if (!object.shape) problems.push_back(std::format("object {} ({}) has a rig but no shape", i, object.name));
            if (!object.dynamic) problems.push_back(std::format("object {} ({}) has a rig but is not dynamic", i, object.name));
            if (!rig.asset) problems.push_back(std::format("object {} ({}) has a rig without an asset", i, object.name));
            else if (rig.clip >= rig.asset->clips.size())
                problems.push_back(std::format("object {} ({}) plays missing clip {}", i, object.name, rig.clip));
        }
        if (!object.shape) continue;
        if (!object.bones.empty() && !object.rig)
            problems.push_back(std::format("object {} ({}) binds bones but has no rig", i, object.name));
        if (object.shapeIndex >= shapes.size()) {
            problems.push_back(std::format("object {} ({}) uses missing shape {}", i, object.name, object.shapeIndex));
            continue;
        }
        if (!object.visible) continue;  // an invisible Object is never drawn, so it needs no materials
        // Which slots a shape paints with is in its code: the scene only knows that it needs one material at least,
        // and a slot past the Object's list shows its last material.
        if (object.materials.empty()) problems.push_back(std::format("object {} ({}) has no materials", i, object.name));
        for (uint32_t material : object.materials)
            if (material >= materials.size()) problems.push_back(std::format("object {} ({}) uses missing material {}", i, object.name, material));
    }
    return problems;
}

void Scene::ReloadFiles() {
    for (Shape& shape : shapes)
        if (!shape.IsBuiltin()) shape = Shape::Load(shape.Path(), shape.Constants());
    for (Object& object : objects) {
        if (!object.shape) continue;
        object.shape = shapes[object.shapeIndex];
        NameMaterials(object);
    }
}
