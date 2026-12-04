#include "seal/SlangShape.h"

#include "seal/Builtins.h"
#include "seal/Error.h"
#include "seal/Printer.h"

#include <algorithm>
#include <cctype>
#include <format>
#include <functional>
#include <map>
#include <optional>

namespace seal {

namespace {

// --- Names and kinds of nodes

std::string FieldName(const std::string& name) {
    std::string out = name;
    std::replace(out.begin(), out.end(), '-', '_');
    return out;
}

std::string TypeName(const std::string& shape) {
    std::string out = "Seal";
    bool upper = true;
    for (char c : shape) {
        if (c == '-' || c == '_') {
            upper = true;
            continue;
        }
        out += upper ? (char)std::toupper((unsigned char)c) : c;
        upper = false;
    }
    return out;
}

bool IsNode(const Form& f) { return f.IsList() && !FindNodes(f.Head()).empty(); }

// A defconst's value as part of a name: 0.5 is 0p5, -1 is m1, true is 1, [1 2] is 1_2.
std::string NamePart(const Form& value) {
    if (value.kind == FormKind::Bool) return value.number != 0.0 ? "1" : "0";
    if (value.IsVector()) {
        std::string out;
        for (size_t i = 0; i < value.items.size(); ++i) out += (i ? "_" : "") + NamePart(value.items[i]);
        return out;
    }
    std::string out;
    for (char c : PrintNumber(value.number)) out += c == '.' ? 'p' : c == '-' ? 'm' : c == '+' ? 'p' : c;
    return out;
}

// A shape or a profile: a built-in node, or an if that picks one.
bool IsGeometry(const Form& f) { return IsNode(f) || (f.Head() == "if" && f.items.size() == 4 && IsGeometry(f.items[2])); }

const NodeSpec& Spec(const Form& f) { return *FindNodes(f.Head())[0]; }

// A built-in node's parts: its arguments by position, its keyword arguments, and its shapes.
struct NodeArgs {
    std::vector<const Form*> args;
    std::map<std::string, const Form*> keywords;
    std::vector<const Form*> children;
};

NodeArgs Split(const Form& node) {
    NodeArgs out;
    for (size_t i = 1; i < node.items.size(); ++i) {
        const Form& f = node.items[i];
        if (f.IsKeyword()) {
            out.keywords[f.text] = &node.items[++i];
        } else if (IsGeometry(f)) {
            out.children.push_back(&f);
        } else {
            out.args.push_back(&f);
        }
    }
    return out;
}

// Whether a curve closes on itself, so that what is swept along it has no ends: a closed polyline, spline or bezier,
// a whole circle, or one of these moved. A join is taken as open.
bool Closed(const Form& curve) {
    const std::string& h = curve.Head();
    NodeArgs a = Split(curve);
    if (h == "polyline" || h == "spline" || h == "bezier") return a.args[0]->number != 0.0;
    if (h == "arc-curve")
        return a.args[1]->IsNumber() && a.args[2]->IsNumber() && std::abs(a.args[2]->number - a.args[1]->number) >= 360.0;
    if (h == "translate" || h == "rotate" || h == "scale" || h == "reverse") return Closed(*a.children[0]);
    return false;
}

bool IsProfile(const Form& f) {
    if (f.Head() == "if") return IsProfile(f.items[2]);
    const NodeSpec& spec = Spec(f);
    if (spec.category == Category::Profile) return true;
    if (spec.category == Category::Solid) return spec.makes == Type::Profile;
    if (spec.category == Category::Primitive || spec.category == Category::Curve) return false;
    NodeArgs a = Split(f);
    return !a.children.empty() && IsProfile(*a.children[0]);
}

class Generator;

// --- Code: statements written one after another into a function body, each naming its result.

class Code {
public:
    explicit Code(const Generator& g, int indent) : m_g(g), m_indent(indent) {}

    std::string text;

    std::string Name(const char* prefix) { return std::format("{}{}", prefix, m_next++); }
    void Line(const std::string& line) { text += std::string((size_t)m_indent * 4, ' ') + line + "\n"; }
    void Open(const std::string& line) {
        Line(line);
        ++m_indent;
    }
    void Close(const std::string& line = "}") {
        --m_indent;
        Line(line);
    }

    // The value of a shape or profile node at the point p, as the type value ("R" or "float"), painted with slot.
    std::string Shape(const Form& node, const std::string& p, const std::string& value, uint32_t slot);
    // The box that holds a node's surface, as an Aabb in the shape's space: a profile's in XY, with z 0.
    std::string Box(const Form& node);

private:
    const Generator& m_g;
    int m_indent;
    int m_next = 0;

    // A curve's segment, its points as Slang expressions in 3D, a 2D curve's at z = 0.
    struct Segment {
        enum class Kind { Line, Quadratic, Arc } kind = Kind::Line;
        std::string a, control, b;  // a line's ends, a quadratic's ends and control; an arc's center in a
        std::string r, from, to;    // an arc's radius, and where it starts and ends in degrees from +X
        std::string Start() const;
        std::string End() const;
    };
    // A curve as its segments, in order: its points written to variables first, then moved as the curve is.
    std::vector<Segment> Segments(const Form& curve);
    // The CurveHit of q against the segments, visited in order: its variable.
    std::string Hit(const std::vector<Segment>& segments, const std::string& q);
    // A pass over the segments to the point at a length along them, in a CurveAt.
    std::string At(const std::vector<Segment>& segments, const std::string& length);
    // The box that holds the segments.
    std::string SegmentsBox(const std::vector<Segment>& segments);
    // The segments of a fill or a stroke's curves; a fill's each closed by a straight line back to its start.
    std::vector<Segment> ConversionSegments(const Form& node);

    std::string Fold(const char* op, const std::vector<std::string>& values, const std::string& value, const std::string& k);
};

class Generator {
public:
    Generator(const Form& output, const std::string& source) : m_source(source) {
        if (output.Head() != "shape" || output.items.size() < 4 || output.items[1].kind != FormKind::String)
            throw Error(ErrorKind::Argument, output.at, "the output starts (shape name (params ...) body)", {}, PrintShort(output));
        m_name = output.items[1].text;
        for (const Form& p : output.items[2].items) {
            if (p.IsSymbol("params")) continue;
            Param param;
            if (p.IsSymbol()) {
                param.name = p.text;
                param.type = "Bone";
                param.bone = true;
            } else {
                param.name = p.items[0].text;
                const Form& d = p.items[1];
                if (d.kind == FormKind::Bool) {
                    param.type = "uint";
                    param.boolean = true;
                } else if (d.kind == FormKind::Int) {
                    param.type = "int";
                } else if (d.kind == FormKind::Vector) {
                    param.type = std::format("float{}", d.items.size());
                    param.dim = (int)d.items.size();
                } else {
                    param.type = "float";
                }
                std::vector<double> value;
                if (d.kind == FormKind::Vector)
                    for (const Form& c : d.items) value.push_back(c.number);
                else
                    value.push_back(d.number);
                m_defaults.push_back({FieldName(param.name), std::move(value)});
            }
            m_params[param.name] = param;
            m_order.push_back(param.name);
        }
        m_body = output.items[3];
        for (size_t i = 4; i < output.items.size(); ++i) {
            const Form& item = output.items[i];
            if (item.Head() == "proxy") m_proxy = item.items[1];
            if (item.Head() == "constants")
                for (size_t c = 1; c < item.items.size(); ++c)
                    m_variant += (m_variant.empty() ? "" : "_") + item.items[c].items[0].text + NamePart(item.items[c].items[1]);
        }
        CollectMaterials(m_body);
    }

