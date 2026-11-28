#include "core/SdfCodegen.h"

#include <algorithm>
#include <format>
#include <type_traits>

namespace {

// Shortest text that reads back as the same float, always with a decimal point or exponent.
std::string Float(float v) {
    std::string s = std::format("{}", v);
    if (s.find_first_of(".en") == std::string::npos) s += ".0";
    return s;
}

std::string Float2(float2 v) { return std::format("float2({}, {})", Float(v.x), Float(v.y)); }
std::string Float3(float3 v) { return std::format("float3({}, {}, {})", Float(v.x), Float(v.y), Float(v.z)); }

// Unions with more hard-edged children than this get a bounding hierarchy (CulledUnion).
constexpr size_t kFlatUnionLimit = 4;

class Generator {
public:
    Generator(const Shape& shape, const std::string& aliasPrefix, const LiveLayout* live)
        : m_shape(shape), m_aliasPrefix(aliasPrefix), m_live(live && !live->Empty() ? live : nullptr) {}

    const std::string& Declarations() const { return m_declarations; }

    SdfSlang Node(uint32_t index, uint32_t slot) {
        const SdfNode& node = m_shape.Nodes()[index];
        return std::visit([&](const auto& n) { return Emit(n, node, index, slot); }, node.data);
    }

private:
    // A node's number: written in, or for a live one, worked out from the Object's parameters.
    std::string N(uint32_t node, uint32_t field, float v) const {
        const LiveField* live = m_live ? m_live->Find(node, field) : nullptr;
        if (!live) return Float(v);
        std::string expr = Float(live->constant);
        for (const LiveField::Term& term : live->terms) expr += std::format(" + {} * sdfParam({})", Float(term.scale), term.param);
        return "(" + expr + ")";
    }
    std::string N2(uint32_t node, uint32_t field, float2 v) const { return std::format("float2({}, {})", N(node, field, v.x), N(node, field + 1, v.y)); }
    std::string N3(uint32_t node, uint32_t field, float3 v) const {
        return std::format("float3({}, {}, {})", N(node, field, v.x), N(node, field + 1, v.y), N(node, field + 2, v.z));
    }
    bool Live(uint32_t node, uint32_t field) const { return m_live && m_live->Find(node, field); }
    bool NodeLive(uint32_t node) const { return m_live && m_live->nodeLive[node]; }

    SdfSlang Leaf(const char* type, std::string params, uint32_t slot) {
        return {type, std::format("{{ {}, {} }}", params, slot)};
    }

    // A generic node with one child: Type<child> { params, child }.
    SdfSlang Wrap(const char* type, const std::string& params, const SdfSlang& child) {
        return {std::format("{}<{}>", type, child.type), std::format("{{ {}, {} }}", params, child.value)};
    }

    SdfSlang Pair(const char* type, const std::string& params, const SdfSlang& a, const SdfSlang& b) {
        std::string prefix = params.empty() ? "" : params + ", ";
        return {Alias(std::format("{}<{}, {}>", type, a.type, b.type)), std::format("{{ {}{}, {} }}", prefix, a.value, b.value)};
    }

    // The operations are what nest deep (a union of n children is n - 1 of them, one inside the next), so their
    // types are the ones declared apart. See GenerateSdfSlang in the header.
    std::string Alias(std::string type) {
        if (m_aliasPrefix.empty()) return type;
        std::string name = std::format("{}{}", m_aliasPrefix, m_aliasCount++);
        m_declarations += std::format("typealias {} = {};\n", name, type);
        return name;
    }

