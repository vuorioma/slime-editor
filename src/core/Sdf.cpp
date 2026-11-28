#include "core/Sdf.h"

#include <algorithm>
#include <cassert>
#include <set>
#include <type_traits>
#include <unordered_map>

using namespace SdfNodes;

// --- Terrain noise --------------------------------------------------------------
//
// Fractal value noise, the same arithmetic as NoiseOctaves in shaders/sdf/modifiers.slang: a hash of
// each lattice corner gives a value in [-1, 1], blended with a smoothstep curve. Each octave comes with
// its derivatives in X and Z, so the noise has an analytic gradient.

namespace {

float LatticeValue(int32_t x, int32_t z) {
    uint32_t h = (uint32_t)x * 374761393u + (uint32_t)z * 668265263u;
    h = (h ^ (h >> 13)) * 1274126177u;
    h ^= h >> 16;
    return (float)(h & 0xFFFFFFu) / 8388607.5f - 1.0f;
}

// A value of the noise and its partial derivatives in X and Z.
struct NoiseValue {
    float value = 0;
    float dx = 0;
    float dz = 0;
};

NoiseValue ValueNoise(float x, float z) {
    float fx = std::floor(x), fz = std::floor(z);
    int32_t ix = (int32_t)fx, iz = (int32_t)fz;
    float u = x - fx, v = z - fz;
    // The smoothstep curves S(t) = 3t^2 - 2t^3 and their derivatives S'(t) = 6t(1 - t), which vanish at the cell's edges.
    float su = u * u * (3 - 2 * u), sv = v * v * (3 - 2 * v);
    float du = 6 * u * (1 - u), dv = 6 * v * (1 - v);
    float c00 = LatticeValue(ix, iz), c10 = LatticeValue(ix + 1, iz);
    float c01 = LatticeValue(ix, iz + 1), c11 = LatticeValue(ix + 1, iz + 1);
    float low = c00 + (c10 - c00) * su;
    float high = c01 + (c11 - c01) * su;
    float lowDx = (c10 - c00) * du;
    float highDx = (c11 - c01) * du;
    return {low + (high - low) * sv, lowDx + (highDx - lowDx) * sv, (high - low) * dv};
}

// Octaves of value noise, each at double the frequency and half the weight, divided by the total weight: in [-1, 1].
// The derivatives in X and Z are per meter, so each octave's are scaled by its frequency.
NoiseValue FractalNoise(float x, float z, float frequency, uint32_t octaves) {
    NoiseValue sum;
    float weight = 0, amplitude = 1, octaveFrequency = frequency;
    float fx = x * frequency, fz = z * frequency;
    for (uint32_t i = 0; i < octaves; ++i) {
        NoiseValue v = ValueNoise(fx, fz);
        sum.value += amplitude * v.value;
        sum.dx += amplitude * octaveFrequency * v.dx;
        sum.dz += amplitude * octaveFrequency * v.dz;
        weight += amplitude;
        amplitude *= 0.5f;
        octaveFrequency *= 2;
        fx *= 2;
        fz *= 2;
    }
    if (weight <= 0) return {};
    return {sum.value / weight, sum.dx / weight, sum.dz / weight};
}

}  // namespace

// --- Gradient helpers ---------------------------------------------------------------

namespace {

// A linear map of a gradient, as three rows: the gradient of a point that is moved by a map is the map's transpose
// applied to the gradient there (see Shape::Gradient).
struct Matrix3 {
    float3 r0, r1, r2;

    float3 operator*(float3 v) const { return {Dot(r0, v), Dot(r1, v), Dot(r2, v)}; }
};

Matrix3 Diagonal(float3 s) { return {float3{s.x, 0, 0}, float3{0, s.y, 0}, float3{0, 0, s.z}}; }

// The matrix of a rotation: the columns are the images of the axes.
Matrix3 TurnMatrix(quat q) {
    float3 x = ::Rotate(q, {1, 0, 0}), y = ::Rotate(q, {0, 1, 0}), z = ::Rotate(q, {0, 0, 1});
    return {float3{x.x, y.x, z.x}, float3{x.y, y.y, z.y}, float3{x.z, y.z, z.z}};
}

// The sign of a coordinate, with +1 at zero: the derivative of |x| on the side it is taken.
float SignOf(float v) { return v < 0 ? -1.0f : 1.0f; }
float3 SignOf(float3 v) { return {SignOf(v.x), SignOf(v.y), SignOf(v.z)}; }

// v normalized, or fallback where v is zero.
float3 UnitOr(float3 v, float3 fallback) {
    float length = Length(v);
    return length > 1e-9f ? v * (1.0f / length) : fallback;
}

// The weight of b in the gradient of SmoothMin(a, b, k): the derivative of SmoothMin with respect to b. It is h / 2
// where a is the smaller and 1 - h / 2 where b is, with h as in SmoothMin.
float SmoothMinGradientWeight(float a, float b, float k) {
    float h = std::max(k - std::fabs(a - b), 0.0f) / k;
    return a < b ? h * 0.5f : 1.0f - h * 0.5f;
}

}  // namespace

// --- Flattening and bounds --------------------------------------------------------

