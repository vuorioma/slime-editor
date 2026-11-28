#pragma once

// A Scene: Objects in a hierarchy, stored as a flat array with parent indices.

#include "core/Aabb.h"
#include "core/Sdf.h"

#include <optional>
#include <string>
#include <vector>

// Scale, then rotate, then translate.
struct Transform {
    float3 position;
    quat rotation;
    float scale = 1.0f;

    float3 Apply(float3 p) const { return position + Rotate(rotation, p * scale); }
    Transform operator*(const Transform& child) const;  // this applied after child
};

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

    // A copy at position, turned yawDegrees about +Y. Copies share the shape, so build an Object
    // once and place it many times.
    Object At(float3 position, float yawDegrees = 0) const;

    std::string name;
    int32_t parent = -1;  // always lower than the Object's own index
    Transform local;
    std::optional<ShapeComponent> shape;
    std::optional<LightComponent> light;  // directional lights shine along the Object's -Z
    std::optional<CameraComponent> camera;  // looks along the Object's -Z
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
    // The placed shapes: one per distinct Shape, however many Objects use it. Filled by Add.
    std::vector<Shape> shapes;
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

    // World-space box around an Object's shape, given its world transform.
    Aabb WorldBounds(const Object& object, const Transform& world) const;

    // Empty when the Scene is consistent; otherwise one line per problem.
    std::vector<std::string> Validate() const;

private:
    uint32_t IndexOf(const Shape& shape);
};