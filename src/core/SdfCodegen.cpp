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
    Generator(const Shape& shape, const std::string& aliasPrefix) : m_shape(shape), m_aliasPrefix(aliasPrefix) {}

    const std::string& Declarations() const { return m_declarations; }

    SdfSlang Node(uint32_t index, uint32_t slot) {
        const SdfNode& node = m_shape.Nodes()[index];
        return std::visit([&](const auto& n) { return Emit(n, node, index, slot); }, node.data);
    }

private:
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

    SdfSlang Emit(const SdfNodes::Sphere& n, const SdfNode&, uint32_t, uint32_t slot) { return Leaf("Sphere", Float(n.radius), slot); }
    SdfSlang Emit(const SdfNodes::Box& n, const SdfNode&, uint32_t, uint32_t slot) {
        return Leaf("Box", std::format("{}, {}", Float3(n.halfSize), Float(n.rounding)), slot);
    }
    SdfSlang Emit(const SdfNodes::Capsule& n, const SdfNode&, uint32_t, uint32_t slot) {
        return Leaf("Capsule", std::format("{}, {}", Float(n.radius), Float(n.halfLength)), slot);
    }
    SdfSlang Emit(const SdfNodes::Cylinder& n, const SdfNode&, uint32_t, uint32_t slot) {
        return Leaf("Cylinder", std::format("{}, {}, {}", Float(n.radius), Float(n.halfHeight), Float(n.rounding)), slot);
    }
    SdfSlang Emit(const SdfNodes::Torus& n, const SdfNode&, uint32_t, uint32_t slot) {
        return Leaf("Torus", std::format("{}, {}", Float(n.majorRadius), Float(n.minorRadius)), slot);
    }
    SdfSlang Emit(const SdfNodes::Cone& n, const SdfNode&, uint32_t, uint32_t slot) {
        return Leaf("Cone", std::format("{}, {}, {}", Float(n.halfHeight), Float(n.bottomRadius), Float(n.topRadius)), slot);
    }
    SdfSlang Emit(const SdfNodes::Ellipsoid& n, const SdfNode&, uint32_t, uint32_t slot) { return Leaf("Ellipsoid", Float3(n.radii), slot); }
    SdfSlang Emit(const SdfNodes::Plane& n, const SdfNode&, uint32_t, uint32_t slot) {
        return Leaf("Plane", std::format("{}, {}", Float3(n.normal), Float(n.height)), slot);
    }
    SdfSlang Emit(const SdfNodes::Circle& n, const SdfNode&, uint32_t, uint32_t slot) { return Leaf("Circle", Float(n.radius), slot); }
    SdfSlang Emit(const SdfNodes::Rectangle& n, const SdfNode&, uint32_t, uint32_t slot) {
        return Leaf("Rectangle", std::format("{}, {}", Float2(n.halfSize), Float(n.rounding)), slot);
    }
    SdfSlang Emit(const SdfNodes::Segment& n, const SdfNode&, uint32_t, uint32_t slot) {
        return Leaf("Segment", std::format("{}, {}", Float2(n.a), Float2(n.b)), slot);
    }
    SdfSlang Emit(const SdfNodes::Triangle& n, const SdfNode&, uint32_t, uint32_t slot) {
        return Leaf("Triangle", std::format("{}, {}, {}", Float2(n.a), Float2(n.b), Float2(n.c)), slot);
    }
    SdfSlang Emit(const SdfNodes::Arc& n, const SdfNode&, uint32_t, uint32_t slot) {
        return Leaf("Arc", std::format("{}, {}, {}", Float2(n.sc), Float(n.radius), Float(n.halfWidth)), slot);
    }

    SdfSlang Emit(const SdfNodes::Transform& n, const SdfNode& node, uint32_t, uint32_t slot) {
        SdfSlang child = Node(node.children[0], slot);
        if (n.rotation == quat{} && n.scale == 1.0f) return Wrap("Translate", Float3(n.position), child);
        // Rows of the inverse rotation are the rotated axes.
        float3 x = Rotate(n.rotation, {1, 0, 0}), y = Rotate(n.rotation, {0, 1, 0}), z = Rotate(n.rotation, {0, 0, 1});
        std::string matrix = std::format("float3x3({}, {}, {}, {}, {}, {}, {}, {}, {})", Float(x.x), Float(x.y), Float(x.z),
                                         Float(y.x), Float(y.y), Float(y.z), Float(z.x), Float(z.y), Float(z.z));
        return Wrap("Transform", std::format("{}, {}, {}", Float3(n.position), matrix, Float(n.scale)), child);
    }
    SdfSlang Emit(const SdfNodes::Repeat& n, const SdfNode& node, uint32_t, uint32_t slot) {
        // Axes without repetition get spacing 1 and count 0, which leaves them unchanged.
        float spacing[3] = {n.spacing.x, n.spacing.y, n.spacing.z}, count[3] = {n.count.x, n.count.y, n.count.z};
        std::string s[3], c[3];
        for (uint32_t axis = 0; axis < 3; ++axis) {
            s[axis] = spacing[axis] > 0 ? Float(spacing[axis]) : "1.0";
            c[axis] = spacing[axis] > 0 ? Float(count[axis]) : "0.0";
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
    SdfSlang Emit(const SdfNodes::Round& n, const SdfNode& node, uint32_t, uint32_t slot) {
        return Wrap("Round", Float(n.radius), Node(node.children[0], slot));
    }
    SdfSlang Emit(const SdfNodes::Onion& n, const SdfNode& node, uint32_t, uint32_t slot) {
        return Wrap("Onion", Float(n.thickness), Node(node.children[0], slot));
    }
    SdfSlang Emit(const SdfNodes::Extrude& n, const SdfNode& node, uint32_t, uint32_t slot) {
        return Wrap("Extrude", Float(n.halfHeight), Node(node.children[0], slot));
    }
    SdfSlang Emit(const SdfNodes::Revolve& n, const SdfNode& node, uint32_t, uint32_t slot) {
        return Wrap("Revolve", Float(n.offset), Node(node.children[0], slot));
    }
    // The pose is not part of the type or the constant: the scene module binds it (Pose in shaders/sdf/core.slang).
    SdfSlang Emit(const SdfNodes::BoneTransform& n, const SdfNode& node, uint32_t, uint32_t slot) {
        return Wrap("BoneTransform", std::format("{}u", n.bone), Node(node.children[0], slot));
    }
    // A slot has no Slang node: it sets the slot of the primitives below it.
    SdfSlang Emit(const SdfNodes::Slot& n, const SdfNode& node, uint32_t, uint32_t) { return Node(node.children[0], n.index); }

    SdfSlang Emit(const SdfNodes::Union& n, const SdfNode& node, uint32_t index, uint32_t slot) {
        // The hierarchy's boxes are fixed in the code, so it is left out where bone parts move the children.
        if (n.smoothness <= 0 && node.children.size() > kFlatUnionLimit && !m_shape.Posed(index))
            return Group(node.children, slot).slang;
        SdfSlang result = Node(node.children[0], slot);
        for (size_t i = 1; i < node.children.size(); ++i) {
            SdfSlang next = Node(node.children[i], slot);
            result = n.smoothness > 0 ? Pair("SmoothUnion", Float(n.smoothness), result, next) : Pair("Union", "", result, next);
        }
        return result;
    }
    SdfSlang Emit(const SdfNodes::Subtract& n, const SdfNode& node, uint32_t, uint32_t slot) {
        SdfSlang a = Node(node.children[0], slot), b = Node(node.children[1], slot);
        return n.smoothness > 0 ? Pair("SmoothSubtract", Float(n.smoothness), a, b) : Pair("Subtract", "", a, b);
    }
    SdfSlang Emit(const SdfNodes::Intersect& n, const SdfNode& node, uint32_t, uint32_t slot) {
        SdfSlang a = Node(node.children[0], slot), b = Node(node.children[1], slot);
        return n.smoothness > 0 ? Pair("SmoothIntersect", Float(n.smoothness), a, b) : Pair("Intersect", "", a, b);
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
    std::string m_declarations;
    uint32_t m_aliasCount = 0;
};



// The function that reads an Object's values of a shape file's Params from its span of the params buffer, in the
// order of the layout: one 32-bit value per component, floats as their bits.
std::string LoadParams(const ShapeLayout& layout, size_t shape) {
    std::string source = std::format("{}.Params loadParams{}() {{\n    {}.Params prm = {{}};\n", layout.type, shape, layout.type);
    if (!layout.fields.empty())
        source += "    Pose pose = Pose.bound();\n"
                  "    StructuredBuffer<uint> values = ResourceDescriptorHeap[pose.params];\n"
                  "    uint at = pose.paramsOffset;\n";
    for (const ParamField& field : layout.fields) {
        auto value = [&](uint32_t component) {
            std::string raw = std::format("values[at + {}]", field.offset + component);
            return field.type == ParamField::Type::Float ? "asfloat(" + raw + ")" : field.type == ParamField::Type::Int ? "asint(" + raw + ")" : raw;
        };
        if (field.type == ParamField::Type::Bone) {
            source += std::format("    prm.{}.index = {};\n", field.name, value(0));
        } else if (field.components == 1) {
            source += std::format("    prm.{} = {};\n", field.name, value(0));
        } else {
            const char* scalar = field.type == ParamField::Type::Float ? "float" : field.type == ParamField::Type::Int ? "int" : "uint";
            std::string components;
            for (uint32_t i = 0; i < field.components; ++i) components += (i ? ", " : "") + value(i);
            source += std::format("    prm.{} = {}{}({});\n", field.name, scalar, field.components, components);
        }
    }
    return source + "    return prm;\n}\n";
}

}  // namespace

SdfSlang GenerateSdfSlang(const Shape& shape, const std::string& aliasPrefix) {
    Generator generator(shape, aliasPrefix);
    SdfSlang slang = generator.Node(shape.Root(), 0);
    slang.declarations = generator.Declarations();
    return slang;
}

std::string GenerateSceneModule(const std::vector<Shape>& shapes, const std::vector<ShapeLayout>& files) {
    std::string source =
        "// Generated from the scene's shapes by src/core/SdfCodegen.cpp.\n"
        "\n"
        "import sdf;\n";
    for (const ShapeLayout& file : files) source += std::format("import {};\n", file.module);

    for (size_t i = 0; i < shapes.size(); ++i) {
        SdfSlang slang = GenerateSdfSlang(shapes[i], std::format("Shape{}_", i));
        source += std::format("\n{}typealias Shape{} = {};\n", slang.declarations, i, slang.type);
        source += std::format("static const Shape{} kShape{} = {};\n", i, i, slang.value);
    }
    // The shape files follow the shapes built in C++: file i is shape shapes.size() + i.
    for (size_t i = 0; i < files.size(); ++i) source += "\n" + LoadParams(files[i], shapes.size() + i);

    // What evaluates each shape for R. Only the shapes with bone parts read the pose, so only their cases bind
    // it; a shape file also reads its Params through it.
    auto cases = [&](const char* r, const char* before, const char* after) {
        std::string text;
        for (size_t i = 0; i < shapes.size(); ++i)
            text += std::format("    case {}: {}{}kShape{}.eval<{}>(p){}\n", i, shapes[i].Bones().empty() ? "" : "bindPose(pose); ", before, i, r, after);
        for (size_t i = 0; i < files.size(); ++i) {
            size_t shape = shapes.size() + i;
            text += std::format("    case {}: bindPose(pose); {}{}.eval<{}>(p, loadParams{}()){}\n", shape, before, files[i].type, r, shape, after);
        }
        return text;
    };

    source += "\npublic float mapDist(uint shape, float3 p, Pose pose) {\n    switch (shape) {\n";
    source += cases("float", "return ", ";");
    source += "    }\n    return kSdfFar;\n}\n";

    source +=
        "\npublic float mapMaterial(uint shape, float3 p, Pose pose, out MaterialSet m, out SurfaceUv uv, out float3 motion) {\n"
        "    SdfSample s = SdfSample.leaf(kSdfFar, 0);\n"
        "    switch (shape) {\n";
    source += cases("SdfSample", "s = ", "; break;");
    source += "    }\n    m = s.m;\n    uv = s.uv;\n    motion = s.motion;\n    return s.d;\n}\n";

    source += "\npublic SdfGrad mapGradient(uint shape, float3 p, Pose pose) {\n    switch (shape) {\n";
    source += cases("SdfGrad", "return ", ";");
    source += "    }\n    return SdfGrad.leafGrad(kSdfFar, float3(0, 1, 0), 0, SurfaceUv.none());\n}\n";

    // The boxes of the shapes built in C++ come from the CPU.
    source += "\npublic Aabb mapBounds(uint shape, Pose pose) {\n    switch (shape) {\n";
    for (size_t i = 0; i < files.size(); ++i) {
        size_t shape = shapes.size() + i;
        source += std::format("    case {}: bindPose(pose); return {}.bounds(loadParams{}());\n", shape, files[i].type, shape);
    }
    source += "    }\n    return Aabb(float3(0.0), float3(0.0));\n}\n";
    return source;
}
