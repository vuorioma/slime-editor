#pragma once

// Shapes: what an Object looks like, as a DAG of SdfNodes.
//
// Shapes are built with the fluent Shape API (Sdf::Box(...).Move(...).Subtract(...)), which
// makes an immutable graph of shared nodes. On first use a shape also flattens itself into a node
// array in children-before-parent order, which the renderer generates Slang from
// (core/SdfCodegen.h) and which evaluates the same distance on the CPU. The node kinds and their
// math follow the Slang node types in shaders/sdf/, which must stay in step with this file.

#include "core/Aabb.h"
#include "core/MaterialSet.h"
#include "core/Math.h"
#include "core/Transform.h"

#include <cstdint>
#include <initializer_list>
#include <memory>
#include <span>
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

// Profiles: 2D leaves in the XY plane, centered on the origin. Their distance ignores Z; they become solids
// only through Extrude or Revolve, which take a Profile (see Sdf2D below).
struct Circle { float radius; };
struct Rectangle { float2 halfSize; float rounding = 0; };  // rounding is inside the size
struct Segment { float2 a; float2 b; };  // round it with Round for a capsule
struct Triangle { float2 a; float2 b; float2 c; };
struct Arc { float2 sc; float radius; float halfWidth; };  // sc = (sin, cos) of the half aperture, centered on +Y

// Modifiers: one child.
struct Transform { float3 position; quat rotation; float scale = 1; };  // scale, then rotate, then move
struct Repeat { float3 spacing; float3 count; };  // 2 * count + 1 copies per axis; spacing 0 leaves the axis alone
struct RepeatPolar { uint32_t count; };  // copies around Y; model the copy on +X
struct Mirror { bool x, y, z; };  // mirrors across the chosen planes through the origin
struct Twist { float rate; };  // radians per meter about Y
struct Bend { float rate; };  // radians per meter in the XY plane, along X
struct Displace { float amplitude; float frequency; };  // sine ripples, frequency in radians per meter
// Terrain: fractal value noise of X and Z, up to amplitude in and out of the surface. frequency is the
// lattice cells per meter of the first octave; each further octave doubles it and halves its amplitude.
struct Noise { float amplitude; float frequency; uint32_t octaves; };
struct Round { float radius; };  // inflates by radius
struct Onion { float thickness; };  // hollow shell 2 * thickness thick
struct Slot { uint32_t index; };  // material slot for every primitive below, unless one closer sets its own
// The child follows a bone of the Object's rig (core/Rig.h): it is authored in the rig's rest pose and moved by
// the joint's displacement from rest, which is rigid, so the distance stays exact. bone is the joint's index in
// the Skeleton. Twist and Bend above it are not supported: their distance factor comes from the rest bounds.
struct BoneTransform { uint32_t bone; };
// A Profile's child, in the XY plane, becomes a solid: Extrude along Z, or Revolve about Y. Revolve reads a
// point at distance r from the axis as profile X = r - offset, so the profile sits at radius X + offset.
struct Extrude { float halfHeight; };  // full height along Z, centered
struct Revolve { float offset; };

// Operations: two or more children. Smoothness 0 is the hard version.
struct Union { float smoothness = 0; };
struct Subtract { float smoothness = 0; };  // first child minus the second
struct Intersect { float smoothness = 0; };

}  // namespace SdfNodes

using SdfNodeData =
    std::variant<SdfNodes::Sphere, SdfNodes::Box, SdfNodes::Capsule, SdfNodes::Cylinder, SdfNodes::Torus, SdfNodes::Cone,
                 SdfNodes::Ellipsoid, SdfNodes::Plane, SdfNodes::Circle, SdfNodes::Rectangle, SdfNodes::Segment,
                 SdfNodes::Triangle, SdfNodes::Arc, SdfNodes::Transform, SdfNodes::Repeat, SdfNodes::RepeatPolar,
                 SdfNodes::Mirror, SdfNodes::Twist, SdfNodes::Bend, SdfNodes::Displace, SdfNodes::Noise, SdfNodes::Round,
                 SdfNodes::Onion, SdfNodes::Slot, SdfNodes::BoneTransform, SdfNodes::Extrude, SdfNodes::Revolve, SdfNodes::Union, SdfNodes::Subtract,
                 SdfNodes::Intersect>;