namespace {

constexpr float kSqrt3 = 1.7320508f;
constexpr float kEllipsoidSafety = 0.8f;  // keeps the ellipsoid approximation conservative

// The box around some points of a profile, which lies in the XY plane.
Aabb Hull2D(std::initializer_list<float2> points) {
    float3 lo = {Aabb::kHuge, Aabb::kHuge, 0}, hi = {-Aabb::kHuge, -Aabb::kHuge, 0};
    for (float2 p : points) {
        lo = Min(lo, {p.x, p.y, 0});
        hi = Max(hi, {p.x, p.y, 0});
    }
    return {lo, hi};
}

// The box around a node given its children's. Bone parts are where pose puts them: at rest without one.
Aabb NodeBounds(const SdfNodeData& data, const std::vector<Aabb>& children, Pose pose = {}) {
    return std::visit(
        [&](const auto& n) -> Aabb {
            using T = std::decay_t<decltype(n)>;
            if constexpr (std::is_same_v<T, Sphere>) return Aabb::FromCenter({}, {n.radius, n.radius, n.radius});
            else if constexpr (std::is_same_v<T, Box>) return Aabb::FromCenter({}, n.halfSize);
            else if constexpr (std::is_same_v<T, Capsule>) return Aabb::FromCenter({}, {n.radius, n.halfLength + n.radius, n.radius});
            else if constexpr (std::is_same_v<T, Cylinder>) return Aabb::FromCenter({}, {n.radius, n.halfHeight, n.radius});
            else if constexpr (std::is_same_v<T, Torus>) {
                float r = n.majorRadius + n.minorRadius;
                return Aabb::FromCenter({}, {r, n.minorRadius, r});
            } else if constexpr (std::is_same_v<T, Cone>) {
                float r = std::max(n.bottomRadius, n.topRadius);
                return Aabb::FromCenter({}, {r, n.halfHeight, r});
            } else if constexpr (std::is_same_v<T, Ellipsoid>) return Aabb::FromCenter({}, n.radii);
            else if constexpr (std::is_same_v<T, Plane>) return Aabb::Infinite();
            else if constexpr (std::is_same_v<T, Circle>) return Aabb::FromCenter({}, {n.radius, n.radius, 0});
            else if constexpr (std::is_same_v<T, Rectangle>) return Aabb::FromCenter({}, {n.halfSize.x, n.halfSize.y, 0});
            else if constexpr (std::is_same_v<T, Segment>) return Hull2D({n.a, n.b});
            else if constexpr (std::is_same_v<T, Triangle>) return Hull2D({n.a, n.b, n.c});
            else if constexpr (std::is_same_v<T, Arc>) {
                // The arc runs from -a to +a around +Y, with a = acos(sc.y) in [0, pi]: its highest point is on +Y, its
                // lowest is an end at y = radius * cos a, and its widest is at x = radius * sin a, or at the side (90 degrees)
                // when the aperture passes it. Each end's cap adds the half width.
                float reach = n.sc.y >= 0 ? n.radius * n.sc.x : n.radius;
                return {{-reach - n.halfWidth, n.radius * n.sc.y - n.halfWidth, 0}, {reach + n.halfWidth, n.radius + n.halfWidth, 0}};
            } else if constexpr (std::is_same_v<T, SdfNodes::Transform>) return children[0].Scale(n.scale).Rotate(n.rotation).Translate(n.position);
            else if constexpr (std::is_same_v<T, Repeat>) return children[0].Expand(n.spacing * n.count);
            else if constexpr (std::is_same_v<T, RepeatPolar>) return children[0].AnyRotationAbout({0, 1, 0});
            else if constexpr (std::is_same_v<T, Mirror>) return children[0].Mirror(n.x, n.y, n.z);
            else if constexpr (std::is_same_v<T, Twist>) return children[0].AnyRotationAbout({0, 1, 0});
            else if constexpr (std::is_same_v<T, Bend>) return children[0].AnyRotationAbout({0, 0, 1});
            else if constexpr (std::is_same_v<T, Displace>) return children[0].Expand(std::fabs(n.amplitude));
            else if constexpr (std::is_same_v<T, Noise>) return children[0].Expand(std::fabs(n.amplitude));
            else if constexpr (std::is_same_v<T, Round>) return children[0].Expand(n.radius);
            else if constexpr (std::is_same_v<T, Onion>) return children[0].Expand(n.thickness);
            else if constexpr (std::is_same_v<T, Slot>) return children[0];
            else if constexpr (std::is_same_v<T, BoneTransform>) {
                if (n.bone >= pose.size()) return children[0];
                return children[0].Rotate(pose[n.bone].rotation).Translate(pose[n.bone].position);
            }
            else if constexpr (std::is_same_v<T, Extrude>) {
                const Aabb& c = children[0];
                return {{c.min.x, c.min.y, -n.halfHeight}, {c.max.x, c.max.y, n.halfHeight}};
            } else if constexpr (std::is_same_v<T, Revolve>) {
                // A profile point at X sits at radius X + offset, so the profile's X range gives the radius.
                const Aabb& c = children[0];
                float radius = std::max(std::fabs(c.min.x + n.offset), std::fabs(c.max.x + n.offset));
                return {{-radius, c.min.y, -radius}, {radius, c.max.y, radius}};
            }
            else if constexpr (std::is_same_v<T, Union>) {
                Aabb b = children[0];
                for (size_t i = 1; i < children.size(); ++i) b = b.Union(children[i]);
                return b.Expand(n.smoothness * 0.25f);  // a smooth blend bulges out by up to a quarter of the smoothness
            } else if constexpr (std::is_same_v<T, Subtract>) return children[0];
            else if constexpr (std::is_same_v<T, Intersect>) return children[0].Intersect(children[1]);
        },
        data);
}

// The distance-and-material operations, for the three result types. Mirrors ISdfValue in shaders/sdf/core.slang.
template <class R>
struct SdfOps;

template <>
struct SdfOps<float> {
    static float Leaf(float d, float3, uint32_t, const SurfaceUv&) { return d; }
    static float Dist(float r) { return r; }
    static float WithDist(float, float d) { return d; }
    static float Remap(float, float d, const Matrix3&, float3) { return d; }
    static float Union(float a, float b, float k) { return k > 0 ? SmoothMin(a, b, k) : std::min(a, b); }
    static float Intersect(float a, float b, float k) { return k > 0 ? -SmoothMin(-a, -b, k) : std::max(a, b); }
    static float Subtract(float a, float b, float k) { return k > 0 ? -SmoothMin(-a, b, k) : std::max(a, -b); }
};

template <>
struct SdfOps<SdfSample> {
    static SdfSample Leaf(float d, float3, uint32_t slot, const SurfaceUv& uv) { return {d, MaterialSet::Single(slot), uv}; }
    static float Dist(const SdfSample& r) { return r.distance; }
    static SdfSample WithDist(SdfSample r, float d) {
        r.distance = d;
        return r;
    }
    static SdfSample Remap(const SdfSample& r, float d, const Matrix3&, float3) { return WithDist(r, d); }
    // The UV goes with the surface the distance comes from, as in shaders/sdf/core.slang.
    static SdfSample Union(const SdfSample& a, const SdfSample& b, float k) {
        if (k <= 0) return a.distance < b.distance ? a : b;
        float t;
        float d = SmoothMin(a.distance, b.distance, k, &t);
        return {d, MaterialSet::Blend(a.materials, b.materials, t), t < 0.5f ? a.uv : b.uv};
    }
    static SdfSample Intersect(const SdfSample& a, const SdfSample& b, float k) {
        if (k <= 0) return a.distance > b.distance ? a : b;
        float t;
        float d = -SmoothMin(-a.distance, -b.distance, k, &t);
        return {d, MaterialSet::Blend(a.materials, b.materials, t), t < 0.5f ? a.uv : b.uv};
    }
    // The carved faces keep the first child's materials. Its walls are the cutter's own surface, so
    // they take the cutter's UV.
    static SdfSample Subtract(const SdfSample& a, const SdfSample& b, float k) {
        SdfSample r = {SdfOps<float>::Subtract(a.distance, b.distance, k), a.materials, a.uv};
        if (k <= 0) {
            if (-b.distance > a.distance) r.uv = b.uv;
        } else {
            float t;
            SmoothMin(-a.distance, b.distance, k, &t);
            r.uv = t < 0.5f ? a.uv : b.uv;
        }
        return r;
    }
};

// Operations on gradients: a hard operation takes the gradient of the child it picks; a smooth one blends them
// by the derivative of its distance, which is exact (SmoothMinGradientWeight).
template <>
struct SdfOps<SdfGradient> {
    static SdfGradient Leaf(float d, float3 g, uint32_t, const SurfaceUv&) { return {d, g}; }
    static float Dist(const SdfGradient& r) { return r.distance; }
    static SdfGradient WithDist(SdfGradient r, float d) {
        r.distance = d;
        return r;
    }
    static SdfGradient Remap(const SdfGradient& r, float d, const Matrix3& m, float3 offset) { return {d, m * r.gradient + offset}; }
    // a weighted by 1 - wb and b by wb, with the distance d.
    static SdfGradient Mix(const SdfGradient& a, const SdfGradient& b, float wb, float d) {
        return {d, a.gradient * (1 - wb) + b.gradient * wb};
    }
    static SdfGradient Negate(const SdfGradient& r) { return {-r.distance, -r.gradient}; }

