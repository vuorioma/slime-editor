#pragma once

// A Scene: Objects in a hierarchy, stored as a flat array with parent indices.

#include "core/Aabb.h"
#include "core/Rig.h"
#include "core/Sdf.h"
#include "core/SlangShape.h"
#include "core/Transform.h"

#include <optional>
#include <string>
#include <vector>

// How a surface looks: glTF-style metallic-roughness. Textures are projected triplanar, one repeat
// every textureScale meters, unless the primitive the surface belongs to carries its own UV (box,
// cylinder and sphere: see SurfaceUv in core/Sdf.h), which is then used instead. A base color texture, when set, is multiplied by baseColor. An ORM
// texture (R occlusion, G roughness, B metalness) multiplies roughness and metallic, and its
// occlusion darkens the ambient light. A normal map perturbs the shading normal.
struct Material {
    std::string name;
    float3 baseColor = {1, 1, 1};
    std::string baseColorTexture;  // file stem in the texture directory, empty for none
    std::string ormTexture;        // file stem, empty for none
    std::string normalTexture;     // file stem, tangent-space normal in OpenGL convention, empty for none
    float textureScale = 1.0f;
    float metallic = 0.0f;
    float roughness = 0.6f;
    float3 emissive;
};

static constexpr uint32_t kMaxMaterials = 256;  // material IDs are 8-bit

struct ShapeComponent {
    // The shape built in C++. For a shape from a file, a unit box that stands in for it where the CPU still asks
    // for a shape; its bounds come from the GPU (SceneGpu::WorldBounds).
    Shape shape;
    std::vector<uint32_t> materials;  // material ID per material slot of the shape
    uint32_t index = 0;               // index into Scene::shapes, or into Scene::files for a shape from a file; set by Scene::Add
    // For a shape written in Slang (core/SlangShape.h): its file, the values of its Params, and the joints its
    // Bone fields follow in the Object's rig. The update function may change the values, which takes effect the
    // next frame without a compile.
    std::optional<SlangShape> file;
    ShapeParams params;
    BoneBindings bones;

    // The Bone field of the shape's Params follows the joint of this name in the Object's rig.
    void Bind(std::string field, std::string joint) { bones[std::move(field)] = std::move(joint); }
};

struct LightComponent {
    enum class Type { Directional, Point };
    Type type = Type::Point;
    float3 color = {1, 1, 1};  // color times intensity
    float range = 10.0f;       // point lights fade to nothing here
    float bulbRadius = 0.0f;   // shadow rays stop this far short of a point light, so its bulb doesn't shadow it
    bool castsShadows = true;
};

struct CameraComponent {
    float fovY = Radians(60.0f);
    float nearZ = 0.05f;
};

// A box that an Object collides as, in the Object's space: size is its full size, and it is turned by rotation
// and then moved to center. The Object's transform places it in the world, scale included.
struct Collider {
    float3 size;
    float3 center;
    quat rotation;

    static Collider Box(float3 size, float3 center = {}, quat rotation = {}) { return {size, center, rotation}; }
    bool operator==(const Collider& o) const { return size == o.size && center == o.center && rotation == o.rotation; }
};

struct Object {
    Object() = default;
    // An Object showing shape, with a material ID per material slot of the shape. Place it with At.
    Object(std::string name, Shape shape, std::vector<uint32_t> materials = {});
    // An Object showing a shape written in Slang, with the values of its Params. The running program compiles it
    // again when the file changes.
    Object(std::string name, const SlangShape& file, std::vector<uint32_t> materials = {}, ShapeParams params = {});

    // A copy at position, turned yawDegrees about +Y. Copies share the shape, so build an Object
    // once and place it many times.
    Object At(float3 position, float yawDegrees = 0) const;

    std::string name;
    int32_t parent = -1;  // always lower than the Object's own index
    Transform local;
    std::optional<ShapeComponent> shape;
    std::optional<LightComponent> light;  // directional lights shine along the Object's -Z
    std::optional<CameraComponent> camera;  // looks along the Object's -Z
    // The shape's bone parts (Sdf::BoneTransform) follow this rig's clip. Set it before Scene::Add. Needs movable.
    std::optional<Rig> rig;
    // Moves at run time: left out of baked data (sun visibility), so its shadow is traced live.
    bool movable = false;
    // What the Object collides as: a static body in the physics world, made of these boxes (see core/Physics.h).
    // They are declared here and not taken from the shape, so they follow the shape only where the program sets
    // both. The update function may change them.
    std::vector<Collider> colliders;
    // Drawn, and in the sun visibility bake. Off: left out of both, but it still collides.
    bool visible = true;
};

// Sky and fog.
struct Environment {
    // Equirectangular Radiance .hdr file stem in the texture directory. Texels brighter than
    // sunThreshold become the sun, unless the scene has its own directional light.
    std::string sky = "sky";
    float skyIntensity = 1.0f;
    float sunThreshold = 20.0f;
    float fogDensity = 0.0002f;
};

class Scene {
public:
    // The placed shapes: one per distinct Shape built in C++, however many Objects use it, and one per shape file,
    // whatever the values its Objects give it. Filled by Add.
    std::vector<Shape> shapes;
    std::vector<SlangShape> files;
    std::vector<Material> materials;
    std::vector<Object> objects;
    Environment environment;

    uint32_t AddMaterial(Material material);
    // Placing the same Shape (or a copy of it) again reuses its entry in shapes, so keep a shape in
    // a variable to place it many times.
    uint32_t Add(Object object);

    // Shorthands for the common cases.
    uint32_t AddPointLight(float3 position, float3 color, float range, float bulbRadius);
    uint32_t AddSun(float3 towardSun, float3 color);
    uint32_t AddCamera(float3 position, float3 target);  // looking at target

    // World transform of every Object, in Object order.
    std::vector<Transform> WorldTransforms() const;

    // World-space box around the shape of an Object built in C++, given its world transform. For a rigged Object it
    // holds every pose of the rig's current clip. A shape file's box comes from the GPU (SceneGpu::WorldBounds).
    Aabb WorldBounds(const Object& object, const Transform& world) const;

    // Empty when the Scene is consistent; otherwise one line per problem.
    std::vector<std::string> Validate() const;

    // The shape of an Object's component as the scene module numbers them: the shapes built in C++, then the files.
    uint32_t ShapeIndex(const ShapeComponent& component) const { return component.file ? (uint32_t)shapes.size() + component.index : component.index; }
    // The Slang modules of the shape files: each file and the files it imports from its folder (CollectShapeModules).
    std::vector<ShapeModule> ShapeModules() const { return CollectShapeModules(files); }
    // Reads every shape file again. Throws ShapeError when one cannot be read.
    void ReloadFiles();

private:
    uint32_t IndexOf(const ShapeComponent& component);
};