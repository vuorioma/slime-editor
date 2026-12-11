#include "core/Scene.h"

#include "core/Materials.h"

#include "slime/Evaluator.h"

#include <algorithm>
#include <filesystem>
#include <format>
#include <unordered_map>

uint32_t Scene::AddShape(const Shape& shape) {
    for (uint32_t i = 0; i < shapes.size(); ++i)
        if (shapes[i].Path() == shape.Path()) return i;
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

Object Object::At(float3 position, float yawDegrees) const {
    Object placed = *this;
    placed.local = {position, AxisAngle({0, 1, 0}, Radians(yawDegrees)), 1.0f};
    return placed;
}

float3 Scene::ShadowTint(const Object& object) const {
    float3 tint = {};
    for (uint32_t id : object.materials) {
        const Material& m = materials[id];
        if (m.alpha >= 1.0f) continue;
        tint = Max(tint, (1.0f - m.alpha) * m.baseColor);
    }
    return tint;
}

uint32_t Scene::MaterialId(const std::string& name, const std::string& near) {
    std::string file = FindMaterialFile(name, near, folder);
    if (file.empty()) {
        std::string guessed = name;
        std::replace(guessed.begin(), guessed.end(), '_', '-');
        auto [it, added] = m_guessed.try_emplace(guessed, 0u);
        if (added) it->second = AddMaterial(GuessMaterial(guessed));
        return it->second;
    }
    auto it = m_materialFiles.find(file);
    if (it != m_materialFiles.end()) return it->second;
    uint32_t id = AddMaterial(LoadMaterial(file));
    m_materialFiles.emplace(file, id);
    return id;
}

void Scene::NameMaterials(Object& object) {
    if (!object.shape) return;
    const std::vector<std::string>& slots = object.shape->MaterialSlots();
    if (slots.empty()) {
        if (!object.materialNames.empty() || !object.slotParams.empty())
            throw ShapeError(std::format("{}: {} names no material slots, so its materials are a list, not names", object.name,
                                         object.shape->Path()));
        return;
    }
    auto painted = [&](const std::string& slot) { return std::find(slots.begin(), slots.end(), slot) != slots.end(); };
    for (const auto& [slot, material] : object.materialNames.byName)
        if (!painted(slot))
            throw ShapeError(std::format("{}: a material for \"{}\", which {} does not paint with", object.name, slot, object.shape->Path()));
    for (const auto& [slot, values] : object.slotParams)
        if (!painted(slot))
            throw ShapeError(std::format("{}: values for \"{}\", which {} does not paint with", object.name, slot, object.shape->Path()));
    std::string near = std::filesystem::path(object.shape->Path()).parent_path().string();
    object.materials.clear();
    for (const std::string& slot : slots) {
        auto bound = object.materialNames.byName.find(slot);
        if (bound != object.materialNames.byName.end())
            object.materials.push_back(bound->second.id != kNoMaterial ? bound->second.id : MaterialId(bound->second.name, near));
        // The fallback, when nothing is painted with it, takes another slot's material below: every Object has one.
        else if (slot == "default" && !object.shape->PaintsFallback())
            object.materials.push_back(kNoMaterial);
        else
            object.materials.push_back(MaterialId(slime::MaterialFileStem(slot), near));
    }
    if (object.materials[0] == kNoMaterial) object.materials[0] = object.materials.size() > 1 ? object.materials[1] : MaterialId("default", near);
    // A value for a Param that the slot's own material lacks is a mistake; once another material is bound in its place,
    // it may be one for the material it had (UnusedSlotParams).
    for (const auto& [slot, values] : object.slotParams) {
        if (object.materialNames.byName.contains(slot)) continue;
        const Material& material = materials[object.materials[std::find(slots.begin(), slots.end(), slot) - slots.begin()]];
        for (const auto& [name, value] : values)
            if (!material.paramDefaults.contains(name))
                throw ShapeError(std::format("{}: a value for \"{}\" of slot \"{}\", whose material {} has no such Param", object.name, name, slot,
                                             material.name));
    }
}

uint32_t Scene::Add(Object object) {
    // A Slime shape's defaults, for the parameters the Object gives no value.
    if (object.shape)
        for (const auto& [field, value] : object.shape->ParamDefaults()) object.params.try_emplace(field, value);
    if (object.shape && !object.shape->MaterialSlots().empty() && !object.materials.empty())
        throw ShapeError(std::format("{}: {} names its material slots, so its materials are bound by name, MaterialNames{{{{\"{}\", id}}}}, "
                                     "not a list",
                                     object.name, object.shape->Path(), object.shape->MaterialSlots().back()));
    NameMaterials(object);
    objects.push_back(std::move(object));
    uint32_t index = (uint32_t)objects.size() - 1;
    if (objects[index].shape) objects[index].shapeIndex = AddShape(*objects[index].shape);
    return index;
}

std::vector<uint32_t> PackSlotParams(const std::vector<Material>& materials, const Object& object, std::vector<uint32_t>& slotOffsets) {
    std::vector<uint32_t> values;
    slotOffsets.assign(object.materials.size(), kNoMaterial);
    const std::vector<std::string>* slots = object.shape ? &object.shape->MaterialSlots() : nullptr;
    for (size_t k = 0; k < object.materials.size(); ++k) {
        const Material& material = materials[object.materials[k]];
        if (material.code.empty() || material.paramTypes.empty()) continue;
        const ShapeParams* own = nullptr;
        if (slots && k < slots->size())
            if (auto it = object.slotParams.find((*slots)[k]); it != object.slotParams.end()) own = &it->second;
        // The slot's own value, else the Object's of the shape Param of that name, else the material's default.
        ShapeParams resolved = material.paramDefaults;
        for (auto& [field, value] : resolved) {
            if (own)
                if (auto it = own->find(field); it != own->end() && it->second.count == value.count) {
                    value = it->second;
                    continue;
                }
            if (auto it = object.params.find(field); it != object.params.end() && it->second.count == value.count) value = it->second;
        }
        std::vector<uint32_t> packed = PackParams(LayoutOf(material.paramTypes, material.name, "MaterialSurface"), resolved, {}, nullptr);
        slotOffsets[k] = (uint32_t)values.size();
        values.insert(values.end(), packed.begin(), packed.end());
    }
    return values;
}

std::vector<std::string> Scene::UnusedSlotParams(const Object& object) const {
    std::vector<std::string> unused;
    if (!object.shape) return unused;
    const std::vector<std::string>& slots = object.shape->MaterialSlots();
    for (const auto& [slot, values] : object.slotParams) {
        size_t k = std::find(slots.begin(), slots.end(), slot) - slots.begin();
        if (k >= object.materials.size()) continue;
        const Material& material = materials[object.materials[k]];
        for (const auto& [name, value] : values)
            if (!material.paramDefaults.contains(name)) unused.push_back(slot + "." + name);
    }
    return unused;
}

std::vector<std::string> Scene::MaterialPaths() const {
    std::vector<std::string> paths;
    for (const auto& [file, id] : m_materialFiles) paths.push_back(file);
    std::vector<std::string> folders;
    for (const Shape& shape : shapes)
        if (!shape.IsBuiltin() && !shape.MaterialSlots().empty())
            for (const std::string& f : MaterialFolders(std::filesystem::path(shape.Path()).parent_path().string(), folder))
                if (std::find(folders.begin(), folders.end(), f) == folders.end()) folders.push_back(f);
    paths.insert(paths.end(), folders.begin(), folders.end());
    return paths;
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
        if (!shape.IsBuiltin()) shape = Shape::Load(shape.Path());
    // A material file that is gone keeps its material; the slots its name found find another below, or a guess.
    for (const auto& [file, id] : m_materialFiles) {
        std::error_code error;
        if (std::filesystem::is_regular_file(file, error)) materials[id] = LoadMaterial(file);
    }
    for (Object& object : objects) {
        if (!object.shape) continue;
        object.shape = shapes[object.shapeIndex];
        NameMaterials(object);
    }
}