    static SdfGradient Union(const SdfGradient& a, const SdfGradient& b, float k) {
        if (k <= 0) return a.distance < b.distance ? a : b;
        return Mix(a, b, SmoothMinGradientWeight(a.distance, b.distance, k), SmoothMin(a.distance, b.distance, k));
    }
    static SdfGradient Intersect(const SdfGradient& a, const SdfGradient& b, float k) {
        if (k <= 0) return a.distance > b.distance ? a : b;
        return Mix(a, b, SmoothMinGradientWeight(-a.distance, -b.distance, k), -SmoothMin(-a.distance, -b.distance, k));
    }
    static SdfGradient Subtract(const SdfGradient& a, const SdfGradient& b, float k) {
        if (k <= 0) return a.distance > -b.distance ? a : Negate(b);
        return Mix(a, Negate(b), SmoothMinGradientWeight(-a.distance, b.distance, k), -SmoothMin(-a.distance, b.distance, k));
    }
};

}  // namespace

float SmoothMin(float a, float b, float k, float* weightOfB) {
    float h = std::max(k - std::fabs(a - b), 0.0f) / k;
    if (weightOfB) {
        float m = h * h * 0.5f;
        *weightOfB = a < b ? m : 1.0f - m;
    }
    return std::min(a, b) - h * h * k * 0.25f;
}

// --- Builder ------------------------------------------------------------------

Shape::Shape(SdfNodeData data, std::vector<Shape> children)
    : m_node(std::make_shared<ShapeNode>(ShapeNode{std::move(data), std::move(children)})) {}

Shape Shape::Transformed(float3 position, quat rotation, float scale) const {
    rotation = Normalize(rotation);
    // Merge with a transform directly below: outer(inner(x)) is one scale, rotation and offset.
    if (auto inner = std::get_if<SdfNodes::Transform>(&m_node->data)) {
        SdfNodes::Transform merged = {position + ::Rotate(rotation, inner->position) * scale, Normalize(rotation * inner->rotation),
                            scale * inner->scale};
        return Shape(merged, m_node->children);
    }
    return Shape(SdfNodes::Transform{position, rotation, scale}, {*this});
}

Shape Shape::Move(float3 offset) const { return Transformed(offset, {}, 1.0f); }
Shape Shape::Rotate(float3 axis, float degrees) const { return Transformed({}, AxisAngle(axis, Radians(degrees)), 1.0f); }
Shape Shape::Scale(float scale) const { return Transformed({}, {}, scale); }
Shape Shape::Place(float3 position, float yawDegrees) const {
    return Transformed(position, AxisAngle({0, 1, 0}, Radians(yawDegrees)), 1.0f);
}

Shape Shape::Repeat(float3 spacing, float3 count) const { return Shape(SdfNodes::Repeat{spacing, count}, {*this}); }
Shape Shape::RepeatPolar(uint32_t count) const { return Shape(SdfNodes::RepeatPolar{count}, {*this}); }
Shape Shape::Mirror(bool x, bool y, bool z) const { return Shape(SdfNodes::Mirror{x, y, z}, {*this}); }
Shape Shape::Twist(float degreesPerMeter) const { return Shape(SdfNodes::Twist{Radians(degreesPerMeter)}, {*this}); }
Shape Shape::Bend(float degreesPerMeter) const { return Shape(SdfNodes::Bend{Radians(degreesPerMeter)}, {*this}); }
Shape Shape::Displace(float amplitude, float frequency) const {
    return Shape(SdfNodes::Displace{amplitude, frequency}, {*this});
}
Shape Shape::Noise(float amplitude, float frequency, uint32_t octaves) const {
    return Shape(SdfNodes::Noise{amplitude, frequency, octaves}, {*this});
}
Shape Shape::Round(float radius) const { return Shape(SdfNodes::Round{radius}, {*this}); }
Shape Shape::Onion(float thickness) const { return Shape(SdfNodes::Onion{thickness}, {*this}); }
Shape Shape::Slot(uint32_t index) const { return Shape(SdfNodes::Slot{index}, {*this}); }

Shape Shape::Union(const Shape& other) const { return Shape(SdfNodes::Union{}, {*this, other}); }
Shape Shape::SmoothUnion(const Shape& other, float smoothness) const {
    return Shape(SdfNodes::Union{smoothness}, {*this, other});
}
Shape Shape::Subtract(const Shape& cutter, float smoothness) const {
    return Shape(SdfNodes::Subtract{smoothness}, {*this, cutter});
}
Shape Shape::Intersect(const Shape& other, float smoothness) const {
    return Shape(SdfNodes::Intersect{smoothness}, {*this, other});
}

