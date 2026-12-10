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

// How a surface looks: glTF-style metallic-roughness. Textures are projected triplanar, one repeat
// every textureScale meters, unless the primitive the surface belongs to carries its own UV (box,
// cylinder and sphere: see SurfaceUv in slang/sdf/core.slang), which is then used instead. A base color texture, when set, is multiplied by baseColor. An ORM
// texture (R occlusion, G roughness, B metalness) multiplies roughness and metallic, and its
// occlusion darkens the ambient light. A normal map perturbs the shading normal.
struct Material {
    std::string name;
    float3 baseColor = {1, 1, 1};
    std::string baseColorTexture;  // file stem in the texture directory, or <object>/<stem> for the object library's; empty for none
    std::string ormTexture;        // file stem, empty for none
    std::string normalTexture;     // file stem, tangent-space normal in OpenGL convention, empty for none
    std::string emissiveTexture;   // file stem, multiplies emissive; empty for none
    float textureScale = 1.0f;
    float metallic = 0.0f;
    float roughness = 0.6f;
    float occlusion = 1.0f;  // 1 open, 0 enclosed: how much of the ambient light reaches it; an ORM texture's replaces it
    float3 emissive;
    // Transparency, as glTF's KHR_materials_transmission and _volume. transmission is the share of the light that is
    // not reflected that passes through, tinted by baseColor: 0 opaque, 1 clear glass. Inside, the light keeps
    // attenuationColor of itself over every attenuationDistance meters (0: it is not absorbed). The light passes
    // straight through: nothing refracts. An Object with a transparent material is transparent as a whole: the camera
    // sees through it one layer deep. Shadow rays pass it by, so a transparent Object casts no shadow, unless its
    // shape has a shadow shape: that casts its shadow whole.
    float transmission = 0.0f;
    float3 attenuationColor = {1, 1, 1};
    float attenuationDistance = 0.0f;
    // A Slime material whose values depend on the point (ShapeMaterial::procedural): its code, in the parts of the
    // shape that paints with it, gives the color, ORM, emission and normal, and the values above but transmission are
    // unused. code tells two apart; textures are the stems of the textures it reads, in the order it numbers them; and
    // the radii, in meters, those its (cavity) and (edge) read at, 0 for none.
    std::string code;
    std::vector<std::string> textures;
    float cavityRadius = 0.0f;
    float edgeRadius = 0.0f;
};

// Material IDs are 32-bit everywhere; past this many, a scene is surely built wrong (a material per Object in a loop).
static constexpr uint32_t kMaxMaterials = 65536;

// The Material of one a .slime file defines (Shape::DefinedMaterial), named name: :color, :orm (occlusion, roughness,
// metalness) and :emission, each a vec3 or a texture; :normal a texture; :alpha, as transmission 1 - alpha; and :scale,
// the meters a repeat of its textures covers. A key left out keeps Material's default.
Material MaterialOf(std::string name, const ShapeMaterial& defined);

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

// The material of each named slot of a Slime shape (Shape::MaterialSlots): {{"wood", wood}, {"iron", iron}}, and
// {"default", stone} for the fallback its unpainted parts take. A type of its own, which braces of names and
// materials alone make, so that {wood, iron} stays a list of slots.
struct MaterialNames {
    std::map<std::string, uint32_t, std::less<>> byName;

    MaterialNames() = default;
    MaterialNames(std::initializer_list<std::pair<const std::string, uint32_t>> names) : byName(names) {}
    bool empty() const { return byName.empty(); }
};

// A shape, its materials and its transform. The update function may change the values of the shape's Params, which
// takes effect the next frame without a compile.
struct Object {
    Object() = default;
    // An Object showing shape, with a material ID per material slot of the shape. Place it with At. With values for
    // the shape's Params: Object(name, shape, {{"radius", 0.5f}}, materials), or one of Primitives::
    // (core/Primitives.h). The running program compiles a shape again when its file changes. Objects::
    // (content/objects) builds ready-made Objects.
    Object(std::string name, Shape shape, std::vector<uint32_t> materials = {});
    Object(std::string name, Shape shape, ShapeParams params, std::vector<uint32_t> materials);
    Object(std::string name, ShapeWithParams shape, std::vector<uint32_t> materials = {});
    // An Object showing a Slime shape (a .slime file), with a material for each name its materialize and paint give.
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
    // Of a Slime shape: the material ID of each slot's name, which Scene::Add (and ReloadFiles, as the names may change)
    // turns into materials.
    MaterialNames materialNames;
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

private:
    // The Material of each slot whose material a .slime file defines, by shape path and slot: "path|slot".
    std::map<std::string, uint32_t, std::less<>> m_definedMaterials;  // by file and slot
    std::map<std::string, uint32_t, std::less<>> m_definedByValue;    // by their values, which files may share
    // The ID of path's slot's defined material, made once.
    uint32_t DefinedMaterialId(const Shape& shape, const std::string& slot, const ShapeMaterial& defined);

public:

    uint32_t AddMaterial(Material material);
    // A Slime shape's Object gets the materials its file defines, one Material per shape and slot however many Objects
    // show it, unless it gives its own for those slots by name (or gives its materials as a list). Throws ShapeError
    // when an Object of a Slime shape leaves out a material the shape names, or names one it does not.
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
    // through its most transparent material's share, tinted by its base color and by one attenuationDistance of
    // absorption, whatever the Object's thickness.
    float3 ShadowTint(const Object& object) const;

    // Empty when the Scene is consistent; otherwise one line per problem.
    std::vector<std::string> Validate() const;

    // The Slang modules of the shapes: each file and the files it imports, from its folder or the object library
    // (CollectShapeModules). Built-in shapes are the engine's and have none.
    std::vector<ShapeModule> ShapeModules() const { return CollectShapeModules(shapes, ObjectLibraryFolders()); }
    // Reads every shape file again, and gives each Object of a Slime shape its materials by name again. Throws ShapeError
    // when a file cannot be read, a Slime file has an error, or a material name no longer matches.
    void ReloadFiles();

private:
    // Returns shape's index into shapes; one already there is not added again.
    uint32_t AddShape(const Shape& shape);
};