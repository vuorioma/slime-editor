#include "core/Sdf.h"

#include <algorithm>
#include <cassert>
#include <set>
#include <type_traits>
#include <unordered_map>

using namespace SdfNodes;

// --- Builder ------------------------------------------------------------------

SdfShape::SdfShape(SdfNodeData data, std::vector<SdfShape> children)
    : m_node(std::make_shared<ShapeNode>(ShapeNode{std::move(data), std::move(children)})) {}

SdfShape SdfShape::Transformed(float3 position, quat rotation, float scale) const {
    rotation = Normalize(rotation);
    // Merge with a transform directly below: outer(inner(x)) is one scale, rotation and offset.
    if (auto inner = std::get_if<Transform>(&m_node->data)) {
        Transform merged = {position + ::Rotate(rotation, inner->position) * scale, Normalize(rotation * inner->rotation),
                            scale * inner->scale};
        return SdfShape(merged, m_node->children);
    }
    return SdfShape(Transform{position, rotation, scale}, {*this});
}

SdfShape SdfShape::Move(float3 offset) const { return Transformed(offset, {}, 1.0f); }
SdfShape SdfShape::Rotate(float3 axis, float degrees) const { return Transformed({}, AxisAngle(axis, Radians(degrees)), 1.0f); }
SdfShape SdfShape::Scale(float scale) const { return Transformed({}, {}, scale); }
SdfShape SdfShape::Place(float3 position, float yawDegrees) const {
    return Transformed(position, AxisAngle({0, 1, 0}, Radians(yawDegrees)), 1.0f);
}

SdfShape SdfShape::Repeat(float3 spacing, float3 count) const { return SdfShape(SdfNodes::Repeat{spacing, count}, {*this}); }
SdfShape SdfShape::RepeatPolar(uint32_t count) const { return SdfShape(SdfNodes::RepeatPolar{count}, {*this}); }
SdfShape SdfShape::Mirror(bool x, bool y, bool z) const { return SdfShape(SdfNodes::Mirror{x, y, z}, {*this}); }
SdfShape SdfShape::Twist(float degreesPerMeter) const { return SdfShape(SdfNodes::Twist{Radians(degreesPerMeter)}, {*this}); }
SdfShape SdfShape::Bend(float degreesPerMeter) const { return SdfShape(SdfNodes::Bend{Radians(degreesPerMeter)}, {*this}); }
SdfShape SdfShape::Displace(float amplitude, float frequency) const {
    return SdfShape(SdfNodes::Displace{amplitude, frequency}, {*this});
}
SdfShape SdfShape::Round(float radius) const { return SdfShape(SdfNodes::Round{radius}, {*this}); }
SdfShape SdfShape::Onion(float thickness) const { return SdfShape(SdfNodes::Onion{thickness}, {*this}); }
SdfShape SdfShape::Slot(uint32_t index) const { return SdfShape(SdfNodes::Slot{index}, {*this}); }

SdfShape SdfShape::Union(const SdfShape& other) const { return SdfShape(SdfNodes::Union{}, {*this, other}); }
SdfShape SdfShape::SmoothUnion(const SdfShape& other, float smoothness) const {
    return SdfShape(SdfNodes::Union{smoothness}, {*this, other});
}
SdfShape SdfShape::Subtract(const SdfShape& cutter, float smoothness) const {
    return SdfShape(SdfNodes::Subtract{smoothness}, {*this, cutter});
}
SdfShape SdfShape::Intersect(const SdfShape& other, float smoothness) const {
    return SdfShape(SdfNodes::Intersect{smoothness}, {*this, other});
}