namespace Sdf {

Shape Sphere(float radius) { return Shape(SdfNodes::Sphere{radius}); }
Shape Box(float3 size, float rounding) { return Shape(SdfNodes::Box{size * 0.5f, rounding}); }
Shape Capsule(float radius, float height) { return Shape(SdfNodes::Capsule{radius, std::max(height * 0.5f - radius, 0.0f)}); }
Shape Cylinder(float radius, float height, float rounding) { return Shape(SdfNodes::Cylinder{radius, height * 0.5f, rounding}); }
Shape Torus(float majorRadius, float minorRadius) { return Shape(SdfNodes::Torus{majorRadius, minorRadius}); }
Shape Cone(float height, float bottomRadius, float topRadius) {
    return Shape(SdfNodes::Cone{height * 0.5f, bottomRadius, topRadius});
}
Shape Ellipsoid(float3 radii) { return Shape(SdfNodes::Ellipsoid{radii}); }
Shape Plane(float3 normal, float height) { return Shape(SdfNodes::Plane{Normalize(normal), height}); }

Shape Union(std::vector<Shape> shapes) {
    assert(!shapes.empty());
    if (shapes.size() == 1) return shapes[0];
    return Shape(SdfNodes::Union{}, std::move(shapes));
}

Shape SmoothUnion(float smoothness, std::vector<Shape> shapes) {
    assert(!shapes.empty());
    if (shapes.size() == 1) return shapes[0];
    return Shape(SdfNodes::Union{smoothness}, std::move(shapes));
}

Shape BoneTransform(uint32_t bone, const Shape& part) { return Shape(SdfNodes::BoneTransform{bone}, {part}); }

Shape Extrude(const Profile& profile, float height) { return Shape(SdfNodes::Extrude{height * 0.5f}, {profile.AsShape()}); }
Shape Revolve(const Profile& profile, float offset) { return Shape(SdfNodes::Revolve{offset}, {profile.AsShape()}); }

}  // namespace Sdf

namespace Sdf2D {

Profile Circle(float radius) { return Profile(Shape(SdfNodes::Circle{radius})); }
Profile Rectangle(float2 size, float rounding) {
    return Profile(Shape(SdfNodes::Rectangle{{size.x * 0.5f, size.y * 0.5f}, rounding}));
}
Profile Segment(float2 a, float2 b) { return Profile(Shape(SdfNodes::Segment{a, b})); }
Profile Triangle(float2 a, float2 b, float2 c) { return Profile(Shape(SdfNodes::Triangle{a, b, c})); }
Profile Arc(float radius, float apertureDegrees, float width) {
    float half = Radians(apertureDegrees * 0.5f);
    return Profile(Shape(SdfNodes::Arc{{std::sin(half), std::cos(half)}, radius, width * 0.5f}));
}

}  // namespace Sdf2D

const FlatShape& Shape::Flat() const {
    if (m_node->flat) return *m_node->flat;
    auto flat = std::make_unique<FlatShape>();
    std::unordered_map<const ShapeNode*, uint32_t> indices;

    // Post-order: children first, so every node's children have smaller indices and the root is last.
    auto visit = [&](auto& self, const Shape& shape) -> uint32_t {
        if (auto it = indices.find(shape.Id()); it != indices.end()) return it->second;
        SdfNode node = {shape.Node().data, {}};
        std::vector<Aabb> childBounds;
        bool posed = std::holds_alternative<SdfNodes::BoneTransform>(node.data);
        for (const Shape& child : shape.Node().children) {
            uint32_t index = self(self, child);
            node.children.push_back(index);
            childBounds.push_back(flat->bounds[index]);
            posed = posed || flat->posed[index];
        }
        flat->bounds.push_back(NodeBounds(node.data, childBounds));
        flat->posed.push_back(posed);
        flat->nodes.push_back(std::move(node));
        uint32_t index = (uint32_t)flat->nodes.size() - 1;
        indices[shape.Id()] = index;
        return index;
    };
    visit(visit, *this);
    m_node->flat = std::move(flat);
    return *m_node->flat;
}

float Shape::DistanceFactor(uint32_t index) const {
    const SdfNode& node = Nodes()[index];
    if (auto n = std::get_if<SdfNodes::Twist>(&node.data)) {
        float r = n->rate * Bounds(node.children[0]).RadiusAroundY();
        return 1.0f / std::sqrt(1.0f + r * r);
    }
    // Bending turns each slice by an angle growing along X, which stretches space by up to
    // 1 + rate * r. (sdf-demo used sqrt(1 + (rate * r)^2), which is exact for twist, where the
    // stretch is perpendicular to the axis, but slightly too large a step for bend.)
    if (auto n = std::get_if<SdfNodes::Bend>(&node.data)) return 1.0f / (1.0f + std::fabs(n->rate) * Bounds(node.children[0]).Radius());
    if (auto n = std::get_if<SdfNodes::Displace>(&node.data)) return 1.0f / (1.0f + std::fabs(n->amplitude * n->frequency) * kSqrt3);
    // Each octave's slope is at most 3 per cell (the smoothstep blend of corners in [-1, 1]), so the
    // total slope in X and Z is at most 3 * sqrt(2) * frequency * octaves, over the weights' total.
    if (auto n = std::get_if<SdfNodes::Noise>(&node.data)) {
        float weight = 0, amplitude = 1;
        for (uint32_t i = 0; i < n->octaves; ++i, amplitude *= 0.5f) weight += amplitude;
        float slope = weight > 0 ? 3 * 1.41421356f * std::fabs(n->amplitude * n->frequency) * n->octaves / weight : 0;
        return 1.0f / (1.0f + slope);
    }
    return 1.0f;
}

float Shape::Distance(float3 p, Pose pose) const { return Eval<float>(Root(), p, 0, pose); }

SdfSample Shape::Sample(float3 p, Pose pose) const { return Eval<SdfSample>(Root(), p, 0, pose); }

