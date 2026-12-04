#pragma once

// A Scene: Objects in a hierarchy, stored as a flat array with parent indices, and its lights and cameras.

#include "core/Aabb.h"
#include "core/Camera.h"
#include "core/Rig.h"
#include "core/Shape.h"
#include "core/Sound.h"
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
    float textureScale = 1.0f;
    float metallic = 0.0f;
    float roughness = 0.6f;
    float3 emissive;
    // Transparency, as glTF's KHR_materials_transmission and _volume. transmission is the share of the light that is
    // not reflected that passes through, tinted by baseColor: 0 opaque, 1 clear glass. Inside, the light keeps
    // attenuationColor of itself over every attenuationDistance meters (0: it is not absorbed). The light passes
    // straight through: nothing refracts. An Object with a transparent material is transparent as a whole: the camera
    // sees through it one layer deep, and in shadows it lets its light through, tinted (Scene::ShadowTint), in the bake;
    // live shadow rays (a dynamic Object's) pass it by, so a dynamic transparent Object casts no shadow, unless its
    // shape has a shadow shape: that casts its shadow whole.
    float transmission = 0.0f;
    float3 attenuationColor = {1, 1, 1};
    float attenuationDistance = 0.0f;
};

static constexpr uint32_t kMaxMaterials = 256;  // material IDs are 8-bit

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
    // Baked with the static Objects' light (core/SunVisibility.h) instead of shaded live: it costs nothing a frame,
    // and its shadows are as soft and long as the bake's, but dynamic Objects cast none of it, its highlights come from
    // the bake's main direction of light, and changing it bakes again. Live, it is shaded every frame as before.
    bool baked = false;
};

// A box, a ball or a capsule that an Object collides as, in the Object's space: size is its full size (a ball's
// diameter on each axis; a capsule's diameter on X and Z and its height, ends included, on Y), and it is turned by
// rotation and then moved to center. The Object's transform places it in the world, scale included.
struct Collider {
    float3 size;
    float3 center;
    quat rotation;
    bool sphere = false;
    bool capsule = false;

    static Collider Box(float3 size, float3 center = {}, quat rotation = {}) { return {size, center, rotation}; }
    static Collider Sphere(float radius, float3 center = {}) { return {{2 * radius, 2 * radius, 2 * radius}, center, {}, true}; }
    // Upright along Y before rotation; height is at least the diameter.
    static Collider Capsule(float radius, float height, float3 center = {}, quat rotation = {}) {
        return {{2 * radius, std::max(height, 2 * radius), 2 * radius}, center, rotation, false, true};
    }
    float Radius() const { return size.x * 0.5f; }  // a ball's or a capsule's
    bool operator==(const Collider& o) const {
        return size == o.size && center == o.center && rotation == o.rotation && sphere == o.sphere && capsule == o.capsule;
    }
};

// The material of each named slot of a SEAL shape (Shape::MaterialSlots): {{"wood", wood}, {"iron", iron}}, and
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
    // An Object showing a SEAL shape (a .seal file), with a material for each name its materialize and paint give.
    Object(std::string name, Shape shape, MaterialNames materials);
    Object(std::string name, Shape shape, ShapeParams params, MaterialNames materials);
    Object(std::string name, ShapeWithParams shape, MaterialNames materials);

    // A copy at position, turned yawDegrees about +Y. Copies share the shape, so build an Object
    // once and place it many times.
    Object At(float3 position, float yawDegrees = 0) const;

    std::string name;
    int32_t parent = -1;  // always lower than the Object's own index
    Transform local;
    std::optional<Shape> shape;       // none: an Object that only collides
    ShapeParams params;               // a value for every field of the shape's Params but its Bones
    BoneBindings bones;               // the joint of the Object's rig that each Bone field follows
    std::vector<uint32_t> materials;  // material ID per material slot of the shape
    // Of a SEAL shape: the material ID of each slot's name, which Scene::Add (and ReloadFiles, as the names may change)
    // turns into materials.
    MaterialNames materialNames;
    // Of a SEAL shape: values for the defconsts of its file, {{"kind", 1}}, which Scene::Add turns into the variant of
    // the shape they make (Shape::Load). Changing them means compiling again.
    ShapeConstants constants;
    uint32_t shapeIndex = 0;          // index into Scene::shapes, set by Scene::Add
    // The shape's bone parts follow this rig's clip: the Bone fields of its Params are bound to the rig's joints
    // (Bind). Needs dynamic.
    std::optional<Rig> rig;
    // May move at run time: left out of baked data (sun visibility), so its shadow is traced live. Update moves it,
    // unless it is kinematic; its colliders follow it and push what they meet.
    bool dynamic = false;
    // Simulated by Jolt: its colliders are a body that falls, bounces, tumbles and collides with the static bodies,
    // the player and the other kinematic Objects, and the Object is placed where Jolt puts the body each frame,
    // before update. Update may still move it: its body is put there, at rest. Needs dynamic, colliders and no parent.
    bool kinematic = false;
    // What the Object collides as: a body in the physics world made of these boxes and balls (see core/Physics.h),
    // static unless the Object is dynamic. They are declared here and not taken from the shape, so they follow the
    // shape only where the program sets both. The update function may change them.
    std::vector<Collider> colliders;
    // Drawn, and in the sun visibility bake. Off: left out of both, but it still collides.
    bool visible = true;
    // What the Object sounds like, from the moment the scene starts: a looping one plays until the program ends, any
    // other once. Each follows the Object as it moves. Audio::Play plays one at a time from update.
    std::vector<Sound> sounds;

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

    uint32_t AddMaterial(Material material);
    // Throws ShapeError when an Object of a SEAL shape leaves out a material the shape names, or names one it does not,
    // or sets a defconst its file does not have, or to a value of the wrong kind.
    uint32_t Add(Object object);
    // A shape no Object shows at the start, compiled with the scene so that Objects spawned at run time may show it
    // (Frame::Spawn). Returns its index into shapes; one already there is not added again.
    uint32_t AddShape(const Shape& shape);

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
    // Reads every shape file again, and gives each Object of a SEAL shape its materials by name again. Throws ShapeError
    // when a file cannot be read, a SEAL file has an error, or a material name no longer matches.
    void ReloadFiles();
};