    // The field numbers are the order of NodeFloats in core/LiveParams.cpp.
    SdfSlang Emit(const SdfNodes::Sphere& n, const SdfNode&, uint32_t i, uint32_t slot) { return Leaf("Sphere", N(i, 0, n.radius), slot); }
    SdfSlang Emit(const SdfNodes::Box& n, const SdfNode&, uint32_t i, uint32_t slot) {
        return Leaf("Box", std::format("{}, {}", N3(i, 0, n.halfSize), N(i, 3, n.rounding)), slot);
    }
    SdfSlang Emit(const SdfNodes::Capsule& n, const SdfNode&, uint32_t i, uint32_t slot) {
        return Leaf("Capsule", std::format("{}, {}", N(i, 0, n.radius), N(i, 1, n.halfLength)), slot);
    }
    SdfSlang Emit(const SdfNodes::Cylinder& n, const SdfNode&, uint32_t i, uint32_t slot) {
        return Leaf("Cylinder", std::format("{}, {}, {}", N(i, 0, n.radius), N(i, 1, n.halfHeight), N(i, 2, n.rounding)), slot);
    }
    SdfSlang Emit(const SdfNodes::Torus& n, const SdfNode&, uint32_t i, uint32_t slot) {
        return Leaf("Torus", std::format("{}, {}", N(i, 0, n.majorRadius), N(i, 1, n.minorRadius)), slot);
    }
    SdfSlang Emit(const SdfNodes::Cone& n, const SdfNode&, uint32_t i, uint32_t slot) {
        return Leaf("Cone", std::format("{}, {}, {}", N(i, 0, n.halfHeight), N(i, 1, n.bottomRadius), N(i, 2, n.topRadius)), slot);
    }
    SdfSlang Emit(const SdfNodes::Ellipsoid& n, const SdfNode&, uint32_t i, uint32_t slot) { return Leaf("Ellipsoid", N3(i, 0, n.radii), slot); }
    SdfSlang Emit(const SdfNodes::Plane& n, const SdfNode&, uint32_t i, uint32_t slot) {
        return Leaf("Plane", std::format("{}, {}", N3(i, 0, n.normal), N(i, 3, n.height)), slot);
    }
    SdfSlang Emit(const SdfNodes::Circle& n, const SdfNode&, uint32_t i, uint32_t slot) { return Leaf("Circle", N(i, 0, n.radius), slot); }
    SdfSlang Emit(const SdfNodes::Rectangle& n, const SdfNode&, uint32_t i, uint32_t slot) {
        return Leaf("Rectangle", std::format("{}, {}", N2(i, 0, n.halfSize), N(i, 2, n.rounding)), slot);
    }
    SdfSlang Emit(const SdfNodes::Segment& n, const SdfNode&, uint32_t i, uint32_t slot) {
        return Leaf("Segment", std::format("{}, {}", N2(i, 0, n.a), N2(i, 2, n.b)), slot);
    }
    SdfSlang Emit(const SdfNodes::Triangle& n, const SdfNode&, uint32_t i, uint32_t slot) {
        return Leaf("Triangle", std::format("{}, {}, {}", N2(i, 0, n.a), N2(i, 2, n.b), N2(i, 4, n.c)), slot);
    }
    SdfSlang Emit(const SdfNodes::Arc& n, const SdfNode&, uint32_t i, uint32_t slot) {
        return Leaf("Arc", std::format("{}, {}, {}", N2(i, 0, n.sc), N(i, 2, n.radius), N(i, 3, n.halfWidth)), slot);
    }