namespace Sdf {

SdfShape Sphere(float radius) { return SdfShape(SdfNodes::Sphere{radius}); }
SdfShape Box(float3 size, float rounding) { return SdfShape(SdfNodes::Box{size * 0.5f, rounding}); }
SdfShape Capsule(float radius, float height) { return SdfShape(SdfNodes::Capsule{radius, std::max(height * 0.5f - radius, 0.0f)}); }
SdfShape Cylinder(float radius, float height, float rounding) { return SdfShape(SdfNodes::Cylinder{radius, height * 0.5f, rounding}); }
SdfShape Torus(float majorRadius, float minorRadius) { return SdfShape(SdfNodes::Torus{majorRadius, minorRadius}); }
SdfShape Cone(float height, float bottomRadius, float topRadius) {
    return SdfShape(SdfNodes::Cone{height * 0.5f, bottomRadius, topRadius});
}
SdfShape Ellipsoid(float3 radii) { return SdfShape(SdfNodes::Ellipsoid{radii}); }
SdfShape Plane(float3 normal, float height) { return SdfShape(SdfNodes::Plane{Normalize(normal), height}); }

SdfShape Union(std::vector<SdfShape> shapes) {
    assert(!shapes.empty());
    if (shapes.size() == 1) return shapes[0];
    return SdfShape(SdfNodes::Union{}, std::move(shapes));
}

SdfShape SmoothUnion(float smoothness, std::vector<SdfShape> shapes) {
    assert(!shapes.empty());
    if (shapes.size() == 1) return shapes[0];
    return SdfShape(SdfNodes::Union{smoothness}, std::move(shapes));
}

}  // namespace Sdf

// --- Flattening and bounds --------------------------------------------------------

namespace {

constexpr float kSqrt3 = 1.7320508f;
constexpr float kEllipsoidSafety = 0.8f;  // keeps the ellipsoid approximation conservative

Aabb NodeBounds(const SdfNodeData& data, const std::vector<Aabb>& children) {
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
            else if constexpr (std::is_same_v<T, Transform>) return children[0].Scale(n.scale).Rotate(n.rotation).Translate(n.position);
            else if constexpr (std::is_same_v<T, Repeat>) return children[0].Expand(n.spacing * n.count);
            else if constexpr (std::is_same_v<T, RepeatPolar>) return children[0].AnyRotationAbout({0, 1, 0});
            else if constexpr (std::is_same_v<T, Mirror>) return children[0].Mirror(n.x, n.y, n.z);
            else if constexpr (std::is_same_v<T, Twist>) return children[0].AnyRotationAbout({0, 1, 0});
            else if constexpr (std::is_same_v<T, Bend>) return children[0].AnyRotationAbout({0, 0, 1});
            else if constexpr (std::is_same_v<T, Displace>) return children[0].Expand(std::fabs(n.amplitude));
            else if constexpr (std::is_same_v<T, Round>) return children[0].Expand(n.radius);
            else if constexpr (std::is_same_v<T, Onion>) return children[0].Expand(n.thickness);
            else if constexpr (std::is_same_v<T, Slot>) return children[0];
            else if constexpr (std::is_same_v<T, Union>) {
                Aabb b = children[0];
                for (size_t i = 1; i < children.size(); ++i) b = b.Union(children[i]);
                return b.Expand(n.smoothness * 0.25f);  // a smooth blend bulges out by up to a quarter of the smoothness
            } else if constexpr (std::is_same_v<T, Subtract>) return children[0];
            else if constexpr (std::is_same_v<T, Intersect>) return children[0].Intersect(children[1]);
        },
        data);
}

// The distance-and-material operations, for both result types. Mirrors ISdfValue in shaders/sdf/core.slang.
template <class R>
struct SdfOps;

template <>
struct SdfOps<float> {
    static float Leaf(float d, uint32_t) { return d; }
    static float Dist(float r) { return r; }
    static float WithDist(float, float d) { return d; }
    static float Union(float a, float b, float k) { return k > 0 ? SmoothMin(a, b, k) : std::min(a, b); }
    static float Intersect(float a, float b, float k) { return k > 0 ? -SmoothMin(-a, -b, k) : std::max(a, b); }
    static float Subtract(float a, float b, float k) { return k > 0 ? -SmoothMin(-a, b, k) : std::max(a, -b); }
};

