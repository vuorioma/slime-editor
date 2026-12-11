#pragma once

// A Scene: Objects in a hierarchy, stored as a flat array with parent indices, and its lights and cameras.

#include "core/Aabb.h"
#include "core/Camera.h"
#include "core/Rig.h"
#include "core/Shape.h"
#include "core/Transform.h"

#include <algorithm>
#include <optional>
#include <string>
#include <vector>

// How a surface looks: glTF's metallic-roughness, the values a material file gives (LoadMaterial, core/Materials.h) or
// Plain and Pbr build. Textures are projected triplanar, one repeat every textureScale meters, unless the primitive
// the surface belongs to carries its own UV (box, cylinder and sphere: see SurfaceUv in slang/sdf/core.slang), which is
// then used instead. A base color texture multiplies baseColor, an emissive one emissive. Normal and occlusion are the
// shape's own.
struct Material {
    std::string name;
    float3 baseColor = {1, 1, 1};
    // A file stem in the program's texture directory, or <folder>/<stem> for a texture of a material file
    // (materials/CrateWood_Albedo); empty for none.
    std::string baseColorTexture;
    std::string emissiveTexture;   // likewise, multiplies emissive; empty for none
    std::string baseColorFile;     // a material file's textures' image files, for the export
    std::string emissiveFile;
    float textureScale = 1.0f;
    float metallic = 0.0f;
    float roughness = 0.6f;
    float3 emissive;  // light it gives off; none at 0
    // How opaque: 1 opaque, below 1 transparent, the light it lets through tinted by baseColor (glTF's transmission,
    // 1 - alpha; the export writes it as the base color's alpha). The light passes straight through, nothing refracts,
    // and the camera sees through the Object one layer deep. Shadow rays pass it by, so a transparent Object casts no
    // shadow, unless its shape has a shadow shape: that casts its shadow whole.
    float alpha = 1.0f;
    // A material file's whose values depend on the point or on its Params (procedural): code is its Slang module
    // (slime::SlangMaterial::source), compiled to a callable of its own, which gives the color, roughness, metalness,
    // emission and normal, and the values above but alpha are unused. textures are the stems of the textures it reads,
    // in the order it numbers them; volumes the files of the volumes it reads, numbered after them; and the radii, in
    // meters, those its (cavity) and (edge) read at, 0 for none.
    std::string code;
    std::vector<std::string> textures;
    std::vector<std::string> volumes;
    float cavityRadius = 0.0f;
    float edgeRadius = 0.0f;
    // A material file's: its path, its Params' Slang types by field name, in the order its Params lists them (float,
    // int, float2 to float4, or uint for a bool), and their defaults. Each slot bound to a procedural material with
    // Params has its own values for them (Object::slotParams).
    std::string file;
    std::vector<std::pair<std::string, std::string>> paramTypes;
    ShapeParams paramDefaults;
    // A slot's whose name found no material file: a color guessed from the name (GuessMaterial).
    bool guessed = false;
};

// Material IDs are 32-bit everywhere; past this many, a scene is surely built wrong (a material per Object in a loop).
static constexpr uint32_t kMaxMaterials = 65536;
static constexpr uint32_t kNoMaterial = 0xFFFFFFFFu;

// A shape with values for its Params, to build an Object from: what Primitives:: give. A Shape alone will do for
// one without Params.
struct ShapeWithParams {
    Shape shape;
    ShapeParams params;

    ShapeWithParams(Shape shape, ShapeParams params = {}) : shape(std::move(shape)), params(std::move(params)) {}
};

// A light of the Scene, placed in the world. The sun is not one: it is the Environment's.
struct Light {
    enum class Type { Directional, Point };
    Type type = Type::Point;
    float3 position;               // a point light's
    float3 direction = {0, -1, 0};  // a directional light's: the way it shines
    float3 color = {1, 1, 1};      // color times intensity
    float range = 10.0f;           // point lights fade to nothing here
    float bulbRadius = 0.0f;       // shadow rays stop this far short of a point light, so its bulb doesn't shadow it
    bool castsShadows = true;

    bool operator==(const Light&) const = default;
};

// A material a slot is bound to: a material ID, or a material file's name, its stem ("oak"), which Scene::MaterialId
// finds as a slot's name finds its own.
struct MaterialRef {
    uint32_t id = kNoMaterial;
    std::string name;

