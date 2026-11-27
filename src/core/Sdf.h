#pragma once

// SdfTrees: the shape of an Object as a DAG of SdfNodes (see ENGINE.md).
//
// Shapes are built with the fluent SdfShape API (Sdf::Box(...).Move(...).Subtract(...)), which
// makes an immutable graph of shared nodes, and then flattened into an SdfTree: a node array in
// children-before-parent order, which the renderer generates Slang from (core/SdfCodegen.h) and
// which evaluates the same distance on the CPU. The node kinds and their math follow the Slang
// node types in shaders/sdf/, which must stay in step with this file.

#include "core/Aabb.h"
#include "core/MaterialSet.h"
#include "core/Math.h"

#include <cstdint>
#include <initializer_list>
#include <memory>
#include <variant>
#include <vector>

// --- Node kinds -------------------------------------------------------------

namespace SdfNodes {

// Primitives: leaves, each in its own local space, centered on the origin.
struct Sphere { float radius; };
struct Box { float3 halfSize; float rounding = 0; };  // rounding is inside the size
struct Capsule { float radius; float halfLength; };  // along Y, segment from -halfLength to +halfLength
struct Cylinder { float radius; float halfHeight; float rounding = 0; };  // along Y
struct Torus { float majorRadius; float minorRadius; };  // in the XZ plane
struct Cone { float halfHeight; float bottomRadius; float topRadius; };  // along Y, capped
struct Ellipsoid { float3 radii; };  // approximate distance, kept conservative
struct Plane { float3 normal; float height; };  // infinite: dot(p, normal) = height

// Modifiers: one child.
struct Transform { float3 position; quat rotation; float scale = 1; };  // scale, then rotate, then move
struct Repeat { float3 spacing; float3 count; };  // 2 * count + 1 copies per axis; spacing 0 leaves the axis alone
struct RepeatPolar { uint32_t count; };  // copies around Y; model the copy on +X
struct Mirror { bool x, y, z; };  // mirrors across the chosen planes through the origin
struct Twist { float rate; };  // radians per meter about Y
struct Bend { float rate; };  // radians per meter in the XY plane, along X
struct Displace { float amplitude; float frequency; };  // sine ripples, frequency in radians per meter
struct Round { float radius; };  // inflates by radius
struct Onion { float thickness; };  // hollow shell 2 * thickness thick
struct Slot { uint32_t index; };  // material slot for every primitive below, unless one closer sets its own

// Operations: two or more children. Smoothness 0 is the hard version.
struct Union { float smoothness = 0; };
struct Subtract { float smoothness = 0; };  // first child minus the second
struct Intersect { float smoothness = 0; };

}  // namespace SdfNodes

using SdfNodeData = std::variant<SdfNodes::Sphere, SdfNodes::Box, SdfNodes::Capsule, SdfNodes::Cylinder, SdfNodes::Torus,
                                 SdfNodes::Cone, SdfNodes::Ellipsoid, SdfNodes::Plane, SdfNodes::Transform,
                                 SdfNodes::Repeat, SdfNodes::RepeatPolar, SdfNodes::Mirror, SdfNodes::Twist,
                                 SdfNodes::Bend, SdfNodes::Displace, SdfNodes::Round, SdfNodes::Onion, SdfNodes::Slot,
                                 SdfNodes::Union, SdfNodes::Subtract, SdfNodes::Intersect>;

// --- Builder ------------------------------------------------------------------

class SdfShape;

struct ShapeNode {
    SdfNodeData data;
    std::vector<SdfShape> children;
};

// An immutable shape. Copies share nodes, so one part reused in several places is one node.
class SdfShape {
public:
    SdfShape(SdfNodeData data, std::vector<SdfShape> children = {});

    const ShapeNode& Node() const { return *m_node; }
    const ShapeNode* Id() const { return m_node.get(); }