// A surface's UV in its primitive's own frame, in meters. Mirrors SurfaceUv in shaders/sdf/core.slang.
// Where mapped is false the surface is projected triplanar instead. wrap holds, for each axis, the
// length it takes once around a circle (0 when the axis does not wrap).
struct SurfaceUv {
    float2 uv;
    float2 wrap = {};
    bool mapped = false;

    static SurfaceUv Planar(float2 uv) { return {uv, {}, true}; }
    static SurfaceUv Wrapped(float2 uv, float2 wrap) { return {uv, wrap, true}; }
};

// The value a shape evaluates to when materials matter: distance, MaterialSet (of slots) and UV.
// Mirrors SdfSample in shaders/sdf/core.slang.
struct SdfSample {
    float distance = 0;
    MaterialSet materials;
    SurfaceUv uv;
};

// The distance and its gradient: the partial derivatives of the distance with respect to the point. Mirrors
// SdfGrad in shaders/sdf/core.slang. Where the distance is exact the gradient has length 1, and it is the
// surface normal wherever the distance is smooth.
struct SdfGradient {
    float distance = 0;
    float3 gradient;
};

// A rig's pose, for the bone parts of a shape: per joint, its displacement from the rest pose (SamplePose in
// core/Rig.h). Empty is the rest pose, and so is a bone the pose does not reach.
using Pose = std::span<const Transform>;

// One node of a flattened shape; children are indices of earlier nodes.
struct SdfNode {
    SdfNodeData data;
    std::vector<uint32_t> children;
};

// --- Shape ------------------------------------------------------------------------

class Shape;

struct FlatShape {
    std::vector<SdfNode> nodes;
    std::vector<Aabb> bounds;  // per node, in the rest pose
    std::vector<bool> posed;   // per node: a bone part is at or below it, so its bounds move with the pose
};

struct ShapeNode {
    SdfNodeData data;
    std::vector<Shape> children;
    mutable std::unique_ptr<const FlatShape> flat;  // made on first use by Shape::Flat
};

// An immutable shape. Copies share nodes, so one part reused in several places is one node.
class Shape {
public:
    Shape(SdfNodeData data, std::vector<Shape> children = {});

    const ShapeNode& Node() const { return *m_node; }
    const ShapeNode* Id() const { return m_node.get(); }

    // Placement. Consecutive transforms merge into one node.
    Shape Move(float3 offset) const;
    Shape Move(float x, float y, float z) const { return Move(float3{x, y, z}); }
    Shape Rotate(float3 axis, float degrees) const;
    Shape RotateX(float degrees) const { return Rotate({1, 0, 0}, degrees); }
    Shape RotateY(float degrees) const { return Rotate({0, 1, 0}, degrees); }
    Shape RotateZ(float degrees) const { return Rotate({0, 0, 1}, degrees); }
    Shape Scale(float scale) const;
    Shape Place(float3 position, float yawDegrees = 0) const;  // turned about Y, then moved
    Shape Transformed(float3 position, quat rotation, float scale) const;

    Shape Repeat(float3 spacing, float3 count) const;
    Shape RepeatPolar(uint32_t count) const;
    Shape Mirror(bool x = true, bool y = false, bool z = false) const;
    Shape Twist(float degreesPerMeter) const;
    Shape Bend(float degreesPerMeter) const;
    Shape Displace(float amplitude, float frequency) const;
    Shape Noise(float amplitude, float frequency, uint32_t octaves = 4) const;  // see SdfNodes::Noise
    Shape Round(float radius) const;
    Shape Onion(float thickness) const;
    Shape Slot(uint32_t index) const;  // paints this shape with material slot index of its Object

    Shape Union(const Shape& other) const;
    Shape SmoothUnion(const Shape& other, float smoothness) const;
    Shape Subtract(const Shape& cutter, float smoothness = 0) const;
    Shape Intersect(const Shape& other, float smoothness = 0) const;

    // Evaluation, on the flattened shape. Signed distance, negative inside. It may underestimate
    // the true distance but never overestimates it.
    // Bone parts are evaluated in pose; without one, at rest.
    float Distance(float3 p, Pose pose = {}) const;
    SdfSample Sample(float3 p, Pose pose = {}) const;
    SdfGradient Gradient(float3 p, Pose pose = {}) const;
    const Aabb& Bounds() const { return Flat().bounds.back(); }  // in the rest pose
    Aabb Bounds(Pose pose) const;  // with the bone parts where pose puts them
    std::vector<uint32_t> Slots() const;  // every material slot a surface of the shape can report
    std::vector<uint32_t> Bones() const;  // every bone a part of the shape follows