template <>
struct SdfOps<SdfSample> {
    static SdfSample Leaf(float d, uint32_t slot) { return {d, MaterialSet::Single(slot)}; }
    static float Dist(const SdfSample& r) { return r.distance; }
    static SdfSample WithDist(SdfSample r, float d) {
        r.distance = d;
        return r;
    }
    static SdfSample Union(const SdfSample& a, const SdfSample& b, float k) {
        if (k <= 0) return a.distance < b.distance ? a : b;
        float t;
        float d = SmoothMin(a.distance, b.distance, k, &t);
        return {d, MaterialSet::Blend(a.materials, b.materials, t)};
    }
    static SdfSample Intersect(const SdfSample& a, const SdfSample& b, float k) {
        if (k <= 0) return a.distance > b.distance ? a : b;
        float t;
        float d = -SmoothMin(-a.distance, -b.distance, k, &t);
        return {d, MaterialSet::Blend(a.materials, b.materials, t)};
    }
    // The carved faces keep the first child's materials.
    static SdfSample Subtract(const SdfSample& a, const SdfSample& b, float k) {
        return {SdfOps<float>::Subtract(a.distance, b.distance, k), a.materials};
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

const FlatShape& SdfShape::Flat() const {
    if (m_node->flat) return *m_node->flat;
    auto flat = std::make_unique<FlatShape>();
    std::unordered_map<const ShapeNode*, uint32_t> indices;

    // Post-order: children first, so every node's children have smaller indices and the root is last.
    auto visit = [&](auto& self, const SdfShape& shape) -> uint32_t {
        if (auto it = indices.find(shape.Id()); it != indices.end()) return it->second;
        SdfNode node = {shape.Node().data, {}};
        std::vector<Aabb> childBounds;
        for (const SdfShape& child : shape.Node().children) {
            uint32_t index = self(self, child);
            node.children.push_back(index);
            childBounds.push_back(flat->bounds[index]);
        }
        flat->bounds.push_back(NodeBounds(node.data, childBounds));
        flat->nodes.push_back(std::move(node));
        uint32_t index = (uint32_t)flat->nodes.size() - 1;
        indices[shape.Id()] = index;
        return index;
    };
    visit(visit, *this);
    m_node->flat = std::move(flat);
    return *m_node->flat;
}

float SdfShape::DistanceFactor(uint32_t index) const {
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
    return 1.0f;
}

float SdfShape::Distance(float3 p) const { return Eval<float>(Root(), p, 0); }

SdfSample SdfShape::Sample(float3 p) const { return Eval<SdfSample>(Root(), p, 0); }

std::vector<uint32_t> SdfShape::Slots() const {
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

template <class R>
R SdfShape::Eval(uint32_t index, float3 p, uint32_t slot) const {
    using Ops = SdfOps<R>;
    const SdfNode& node = Nodes()[index];
    auto child = [&](size_t i, float3 q) { return Eval<R>(node.children[i], q, slot); };
    auto scaled = [&](R r, float s) { return Ops::WithDist(r, Ops::Dist(r) * s); };

    return std::visit(
        [&](const auto& n) -> R {
            using T = std::decay_t<decltype(n)>;
            if constexpr (std::is_same_v<T, SdfNodes::Sphere>) {
                return Ops::Leaf(Length(p) - n.radius, slot);
            } else if constexpr (std::is_same_v<T, SdfNodes::Box>) {
                float3 q = Abs(p) - (n.halfSize - float3{n.rounding, n.rounding, n.rounding});
                return Ops::Leaf(Length(Max(q, {})) + std::min(MaxComponent(q), 0.0f) - n.rounding, slot);
            } else if constexpr (std::is_same_v<T, SdfNodes::Capsule>) {
                float3 q = {p.x, p.y - std::clamp(p.y, -n.halfLength, n.halfLength), p.z};
                return Ops::Leaf(Length(q) - n.radius, slot);
            } else if constexpr (std::is_same_v<T, SdfNodes::Cylinder>) {
                float dx = Length(float2{p.x, p.z}) - n.radius + n.rounding;
                float dy = std::fabs(p.y) - n.halfHeight + n.rounding;
                return Ops::Leaf(std::min(std::max(dx, dy), 0.0f) + Length(float2{std::max(dx, 0.0f), std::max(dy, 0.0f)}) - n.rounding, slot);
            } else if constexpr (std::is_same_v<T, SdfNodes::Torus>) {
                return Ops::Leaf(Length(float2{Length(float2{p.x, p.z}) - n.majorRadius, p.y}) - n.minorRadius, slot);
            } else if constexpr (std::is_same_v<T, SdfNodes::Cone>) {
                float2 q = {Length(float2{p.x, p.z}), p.y};
                float2 k1 = {n.topRadius, n.halfHeight};
                float2 k2 = {n.topRadius - n.bottomRadius, 2.0f * n.halfHeight};
                float2 ca = {q.x - std::min(q.x, q.y < 0 ? n.bottomRadius : n.topRadius), std::fabs(q.y) - n.halfHeight};
                float2 cb = q - k1 + k2 * std::clamp(Dot(k1 - q, k2) / Dot(k2, k2), 0.0f, 1.0f);
                float s = cb.x < 0 && ca.y < 0 ? -1.0f : 1.0f;
                return Ops::Leaf(s * std::sqrt(std::min(Dot(ca, ca), Dot(cb, cb))), slot);
            } else if constexpr (std::is_same_v<T, SdfNodes::Ellipsoid>) {
                float k0 = Length(p / n.radii);
                if (k0 < 1.0f) return Ops::Leaf((k0 - 1.0f) * std::min(n.radii.x, std::min(n.radii.y, n.radii.z)), slot);
                float k1 = Length(p / (n.radii * n.radii));
                return Ops::Leaf(k0 * (k0 - 1.0f) / k1 * kEllipsoidSafety, slot);
            } else if constexpr (std::is_same_v<T, SdfNodes::Plane>) {
                return Ops::Leaf(Dot(p, n.normal) - n.height, slot);
            } else if constexpr (std::is_same_v<T, SdfNodes::Transform>) {
                return scaled(child(0, ::Rotate(Conjugate(n.rotation), p - n.position) / n.scale), n.scale);
            } else if constexpr (std::is_same_v<T, SdfNodes::Repeat>) {
                auto cell = [](float x, float spacing, float count) {
                    return spacing > 0 ? x - spacing * std::clamp(std::floor(x / spacing + 0.5f), -count, count) : x;
                };
                return child(0, {cell(p.x, n.spacing.x, n.count.x), cell(p.y, n.spacing.y, n.count.y), cell(p.z, n.spacing.z, n.count.z)});
            } else if constexpr (std::is_same_v<T, SdfNodes::RepeatPolar>) {
                float sector = 2.0f * kPi / (float)n.count;
                float a = std::atan2(p.z, p.x) + sector * 0.5f;
                a = a - sector * std::floor(a / sector) - sector * 0.5f;
                float r = Length(float2{p.x, p.z});
                return child(0, {std::cos(a) * r, p.y, std::sin(a) * r});
            } else if constexpr (std::is_same_v<T, SdfNodes::Mirror>) {
                return child(0, {n.x ? std::fabs(p.x) : p.x, n.y ? std::fabs(p.y) : p.y, n.z ? std::fabs(p.z) : p.z});
            } else if constexpr (std::is_same_v<T, SdfNodes::Twist>) {
                float s = std::sin(-n.rate * p.y), c = std::cos(-n.rate * p.y);
                return scaled(child(0, {c * p.x - s * p.z, p.y, s * p.x + c * p.z}), DistanceFactor(index));
            } else if constexpr (std::is_same_v<T, SdfNodes::Bend>) {
                float s = std::sin(-n.rate * p.x), c = std::cos(-n.rate * p.x);
                return scaled(child(0, {c * p.x - s * p.y, s * p.x + c * p.y, p.z}), DistanceFactor(index));
            } else if constexpr (std::is_same_v<T, SdfNodes::Displace>) {
                R r = child(0, p);
                float f = n.frequency;
                float ripple = std::sin(f * p.x) * std::sin(f * p.y) * std::sin(f * p.z);
                return Ops::WithDist(r, (Ops::Dist(r) + n.amplitude * ripple) * DistanceFactor(index));
            } else if constexpr (std::is_same_v<T, SdfNodes::Round>) {
                R r = child(0, p);
                return Ops::WithDist(r, Ops::Dist(r) - n.radius);
            } else if constexpr (std::is_same_v<T, SdfNodes::Onion>) {
                R r = child(0, p);
                return Ops::WithDist(r, std::fabs(Ops::Dist(r)) - n.thickness);
            } else if constexpr (std::is_same_v<T, SdfNodes::Slot>) {
                return Eval<R>(node.children[0], p, n.index);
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