    SlangShape Generate() {
        SlangShape shape;
        shape.variant = m_variant;
        shape.type = TypeName(m_name) + (m_variant.empty() ? "" : "_" + m_variant);
        shape.materials = m_materials;
        shape.fallback = PaintsFallback(m_body, false);
        shape.defaults = m_defaults;
        std::vector<Form> parts = Parts(m_body);
        shape.parts = parts.size() > 1 ? (uint32_t)parts.size() : 0;
        std::vector<Instances> units = shape.parts ? Group(parts) : std::vector<Instances>{};
        // What grouping wrote, to try the bodies, is not kept.

        std::string& s = shape.source;
        s += std::format("// Generated from {} by the SEAL compiler (seal/src/seal/SlangShape.cpp): edit that file.\n", m_source);
        s += "// Material slots:";
        for (size_t i = 0; i < m_materials.size(); ++i) s += std::format(" {} \"{}\"", i, m_materials[i]);
        s += shape.fallback ? ".\n" : " (0 unused).\n";
        s += "import sdf;\n\n";
        for (size_t u = 0; u < units.size(); ++u) {
            if (!units[u].columns) continue;
            s += std::format("// The numbers of {} parts alike, a row each.\nstatic const float {}[] = {{\n", units[u].parts.size(), TableName(shape.type, u));
            for (size_t r = 0; r < units[u].parts.size(); ++r) {
                s += "    ";
                for (size_t c = 0; c < units[u].columns; ++c) s += (c ? ", " : "") + Number(Form::Float(units[u].rows[r * units[u].columns + c]));
                s += ",\n";
            }
            // Read through a call, which a differentiable function takes as no_diff.
            s += std::format("}};\nfloat {0}At(uint i) {{ return {0}[i]; }}\n\n", TableName(shape.type, u));
        }
        std::string interfaces = shape.parts ? "IShapeParts" : "IShape";
        if (m_proxy) interfaces += ", IShadowShape";
        s += std::format("public struct {} : {} {{\n", shape.type, interfaces);
        s += "    public struct Params {\n";
        for (const std::string& name : m_order) s += std::format("        public {} {};\n", m_params.at(name).type, FieldName(name));
        s += "    }\n\n";
        if (shape.parts) s += std::format("    public static const uint kParts = {};\n\n", shape.parts);

        if (!shape.parts) {
            s += "    public static Aabb bounds(Params prm) {\n" + BoxBody(m_body, 2) + "    }\n\n";
            s += "    [Differentiable]\n    public static R eval<R : ISdfValue>(float3 p, Params prm) {\n" + EvalBody(m_body, "R", 2) + "    }\n";
        } else {
            // Each unit's parts are numbered on from the last's; a unit of instances is one case for them all.
            auto cases = [&](const std::function<std::string(const Form&, int)>& body) {
                std::string out;
                size_t first = 0;
                for (size_t u = 0; u < units.size(); ++u) {
                    const Instances& unit = units[u];
                    bool last = u + 1 == units.size();
                    m_rows = TableName(shape.type, u);
                    m_columns = unit.columns;
                    if (unit.parts.size() == 1) {
                        if (last) out += body(unit.body, 2);
                        else out += std::format("        if (part == {}) {{\n{}        }}\n", first, body(unit.body, 3));
                    } else {
                        int indent = last ? 2 : 3;
                        std::string row = std::string((size_t)indent * 4, ' ') + std::format("uint {} = part - {};\n", kRow, first);
                        if (last) out += row + body(unit.body, indent);
                        else out += std::format("        if (part < {}) {{\n{}{}        }}\n", first + unit.parts.size(), row, body(unit.body, indent));
                    }
                    first += unit.parts.size();
                }
                return out;
            };
            s += "    public static Aabb partBounds(uint part, Params prm) {\n";
            s += cases([&](const Form& f, int indent) { return BoxBody(f, indent); });
            s += "    }\n\n    [Differentiable]\n    public static R evalPart<R : ISdfValue>(uint part, float3 p, Params prm) {\n";
            s += cases([&](const Form& f, int indent) { return EvalBody(f, "R", indent); });
            s += "    }\n";
        }
        if (m_proxy) {
            s += "\n    public static Aabb shadowBounds(Params prm) {\n" + BoxBody(*m_proxy, 2) + "    }\n\n";
            s += "    public static float shadow(float3 p, Params prm) {\n" + EvalBody(*m_proxy, "float", 2) + "    }\n";
        }
        s += kHelpers;
        s += "}\n";
        return shape;
    }

    // --- Expressions: numbers, vectors and the run-time ones

    std::string Number(const Form& f) const {
        if (f.kind == FormKind::Int) return std::format("{}", (int64_t)f.number);
        std::string text = PrintNumber(f.number);
        if (text.find_first_of(".en") == std::string::npos) text += ".0";
        return text;
    }

    std::string Expr(const Form& f) const {
        switch (f.kind) {
            case FormKind::Int:
            case FormKind::Float: return Number(f);
            case FormKind::Bool: return f.number != 0.0 ? "true" : "false";
            case FormKind::Vector: {
                std::string out = std::format("float{}(", f.items.size());
                for (size_t i = 0; i < f.items.size(); ++i) out += (i ? ", " : "") + Expr(f.items[i]);
                return out + ")";
            }
            case FormKind::Symbol: {
                // A column of the table of the instances being written (Instances): the value in the part's row.
                if (f.text.starts_with('%'))
                    return NoDiff(std::format("{}At({} * {} + {})", m_rows, kRow, m_columns, f.text.substr(1)));
                auto it = m_params.find(f.text);
                if (it == m_params.end()) Fail(f, std::format("`{}` is not a parameter", f.text));
                std::string field = "prm." + FieldName(f.text);
                return it->second.boolean ? "(" + field + " != 0u)" : field;
            }
            case FormKind::List: return Call(f);
            default: Fail(f, "not a value");
        }
    }

    // A value's components: 1 for a number, 2 to 4 for a vector.
    int Dim(const Form& f) const {
        switch (f.kind) {
            case FormKind::Vector: return (int)f.items.size();
            case FormKind::Symbol: {
                auto it = m_params.find(f.text);
                return it == m_params.end() ? 1 : it->second.dim;
            }
            case FormKind::List: {
                const std::string& h = f.Head();
                if (h == "vec2" || h == "vec3" || h == "vec4") return h[3] - '0';
                if (h == "x" || h == "y" || h == "z" || h == "w" || h == "length" || h == "distance" || h == "dot") return 1;
                if (h == "cross" || h == "rest") return 3;
                if (h == "if") return Dim(f.items[2]);
                int d = 1;
                for (size_t i = 1; i < f.items.size(); ++i) d = std::max(d, Dim(f.items[i]));
                return d;
            }
            default: return 1;
        }
    }

    // Half of a size: folded for a constant.
    std::string Half(const Form& f) const {
        if (f.IsNumber()) return Number(Form::Float(f.number * 0.5));
        if (f.IsVector() && std::all_of(f.items.begin(), f.items.end(), [](const Form& c) { return c.IsNumber(); })) {
            Form half = f;
            for (Form& item : half.items) item = Form::Float(item.number * 0.5);
            return Expr(half);
        }
        return "(" + Expr(f) + ") * 0.5";
    }

    // A 2D vector of a profile's as a 3D one in its plane.
    std::string Flat(const Form& v) const { return std::format("float3({}, 0.0)", Expr(v)); }

    uint32_t Slot(const std::string& name) const {
        return (uint32_t)(std::find(m_materials.begin(), m_materials.end(), name) - m_materials.begin());
    }

    std::string Bone(const Form& f) const {
        if (!f.IsSymbol() || !m_params.contains(f.text) || !m_params.at(f.text).bone) Fail(f, "a bone parameter goes here");
        return "prm." + FieldName(f.text);
    }

    std::string NoDiff(const std::string& call) const { return m_differentiable ? "no_diff(" + call + ")" : call; }

    [[noreturn]] void Fail(const Form& f, const std::string& message) const {
        throw Error(ErrorKind::Argument, f.at, message, m_name, PrintShort(f));
    }

private:
    struct Param {
        std::string name;
        std::string type;
        int dim = 1;
        bool boolean = false;
        bool bone = false;
    };

    std::string m_source;
    std::string m_name;
    std::string m_variant;
    std::map<std::string, Param> m_params;
    std::vector<std::string> m_order;
    std::vector<std::pair<std::string, std::vector<double>>> m_defaults;
    Form m_body;
    std::optional<Form> m_proxy;
    std::vector<std::string> m_materials = {"default"};
    mutable bool m_differentiable = false;  // whether the function being written is
    mutable std::string m_rows;             // the table of the instances being written, and its columns per row
    mutable size_t m_columns = 0;

    static constexpr const char* kHelpers = R"slang(
    // Copies on a grid, counts along each axis centered on the origin; an axis with one copy or no spacing is left
    // alone.
    [Differentiable]
    static float3 repeatCentered(float3 p, no_diff float3 spacing, no_diff float3 counts) {
        bool3 on = bool3(spacing.x > 0.0 && counts.x > 1.0, spacing.y > 0.0 && counts.y > 1.0, spacing.z > 0.0 && counts.z > 1.0);
        float3 s = select(on, spacing, float3(1.0));
        float3 middle = (counts - 1.0) * 0.5;
        float3 cell = clamp(round(p / s + middle), 0.0, counts - 1.0);
        return select(on, p - s * (cell - middle), p);
    }

    // The turn of the motion of a point mirrored across the plane facing n: the reflection, on the far side.
    static float3x3 mirrorTurn(float d, float3 n) {
        float3x3 identity = float3x3(1, 0, 0, 0, 1, 0, 0, 0, 1);
        return d < 0.0 ? identity - 2.0 * float3x3(n.x * n, n.y * n, n.z * n) : identity;
    }

    // A part and its mirror image across the plane through the origin facing n, modeled on the side n points to.
    [Differentiable]
    static Frame mirrorAcross(float3 p, no_diff float3 n) {
        float d = dot(p, n);
        return Frame(p - 2.0 * min(d, 0.0) * n, no_diff(mirrorTurn(d, n)), 1.0);
    }

    // A part scaled by k per axis: the distance by the smallest, so it stays an underestimate.
    [Differentiable]
    static Frame scaledUneven(float3 p, no_diff float3 k) {
        return Frame(p / k, float3x3(1, 0, 0, 0, 1, 0, 0, 0, 1), min(k.x, min(k.y, k.z)));
    }

    // The box of a part on a bone, where the bone is now; at rest without a pose.
    static Aabb boneBox(Bone bone, Aabb box) {
        Pose pose = Pose.bound();
        if (!pose.posed()) return box;
        BoneMatrix m = pose.bone(bone.index);
        return box.turned(m.linear()).moved(m.translation());
    }

    // The box of a part in the box overlap of two.
    static Aabb overlap(Aabb a, Aabb b) { return Aabb(max(a.lo, b.lo), min(a.hi, b.hi)); }
)slang";

