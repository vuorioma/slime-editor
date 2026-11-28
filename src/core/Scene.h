#pragma once

// A Scene: Objects in a hierarchy, stored as a flat array with parent indices.

#include "core/Aabb.h"
#include "core/LiveParams.h"
#include "core/Rig.h"
#include "core/Sdf.h"
#include "core/ShapeFile.h"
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
    Shape shape;
    std::vector<uint32_t> materials;  // material ID per material slot of the shape
    uint32_t index = 0;               // index into Scene::shapes, set by Scene::Add
    // For a shape from an object file (core/ShapeFile.h): the file, and the values of its parameters. The update
    // function may change them: a live parameter (core/LiveParams.h) takes effect the next frame, and any other
    // compiles the shape again in the background. Empty for a shape built in C++.
    std::optional<ShapeFile> source;
    ShapeParams params;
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

struct Object {
    Object() = default;
    // An Object showing shape, with a material ID per material slot of the shape. Place it with At.
    Object(std::string name, Shape shape, std::vector<uint32_t> materials = {});
    // An Object showing the shape of an object file, built with params. The running program reloads it when
    // the file changes.
    Object(std::string name, const ShapeFile& file, std::vector<uint32_t> materials = {}, ShapeParams params = {});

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
    // Collides: a static body in the physics world, built from the shape (see core/Physics.h).
    bool collision = false;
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
    // The placed shapes: one per distinct Shape, however many Objects use it. Filled by Add. Objects showing one
    // object file share an entry while their live parameters are all that differ.
    std::vector<Shape> shapes;
    std::vector<LiveLayout> live;  // per shape entry: its live parameters (empty for a shape built in C++)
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

    // World-space box around an Object's shape, given its world transform. For a rigged Object it holds every
    // pose of the rig's current clip.
    Aabb WorldBounds(const Object& object, const Transform& world) const;

    // Empty when the Scene is consistent; otherwise one line per problem.
    std::vector<std::string> Validate() const;

    // The object files the Objects' shapes come from, each once.
    std::vector<std::string> ShapeFiles() const;
    // A copy of the Scene with the shapes from file built again from its new contents, each with its Object's
    // parameters. Throws ShapeFileError when they do not build, or leave the Scene inconsistent.
    Scene Reloaded(const std::string& file, const ShapeFile& contents) const;
    // A copy of the Scene with the shapes of these Objects (from object files) built again with their parameters as
    // they are now, each in a shape entry it can share. Throws as Reloaded does.
    Scene Rebuilt(const std::vector<uint32_t>& objectIndices) const;

    // Whether an Object's parameters, set to what they are now from before, changed a compiled-in one, so its
    // shape needs Rebuilt and a compile; otherwise only live ones changed, if any.
    bool ChangesCode(uint32_t object, const ShapeParams& before) const;
    // Builds an Object's shape again from its file and parameters, for its bounds and collision, when only live
    // parameters changed. Throws ShapeFileError.
    void RebuildLive(uint32_t object);

private:
    uint32_t IndexOf(const ShapeComponent& component);
    // The shape entry the Object at objectIndex shares, or a new one, for its shape from a file with this layout.
    // Ignores the entry it is in now.
    uint32_t EntryFor(uint32_t objectIndex, const LiveLayout& layout);
};