    MaterialRef(uint32_t id) : id(id) {}
    MaterialRef(const char* name) : name(name) {}
    MaterialRef(std::string name) : name(std::move(name)) {}
    bool operator==(const MaterialRef&) const = default;
};

// The material of named slots of a Slime shape (Shape::MaterialSlots), by the slot's full name, each an ID or a name:
// {{"wood", "oak"}, {"rusty-iron/lid", brass}}, and {"default", stone} for the fallback its unpainted parts take. A
// slot left out finds its material by its name without the variant. A type of its own, which braces of names and
// materials alone make, so that {wood, iron} stays a list of slots.
struct MaterialNames {
    std::map<std::string, MaterialRef, std::less<>> byName;

    MaterialNames() = default;
    MaterialNames(std::initializer_list<std::pair<const std::string, MaterialRef>> names) : byName(names) {}
    bool empty() const { return byName.empty(); }
};

// A shape, its materials and its transform. The update function may change the values of the shape's Params, which
// takes effect the next frame without a compile.
struct Object {
    Object() = default;
    // An Object showing shape, with a material ID per material slot of the shape. Place it with At. With values for
    // the shape's Params: Object(name, shape, {{"radius", 0.5f}}, materials), or one of Primitives::
    // (core/Primitives.h). The running program compiles a shape again when its file changes. The shape library
    // (content/shapes) holds ready-made shapes, whose slots find the material library (content/materials).
    Object(std::string name, Shape shape, std::vector<uint32_t> materials = {});
    Object(std::string name, Shape shape, ShapeParams params, std::vector<uint32_t> materials);
    Object(std::string name, ShapeWithParams shape, std::vector<uint32_t> materials = {});
    // An Object showing a Slime shape (a .slime file): each slot its paint names gets the material its name finds
    // (Scene::Add), or the one materials binds it to.
    Object(std::string name, Shape shape, MaterialNames materials);
    Object(std::string name, Shape shape, ShapeParams params, MaterialNames materials);
    Object(std::string name, ShapeWithParams shape, MaterialNames materials);

    // A copy at position, turned yawDegrees about +Y. Copies share the shape, so build an Object
    // once and place it many times.
    Object At(float3 position, float yawDegrees = 0) const;

    std::string name;
    int32_t parent = -1;  // always lower than the Object's own index
    Transform local;
    std::optional<Shape> shape;       // none: an Object that is not drawn, a parent for others
    ShapeParams params;               // a value for every field of the shape's Params but its Bones
    BoneBindings bones;               // the joint of the Object's rig that each Bone field follows
    std::vector<uint32_t> materials;  // material ID per material slot of the shape
    // Of a Slime shape: the materials its slots are bound to, by slot name, which Scene::Add (and ReloadFiles, as the
    // names may change) turns into materials, with the material each other slot's name finds.
    MaterialNames materialNames;
    // Of a Slime shape: values for the Params of the materials its slots are bound to, by full slot name, then by Param.
    // A material's Param resolves to the slot's own value, else the Object's value of the shape Param of that name
    // (params), else the material file's default.
    std::map<std::string, ShapeParams, std::less<>> slotParams;
    uint32_t shapeIndex = 0;          // index into Scene::shapes, set by Scene::Add
    // The shape's bone parts follow this rig's clip: the Bone fields of its Params are bound to the rig's joints
    // (Bind). Needs dynamic.
    std::optional<Rig> rig;
    // May move at run time: update moves it. A static Object is in the static BVH, which is built once.
    bool dynamic = false;
    // Drawn. Off: left out.
    bool visible = true;

    // The Bone field of the shape's Params follows the joint of this name in the Object's rig.
    void Bind(std::string field, std::string joint) { bones[std::move(field)] = std::move(joint); }
};

// The values of the Params of the materials an Object's slots are bound to (into materials), packed as PackParams
// packs a shape's, a block per slot bound to a procedural material with Params, in slot order. slotOffsets gets each
// slot's block's offset in them, kNoMaterial for a slot without one. Throws ShapeError for a value of the wrong size.
std::vector<uint32_t> PackSlotParams(const std::vector<Material>& materials, const Object& object, std::vector<uint32_t>& slotOffsets);