    SdfSlang Emit(const SdfNodes::Transform& n, const SdfNode& node, uint32_t i, uint32_t slot) {
        SdfSlang child = Node(node.children[0], slot);
        // A live scale needs the full transform even where it starts at 1. A rotation is never live.
        if (n.rotation == quat{} && n.scale == 1.0f && !Live(i, 7)) return Wrap("Translate", N3(i, 0, n.position), child);
        // Rows of the inverse rotation are the rotated axes.
        float3 x = Rotate(n.rotation, {1, 0, 0}), y = Rotate(n.rotation, {0, 1, 0}), z = Rotate(n.rotation, {0, 0, 1});
        std::string matrix = std::format("float3x3({}, {}, {}, {}, {}, {}, {}, {}, {})", Float(x.x), Float(x.y), Float(x.z),
                                         Float(y.x), Float(y.y), Float(y.z), Float(z.x), Float(z.y), Float(z.z));
        return Wrap("Transform", std::format("{}, {}, {}", N3(i, 0, n.position), matrix, N(i, 7, n.scale)), child);
    }
    SdfSlang Emit(const SdfNodes::Repeat& n, const SdfNode& node, uint32_t i, uint32_t slot) {
        // Axes without repetition get spacing 1 and count 0, which leaves them unchanged.
        float spacing[3] = {n.spacing.x, n.spacing.y, n.spacing.z}, count[3] = {n.count.x, n.count.y, n.count.z};
        std::string s[3], c[3];
        for (uint32_t axis = 0; axis < 3; ++axis) {
            s[axis] = spacing[axis] > 0 ? N(i, axis, spacing[axis]) : "1.0";
            c[axis] = spacing[axis] > 0 ? N(i, 3 + axis, count[axis]) : "0.0";
        }
        return Wrap("Repeat", std::format("float3({}, {}, {}), float3({}, {}, {})", s[0], s[1], s[2], c[0], c[1], c[2]),
                    Node(node.children[0], slot));
    }
    SdfSlang Emit(const SdfNodes::RepeatPolar& n, const SdfNode& node, uint32_t, uint32_t slot) {
        return Wrap("RepeatPolar", Float((float)n.count), Node(node.children[0], slot));
    }
    SdfSlang Emit(const SdfNodes::Mirror& n, const SdfNode& node, uint32_t, uint32_t slot) {
        return Wrap("Mirror", std::format("uint3({}, {}, {})", n.x ? 1 : 0, n.y ? 1 : 0, n.z ? 1 : 0), Node(node.children[0], slot));
    }
    SdfSlang Emit(const SdfNodes::Twist& n, const SdfNode& node, uint32_t index, uint32_t slot) {
        return Wrap("Twist", std::format("{}, {}", Float(n.rate), Float(m_shape.DistanceFactor(index))), Node(node.children[0], slot));
    }
    SdfSlang Emit(const SdfNodes::Bend& n, const SdfNode& node, uint32_t index, uint32_t slot) {
        return Wrap("Bend", std::format("{}, {}", Float(n.rate), Float(m_shape.DistanceFactor(index))), Node(node.children[0], slot));
    }
    SdfSlang Emit(const SdfNodes::Displace& n, const SdfNode& node, uint32_t index, uint32_t slot) {
        return Wrap("Displace", std::format("{}, {}, {}", Float(n.amplitude), Float(n.frequency), Float(m_shape.DistanceFactor(index))),
                    Node(node.children[0], slot));
    }
    SdfSlang Emit(const SdfNodes::Noise& n, const SdfNode& node, uint32_t index, uint32_t slot) {
        return Wrap("Noise", std::format("{}, {}, {}u, {}", Float(n.amplitude), Float(n.frequency), n.octaves, Float(m_shape.DistanceFactor(index))),
                    Node(node.children[0], slot));
    }
    SdfSlang Emit(const SdfNodes::Round& n, const SdfNode& node, uint32_t index, uint32_t slot) {
        return Wrap("Round", N(index, 0, n.radius), Node(node.children[0], slot));
    }
    SdfSlang Emit(const SdfNodes::Onion& n, const SdfNode& node, uint32_t i, uint32_t slot) {
        return Wrap("Onion", N(i, 0, n.thickness), Node(node.children[0], slot));
    }
    SdfSlang Emit(const SdfNodes::Extrude& n, const SdfNode& node, uint32_t i, uint32_t slot) {
        return Wrap("Extrude", N(i, 0, n.halfHeight), Node(node.children[0], slot));
    }
    SdfSlang Emit(const SdfNodes::Revolve& n, const SdfNode& node, uint32_t i, uint32_t slot) {
        return Wrap("Revolve", N(i, 0, n.offset), Node(node.children[0], slot));
    }
    // The pose is not part of the type or the constant: the scene module binds it (Pose in shaders/sdf/core.slang).
    SdfSlang Emit(const SdfNodes::BoneTransform& n, const SdfNode& node, uint32_t, uint32_t slot) {
        return Wrap("BoneTransform", std::format("{}u", n.bone), Node(node.children[0], slot));
    }
    // A slot has no Slang node: it sets the slot of the primitives below it.
    SdfSlang Emit(const SdfNodes::Slot& n, const SdfNode& node, uint32_t, uint32_t) { return Node(node.children[0], n.index); }

    SdfSlang Emit(const SdfNodes::Union& n, const SdfNode& node, uint32_t index, uint32_t slot) {
        // The hierarchy's boxes are fixed in the code, so it is left out where bone parts or live numbers move the
        // children.
        if (n.smoothness <= 0 && node.children.size() > kFlatUnionLimit && !m_shape.Posed(index) && !NodeLive(index))
            return Group(node.children, slot).slang;
        SdfSlang result = Node(node.children[0], slot);
        for (size_t i = 1; i < node.children.size(); ++i) {
            SdfSlang next = Node(node.children[i], slot);
            result = n.smoothness > 0 ? Pair("SmoothUnion", N(index, 0, n.smoothness), result, next) : Pair("Union", "", result, next);
        }
        return result;
    }
    SdfSlang Emit(const SdfNodes::Subtract& n, const SdfNode& node, uint32_t i, uint32_t slot) {
        SdfSlang a = Node(node.children[0], slot), b = Node(node.children[1], slot);
        return n.smoothness > 0 ? Pair("SmoothSubtract", N(i, 0, n.smoothness), a, b) : Pair("Subtract", "", a, b);
    }
    SdfSlang Emit(const SdfNodes::Intersect& n, const SdfNode& node, uint32_t i, uint32_t slot) {
        SdfSlang a = Node(node.children[0], slot), b = Node(node.children[1], slot);
        return n.smoothness > 0 ? Pair("SmoothIntersect", N(i, 0, n.smoothness), a, b) : Pair("Intersect", "", a, b);
    }

    // A bounding hierarchy over many union children: split along the longest axis of their
    // bounds, and test the second half's box against the first half's distance.
    struct GroupResult {
        SdfSlang slang;
        Aabb bounds;
    };