    // A run-time expression's call. Such values come from the parameters, never from the point, so their
    // derivative is zero: in a differentiable function each call is no_diff, which Slang needs for one it cannot
    // differentiate (smoothstep), and which it allows nowhere else.
    std::string Call(const Form& f) const {
        const std::string& h = f.Head();
        std::vector<std::string> a;
        for (size_t i = 1; i < f.items.size(); ++i) a.push_back(h == "rest" ? "" : Expr(f.items[i]));
        auto join = [&](const char* op) {
            std::string out = "(";
            for (size_t i = 0; i < a.size(); ++i) out += (i ? op : "") + a[i];
            return out + ")";
        };
        auto call = [&](const std::string& name) {
            std::string out = name + "(";
            for (size_t i = 0; i < a.size(); ++i) out += (i ? ", " : "") + a[i];
            return NoDiff(out + ")");
        };
        if (h == "+") return join(" + ");
        if (h == "-") return a.size() == 1 ? "(-" + a[0] + ")" : join(" - ");
        if (h == "*") return join(" * ");
        if (h == "/") return join(" / ");
        if (h == "mod") return std::format("({0} - {1} * {2})", a[0], a[1], NoDiff(std::format("floor({} / {})", a[0], a[1])));
        if (h == "<" || h == "<=" || h == ">" || h == ">=" || h == "!=") return join((" " + h + " ").c_str());
        if (h == "=") return join(" == ");
        if (h == "and") return join(" && ");
        if (h == "or") return join(" || ");
        if (h == "not") return "(!" + a[0] + ")";
        if (h == "fract") return call("frac");
        if (h == "min" || h == "max") {
            std::string out = a[0];
            for (size_t i = 1; i < a.size(); ++i) out = NoDiff(std::format("{}({}, {})", h, out, a[i]));
            return out;
        }
        if (h == "vec2" || h == "vec3" || h == "vec4") return call(std::format("float{}", h[3]));
        if (h == "x" || h == "y" || h == "z" || h == "w") return "(" + a[0] + ")." + h;
        if (h == "rest") return NoDiff(Bone(f.items[1]) + ".rest()");
        if (h == "if") return std::format("({} ? {} : {})", a[0], a[1], a[2]);
        return call(h);
    }

    // Whether a leaf is painted with the fallback: inside no materialize, or one that names it. A paint's region is
    // not painted.
    static bool PaintsFallback(const Form& f, bool painted) {
        if (f.Head() == "if") return PaintsFallback(f.items[2], painted) || PaintsFallback(f.items[3], painted);
        if (!IsNode(f)) return false;
        const std::string& h = f.Head();
        if (h == "materialize" || h == "paint") {
            if (f.items[1].text == "default") return true;
            if (h == "materialize") painted = true;
        }
        Category category = Spec(f).category;
        if (category == Category::Primitive || category == Category::Profile || category == Category::Solid) return !painted;
        NodeArgs a = Split(f);
        for (size_t i = h == "paint" ? 1 : 0; i < a.children.size(); ++i)
            if (PaintsFallback(*a.children[i], painted)) return true;
        return false;
    }

    void CollectMaterials(const Form& f) {
        if (!f.IsList()) return;
        const std::string& h = f.Head();
        if ((h == "materialize" || h == "paint") && f.items.size() > 1) {
            const std::string& name = f.items[1].text;
            if (std::find(m_materials.begin(), m_materials.end(), name) == m_materials.end()) m_materials.push_back(name);
        }
        for (const Form& item : f.items) CollectMaterials(item);
    }

    // The parts of a node: the arguments of each split, wherever only operations that take one thing and carry over to each part, unions
    // and splits are between it and the top; the node itself when it has no split.
    std::vector<Form> Parts(const Form& node) const {
        const std::string& h = node.Head();
        if (!IsNode(node)) return {node};
        NodeArgs a = Split(node);
        if (h == "split" || h == "union") {
            std::vector<Form> parts;
            bool split = h == "split";
            for (const Form* c : a.children) {
                std::vector<Form> inner = Parts(*c);
                if (inner.size() > 1) split = true;
                parts.insert(parts.end(), inner.begin(), inner.end());
            }
            if (!split) return {node};
            return parts;
        }
        // An operation that takes one thing and maps each point on its own, or paints, carries over to each part;
        // skin does not (the shell of a union is not the union of the shells).
        if (!Spec(node).single || h == "skin" || a.children.size() != 1) return {node};
        std::vector<Form> inner = Parts(*a.children[0]);
        if (inner.size() == 1) return {node};
        std::vector<Form> parts;
        for (const Form& part : inner) {
            Form wrapped = node;
            wrapped.items.back() = part;
            parts.push_back(std::move(wrapped));
        }
        return parts;
    }

    std::string BoxBody(const Form& node, int indent) const {
        m_differentiable = false;
        Code code(*this, indent);
        std::string box = code.Box(node);
        code.Line("return " + box + ";");
        return code.text;
    }

    std::string EvalBody(const Form& node, const std::string& value, int indent) const {
        // eval<R> is; the shadow shape's float is not.
        m_differentiable = value == "R";
        Code code(*this, indent);
        std::string result = code.Shape(node, "p", value, 0);
        code.Line("return " + result + ";");
        return code.text;
    }

    // --- Instances: parts alike but for their numbers, written once
    //
    // A tree's twigs are as many parts, each the same nodes with its own numbers: where its branch puts it, how far
    // it turns. Parts alike but for their numbers share one body, each number that differs between them a column of a
    // table with a row per part, which the body reads by the part's row; the engine still culls each part by its own
    // box. A number whose value decides what is written stays as it is and keeps parts apart: an int, a 0 or a 1 (an
    // option left off, a :paint of 1, a corner left sharp), and the arguments of mirror and arc-curve, which the
    // generator reads.

    static constexpr const char* kRow = "row";

    struct Instances {
        std::vector<Form> parts;
        Form body;           // the first part, each column's number a symbol %c
        size_t columns = 0;
        std::vector<double> rows;  // the columns' values, row by row
    };

    static std::string TableName(const std::string& type, size_t unit) { return std::format("k{}Rows{}", type, unit); }

    // Whether the numbers an item of node holds are read by the generator, and so stay as they are.
    static bool Exact(const Form& node, const Form& item) {
        return (node.Head() == "mirror" || node.Head() == "arc-curve") && !IsGeometry(item);
    }

    // A text equal for parts alike but for the numbers that may differ.
    static void Key(const Form& f, bool exact, std::string& out) {
        switch (f.kind) {
            case FormKind::Float:
                if (exact) out += PrintNumber(f.number);
                else out += f.number == 0.0 ? "#0" : f.number == 1.0 ? "#1" : "#";
                break;
            case FormKind::Int: out += std::format("{}i", (int64_t)f.number); break;
            case FormKind::Bool: out += f.number != 0.0 ? "true" : "false"; break;
            case FormKind::String: out += "\"" + f.text + "\""; break;
            case FormKind::Keyword: out += ":" + f.text; break;
            case FormKind::Symbol: out += f.text; break;
            case FormKind::List:
            case FormKind::Vector:
                out += f.IsList() ? "(" : "[";
                for (const Form& item : f.items) {
                    Key(item, exact || Exact(f, item), out);
                    out += " ";
                }
                out += f.IsList() ? ")" : "]";
                break;
        }
    }

    // The floats of a part that may differ from another's, in order.
    static void Numbers(Form& f, bool exact, std::vector<Form*>& out) {
        if (f.kind == FormKind::Float && !exact && f.number != 0.0 && f.number != 1.0) out.push_back(&f);
        if (f.IsList() || f.IsVector())
            for (Form& item : f.items) Numbers(item, exact || Exact(f, item), out);
    }

    // The parts in units: each part alone, or with those alike, in the order of each unit's first part.
    std::vector<Instances> Group(const std::vector<Form>& parts) const {
        std::vector<Instances> units;
        std::map<std::string, size_t> byKey;
        for (const Form& part : parts) {
            std::string key;
            Key(part, false, key);
            auto [it, added] = byKey.try_emplace(key, units.size());
            if (added) units.emplace_back();
            units[it->second].parts.push_back(part);
        }
        for (Instances& unit : units) {
            unit.body = unit.parts[0];
            if (unit.parts.size() == 1) continue;
            // Each part written alone first, so that what it would warn of or fail on is found as before.
            for (const Form& part : unit.parts) {
                BoxBody(part, 0);
                EvalBody(part, "R", 0);
            }
            std::vector<std::vector<Form*>> numbers(unit.parts.size());
            for (size_t i = 0; i < unit.parts.size(); ++i) Numbers(unit.parts[i], false, numbers[i]);
            std::vector<Form*> template_;
            Numbers(unit.body, false, template_);
            for (size_t n = 0; n < template_.size(); ++n) {
                bool same = true;
                for (size_t i = 1; i < unit.parts.size(); ++i) same = same && numbers[i][n]->number == numbers[0][n]->number;
                if (same) continue;
                for (size_t i = 0; i < unit.parts.size(); ++i) unit.rows.push_back(numbers[i][n]->number);
                *template_[n] = Form::Symbol(std::format("%{}", unit.columns++), template_[n]->at);
            }
            // rows went column by column: turned to row by row.
            std::vector<double> rows(unit.rows.size());
            for (size_t c = 0; c < unit.columns; ++c)
                for (size_t r = 0; r < unit.parts.size(); ++r) rows[r * unit.columns + c] = unit.rows[c * unit.parts.size() + r];
            unit.rows = std::move(rows);
        }
        // A body the generator cannot write with its numbers in a table (an arc-curve turned by a number from one)
        // leaves its parts each alone.
        std::vector<Instances> out;
        for (Instances& unit : units) {
            bool shared = unit.parts.size() == 1;
            if (!shared) {
                m_columns = unit.columns;
                try {
                    BoxBody(unit.body, 0);
                    EvalBody(unit.body, "R", 0);
                    shared = true;
                } catch (const Error&) {
                }
            }
            if (shared) {
                out.push_back(std::move(unit));
                continue;
            }
            for (Form& part : unit.parts) out.push_back(Instances{{part}, part});
        }
        return out;
    }