// Sky, ambient light and fog.
struct Environment {
    // Equirectangular Radiance .hdr or OpenEXR .exr file name in the texture directory. Texels
    // brighter than sunThreshold become the sun, unless sunColor sets one (Scene::AddSun).
    // Empty for no sky: black, but for the ambient light.
    std::string sky = "sky.hdr";
    float skyIntensity = 1.0f;
    float sunThreshold = 20.0f;
    // The sun in place of the sky's, when sunColor is not zero: towards it, and its color times intensity.
    float3 towardSun = {0, 1, 0};
    float3 sunColor = {};
    // Light from every direction alike, added to the sky's diffuse light: a white surface open to it all around
    // reflects ambient. It is not drawn where the sky shows, nor in reflections, which see the sky alone.
    float3 ambient = {};
    float fogDensity = 0.0002f;
    // A color drawn where no Object is, in place of the sky, which still lights the scene and shows in reflections:
    // an object shown on its own, on black. Unset, the sky is drawn.
    std::optional<float3> background;
};

class Scene {
public:
    // The placed shapes: one per shape file, however many Objects show it and whatever values they give it.
    // Filled by Add.
    std::vector<Shape> shapes;
    std::vector<Material> materials;
    std::vector<Object> objects;
    std::vector<Light> lights;
    std::vector<Camera> cameras;  // the first is where the program starts
    Environment environment;

    // The scene's folder, whose materials/ its Objects' slots look in after their shape's folder's (core/Materials.h);
    // empty for none.
    std::string folder;

    uint32_t AddMaterial(Material material);
    // The material named name, a material file's stem ("rusty_iron", '-' and '_' alike), as a slot of a shape in the
    // folder near finds it (FindMaterialFile): loaded once, however many slots and Objects use it. A name no file has
    // gets the color guessed from it (GuessMaterial), one per name. Throws ShapeError when the file does not compile.
    uint32_t MaterialId(const std::string& name, const std::string& near);
    // A Slime shape's Object gets, for each slot its file paints, the material its materialNames binds it to, else the
    // one the slot's name finds (MaterialId). Throws ShapeError when it binds a slot the shape does not paint, gives
    // values to one, gives a value for a Param the slot's own material lacks, or a material file does not compile.
    uint32_t Add(Object object);

    // Shorthands for the common cases: indices into lights and cameras.
    uint32_t AddPointLight(float3 position, float3 color, float range, float bulbRadius);
    uint32_t AddDirectionalLight(float3 direction, float3 color);  // shining the way direction points
    // Sets the sun (Environment::towardSun and sunColor), in place of the sky's.
    void AddSun(float3 towardSun, float3 color);
    uint32_t AddCamera(float3 position, float3 target);  // looking at target

    // World transform of every Object, in Object order.
    std::vector<Transform> WorldTransforms() const;

    // The light that passes through an Object in shadows, per channel: zero for an opaque one. A transparent one lets
    // through its most transparent material's share, 1 - alpha, tinted by its base color.
    float3 ShadowTint(const Object& object) const;

    // Empty when the Scene is consistent; otherwise one line per problem.
    std::vector<std::string> Validate() const;

    // The Slang modules of the shapes: each file and the files it imports, from its folder or the object library
    // (CollectShapeModules). Built-in shapes are the engine's and have none.
    std::vector<ShapeModule> ShapeModules() const { return CollectShapeModules(shapes, ShapeLibraryFolders()); }
    // Reads every shape file and material file again, and gives each Object of a Slime shape its materials by name
    // again: a slot whose name now finds a file, that file. Throws ShapeError when a file cannot be read, a Slime file
    // has an error, or a material name no longer matches.
    void ReloadFiles();

    // The material files the Objects' slots use, and the materials/ folders their names are looked for in, where a new
    // file may take a guessed slot's place: what to watch for changes.
    std::vector<std::string> MaterialPaths() const;

    // The names of the slot values an Object gives that its slots' materials do not have (a material bound in place of
    // the slot's own): "rusty-iron/lid.rust", which the values leave alone.
    std::vector<std::string> UnusedSlotParams(const Object& object) const;

private:
    // The ID of each material file loaded, by its path, and of each guessed material, by its name.
    std::map<std::string, uint32_t, std::less<>> m_materialFiles;
    std::map<std::string, uint32_t, std::less<>> m_guessed;

    // Returns shape's index into shapes; one already there is not added again.
    uint32_t AddShape(const Shape& shape);
    // An Object's materials, a material ID per slot, from the names its Slime shape gives its slots.
    void NameMaterials(Object& object);
};