    GroupResult Group(std::vector<uint32_t> children, uint32_t slot) {
        Aabb bounds = m_shape.Bounds(children[0]);
        for (uint32_t child : children) bounds = bounds.Union(m_shape.Bounds(child));
        if (children.size() <= 2) {
            SdfSlang result = Node(children[0], slot);
            if (children.size() == 2) result = Pair("Union", "", result, Node(children[1], slot));
            return {result, bounds};
        }
        float3 size = bounds.HalfSize();
        int axis = size.x >= size.y && size.x >= size.z ? 0 : size.y >= size.z ? 1 : 2;
        auto center = [&](uint32_t child) {
            float3 c = m_shape.Bounds(child).Center();
            return axis == 0 ? c.x : axis == 1 ? c.y : c.z;
        };
        std::stable_sort(children.begin(), children.end(), [&](uint32_t a, uint32_t b) { return center(a) < center(b); });
        size_t half = children.size() / 2;
        GroupResult first = Group({children.begin(), children.begin() + half}, slot);
        GroupResult second = Group({children.begin() + half, children.end()}, slot);
        std::string params = std::format("{}, {}", Float3(second.bounds.Center()), Float3(second.bounds.HalfSize()));
        return {Pair("CulledUnion", params, first.slang, second.slang), bounds};
    }

    const Shape& m_shape;
    std::string m_aliasPrefix;
    const LiveLayout* m_live;
    std::string m_declarations;
    uint32_t m_aliasCount = 0;
};

}  // namespace

SdfSlang GenerateSdfSlang(const Shape& shape, const std::string& aliasPrefix, const LiveLayout* live) {
    Generator generator(shape, aliasPrefix, live);
    SdfSlang slang = generator.Node(shape.Root(), 0);
    slang.declarations = generator.Declarations();
    return slang;
}

std::string GenerateSceneModule(const std::vector<Shape>& shapes, const std::vector<LiveLayout>& live) {
    auto layout = [&](size_t i) { return i < live.size() && !live[i].Empty() ? &live[i] : nullptr; };
    std::string source =
        "// Generated from the scene's shapes by src/core/SdfCodegen.cpp.\n"
        "\n"
        "import sdf.core;\n"
        "import sdf.primitives;\n"
        "import sdf.modifiers;\n"
        "import sdf.operations;\n"
        "import sdf.profiles;\n";

    // A shape with live numbers is built where it is evaluated, after its Object's parameters are bound; the
    // compiler still folds the numbers written in.
    for (size_t i = 0; i < shapes.size(); ++i) {
        SdfSlang slang = GenerateSdfSlang(shapes[i], std::format("Shape{}_", i), layout(i));
        source += std::format("\n{}typealias Shape{} = {};\n", slang.declarations, i, slang.type);
        if (layout(i))
            source += std::format("Shape{} makeShape{}() {{\n    Shape{} shape = {};\n    return shape;\n}}\n", i, i, i, slang.value);
        else
            source += std::format("static const Shape{} kShape{} = {};\n", i, i, slang.value);
    }
    auto shape = [&](size_t i) { return layout(i) ? std::format("makeShape{}()", i) : std::format("kShape{}", i); };

    // Only the shapes with bone parts or live numbers read the pose, so only their cases bind it.
    auto bind = [&](size_t i) { return shapes[i].Bones().empty() && !layout(i) ? "" : "bindPose(pose); "; };

    source += "\npublic float mapDist(uint shape, float3 p, Pose pose) {\n    switch (shape) {\n";
    for (size_t i = 0; i < shapes.size(); ++i) source += std::format("    case {}: {}return {}.eval<float>(p);\n", i, bind(i), shape(i));
    source += "    }\n    return kSdfFar;\n}\n";

    source +=
        "\npublic float mapMaterial(uint shape, float3 p, Pose pose, out MaterialSet m, out SurfaceUv uv, out float3 motion) {\n"
        "    SdfSample s = SdfSample.leaf(kSdfFar, 0);\n"
        "    switch (shape) {\n";
    for (size_t i = 0; i < shapes.size(); ++i) source += std::format("    case {}: {}s = {}.eval<SdfSample>(p); break;\n", i, bind(i), shape(i));
    source += "    }\n    m = s.m;\n    uv = s.uv;\n    motion = s.motion;\n    return s.d;\n}\n";

    source += "\npublic SdfGrad mapGradient(uint shape, float3 p, Pose pose) {\n    switch (shape) {\n";
    for (size_t i = 0; i < shapes.size(); ++i) source += std::format("    case {}: {}return {}.eval<SdfGrad>(p);\n", i, bind(i), shape(i));
    source += "    }\n    return SdfGrad.leafGrad(kSdfFar, float3(0, 1, 0), 0, SurfaceUv.none());\n}\n";
    return source;
}