Aabb Shape::Bounds(Pose pose) const {
    const std::vector<SdfNode>& nodes = Nodes();
    std::vector<Aabb> bounds(nodes.size());
    std::vector<Aabb> children;
    for (size_t i = 0; i < nodes.size(); ++i) {
        // Only what is above a bone part moves.
        if (!Posed((uint32_t)i)) {
            bounds[i] = Bounds((uint32_t)i);
            continue;
        }
        children.clear();
        for (uint32_t child : nodes[i].children) children.push_back(bounds[child]);
        bounds[i] = NodeBounds(nodes[i].data, children, pose);
    }
    return bounds.back();
}

// The gradients are derived node by node, each in the frame of its own children: a modifier that moves the point
// by a map J (q = q(p), J = dq/dp) turns the child's gradient g into J^T g, and scales it with the distance.
SdfGradient Shape::Gradient(float3 p, Pose pose) const { return Eval<SdfGradient>(Root(), p, 0, pose); }

std::vector<uint32_t> Shape::Slots() const {
    std::set<uint32_t> slots;
    auto visit = [&](auto& self, uint32_t index, uint32_t slot) -> void {
        const SdfNode& node = Nodes()[index];
        if (auto s = std::get_if<SdfNodes::Slot>(&node.data)) slot = s->index;
        if (node.children.empty()) slots.insert(slot);
        for (uint32_t child : node.children) self(self, child, slot);
    };
    visit(visit, Root(), 0);
    return {slots.begin(), slots.end()};
}

std::vector<uint32_t> Shape::Bones() const {
    std::set<uint32_t> bones;
    for (const SdfNode& node : Nodes())
        if (auto bone = std::get_if<SdfNodes::BoneTransform>(&node.data)) bones.insert(bone->bone);
    return {bones.begin(), bones.end()};
}