    friend class Code;
};

// --- Values

std::string Code::Fold(const char* op, const std::vector<std::string>& values, const std::string& value, const std::string& k) {
    std::string acc = values[0];
    for (size_t i = 1; i < values.size(); ++i) {
        std::string next = Name("v");
        Line(std::format("{} {} = {}.{}({}, {}{});", value, next, value, op, acc, values[i], k.empty() ? "" : ", " + k));
        acc = next;
    }
    return acc;
}

std::string Code::Shape(const Form& node, const std::string& p, const std::string& value, uint32_t slot) {
    const Generator& g = m_g;
    if (node.Head() == "if") {
        std::string result = Name("v");
        Line(std::format("{} {};", value, result));
        Open(std::format("if ({}) {{", g.Expr(node.items[1])));
        Line(std::format("{} = {};", result, Shape(node.items[2], p, value, slot)));
        Close("} else {");
        ++m_indent;
        Line(std::format("{} = {};", result, Shape(node.items[3], p, value, slot)));
        Close();
        return result;
    }
    const std::string& h = node.Head();
    const NodeSpec& spec = Spec(node);
    NodeArgs a = Split(node);
    auto arg = [&](size_t i) { return g.Expr(*a.args[i]); };
    auto option = [&](const char* name) { return g.Expr(*a.keywords.at(name)); };
    std::string s = std::format("{}u", slot);
    std::string R = value;
    auto leaf = [&](const std::string& call) {
        std::string v = Name("v");
        Line(std::format("{} {} = {};", R, v, call));
        return v;
    };
    // An option given, and not the constant 0: a :chamfer calls the library's chamfer forms in place of :round.
    auto given = [&](const char* name) {
        auto it = a.keywords.find(name);
        return it != a.keywords.end() && !(it->second->IsNumber() && it->second->number == 0.0);
    };
    bool chamfered = given("chamfer");
    bool fromTo = a.keywords.contains("from");
    std::string from = fromTo ? option("from") : "", to = fromTo ? option("to") : "";

    // Primitives: the library's function forms take half sizes.
    if (h == "sphere") return leaf(std::format("sdfSphere<{}>({}, {}, {})", R, p, arg(0), s));
    if (h == "box" && chamfered) return leaf(std::format("sdfChamferBox<{}>({}, {}, {}, {})", R, p, g.Half(*a.args[0]), option("chamfer"), s));
    if (h == "box") return leaf(std::format("sdfBox<{}>({}, {}, {}, {})", R, p, g.Half(*a.args[0]), option("round"), s));
    if (h == "ellipsoid") return leaf(std::format("sdfEllipsoid<{}>({}, {}, {})", R, p, arg(0), s));
    if (h == "capsule") {
        if (fromTo) return leaf(std::format("sdfCapsule<{}>({}, {}, {}, {}, {})", R, p, from, to, arg(0), s));
        return leaf(std::format("sdfCapsule<{}>({}, {}, max({} - {}, 0.0), {})", R, p, arg(0), g.Half(*a.args[1]), arg(0), s));
    }
    if (h == "cylinder" && chamfered) {
        if (fromTo) return leaf(std::format("sdfChamferCylinder<{}>({}, {}, {}, {}, {}, {})", R, p, from, to, arg(0), option("chamfer"), s));
        return leaf(std::format("sdfChamferCylinder<{}>({}, {}, {}, {}, {})", R, p, arg(0), g.Half(*a.args[1]), option("chamfer"), s));
    }
    if (h == "cylinder") {
        if (fromTo) return leaf(std::format("sdfCylinder<{}>({}, {}, {}, {}, {}, {})", R, p, from, to, arg(0), option("round"), s));
        return leaf(std::format("sdfCylinder<{}>({}, {}, {}, {}, {})", R, p, arg(0), g.Half(*a.args[1]), option("round"), s));
    }
    if (h == "cone") {
        if (fromTo) return leaf(std::format("sdfCone<{}>({}, {}, {}, {}, {}, {})", R, p, from, to, arg(0), arg(1), s));
        return leaf(std::format("sdfCone<{}>({}, {}, {}, {}, {})", R, p, g.Half(*a.args[2]), arg(0), arg(1), s));
    }
    if (h == "round-cone") {
        if (fromTo) return leaf(std::format("sdfRoundCone<{}>({}, {}, {}, {}, {}, {})", R, p, from, to, arg(0), arg(1), s));
        return leaf(std::format("sdfRoundCone<{}>({}, {}, {}, {}, {})", R, p, arg(0), arg(1), g.Half(*a.args[2]), s));
    }
    if (h == "torus") return leaf(std::format("sdfTorus<{}>({}, {}, {}, {})", R, p, arg(0), g.Half(*a.args[1]), s));
    if (h == "hex-prism") return leaf(std::format("sdfHexPrism<{}>({}, {}, {}, {})", R, p, g.Half(*a.args[0]), g.Half(*a.args[1]), s));
    if (h == "pyramid") return leaf(std::format("sdfPyramid<{}>({}, {}, {}, {})", R, p, g.Half(*a.args[0]), g.Half(*a.args[1]), s));
    if (h == "octahedron") return leaf(std::format("sdfOctahedron<{}>({}, {}, {})", R, p, arg(0), s));
    if (h == "capped-torus")
        return leaf(std::format("sdfCappedTorus<{}>({}, {}, {}, {}, {})", R, p, arg(0), g.Half(*a.args[1]), g.Half(*a.args[2]), s));
    if (h == "tube") return leaf(std::format("sdfTube<{}>({}, {}, {}, {}, {})", R, p, arg(0), g.Half(*a.args[1]), g.Half(*a.args[2]), s));
    if (h == "bowl") return leaf(std::format("sdfBowl<{}>({}, {}, {}, {}, {})", R, p, arg(0), arg(1), g.Half(*a.args[2]), s));
    if (h == "helix")
        return leaf(std::format("sdfHelix<{}>({}, {}, {}, {}, {}, {})", R, p, arg(0), arg(1), g.Half(*a.args[2]), g.Half(*a.args[3]), s));
    if (h == "wire") {
        std::string q = Name("q");
        Line(std::format("float3 {} = {};", q, p));
        std::string hit = Hit(Segments(*a.children[0]), q);
        return leaf(std::format("sdfWire<{}>({}, {}, {}, {} * {}, {})", R, q, hit, arg(0), arg(0), arg(1), s));
    }
    if (h == "beam" && chamfered)
        return leaf(std::format("sdfChamferBeam<{}>({}, {}, {}, {}, {}, {})", R, p, arg(0), arg(1), g.Half(*a.args[2]), option("chamfer"), s));
    if (h == "beam") return leaf(std::format("sdfBeam<{}>({}, {}, {}, {}, {}, {})", R, p, arg(0), arg(1), g.Half(*a.args[2]), option("round"), s));
    if (h == "half-space") return leaf(std::format("sdfPlane<{}>({}, {}, {}, {})", R, p, arg(0), option("offset"), s));

    // Profiles
    if (h == "circle") return leaf(std::format("sdfCircle<{}>({}, {}, {})", R, p, arg(0), s));
    if (h == "rectangle" && chamfered)
        return leaf(std::format("sdfChamferRectangle<{}>({}, {}, {}, {})", R, p, g.Half(*a.args[0]), option("chamfer"), s));
    if (h == "rectangle") return leaf(std::format("sdfRectangle<{}>({}, {}, {}, {})", R, p, g.Half(*a.args[0]), option("round"), s));
    if (h == "triangle") return leaf(std::format("sdfTriangle<{}>({}, {}, {}, {}, {})", R, p, arg(0), arg(1), arg(2), s));
    if (h == "trapezoid")
        return leaf(std::format("sdfIsoscelesTrapezoid<{}>({}, {}, {}, {}, {})", R, p, g.Half(*a.args[0]), g.Half(*a.args[1]),
                                g.Half(*a.args[2]), s));
    if (h == "regular-polygon") return leaf(std::format("sdfRegularPolygon<{}>({}, {}, uint({}), {})", R, p, arg(0), arg(1), s));
    if (h == "ellipse") return leaf(std::format("sdfEllipse<{}>({}, {}, {})", R, p, arg(0), s));
    if (h == "star") return leaf(std::format("sdfStar<{}>({}, {}, {}, uint({}), {})", R, p, arg(0), arg(1), arg(2), s));
    if (h == "stairs") return leaf(std::format("sdfStairs<{}>({}, {}, float({}), {})", R, p, arg(0), arg(1), s));
    if (h == "fill" || h == "stroke") {
        std::string q = Name("q");
        Line(std::format("float3 {} = float3(({}).xy, 0.0);", q, p));
        std::string hit = Hit(ConversionSegments(node), q);
        if (h == "fill") return leaf(std::format("sdfFill<{}>({}, {}, {})", R, q, hit, s));
        return leaf(std::format("sdfStroke<{}>({}, {}, {}, {} * {}, {})", R, q, hit, g.Half(*a.args[0]), g.Half(*a.args[0]), arg(1), s));
    }
    if (h == "squircle") return leaf(std::format("sdfSquircle<{}>({}, {}, {}, {})", R, p, g.Half(*a.args[0]), arg(1), s));
    if (h == "lens") return leaf(std::format("sdfLens<{}>({}, {}, {}, {})", R, p, g.Half(*a.args[0]), g.Half(*a.args[1]), s));
    if (h == "egg") return leaf(std::format("sdfEgg<{}>({}, {}, {}, {})", R, p, arg(0), arg(1), s));
    if (h == "pie") return leaf(std::format("sdfPie<{}>({}, {}, {}, {})", R, p, arg(0), arg(1), s));
    if (h == "polygon") {
        std::string corners = Name("corners");
        std::string list;
        for (size_t i = 0; i < a.args.size(); ++i) list += (i ? ", " : "") + arg(i);
        Line(std::format("float2 {}[{}] = {{ {} }};", corners, a.args.size(), list));
        return leaf(std::format("sdfPolygon<{}, {}>({}, {}, {})", R, a.args.size(), p, corners, s));
    }

    // Solids from profiles
    if (h == "extrude" || h == "revolve") {
        std::string f = Name(h == "extrude" ? "e" : "f");
        std::string edges = given("round") || chamfered ? std::format(", {}, {}", option("round"), option("chamfer")) : "";
        Line(h == "extrude" ? std::format("Extrusion {} = extruded({}, {}{});", f, p, g.Half(*a.args[0]), edges)
                            : std::format("Frame {} = revolved({}, {});", f, p, arg(0)));
        return leaf(std::format("{}.apply({})", f, Shape(*a.children[0], f + ".p", value, slot)));
    }

    // Profiles at point, placed at the fractions at (evenly when it is empty) and blended at fraction f: each
    // neighbouring two morphed between their places. The last place's interval is written first, so the first's wins
    // below it.
    auto blended = [&](const Form& atList, const std::vector<const Form*>& profileForms, const std::string& point, const std::string& f) {
        size_t n = profileForms.size();
        std::vector<std::string> profiles, at;
        for (size_t i = 0; i < n; ++i) {
            profiles.push_back(Shape(*profileForms[i], point, value, slot));
            if (n > 1) at.push_back(atList.items.empty() ? g.Expr(Form::Float((double)i / (double)(n - 1))) : g.Expr(atList.items[i]));
        }
        std::string v = Name("v");
        Line(std::format("{} {} = {};", R, v, profiles.back()));
        for (size_t i = n - 1; i >= 1; --i)
            Line(std::format("if ({0} < {1}) {2} = morph<{3}>({4}, {5}, saturate(({0} - {6}) / max({1} - {6}, 1e-6)));", f, at[i], v, R,
                             profiles[i - 1], profiles[i], at[i - 1]));
        return v;
    };
    // A loft's profiles placed along Z, z the fraction of the length from the start, then extruded.
    if (h == "loft") {
        std::string e = Name("e"), z = Name("z");
        Line(std::format("Extrusion {} = extruded({}, {});", e, p, g.Half(*a.args[0])));
        Line(std::format("float {} = saturate((({}).z + {}) / ({}));", z, p, g.Half(*a.args[0]), arg(0)));
        return leaf(std::format("{}.apply({})", e, blended(*a.args[1], a.children, e + ".p", z)));
    }
    // A sweep's profiles in the frame at the curve's nearest point, blended by how far along the curve it is.
    if (h == "sweep") {
        std::string q = Name("q"), s = Name("s");
        Line(std::format("float3 {} = {};", q, p));
        std::string hit = Hit(Segments(*a.children[0]), q);
        Line(std::format("Sweep {} = swept({}, {}, {}, {}, {}, {});", s, q, hit, arg(0), arg(1), arg(2), Closed(*a.children[0]) ? "true" : "false"));
        std::vector<const Form*> profiles(a.children.begin() + 1, a.children.end());
        return leaf(std::format("{}.apply({})", s, blended(*a.args[3], profiles, s + ".p", hit + ".fraction()")));
    }

    // Operations
    auto children = [&](uint32_t paint) {
        std::vector<std::string> values;
        for (const Form* c : a.children) values.push_back(Shape(*c, p, value, paint));
        return values;
    };
    if (h == "union" || h == "split") return Fold("opUnion", children(slot), R, "");
    // :paint, unless it is 1, the materials' share of the blend.
    auto blend = [&] {
        const Form& paint = *a.keywords.at("paint");
        return paint.IsNumber() && paint.number == 1.0 ? arg(0) : arg(0) + ", " + g.Expr(paint);
    };
    if (h == "smooth-union") return Fold("opSmoothUnion", children(slot), R, blend());
    if (h == "intersect") return Fold("opIntersect", children(slot), R, "");
    if (h == "smooth-intersect") return Fold("opSmoothIntersect", children(slot), R, blend());
    if (h == "subtract") return Fold("opSubtract", children(slot), R, "");
    if (h == "smooth-subtract") return Fold("opSmoothSubtract", children(slot), R, arg(0));
    // The library's other operations are functions of the two values.
    auto call = [&](const char* function, std::vector<std::string> values, const std::string& k) {
        std::string acc = values[0];
        for (size_t i = 1; i < values.size(); ++i)
            acc = leaf(std::format("{}<{}>({}, {}{})", function, R, acc, values[i], k.empty() ? "" : ", " + k));
        return acc;
    };
    if (h == "chamfer-union") return call("chamferUnion", children(slot), arg(0));
    if (h == "chamfer-intersect") return call("chamferIntersect", children(slot), arg(0));
    if (h == "chamfer-subtract") return call("chamferSubtract", children(slot), arg(0));
    if (h == "xor") return call("exclusiveUnion", children(slot), "");
    if (h == "morph") return call("morph", children(slot), arg(0));
    if (h == "paint") {
        std::string shape = Shape(*a.children[1], p, value, slot);
        std::string region = Shape(*a.children[0], p, "float", 0);
        std::string v = Name("v");
        Line(std::format("{} {} = {} < 0.0 ? {}.withSlot({}u) : {};", R, v, region, shape, g.Slot(a.args[0]->text), shape));
        return v;
    }

    // Copies along a curve: the nearest copy's place found from the sample's nearest point, then the copy's frame.
    if (h == "repeat-along") {
        std::string q = Name("q");
        Line(std::format("float3 {} = {};", q, p));
        std::vector<Segment> segments = Segments(*a.children[0]);
        std::string hit = Hit(segments, q);
        std::string at = At(segments, std::format("nearestCopy({}, float({}), {})", hit, arg(0), Closed(*a.children[0]) ? "true" : "false"));
        std::string f = Name("f");
        Line(std::format("Frame {} = onCurve({}, {}, {});", f, q, at, arg(1)));
        return leaf(std::format("{}.apply({})", f, Shape(*a.children[1], f + ".p", value, slot)));
    }

    // The operations that take one thing.
    if (!spec.single) g.Fail(node, std::format("no Slang for `{}`", h));
    const Form& child = *a.children[0];
    bool profile = IsProfile(child);
    if (h == "materialize") return Shape(child, p, value, g.Slot(a.args[0]->text));
    auto moved = [&](const std::string& expression) {
        std::string q = Name("p");
        Line(std::format("float3 {} = {};", q, expression));
        return Shape(child, q, value, slot);
    };
    auto framed = [&](const char* type, const std::string& expression) {
        std::string f = Name("f");
        Line(std::format("{} {} = {};", type, f, expression));
        return leaf(std::format("{}.apply({})", f, Shape(child, f + ".p", value, slot)));
    };
    if (h == "translate") return moved(std::format("{} - {}", p, profile ? g.Flat(*a.args[0]) : arg(0)));
    // :align: moved so that the anchor's point of the child's own box is at the origin.
    if (h == "align") {
        std::string b = Box(child);
        return moved(std::format("{0} + ({1}.lo + {1}.hi) * 0.5 + {2} * ({1}.hi - {1}.lo) * 0.5", p, b, profile ? g.Flat(*a.args[0]) : arg(0)));
    }
    if (h == "rotate") {
        if (profile) return framed("Frame", std::format("rotatedZ({}, {})", p, arg(0)));
        return framed("Frame", std::format("rotated({}, {}, {})", p, arg(0), arg(1)));
    }
    if (h == "scale") {
        int dim = g.Dim(*a.args[0]);
        if (dim == 1) return framed("Frame", std::format("scaled({}, {})", p, arg(0)));
        std::string k = profile ? std::format("float3({}, 1.0)", arg(0)) : arg(0);
        return framed("Frame", std::format("scaledUneven({}, {})", p, k));
    }
    if (h == "mirror") {
        // One fold per normal, outermost first; the values unfold innermost first.
        std::vector<std::string> frames;
        std::string q = p;
        for (const Form* n : a.args) {
            std::string f = Name("f");
            Line(std::format("Frame {} = mirrorAcross({}, {});", f, q, profile ? g.Flat(*n) : g.Expr(*n)));
            frames.push_back(f);
            q = f + ".p";
        }
        std::string v = Shape(child, q, value, slot);
        for (auto it = frames.rbegin(); it != frames.rend(); ++it) v = leaf(std::format("{}.apply({})", *it, v));
        return v;
    }
    if (h == "repeat" || h == "scatter") {
        // A translate just inside, by more than half a cell along a repeated axis, moves each copy out of the cell it is
        // measured in: the copies come out broken. Moving the copies all together is a translate outside.
        // The translate is found through what keeps shapes where they are: all of a union's or a material's parts,
        // the shape a paint or a subtract starts from, and an intersection only when every part of it is moved.
        const Form& spacing = *a.args[0];
        const Form& counts = *a.args[1];
        std::function<const Form*(const Form&, size_t, double)> movedOut = [&](const Form& f, size_t axis, double half) -> const Form* {
            const std::string& head = f.Head();
            if (head == "if" || head.empty()) return nullptr;
            NodeArgs parts = Split(f);
            if (head == "translate") {
                const Form& offset = *parts.args[0];
                if (!offset.IsVector() || axis >= offset.items.size() || !offset.items[axis].IsNumber()) return nullptr;
                return std::abs(offset.items[axis].number) > half ? &f : nullptr;
            }
            if (head == "materialize" || head == "union" || head == "smooth-union" || head == "chamfer-union" ||
                head == "split" || head == "xor") {
                for (const Form* c : parts.children)
                    if (const Form* found = movedOut(*c, axis, half)) return found;
                return nullptr;
            }
            if (head == "paint") return movedOut(*parts.children[1], axis, half);
            if (head == "subtract" || head == "smooth-subtract" || head == "chamfer-subtract") return movedOut(*parts.children[0], axis, half);
            if (head == "intersect" || head == "smooth-intersect" || head == "chamfer-intersect") {
                const Form* first = nullptr;
                for (const Form* c : parts.children) {
                    const Form* found = movedOut(*c, axis, half);
                    if (!found) return nullptr;
                    if (!first) first = found;
                }
                return first;
            }
            return nullptr;
        };
        if (spacing.IsVector() && counts.IsVector())
            for (size_t i = 0; i < 3 && i < spacing.items.size() && i < counts.items.size(); ++i) {
                const Form& s = spacing.items[i];
                const Form& n = counts.items[i];
                if (!s.IsNumber() || !n.IsNumber() || n.number <= 1.0) continue;
                for (const Form* c : a.children)
                    if (const Form* t = movedOut(*c, i, s.number * 0.5))
                        g.Fail(*t, std::format("this translate moves every copy of the {} {:g} along {}, out of its own "
                                               "cell, {:g} wide: put the translate outside the {} to move them all",
                                               h, Split(*t).args[0]->items[i].number, "XYZ"[i], s.number, h));
            }
    }
    if (h == "repeat") return moved(std::format("repeatCentered({}, {}, {})", p, arg(0), arg(1)));
    if (h == "repeat-polar") {
        bool mirror = a.keywords.at("mirror")->number != 0.0;
        return framed("Frame", std::format("{}({}, {})", mirror ? "repeatedPolarMirrored" : "repeatedPolar", p, arg(0)));
    }
    if (h == "scatter")
        return framed("Frame", std::format("scattered({}, {}, {}, {}, {}, float({}))", p, arg(0), arg(1), arg(2), arg(3), option("seed")));
    if (h == "elongate") return moved(std::format("elongated({}, {})", p, g.Half(*a.args[0])));
    if (h == "shear") return framed("Frame", std::format("sheared({}, {})", p, arg(0)));
    if (h == "taper") {
        // The factor that keeps the distance an underestimate comes from how far the part reaches from the Y axis.
        std::string box = Box(child);
        std::string reach = std::format("length(max(abs({0}.lo.xz), abs({0}.hi.xz)))", box);
        std::string factor = std::format("taperFactor({}, {}, {}, {})", arg(0), arg(1), g.Half(*a.args[2]), reach);
        return framed("Frame", std::format("tapered({}, {}, {}, {}, {})", p, arg(0), arg(1), g.Half(*a.args[2]), g.NoDiff(factor)));
    }
    if (h == "twist" || h == "bend") {
        // The factor that keeps the distance an underestimate comes from how far the part reaches: from the Y axis for
        // a twist, from the origin for a bend.
        std::string box = Box(child);
        std::string reach = h == "twist" ? std::format("length(max(abs({0}.lo.xz), abs({0}.hi.xz)))", box)
                                         : std::format("length(max(abs({0}.lo), abs({0}.hi)))", box);
        std::string factor = std::format("{}Factor({}, {})", h == "twist" ? "twist" : "bend", arg(0), reach);
        return framed("Frame", std::format("{}({}, {}, {})", h == "twist" ? "twisted" : "bent", p, arg(0), g.NoDiff(factor)));
    }
    if (h == "inflate") return leaf(std::format("rounded({}, {})", Shape(child, p, value, slot), arg(0)));
    if (h == "shrink") return leaf(std::format("rounded({}, -({}))", Shape(child, p, value, slot), arg(0)));
    if (h == "skin") return leaf(std::format("skinned({}, {}, {}.0)", Shape(child, p, value, slot), g.Half(*a.args[0]), arg(1)));
    if (h == "displace") return leaf(std::format("displaced({}, {}, {}, {})", Shape(child, p, value, slot), p, arg(0), arg(1)));
    if (h == "noise")
        return leaf(std::format("withNoise3({0}, {1}, {2}, {3}, {4}, noise3Factor({2}, {3}, {4}))", Shape(child, p, value, slot), p, arg(0),
                                arg(1), arg(2)));
    if (h == "on-bone") {
        std::string b = Name("b");
        Line(std::format("BonePoint {} = bonePoint({}, {});", b, g.Bone(*a.args[0]), p));
        return leaf(std::format("{}.apply({})", b, Shape(child, b + ".p", value, slot)));
    }
    g.Fail(node, std::format("no Slang for `{}`", h));
}

// --- Boxes

// --- Curves

std::string Code::Segment::Start() const {
    if (kind != Kind::Arc) return a;
    return std::format("({} + {} * float3(cos(radians({})), sin(radians({})), 0.0))", a, r, from, from);
}

std::string Code::Segment::End() const {
    if (kind != Kind::Arc) return b;
    return std::format("({} + {} * float3(cos(radians({})), sin(radians({})), 0.0))", a, r, to, to);
}

std::vector<Code::Segment> Code::Segments(const Form& curve) {
    const Generator& g = m_g;
    const std::string& h = curve.Head();
    NodeArgs a = Split(curve);
    std::vector<Segment> out;
    auto line = [&](const std::string& x, const std::string& y) {
        Segment s;
        s.a = x;
        s.b = y;
        out.push_back(s);
    };
    auto quadratic = [&](const std::string& x, const std::string& control, const std::string& y) {
        Segment s;
        s.kind = Segment::Kind::Quadratic;
        s.a = x;
        s.control = control;
        s.b = y;
        out.push_back(s);
    };
    auto variable = [&](const std::string& expression) {
        std::string v = Name("c");
        Line(std::format("float3 {} = {};", v, expression));
        return v;
    };
    // Each segment's points through f: how a curve's segments are moved.
    auto mapped = [&](std::vector<Segment> segments, const std::function<std::string(const std::string&)>& f) {
        for (Segment& s : segments) {
            s.a = f(s.a);
            if (s.kind == Segment::Kind::Quadratic) s.control = f(s.control);
            if (s.kind != Segment::Kind::Arc) s.b = f(s.b);
        }
        return segments;
    };
    auto hasArc = [](const std::vector<Segment>& segments) {
        return std::any_of(segments.begin(), segments.end(), [](const Segment& s) { return s.kind == Segment::Kind::Arc; });
    };

    if (h == "polyline" || h == "spline" || h == "bezier") {
        bool closed = a.args[0]->number != 0.0;
        size_t first = h == "polyline" ? 2 : 1;
        std::vector<std::string> points;
        for (size_t i = first; i < a.args.size(); ++i)
            points.push_back(variable(g.Dim(*a.args[i]) == 2 ? g.Flat(*a.args[i]) : g.Expr(*a.args[i])));
        size_t n = points.size();
        auto at = [&](size_t i) { return points[i % n]; };
        if (h == "polyline") {
            // Each corner cut back by its rounding along both its segments and bent round by way of the corner; a
            // corner rounded by the constant 0 stays sharp. :round is one for all, or a list with one per point.
            const Form& round = *a.args[1];
            struct Corner {
                bool sharp;
                std::string in, out;
            };
            auto corner = [&](size_t k) {
                const Form& r = round.IsVector() ? round.items[k] : round;
                if (r.IsNumber() && r.number == 0.0) return Corner{true, at(k), at(k)};
                std::string radius = g.Expr(r);
                return Corner{false, variable(std::format("cornerIn({}, {}, {})", at(k + n - 1), at(k), radius)),
                              variable(std::format("cornerOut({}, {}, {})", at(k), at(k + 1), radius))};
            };
            if (!closed) {
                std::string from = at(0);
                for (size_t k = 1; k + 1 < n; ++k) {
                    Corner c = corner(k);
                    line(from, c.in);
                    if (!c.sharp) quadratic(c.in, at(k), c.out);
                    from = c.out;
                }
                line(from, at(n - 1));
                return out;
            }
            std::vector<Corner> corners;
            for (size_t k = 0; k < n; ++k) corners.push_back(corner(k));
            for (size_t k = 0; k < n; ++k) {
                if (!corners[k].sharp) quadratic(corners[k].in, at(k), corners[k].out);
                line(corners[k].out, corners[(k + 1) % n].in);
            }
            return out;
        }
        if (h == "bezier") {
            if (closed) {
                for (size_t i = 0; i + 1 < n; i += 2) quadratic(at(i), at(i + 1), at(i + 2));
            } else {
                for (size_t i = 0; i + 2 < n; i += 2) quadratic(at(i), at(i + 1), at(i + 2));
            }
            return out;
        }
        // A quadratic B-spline: from the midpoint between each two points to the next, by way of the point between;
        // open, it starts and ends on its first and last points.
        auto middle = [&](size_t i, size_t j) { return variable(std::format("0.5 * ({} + {})", at(i), at(j))); };
        if (closed) {
            std::vector<std::string> mids;
            for (size_t i = 0; i < n; ++i) mids.push_back(middle(i, i + 1));
            for (size_t i = 0; i < n; ++i) quadratic(mids[(i + n - 1) % n], at(i), mids[i]);
            return out;
        }
        for (size_t i = 1; i + 1 < n; ++i)
            quadratic(i == 1 ? at(0) : middle(i - 1, i), at(i), i + 2 == n ? at(n - 1) : middle(i, i + 1));
        return out;
    }
    if (h == "arc-curve") {
        Segment s;
        s.kind = Segment::Kind::Arc;
        s.a = "float3(0.0)";
        s.r = g.Expr(*a.args[0]);
        s.from = g.Expr(*a.args[1]);
        s.to = g.Expr(*a.args[2]);
        out.push_back(s);
        return out;
    }
    if (h == "join") {
        for (const Form* c : a.children) {
            std::vector<Segment> next = Segments(*c);
            if (next.empty()) continue;
            // A gap between the end so far and the next start is bridged by a straight segment.
            if (!out.empty() && out.back().End() != next.front().Start()) line(out.back().End(), next.front().Start());
            out.insert(out.end(), next.begin(), next.end());
        }
        return out;
    }
    if (h == "reverse") {
        out = Segments(*a.children[0]);
        std::reverse(out.begin(), out.end());
        for (Segment& s : out) {
            std::swap(s.a, s.b);
            if (s.kind == Segment::Kind::Arc) {
                std::swap(s.a, s.b);  // an arc keeps its center
                std::swap(s.from, s.to);
            }
        }
        return out;
    }
    if (h == "translate") {
        std::string offset = variable(g.Dim(*a.args[0]) == 2 ? g.Flat(*a.args[0]) : g.Expr(*a.args[0]));
        return mapped(Segments(*a.children[0]), [&](const std::string& x) { return std::format("({} + {})", x, offset); });
    }
    if (h == "rotate") {
        bool flat = a.args.size() == 1;
        std::string axis = flat ? "float3(0.0, 0.0, 1.0)" : g.Expr(*a.args[0]);
        std::string degrees = g.Expr(*a.args[flat ? 0 : 1]);
        std::vector<Segment> inner = Segments(*a.children[0]);
        // An arc stays in the XY plane: it turns about Z only, its angles with it.
        double turnZ = 1.0;
        if (hasArc(inner) && !flat) {
            const Form& v = *a.args[0];
            bool alongZ = v.IsVector() && v.items.size() == 3 && v.items[0].IsNumber() && v.items[1].IsNumber() && v.items[2].IsNumber() &&
                          v.items[0].number == 0.0 && v.items[1].number == 0.0 && v.items[2].number != 0.0;
            if (!alongZ) g.Fail(curve, "an arc-curve turns only about Z, in its plane");
            turnZ = v.items[2].number > 0.0 ? 1.0 : -1.0;
        }
        std::string m = Name("m");
        Line(std::format("float3x3 {} = rotationAbout({}, {});", m, axis, degrees));
        inner = mapped(inner, [&](const std::string& x) { return std::format("mul({}, {})", m, x); });
        for (Segment& s : inner)
            if (s.kind == Segment::Kind::Arc) {
                s.from = std::format("({} + {} * {})", s.from, turnZ, degrees);
                s.to = std::format("({} + {} * {})", s.to, turnZ, degrees);
            }
        return inner;
    }
    if (h == "scale") {
        std::vector<Segment> inner = Segments(*a.children[0]);
        int dim = g.Dim(*a.args[0]);
        std::string k = dim == 1 ? g.Expr(*a.args[0]) : dim == 2 ? std::format("float3({}, 1.0)", g.Expr(*a.args[0])) : g.Expr(*a.args[0]);
        if (dim != 1 && hasArc(inner)) g.Fail(curve, "an arc-curve scales only evenly");
        inner = mapped(inner, [&](const std::string& x) { return std::format("({} * {})", x, k); });
        for (Segment& s : inner)
            if (s.kind == Segment::Kind::Arc) s.r = std::format("({} * {})", s.r, k);
        return inner;
    }
    if (h == "if") g.Fail(curve, "a curve chosen at run time: pick between profiles or shapes made of them instead");
    g.Fail(curve, std::format("no curve for `{}`", h));
    return out;
}

std::string Code::At(const std::vector<Segment>& segments, const std::string& length) {
    std::string c = Name("at");
    Line(std::format("CurveAt {} = CurveAt.at({});", c, length));
    for (const Segment& s : segments) {
        switch (s.kind) {
            case Segment::Kind::Line: Line(std::format("{0} = no_diff(curveLineAt({0}, {1}, {2}));", c, s.a, s.b)); break;
            case Segment::Kind::Quadratic: Line(std::format("{0} = no_diff(curveQuadraticAt({0}, {1}, {2}, {3}));", c, s.a, s.control, s.b)); break;
            case Segment::Kind::Arc: Line(std::format("{0} = no_diff(curveArcAt({0}, {1}, {2}, {3}, {4}));", c, s.a, s.r, s.from, s.to)); break;
        }
    }
    return c;
}

std::string Code::Hit(const std::vector<Segment>& segments, const std::string& q) {
    std::string h = Name("h");
    Line(std::format("CurveHit {} = CurveHit.start();", h));
    for (const Segment& s : segments) {
        switch (s.kind) {
            case Segment::Kind::Line: Line(std::format("{0} = no_diff(curveLine({0}, {1}, {2}, {3}));", h, q, s.a, s.b)); break;
            case Segment::Kind::Quadratic:
                Line(std::format("{0} = no_diff(curveQuadratic({0}, {1}, {2}, {3}, {4}));", h, q, s.a, s.control, s.b));
                break;
            case Segment::Kind::Arc:
                Line(std::format("{0} = no_diff(curveArc({0}, {1}, {2}, {3}, {4}, {5}));", h, q, s.a, s.r, s.from, s.to));
                break;
        }
    }
    return h;
}

std::string Code::SegmentsBox(const std::vector<Segment>& segments) {
    std::string expression;
    for (const Segment& s : segments) {
        std::string one;
        switch (s.kind) {
            case Segment::Kind::Line: one = std::format("Aabb.around({}, {}, 0.0)", s.a, s.b); break;
            case Segment::Kind::Quadratic:
                one = std::format("Aabb.around({}, {}, 0.0).join(Aabb.around({}, {}, 0.0))", s.a, s.b, s.control, s.control);
                break;
            case Segment::Kind::Arc: one = std::format("Aabb.centered({}, float3({}, {}, 0.0))", s.a, s.r, s.r); break;
        }
        expression = expression.empty() ? one : std::format("{}.join({})", expression, one);
    }
    std::string b = Name("b");
    Line(std::format("Aabb {} = {};", b, expression));
    return b;
}

std::vector<Code::Segment> Code::ConversionSegments(const Form& node) {
    NodeArgs a = Split(node);
    std::vector<Segment> out;
    for (const Form* c : a.children) {
        std::vector<Segment> one = Segments(*c);
        if (node.Head() == "fill" && !one.empty()) {
            Segment close;
            close.a = one.back().End();
            close.b = one.front().Start();
            one.push_back(close);
        }
        out.insert(out.end(), one.begin(), one.end());
    }
    return out;
}

std::string Code::Box(const Form& node) {
    const Generator& g = m_g;
    auto box = [&](const std::string& expression) {
        std::string b = Name("b");
        Line(std::format("Aabb {} = {};", b, expression));
        return b;
    };
    if (node.Head() == "if") {
        std::string yes = Box(node.items[2]), no = Box(node.items[3]);
        return box(std::format("{} ? {} : {}", g.Expr(node.items[1]), yes, no));
    }
    const std::string& h = node.Head();
    NodeArgs a = Split(node);
    auto arg = [&](size_t i) { return g.Expr(*a.args[i]); };
    auto option = [&](const char* name) { return g.Expr(*a.keywords.at(name)); };
    auto centered = [&](const std::string& half) { return box(std::format("Aabb.centered(float3(0.0), {})", half)); };
    if (a.keywords.contains("from")) {
        // A primitive between two points: the segment, grown by its widest radius.
        std::string r = h == "cone" || h == "round-cone" ? std::format("max({}, {})", arg(0), arg(1)) : arg(0);
        return box(std::format("Aabb.around({}, {}, {})", option("from"), option("to"), r));
    }

    // Primitives
    if (h == "sphere") return centered(std::format("float3({})", arg(0)));
    if (h == "box") return centered(g.Half(*a.args[0]));
    if (h == "ellipsoid") return centered(arg(0));
    if (h == "capsule") return centered(std::format("float3({0}, max({1}, {0}), {0})", arg(0), g.Half(*a.args[1])));
    if (h == "cylinder") return centered(std::format("float3({0}, {1}, {0})", arg(0), g.Half(*a.args[1])));
    if (h == "cone") return centered(std::format("float3(max({0}, {1}), {2}, max({0}, {1}))", arg(0), arg(1), g.Half(*a.args[2])));
    // Its balls' centers at -half and +half the height: each end reaches as far as its own ball.
    if (h == "round-cone")
        return box(std::format("Aabb(float3(-max({0}, {1}), -{2} - {0}, -max({0}, {1})), float3(max({0}, {1}), {2} + {1}, max({0}, {1})))", arg(0),
                               arg(1), g.Half(*a.args[2])));
    if (h == "torus") return centered(std::format("float3({0} + {1}, {1}, {0} + {1})", arg(0), g.Half(*a.args[1])));
    if (h == "hex-prism") return centered(std::format("float3({0} * 1.15470054, {1}, {0})", g.Half(*a.args[0]), g.Half(*a.args[1])));
    if (h == "pyramid") return centered(std::format("float3({0}, {1}, {0})", g.Half(*a.args[0]), g.Half(*a.args[1])));
    if (h == "octahedron") return centered(std::format("float3({})", arg(0)));
    if (h == "capped-torus") return centered(std::format("float3({0} + {1}, {1}, {0} + {1})", arg(0), g.Half(*a.args[1])));
    if (h == "tube") return centered(std::format("float3({0} + {1}, {2}, {0} + {1})", arg(0), g.Half(*a.args[1]), g.Half(*a.args[2])));
    if (h == "bowl") {
        std::string r = std::format("({} + {})", arg(0), g.Half(*a.args[2]));
        return box(std::format("Aabb(float3(-{0}), float3({0}, min({1} + {2}, {0}), {0}))", r, arg(1), g.Half(*a.args[2])));
    }
    if (h == "helix") return centered(std::format("float3({0} + {2}, {1}, {0} + {2})", arg(0), g.Half(*a.args[2]), g.Half(*a.args[3])));
    if (h == "wire") {
        std::string r = std::format("({} * max(1.0, {}))", arg(0), arg(1));
        return box(std::format("{}.grown(float3({}))", SegmentsBox(Segments(*a.children[0])), r));
    }
    if (h == "beam") return box(std::format("Aabb.around({}, {}, length({}))", arg(0), arg(1), g.Half(*a.args[2])));
    // Infinite: a box as far as any shape goes, which an intersect or subtract cuts back.
    if (h == "half-space") return centered("float3(1e5)");

    // Profiles, in XY
    auto flat = [&](const std::string& halfXY) { return centered(std::format("float3({}, 0.0)", halfXY)); };
    if (h == "circle") return flat(std::format("float2({})", arg(0)));
    if (h == "rectangle") return flat(g.Half(*a.args[0]));
    if (h == "trapezoid") return flat(std::format("float2(max({}, {}), {})", g.Half(*a.args[0]), g.Half(*a.args[1]), g.Half(*a.args[2])));
    if (h == "regular-polygon" || h == "star" || h == "pie") return flat(std::format("float2({})", arg(0)));
    if (h == "ellipse") return flat(arg(0));
    if (h == "stairs") return box(std::format("Aabb(float3(0.0), float3({0} * float({1}), 0.0))", arg(0), arg(1)));
    if (h == "squircle") return flat(g.Half(*a.args[0]));
    if (h == "lens") return flat(std::format("float2({}, {})", g.Half(*a.args[0]), g.Half(*a.args[1])));
    if (h == "egg")
        return box(std::format("Aabb(float3(-{0}, -{0}, 0.0), float3({0}, 1.7320508 * ({0} - {1}) + {1}, 0.0))", arg(0), arg(1)));
    if (h == "fill") return SegmentsBox(ConversionSegments(node));
    if (h == "stroke") {
        std::string half = std::format("({} * max(1.0, {}))", g.Half(*a.args[0]), arg(1));
        return box(std::format("{}.grown(float3({}, {}, 0.0))", SegmentsBox(ConversionSegments(node)), half, half));
    }
    if (h == "triangle" || h == "polygon") {
        std::string lo = std::format("float3({}, 0.0)", arg(0)), hi = lo;
        for (size_t i = 1; i < a.args.size(); ++i) {
            lo = std::format("min({}, float3({}, 0.0))", lo, arg(i));
            hi = std::format("max({}, float3({}, 0.0))", hi, arg(i));
        }
        return box(std::format("Aabb({}, {})", lo, hi));
    }

    // Solids from profiles
    if (h == "extrude") {
        std::string b = Box(*a.children[0]);
        return box(std::format("Aabb(float3({0}.lo.xy, -{1}), float3({0}.hi.xy, {1}))", b, g.Half(*a.args[0])));
    }
    // A sweep stays within its largest profile's reach, at its largest scale, of its curve.
    if (h == "sweep") {
        std::string reach = Name("r");
        Line(std::format("float {} = 0.0;", reach));
        for (size_t i = 1; i < a.children.size(); ++i) {
            std::string b = Box(*a.children[i]);
            Line(std::format("{0} = max({0}, length(max(abs({1}.lo.xy), abs({1}.hi.xy))));", reach, b));
        }
        return box(std::format("{}.grown(float3({} * max({}.x, {}.y)))", SegmentsBox(Segments(*a.children[0])), reach, arg(2), arg(2)));
    }
    if (h == "loft") {
        std::vector<std::string> boxes;
        for (const Form* c : a.children) boxes.push_back(Box(*c));
        std::string b = boxes[0];
        for (size_t i = 1; i < boxes.size(); ++i) b = box(std::format("{}.join({})", b, boxes[i]));
        return box(std::format("Aabb(float3({0}.lo.xy, -{1}), float3({0}.hi.xy, {1}))", b, g.Half(*a.args[0])));
    }
    if (h == "revolve") {
        std::string b = Box(*a.children[0]);
        std::string r = Name("r");
        Line(std::format("float {} = max(abs({}.lo.x + {}), abs({}.hi.x + {}));", r, b, arg(0), b, arg(0)));
        return box(std::format("Aabb(float3(-{0}, {1}.lo.y, -{0}), float3({0}, {1}.hi.y, {0}))", r, b));
    }

    // Operations
    auto children = [&] {
        std::vector<std::string> boxes;
        for (const Form* c : a.children) boxes.push_back(Box(*c));
        return boxes;
    };
    auto join = [&](const std::vector<std::string>& boxes) {
        std::string acc = boxes[0];
        for (size_t i = 1; i < boxes.size(); ++i) acc = box(std::format("{}.join({})", acc, boxes[i]));
        return acc;
    };
    if (h == "union" || h == "split") return join(children());
    if (h == "smooth-union") return box(std::format("{}.grown(float3({} * 0.25))", join(children()), arg(0)));
    if (h == "intersect" || h == "smooth-intersect") {
        std::vector<std::string> boxes = children();
        std::string acc = boxes[0];
        for (size_t i = 1; i < boxes.size(); ++i) acc = box(std::format("overlap({}, {})", acc, boxes[i]));
        return acc;
    }
    if (h == "subtract" || h == "smooth-subtract" || h == "chamfer-subtract") return Box(*a.children[0]);
    // The chamfer fills only where both parts are nearer than its size, so within half of it of either one's box.
    if (h == "chamfer-union") return box(std::format("{}.grown(float3({} * 0.5))", join(children()), arg(0)));
    if (h == "chamfer-intersect") {
        std::vector<std::string> boxes = children();
        std::string acc = boxes[0];
        for (size_t i = 1; i < boxes.size(); ++i) acc = box(std::format("overlap({}, {})", acc, boxes[i]));
        return acc;
    }
    // The steps fill only where both parts are nearer than its size.
    if (h == "xor" || h == "morph") return join(children());
    if (h == "paint") return Box(*a.children[1]);
    // Every copy along the curve stays within the copy's reach from its origin.
    if (h == "repeat-along") {
        std::string b = Box(*a.children[1]);
        return box(std::format("{}.grown(float3(length(max(abs({}.lo), abs({}.hi)))))", SegmentsBox(Segments(*a.children[0])), b, b));
    }

    // The operations that take one thing.
    const Form& child = *a.children[0];
    bool profile = IsProfile(child);
    std::string b = Box(child);
    if (h == "materialize") return b;
    if (h == "translate") return box(std::format("{}.moved({})", b, profile ? g.Flat(*a.args[0]) : arg(0)));
    if (h == "align")
        return box(std::format("{0}.moved(-(({0}.lo + {0}.hi) * 0.5 + {1} * ({0}.hi - {0}.lo) * 0.5))", b, profile ? g.Flat(*a.args[0]) : arg(0)));
    if (h == "rotate") {
        if (profile) return box(std::format("{}.turned(rotationAbout(float3(0.0, 0.0, 1.0), {}))", b, arg(0)));
        return box(std::format("{}.turned(rotationAbout({}, {}))", b, arg(0), arg(1)));
    }
    if (h == "scale") {
        if (g.Dim(*a.args[0]) == 1) return box(std::format("{}.scaled({})", b, arg(0)));
        std::string k = profile ? std::format("float3({}, 1.0)", arg(0)) : arg(0);
        return box(std::format("Aabb(min({0}.lo * {1}, {0}.hi * {1}), max({0}.lo * {1}, {0}.hi * {1}))", b, k));
    }
    if (h == "mirror") {
        for (const Form* n : a.args) {
            // Across an axis' plane, the box and its mirror image; across any other, the box at any rotation.
            int axis = -1, nonzero = 0;
            if (n->IsVector())
                for (size_t i = 0; i < n->items.size(); ++i)
                    if (n->items[i].number != 0.0) {
                        axis = (int)i;
                        ++nonzero;
                    }
            if (nonzero == 1) b = box(std::format("{}.mirrored({}, {}, {})", b, axis == 0, axis == 1, axis == 2));
            else b = box(b + ".anyRotation()");
        }
        return b;
    }
    if (h == "repeat") return box(std::format("{}.grown({} * ({} - 1.0) * 0.5)", b, arg(0), arg(1)));
    if (h == "repeat-polar" || h == "twist") return box(b + ".aroundY()");
    // Any copy may be turned about Y and moved by up to the jitter, in any of the cells.
    if (h == "scatter")
        return box(std::format("{}.aroundY().grown({} + {} * ({} - 1.0) * 0.5)", b, arg(2), arg(0), arg(1)));
    if (h == "bend") return box(b + ".anyRotation()");
    if (h == "elongate") return box(std::format("{}.grown({})", b, g.Half(*a.args[0])));
    if (h == "shear") {
        // The box's top and bottom each slide by the slope times their height.
        std::string lo = std::format("min({0}.lo.y * {1}, {0}.hi.y * {1})", b, arg(0));
        std::string hi = std::format("max({0}.lo.y * {1}, {0}.hi.y * {1})", b, arg(0));
        return box(std::format("Aabb({0}.lo + float3({1}.x, 0.0, {1}.y), {0}.hi + float3({2}.x, 0.0, {2}.y))", b, lo, hi));
    }
    if (h == "taper") {
        std::string k = std::format("max({}, {})", arg(0), arg(1));
        return box(std::format("Aabb(float3({0}.lo.x * {1}, {0}.lo.y, {0}.lo.z * {1}), float3({0}.hi.x * {1}, {0}.hi.y, {0}.hi.z * {1}))", b, k));
    }
    if (h == "inflate") return box(std::format("{}.grown(float3({}))", b, arg(0)));
    if (h == "shrink") return b;
    // Outside the surface by half the thickness per side past -1.
    if (h == "skin") return box(std::format("{}.grown(float3({} * {}.0))", b, g.Half(*a.args[0]), a.args[1]->number + 1.0));
    if (h == "displace" || h == "noise") return box(std::format("{}.grown(float3(abs({})))", b, arg(0)));
    if (h == "on-bone") return box(std::format("boneBox({}, {})", g.Bone(*a.args[0]), b));
    g.Fail(node, std::format("no bounds for `{}`", h));
}

}  // namespace

SlangShape GenerateSlang(const Form& output, const std::string& source) { return Generator(output, source).Generate(); }

}  // namespace seal