    // Placement. Consecutive transforms merge into one node.
    SdfShape Move(float3 offset) const;
    SdfShape Move(float x, float y, float z) const { return Move(float3{x, y, z}); }
    SdfShape Rotate(float3 axis, float degrees) const;
    SdfShape RotateX(float degrees) const { return Rotate({1, 0, 0}, degrees); }
    SdfShape RotateY(float degrees) const { return Rotate({0, 1, 0}, degrees); }
    SdfShape RotateZ(float degrees) const { return Rotate({0, 0, 1}, degrees); }
    SdfShape Scale(float scale) const;
    SdfShape Place(float3 position, float yawDegrees = 0) const;  // turned about Y, then moved
    SdfShape Transformed(float3 position, quat rotation, float scale) const;

    SdfShape Repeat(float3 spacing, float3 count) const;
    SdfShape RepeatPolar(uint32_t count) const;
    SdfShape Mirror(bool x = true, bool y = false, bool z = false) const;
    SdfShape Twist(float degreesPerMeter) const;
    SdfShape Bend(float degreesPerMeter) const;
    SdfShape Displace(float amplitude, float frequency) const;
    SdfShape Round(float radius) const;
    SdfShape Onion(float thickness) const;
    SdfShape Slot(uint32_t index) const;  // paints this shape with material slot index of its Object

    SdfShape Union(const SdfShape& other) const;
    SdfShape SmoothUnion(const SdfShape& other, float smoothness) const;
    SdfShape Subtract(const SdfShape& cutter, float smoothness = 0) const;
    SdfShape Intersect(const SdfShape& other, float smoothness = 0) const;

private:
    std::shared_ptr<const ShapeNode> m_node;
};

// Factories. Sizes are full sizes (not half sizes), as in the sdf-demo shape library.
namespace Sdf {

SdfShape Sphere(float radius);
SdfShape Box(float3 size, float rounding = 0);
inline SdfShape Box(float x, float y, float z, float rounding = 0) { return Box(float3{x, y, z}, rounding); }
SdfShape Capsule(float radius, float height);  // total height along Y, caps included
SdfShape Cylinder(float radius, float height, float rounding = 0);
SdfShape Torus(float majorRadius, float minorRadius);
SdfShape Cone(float height, float bottomRadius, float topRadius = 0);
SdfShape Ellipsoid(float3 radii);
inline SdfShape Ellipsoid(float x, float y, float z) { return Ellipsoid(float3{x, y, z}); }
SdfShape Plane(float3 normal, float height = 0);

SdfShape Union(std::vector<SdfShape> shapes);
SdfShape SmoothUnion(float smoothness, std::vector<SdfShape> shapes);

}  // namespace Sdf

// --- Evaluation results -----------------------------------------------------------

// The value an SdfTree evaluates to when materials matter: distance plus MaterialSet (of slots).
// Mirrors SdfSample in shaders/sdf/core.slang.
struct SdfSample {
    float distance = 0;
    MaterialSet materials;
};

// --- Flattened tree ----------------------------------------------------------------

struct SdfNode {
    SdfNodeData data;
    std::vector<uint32_t> children;
};

class SdfTree {
public:
    static SdfTree FromShape(const SdfShape& root);

    const std::vector<SdfNode>& Nodes() const { return m_nodes; }
    uint32_t Root() const { return (uint32_t)m_nodes.size() - 1; }
    const Aabb& Bounds(uint32_t node) const { return m_bounds[node]; }
    const Aabb& Bounds() const { return m_bounds.back(); }

    // Signed distance, negative inside. It may underestimate the true distance but never overestimates it.
    float Distance(float3 p) const;
    SdfSample Sample(float3 p) const;

    // Every material slot a surface of the tree can report.
    std::vector<uint32_t> Slots() const;

    // Scale applied to the child's distance by distance-warping modifiers (twist, bend,
    // displacement) to keep it a safe bound; 1 for every other node.
    float DistanceFactor(uint32_t node) const;

private:
    template <class R>
    R Eval(uint32_t node, float3 p, uint32_t slot) const;

    std::vector<SdfNode> m_nodes;
    std::vector<Aabb> m_bounds;
};

// Smooth minimum (Inigo Quilez's quadratic polynomial) and the weight of b in the blend; shared
// with the Slang nodes.
float SmoothMin(float a, float b, float k, float* weightOfB = nullptr);