template <class R>
R Shape::Eval(uint32_t index, float3 p, uint32_t slot, Pose pose) const {
    using Ops = SdfOps<R>;
    const SdfNode& node = Nodes()[index];
    auto child = [&](size_t i, float3 q) { return Eval<R>(node.children[i], q, slot, pose); };

    return std::visit(
        [&](const auto& n) -> R {
            using T = std::decay_t<decltype(n)>;
            if constexpr (std::is_same_v<T, SdfNodes::Sphere>) {
                float r = Length(p);
                float2 uv = {std::atan2(p.z, p.x) * n.radius, std::asin(std::clamp(p.y / std::max(r, 1e-6f), -1.0f, 1.0f)) * n.radius};
                // The gradient is the radial direction: p / |p|.
                return Ops::Leaf(r - n.radius, UnitOr(p, {0, 1, 0}), slot, SurfaceUv::Wrapped(uv, {2 * kPi * n.radius, 0}));
            } else if constexpr (std::is_same_v<T, SdfNodes::Box>) {
                float3 q = Abs(p) - (n.halfSize - float3{n.rounding, n.rounding, n.rounding});
                // Outside, the gradient points from the box's inner edges to p; inside, along the face the point is nearest.
                // Either way it is turned by the sign of p, since the box is symmetric in each axis.
                float3 outside = Max(q, {});
                float length = Length(outside);
                float3 direction = outside;
                if (length > 0) {
                    direction = outside * (1.0f / length);
                } else {
                    float m = MaxComponent(q);
                    direction = {q.x == m ? 1.0f : 0.0f, q.y == m ? 1.0f : 0.0f, q.z == m ? 1.0f : 0.0f};
                }
                // As in shaders/sdf/primitives.slang: the face the point is furthest out on.
                float3 face = Abs(p) / Max(n.halfSize, float3{1e-6f, 1e-6f, 1e-6f});
                float2 uv = face.x >= std::max(face.y, face.z) ? float2{p.z, p.y} : (face.y >= face.z ? float2{p.x, p.z} : float2{p.x, p.y});
                float d = Length(outside) + std::min(MaxComponent(q), 0.0f) - n.rounding;
                return Ops::Leaf(d, direction * SignOf(p), slot, SurfaceUv::Planar(uv));
            } else if constexpr (std::is_same_v<T, SdfNodes::Capsule>) {
                float end = std::clamp(p.y, -n.halfLength, n.halfLength);
                float3 q = {p.x, p.y - end, p.z};
                float2 uv = {std::atan2(p.z, p.x) * n.radius, end + std::asin(std::clamp(q.y / std::max(Length(q), 1e-6f), -1.0f, 1.0f)) * n.radius};
                return Ops::Leaf(Length(q) - n.radius, UnitOr(q, {0, 1, 0}), slot, SurfaceUv::Wrapped(uv, {2 * kPi * n.radius, 0}));
            } else if constexpr (std::is_same_v<T, SdfNodes::Cylinder>) {
                float radial = Length(float2{p.x, p.z});
                float dx = radial - n.radius + n.rounding;
                float dy = std::fabs(p.y) - n.halfHeight + n.rounding;
                SurfaceUv uv = radial - n.radius > std::fabs(p.y) - n.halfHeight
                                   ? SurfaceUv::Wrapped({std::atan2(p.z, p.x) * n.radius, p.y}, {2 * kPi * n.radius, 0})
                                   : SurfaceUv::Planar({p.x, p.z});
                // The gradients of the two faces' distances: the radial direction and the axis.
                float3 radialDirection = radial > 0 ? float3{p.x / radial, 0, p.z / radial} : float3{1, 0, 0};
                float3 axisDirection = {0, SignOf(p.y), 0};
                float3 g;
                if (std::max(dx, dy) <= 0) {
                    g = dx > dy ? radialDirection : axisDirection;
                } else {
                    float2 h = {std::max(dx, 0.0f), std::max(dy, 0.0f)};
                    g = (radialDirection * h.x + axisDirection * h.y) * (1.0f / Length(h));
                }
                float d = std::min(std::max(dx, dy), 0.0f) + Length(float2{std::max(dx, 0.0f), std::max(dy, 0.0f)}) - n.rounding;
                return Ops::Leaf(d, g, slot, uv);
            } else if constexpr (std::is_same_v<T, SdfNodes::Torus>) {
                float ring = Length(float2{p.x, p.z});
                float2 uv = {std::atan2(p.z, p.x) * n.majorRadius, std::atan2(p.y, ring - n.majorRadius) * n.minorRadius};
                float2 wrap = {2 * kPi * n.majorRadius, 2 * kPi * n.minorRadius};
                // The distance to the tube's core circle: its gradient is the unit vector from the core, which is
                // ((ring - R) x / ring, y, (ring - R) z / ring) normalized, the tube's length having been divided out.
                float3 g = ring > 0 ? float3{(ring - n.majorRadius) * p.x / ring, p.y, (ring - n.majorRadius) * p.z / ring} : float3{0, 1, 0};
                float d = Length(float2{ring - n.majorRadius, p.y}) - n.minorRadius;
                return Ops::Leaf(d, UnitOr(g, {0, 1, 0}), slot, SurfaceUv::Wrapped(uv, wrap));
            } else if constexpr (std::is_same_v<T, SdfNodes::Cone>) {
                float2 q = {Length(float2{p.x, p.z}), p.y};
                float2 k1 = {n.topRadius, n.halfHeight};
                float2 k2 = {n.topRadius - n.bottomRadius, 2.0f * n.halfHeight};
                float2 ca = {q.x - std::min(q.x, q.y < 0 ? n.bottomRadius : n.topRadius), std::fabs(q.y) - n.halfHeight};
                float2 cb = q - k1 + k2 * std::clamp(Dot(k1 - q, k2) / Dot(k2, k2), 0.0f, 1.0f);
                float s = cb.x < 0 && ca.y < 0 ? -1.0f : 1.0f;
                // The nearer of the cap's and the side's distance, each a 2D distance in (radius, height) that is
                // turned into X, Y and Z by the radial direction. The gradient of a 2D distance |c| is c / |c|, so
                // the side's gradient is cb's own direction, and the cap's is ca's, with the height's sign.
                float radial = q.x;
                float3 radialDirection = radial > 0 ? float3{p.x / radial, 0, p.z / radial} : float3{1, 0, 0};
                float la = Dot(ca, ca), lb = Dot(cb, cb);
                float3 capGradient = radialDirection * ca.x + float3{0, ca.y * SignOf(p.y), 0};
                float3 sideGradient = radialDirection * cb.x + float3{0, cb.y, 0};
                float3 g = la < lb ? UnitOr(capGradient, {0, 1, 0}) : UnitOr(sideGradient, {0, 1, 0});
                // As in shaders/sdf/primitives.slang: the side unrolls into a sector around the apex.
                float slope = (n.topRadius - n.bottomRadius) / (2 * n.halfHeight);
                float radiusAt = n.bottomRadius + slope * (p.y + n.halfHeight);
                SurfaceUv uv;
                if (q.x - radiusAt > std::fabs(p.y) - n.halfHeight) {
                    if (std::fabs(slope) < 1e-4f) {
                        uv = SurfaceUv::Wrapped({std::atan2(p.z, p.x) * n.bottomRadius, p.y}, {2 * kPi * n.bottomRadius, 0});
                    } else {
                        float apexY = -n.halfHeight - n.bottomRadius / slope;
                        float k = std::fabs(slope) / std::sqrt(1 + slope * slope);
                        float angle = std::atan2(p.z, p.x);
                        if (angle < 0) angle += 2 * kPi;
                        float dist = std::sqrt(q.x * q.x + (p.y - apexY) * (p.y - apexY));
                        uv = SurfaceUv::Planar({dist * std::cos(angle * k), dist * std::sin(angle * k)});
                    }
                } else {
                    uv = SurfaceUv::Planar({p.x, p.z});
                }
                return Ops::Leaf(s * std::sqrt(std::min(la, lb)), g * s, slot, uv);
            } else if constexpr (std::is_same_v<T, SdfNodes::Ellipsoid>) {
                // With b = p / r^2, k0 = |p / r| has gradient b / k0, and k1 = |b| has gradient (b / r^2) / k1.
                float k0 = Length(p / n.radii);
                float3 b = p / (n.radii * n.radii);
                float k1 = Length(b);
                float smallest = std::min(n.radii.x, std::min(n.radii.y, n.radii.z));
                float d;
                float3 g;
                if (k0 < 1.0f) {
                    d = (k0 - 1.0f) * smallest;
                    g = k0 > 0 ? b * (smallest / k0) : float3{0, 1, 0};
                } else {
                    // The distance k0 (k0 - 1) / k1, scaled by kEllipsoidSafety, by the quotient rule.
                    d = k0 * (k0 - 1.0f) / k1 * kEllipsoidSafety;
                    float3 c = b / (n.radii * n.radii);
                    g = b * (kEllipsoidSafety * (2 * k0 - 1) / (k0 * k1)) - c * (kEllipsoidSafety * k0 * (k0 - 1) / (k1 * k1 * k1));
                }
                // As in shaders/sdf/primitives.slang: latitude and longitude, scaled to the equator's perimeter.
                float a = n.radii.x, bRadius = n.radii.z;
                float perimeter = kPi * (3 * (a + bRadius) - std::sqrt((3 * a + bRadius) * (a + 3 * bRadius)));
                float lon = std::atan2(p.z / bRadius, p.x / a);
                float lat = std::asin(std::clamp(p.y / std::max(n.radii.y, 1e-6f), -1.0f, 1.0f));
                return Ops::Leaf(d, g, slot, SurfaceUv::Wrapped({lon * perimeter / (2 * kPi), lat * n.radii.y}, {perimeter, 0}));
            } else if constexpr (std::is_same_v<T, SdfNodes::Plane>) {
                float3 up = std::fabs(n.normal.y) < 0.99f ? float3{0, 1, 0} : float3{1, 0, 0};
                float3 u = Normalize(Cross(up, n.normal));
                float3 v = Cross(n.normal, u);
                return Ops::Leaf(Dot(p, n.normal) - n.height, n.normal, slot, SurfaceUv::Planar({Dot(p, u), Dot(p, v)}));
            } else if constexpr (std::is_same_v<T, SdfNodes::Circle>) {
                float r = Length(float2{p.x, p.y});
                return Ops::Leaf(r - n.radius, UnitOr({p.x, p.y, 0}, {0, 1, 0}), slot, SurfaceUv::Planar({p.x, p.y}));
            } else if constexpr (std::is_same_v<T, SdfNodes::Rectangle>) {
                // As the Box above, in two dimensions.
                float2 q = {std::fabs(p.x) - (n.halfSize.x - n.rounding), std::fabs(p.y) - (n.halfSize.y - n.rounding)};
                float2 outside = {std::max(q.x, 0.0f), std::max(q.y, 0.0f)};
                float l = Length(outside);
                float2 direction = outside;
                if (l > 0) {
                    direction = outside * (1.0f / l);
                } else {
                    float m = std::max(q.x, q.y);
                    direction = {q.x == m ? 1.0f : 0.0f, q.y == m ? 1.0f : 0.0f};
                }
                float d = l + std::min(std::max(q.x, q.y), 0.0f) - n.rounding;
                float3 g = {direction.x * SignOf(p.x), direction.y * SignOf(p.y), 0};
                return Ops::Leaf(d, g, slot, SurfaceUv::Planar({p.x, p.y}));
            } else if constexpr (std::is_same_v<T, SdfNodes::Segment>) {
                float2 ba = n.b - n.a, pa = float2{p.x, p.y} - n.a;
                float h = std::clamp(Dot(pa, ba) / std::max(Dot(ba, ba), 1e-9f), 0.0f, 1.0f);
                float2 v = pa - ba * h;
                float l = Length(v);
                float2 g = l > 1e-9f ? v * (1.0f / l) : float2{0, 1};
                return Ops::Leaf(l, {g.x, g.y, 0}, slot, SurfaceUv::Planar({p.x, p.y}));
            } else if constexpr (std::is_same_v<T, SdfNodes::Triangle>) {
                // Inigo Quilez's exact triangle: the nearest edge gives the length, and the sign comes from the
                // componentwise minimum of the edges' cross products (the triangle's winding is folded in).
                float2 q = {p.x, p.y};
                float2 e0 = n.b - n.a, e1 = n.c - n.b, e2 = n.a - n.c;
                float2 v0 = q - n.a, v1 = q - n.b, v2 = q - n.c;
                float2 pq0 = v0 - e0 * std::clamp(Dot(v0, e0) / Dot(e0, e0), 0.0f, 1.0f);
                float2 pq1 = v1 - e1 * std::clamp(Dot(v1, e1) / Dot(e1, e1), 0.0f, 1.0f);
                float2 pq2 = v2 - e2 * std::clamp(Dot(v2, e2) / Dot(e2, e2), 0.0f, 1.0f);
                float s = SignOf(e0.x * e2.y - e0.y * e2.x);
                float l0 = Dot(pq0, pq0), l1 = Dot(pq1, pq1), l2 = Dot(pq2, pq2);
                float c0 = s * (v0.x * e0.y - v0.y * e0.x), c1 = s * (v1.x * e1.y - v1.y * e1.x), c2 = s * (v2.x * e2.y - v2.y * e2.x);
                float2 pq = l0 <= std::min(l1, l2) ? pq0 : (l1 <= l2 ? pq1 : pq2);
                float side = SignOf(std::min(c0, std::min(c1, c2)));
                float l = Length(pq);
                float2 g = l > 1e-9f ? pq * (1.0f / l) : float2{0, 1};
                g = g * -side;
                float d = -std::sqrt(std::min(l0, std::min(l1, l2))) * side;
                return Ops::Leaf(d, {g.x, g.y, 0}, slot, SurfaceUv::Planar(q));
            } else if constexpr (std::is_same_v<T, SdfNodes::Arc>) {
                // Inigo Quilez's arc, in the half plane x >= 0. Beyond the aperture the nearer end is the cap at sc * radius;
                // within it, the distance is to the circle.
                float2 q = {std::fabs(p.x), p.y};
                float d;
                float2 g;
                if (n.sc.y * q.x > n.sc.x * q.y) {
                    float2 v = q - n.sc * n.radius;
                    float l = Length(v);
                    d = l - n.halfWidth;
                    g = l > 1e-9f ? v * (1.0f / l) : n.sc;
                } else {
                    float l = Length(q);
                    d = std::fabs(l - n.radius) - n.halfWidth;
                    g = (l > 1e-9f ? q * (1.0f / l) : float2{0, 1}) * SignOf(l - n.radius);
                }
                return Ops::Leaf(d, {g.x * SignOf(p.x), g.y, 0}, slot, SurfaceUv::Planar({p.x, p.y}));
            } else if constexpr (std::is_same_v<T, SdfNodes::Transform>) {
                // The point is moved by the inverse rotation over the scale, so the gradient turns with the rotation.
                R r = child(0, ::Rotate(Conjugate(n.rotation), p - n.position) / n.scale);
                return Ops::Remap(r, Ops::Dist(r) * n.scale, TurnMatrix(n.rotation), {});
            } else if constexpr (std::is_same_v<T, SdfNodes::Repeat>) {
                auto cell = [](float x, float spacing, float count) {
                    return spacing > 0 ? x - spacing * std::clamp(std::floor(x / spacing + 0.5f), -count, count) : x;
                };
                return child(0, {cell(p.x, n.spacing.x, n.count.x), cell(p.y, n.spacing.y, n.count.y), cell(p.z, n.spacing.z, n.count.z)});
            } else if constexpr (std::is_same_v<T, SdfNodes::RepeatPolar>) {
                float sector = 2.0f * kPi / (float)n.count;
                float theta = std::atan2(p.z, p.x);
                float a = theta + sector * 0.5f;
                a = a - sector * std::floor(a / sector) - sector * 0.5f;
                float r = Length(float2{p.x, p.z});
                // The copy is the point turned about Y by delta = a - theta, a constant within a sector.
                float c = std::cos(a - theta), s = std::sin(a - theta);
                R copy = child(0, {std::cos(a) * r, p.y, std::sin(a) * r});
                return Ops::Remap(copy, Ops::Dist(copy), Matrix3{float3{c, 0, s}, float3{0, 1, 0}, float3{-s, 0, c}}, {});
            } else if constexpr (std::is_same_v<T, SdfNodes::Mirror>) {
                float3 mirrored = {n.x ? std::fabs(p.x) : p.x, n.y ? std::fabs(p.y) : p.y, n.z ? std::fabs(p.z) : p.z};
                R r = child(0, mirrored);
                return Ops::Remap(r, Ops::Dist(r), Diagonal({n.x ? SignOf(p.x) : 1.0f, n.y ? SignOf(p.y) : 1.0f, n.z ? SignOf(p.z) : 1.0f}), {});
            } else if constexpr (std::is_same_v<T, SdfNodes::Twist>) {
                // q = (c x - s z, y, s x + c z) with s, c the sine and cosine of -rate y. Its Jacobian, transposed, has
                // rows (c, 0, s), (rate (s x + c z), 1, rate (-c x + s z)) and (-s, 0, c); the distance is scaled by factor.
                float s = std::sin(-n.rate * p.y), c = std::cos(-n.rate * p.y);
                float k = n.rate, f = DistanceFactor(index);
                R r = child(0, {c * p.x - s * p.z, p.y, s * p.x + c * p.z});
                Matrix3 jt = {float3{c * f, 0, s * f}, float3{k * (s * p.x + c * p.z) * f, f, k * (-c * p.x + s * p.z) * f},
                              float3{-s * f, 0, c * f}};
                return Ops::Remap(r, Ops::Dist(r) * f, jt, {});
            } else if constexpr (std::is_same_v<T, SdfNodes::Bend>) {
                // q = (c x - s y, s x + c y, z) with s, c the sine and cosine of -rate x.
                float s = std::sin(-n.rate * p.x), c = std::cos(-n.rate * p.x);
                float k = n.rate, f = DistanceFactor(index);
                R r = child(0, {c * p.x - s * p.y, s * p.x + c * p.y, p.z});
                Matrix3 jt = {float3{(c + k * (s * p.x + c * p.y)) * f, (s + k * (-c * p.x + s * p.y)) * f, 0},
                              float3{-s * f, c * f, 0}, float3{0, 0, f}};
                return Ops::Remap(r, Ops::Dist(r) * f, jt, {});
            } else if constexpr (std::is_same_v<T, SdfNodes::Displace>) {
                // The ripple is sin(f x) sin(f y) sin(f z); its gradient adds to the child's, scaled by the factor.
                R r = child(0, p);
                float f = n.frequency;
                float3 sines = {std::sin(f * p.x), std::sin(f * p.y), std::sin(f * p.z)};
                float3 cosines = {std::cos(f * p.x), std::cos(f * p.y), std::cos(f * p.z)};
                float3 rippleGradient = {f * cosines.x * sines.y * sines.z, f * sines.x * cosines.y * sines.z, f * sines.x * sines.y * cosines.z};
                float ripple = sines.x * sines.y * sines.z;
                float factor = DistanceFactor(index);
                return Ops::Remap(r, (Ops::Dist(r) + n.amplitude * ripple) * factor, Diagonal({factor, factor, factor}),
                                  rippleGradient * (n.amplitude * factor));
            } else if constexpr (std::is_same_v<T, SdfNodes::Noise>) {
                // The noise's gradient is in X and Z only, so it adds to those two components.
                R r = child(0, p);
                NoiseValue noise = FractalNoise(p.x, p.z, n.frequency, n.octaves);
                float factor = DistanceFactor(index);
                return Ops::Remap(r, (Ops::Dist(r) + n.amplitude * noise.value) * factor, Diagonal({factor, factor, factor}),
                                  float3{noise.dx, 0, noise.dz} * (n.amplitude * factor));
            } else if constexpr (std::is_same_v<T, SdfNodes::Round>) {
                R r = child(0, p);
                return Ops::WithDist(r, Ops::Dist(r) - n.radius);
            } else if constexpr (std::is_same_v<T, SdfNodes::Onion>) {
                // |d| - t: the gradient turns with the sign of d.
                R r = child(0, p);
                float d = Ops::Dist(r);
                float sign = SignOf(d);
                return Ops::Remap(r, std::fabs(d) - n.thickness, Diagonal({sign, sign, sign}), {});
            } else if constexpr (std::is_same_v<T, SdfNodes::Extrude>) {
                // The exact distance to the prism of the profile's distance d over |z| <= h: outside both, the length of
                // (d, w) with w = |z| - h; inside, the larger of the two. The gradient blends the profile's gradient
                // (weight wp) with the Z direction (weight wc), by the same parts of the length.
                R r = child(0, {p.x, p.y, 0});
                float d = Ops::Dist(r);
                float w = std::fabs(p.z) - n.halfHeight;
                float2 h = {std::max(d, 0.0f), std::max(w, 0.0f)};
                float len = Length(h);
                float wp = len > 0 ? h.x / len : (d > w ? 1.0f : 0.0f);
                float wc = len > 0 ? h.y / len : (d > w ? 0.0f : 1.0f);
                return Ops::Remap(r, std::min(std::max(d, w), 0.0f) + len, Diagonal({wp, wp, wp}), {0, 0, SignOf(p.z) * wc});
            } else if constexpr (std::is_same_v<T, SdfNodes::Revolve>) {
                // A point at radius r reads the profile at (r - offset, y), and the gradient turns the profile's X to the
                // radial direction: the transpose of d(q)/dp, with q = (|xz| - offset, y).
                float r = Length(float2{p.x, p.z});
                float2 u = r > 0 ? float2{p.x / r, p.z / r} : float2{1, 0};
                R s = child(0, {r - n.offset, p.y, 0});
                return Ops::Remap(s, Ops::Dist(s), Matrix3{float3{u.x, 0, 0}, float3{0, 1, 0}, float3{u.y, 0, 0}}, {});
            } else if constexpr (std::is_same_v<T, SdfNodes::Slot>) {
                return Eval<R>(node.children[0], p, n.index, pose);
            } else if constexpr (std::is_same_v<T, SdfNodes::BoneTransform>) {
                // The child is evaluated where the point was at rest. The bone's motion is rigid, so the distance is
                // kept and the gradient turns with the bone.
                if (n.bone >= pose.size()) return child(0, p);
                const ::Transform& bone = pose[n.bone];
                R r = child(0, ::Rotate(Conjugate(bone.rotation), p - bone.position));
                return Ops::Remap(r, Ops::Dist(r), TurnMatrix(bone.rotation), {});
            } else if constexpr (std::is_same_v<T, SdfNodes::Union>) {
                R r = child(0, p);
                for (size_t i = 1; i < node.children.size(); ++i) r = Ops::Union(r, child(i, p), n.smoothness);
                return r;
            } else if constexpr (std::is_same_v<T, SdfNodes::Subtract>) {
                return Ops::Subtract(child(0, p), child(1, p), n.smoothness);
            } else if constexpr (std::is_same_v<T, SdfNodes::Intersect>) {
                return Ops::Intersect(child(0, p), child(1, p), n.smoothness);
            }
        },
        node.data);
}