    // The flattened nodes, shared parts once, the root last.
    const std::vector<SdfNode>& Nodes() const { return Flat().nodes; }
    uint32_t Root() const { return (uint32_t)Nodes().size() - 1; }
    const Aabb& Bounds(uint32_t node) const { return Flat().bounds[node]; }
    bool Posed(uint32_t node) const { return Flat().posed[node]; }
    // Scale applied to the child's distance by distance-warping modifiers (twist, bend,
    // displacement) to keep it a safe bound; 1 for every other node.
    float DistanceFactor(uint32_t node) const;

private:
    // Not thread-safe on first use: build scenes on one thread.
    const FlatShape& Flat() const;
    template <class R>
    R Eval(uint32_t node, float3 p, uint32_t slot, Pose pose) const;

    std::shared_ptr<const ShapeNode> m_node;
};

// A 2D shape in the XY plane: the profile that Extrude and Revolve turn into a solid. It is a Shape whose
// leaves are the 2D primitives of Sdf2D, so a profile's distance does not depend on Z.
class Profile {
public:
    explicit Profile(Shape shape) : m_shape(std::move(shape)) {}

    const Shape& AsShape() const { return m_shape; }

    Profile Move(float x, float y) const { return Profile(m_shape.Move(x, y, 0)); }
    Profile Rotate(float degrees) const { return Profile(m_shape.RotateZ(degrees)); }  // about the origin
    Profile Scale(float scale) const { return Profile(m_shape.Scale(scale)); }
    Profile Round(float radius) const { return Profile(m_shape.Round(radius)); }
    Profile Onion(float thickness) const { return Profile(m_shape.Onion(thickness)); }

    Profile Union(const Profile& other) const { return Profile(m_shape.Union(other.m_shape)); }
    Profile SmoothUnion(const Profile& other, float smoothness) const {
        return Profile(m_shape.SmoothUnion(other.m_shape, smoothness));
    }
    Profile Subtract(const Profile& cutter, float smoothness = 0) const {
        return Profile(m_shape.Subtract(cutter.m_shape, smoothness));
    }
    Profile Intersect(const Profile& other, float smoothness = 0) const {
        return Profile(m_shape.Intersect(other.m_shape, smoothness));
    }

private:
    Shape m_shape;
};

// Factories. Sizes are full sizes (not half sizes), as in the sdf-demo shape library.
namespace Sdf {

Shape Sphere(float radius);
Shape Box(float3 size, float rounding = 0);
inline Shape Box(float x, float y, float z, float rounding = 0) { return Box(float3{x, y, z}, rounding); }
Shape Capsule(float radius, float height);  // total height along Y, caps included
Shape Cylinder(float radius, float height, float rounding = 0);
Shape Torus(float majorRadius, float minorRadius);
Shape Cone(float height, float bottomRadius, float topRadius = 0);
Shape Ellipsoid(float3 radii);
inline Shape Ellipsoid(float x, float y, float z) { return Ellipsoid(float3{x, y, z}); }
Shape Plane(float3 normal, float height = 0);

Shape Union(std::vector<Shape> shapes);
Shape SmoothUnion(float smoothness, std::vector<Shape> shapes);

// part follows the joint at index bone of the Object's rig (see SdfNodes::BoneTransform). Join the parts of
// neighboring bones with SmoothUnion, so the joint between them shows no seam.
Shape BoneTransform(uint32_t bone, const Shape& part);

// Solids from profiles: Extrude spreads the profile along Z over height; Revolve turns it about Y.
Shape Extrude(const Profile& profile, float height);
Shape Revolve(const Profile& profile, float offset = 0);  // see SdfNodes::Revolve

}  // namespace Sdf

// 2D primitives for profiles, in the XY plane. Sizes are full sizes, as for Sdf::Box.
namespace Sdf2D {

Profile Circle(float radius);
Profile Rectangle(float2 size, float rounding = 0);
Profile Segment(float2 a, float2 b);
Profile Triangle(float2 a, float2 b, float2 c);
Profile Arc(float radius, float apertureDegrees, float width);  // a stroke centered on +Y, open to apertureDegrees

}  // namespace Sdf2D

// Smooth minimum (Inigo Quilez's quadratic polynomial) and the weight of b in the blend; shared
// with the Slang nodes.
float SmoothMin(float a, float b, float k, float* weightOfB = nullptr);
