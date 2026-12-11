#include "slime/SlangShape.h"

#include "slime/Builtins.h"
#include "slime/Error.h"
#include "slime/Printer.h"

#include <algorithm>
#include <cctype>
#include <format>
#include <functional>
#include <map>
#include <optional>

namespace slime {

namespace {

// --- Names and kinds of nodes

std::string FieldName(const std::string& name) {
    std::string out = name;
    std::replace(out.begin(), out.end(), '-', '_');
    return out;
}

std::string TypeName(const std::string& shape) {
    std::string out = "Slime";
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

// The volumes the displaces in f read, by name ('-' as '_'), each once, in the order f first names them.
void CollectVolumes(const Form& f, std::vector<std::string>& volumes) {
    if (!f.IsList()) return;
    if (f.Head() == "displace" && f.items.size() > 1 && f.items[1].kind == FormKind::String) {
        std::string name = FieldName(f.items[1].text);
        if (std::find(volumes.begin(), volumes.end(), name) == volumes.end()) volumes.push_back(name);
    }
    for (const Form& item : f.items) CollectVolumes(item, volumes);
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

// The most parts a shape comes in: past it, neighbouring parts, in the order the output lists them, share one.
constexpr size_t kMaxParts = 32;

// The parts of a shape: the shapes its unions join, found through every union, and every materialize, translate,
// rotate and scale over one, which each part then takes for its own. A part is the first node down that is none of
// these, or whose shapes come to one part; what blends, carves, folds or paints by region across its shapes stays
// one part with them.
void CollectParts(const Form& node, std::vector<Form>& parts) {
    const std::string& h = node.Head();
    bool unites = h == "union";
    bool distributes = h == "materialize" || h == "translate" || h == "rotate" || h == "scale";
    if (unites || distributes) {
        std::vector<Form> inner;
        for (const Form* child : Split(node).children) CollectParts(*child, inner);
        if (unites || inner.size() > 1) {
            for (Form& part : inner) {
                if (unites) {
                    parts.push_back(std::move(part));
                    continue;
                }
                Form wrapped = Form::List({}, node.at);
                for (const Form& item : node.items)
                    if (!IsGeometry(item)) wrapped.items.push_back(item);
                wrapped.items.push_back(std::move(part));
                parts.push_back(std::move(wrapped));
            }
            return;
        }
    }
    parts.push_back(node);
}

// The parts of a shape's body, at most kMaxParts: past it, runs of neighbouring parts joined, as evenly as they go.
std::vector<Form> Parts(const Form& body) {
    std::vector<Form> parts;
    CollectParts(body, parts);
    if (parts.size() <= kMaxParts) return parts;
    std::vector<Form> joined;
    for (size_t group = 0; group < kMaxParts; ++group) {
        size_t from = group * parts.size() / kMaxParts, to = (group + 1) * parts.size() / kMaxParts;
        if (to - from == 1) {
            joined.push_back(std::move(parts[from]));
            continue;
        }
        Form u = Form::List({Form::Symbol("union", parts[from].at)}, parts[from].at);
        for (size_t i = from; i < to; ++i) u.items.push_back(std::move(parts[i]));
        joined.push_back(std::move(u));
    }
    return joined;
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

    // An expression, half of a size, a 2D vector in 3D: as the generator writes them.
    std::string E(const Form& f);
    std::string H(const Form& f);
    std::string F(const Form& v);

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
    // output is a shape's, (shape name (params ...) body), or a material file's, (material name (params ...) {...}).
    Generator(const Form& output, const std::string& source) : m_source(source) {
        const std::string& head = output.Head();
        if ((head != "shape" && head != "material") || output.items.size() != 4 || output.items[1].kind != FormKind::String)
            throw Error(ErrorKind::Argument, output.at, "the output is (shape name (params ...) body) or (material name (params ...) {...})", {},
                        PrintShort(output));
        m_name = output.items[1].text;
        for (const Form& p : output.items[2].items) {
            if (p.IsSymbol("params")) continue;
            Param param;
            if (p.IsSymbol()) {
                Fail(p, "a parameter without a default: the main shape's parameters each have one");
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
        if (head == "shape") CollectMaterials(m_body);
    }

    // A material file's: its values, {:key value ...}, each a number, a vector, or a texture's path, as the evaluator
    // checked them; or, in a procedural one, an expression of the parameters and the surface point, which becomes the
    // code of its module.
    SlangMaterial GenerateMaterial() {
        const Form& map = m_body;
        SlangMaterial d;
        d.name = m_name;
        d.defaults = m_defaults;
        for (const std::string& name : m_order) d.types.emplace_back(FieldName(name), m_params.at(name).type);
        auto constant = [](const Form& v) {
            return v.IsNumber() || v.kind == FormKind::String ||
                   (v.IsVector() && std::all_of(v.items.begin(), v.items.end(), [](const Form& c) { return c.IsNumber(); }));
        };
        for (size_t k = 0; k + 1 < map.items.size(); k += 2) d.procedural = d.procedural || !constant(map.items[k + 1]);
        if (!d.procedural) {
            for (size_t k = 0; k + 1 < map.items.size(); k += 2) d.values.push_back({map.items[k].text, map.items[k + 1]});
            return d;
        }
        // The code that sets each value of SurfaceValues the material gives; the others keep none's. :height is a function
        // of its own, which bends the normal by its slope along the surface (SurfaceInput.bumped).
        m_surface = &d;
        Code code(*this, 2);
        std::string height;
        for (size_t k = 0; k + 1 < map.items.size(); k += 2) {
            const std::string& key = map.items[k].text;
            const Form& value = map.items[k + 1];
            if (key == "alpha") {
                d.values.push_back({key, value});
                continue;
            }
            if (key == "height") {
                Code heightCode(*this, 2);
                std::string h = Expr(value, &heightCode);
                height = heightCode.text + "        return " + h + ";\n";
                continue;
            }
            if (key != "color" && key != "roughness" && key != "metallic" && key != "emission")
                Fail(value, std::format("a procedural material has no :{}", key));
            code.Line(std::format("v.{} = {};", key, Expr(value, &code)));
        }
        m_surface = nullptr;
        std::string& s = d.source;
        s += std::format("// Generated from {} by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.\n", m_source);
        s += "import sdf;\n\npublic struct MaterialSurface {\n    public struct Params {\n";
        for (const std::string& name : m_order) s += std::format("        public {} {};\n", m_params.at(name).type, FieldName(name));
        s += "    }\n";
        // Its volumes are in its list of textures after its textures.
        if (!d.volumes.empty()) s += std::format("\n    static const uint kVolumeBase = {};\n", d.textures.size());
        std::string bump;
        if (!height.empty()) {
            s += "\n    static float height(SurfaceInput s, Params prm) {\n" + height + "    }\n";
            bump = "        v.normal = s.bumped(v.normal, height(s, prm), height(s.along(0u), prm), height(s.along(1u), prm));\n";
        }
        s += m_helpers;
        s += "\n    public static SurfaceValues surface(SurfaceInput s, Params prm) {\n        SurfaceValues v = SurfaceValues.none(s);\n" +
             code.text + bump + "        return v;\n    }\n}\n";
        return d;
    }

    SlangShape Generate() {
        SlangShape shape;
        shape.type = TypeName(m_name);
        shape.materials = m_materials;
        shape.fallback = PaintsFallback(m_body, false);
        shape.defaults = m_defaults;
        for (const std::string& name : m_order) shape.types.emplace_back(FieldName(name), m_params.at(name).type);

        std::string& s = shape.source;
        s += std::format("// Generated from {} by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.\n", m_source);
        s += "// Material slots:";
        for (size_t i = 0; i < m_materials.size(); ++i) s += std::format(" {} \"{}\"", i, m_materials[i]);
        s += shape.fallback ? ".\n" : " (0 unused).\n";
        s += "import sdf;\n\n";
        // A shape whose unions join several parts comes in them (IShapeParts): the renderer culls each by its own box.
        std::vector<Form> parts = Parts(m_body);
        shape.parts = parts.size() > 1 ? (uint32_t)parts.size() : 0;
        s += std::format("public struct {} : {} {{\n", shape.type, shape.parts ? "IShapeParts" : "IShape");
        // The volumes the displaces read: fields after the parameters, which C++ binds by name, as it binds a Bone.
        CollectVolumes(m_body, shape.volumes);
        std::string params = "    public struct Params {\n";
        for (const std::string& name : m_order) params += std::format("        public {} {};\n", m_params.at(name).type, FieldName(name));
        for (const std::string& name : shape.volumes) params += std::format("        public Volume volume_{};\n", name);
        params += "    }\n\n";
        s += params;
        // Each part on its own, which the renderer compiles apart: the text depends on the part and the Params alone,
        // so that a part an edit leaves alone keeps its code.
        for (const Form& part : parts)
            shape.partSources.push_back("import sdf;\n\npublic struct PartShape {\n" + params + "    public static Aabb bounds(Params prm) {\n" +
                                        BoxBody(part, 2) + "    }\n\n    [Differentiable]\n    public static R eval<R : ISdfValue>(float3 p, Params prm) {\n" +
                                        EvalBody(part, "R", 2) + "    }\n" + kHelpers + "}\n");
        if (!shape.parts) {
            s += "    public static Aabb bounds(Params prm) {\n" + BoxBody(m_body, 2) + "    }\n\n";
            s += "    [Differentiable]\n    public static R eval<R : ISdfValue>(float3 p, Params prm) {\n" + EvalBody(m_body, "R", 2) + "    }\n";
        } else {
            s += std::format("    public static const uint kParts = {};\n\n", parts.size());
            s += "    public static Aabb partBounds(uint part, Params prm) {\n" + PartwiseBody(parts, [&](const Form& f, int indent) { return BoxBody(f, indent); }) + "    }\n\n";
            s += "    [Differentiable]\n    public static R evalPart<R : ISdfValue>(uint part, float3 p, Params prm) {\n" +
                 PartwiseBody(parts, [&](const Form& f, int indent) { return EvalBody(f, "R", indent); }) + "    }\n";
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

    // An expression, in the function code writes.
    std::string Expr(const Form& f, Code* code) const {
        switch (f.kind) {
            case FormKind::Int:
            case FormKind::Float: return Number(f);
            case FormKind::Bool: return f.number != 0.0 ? "true" : "false";
            case FormKind::Vector: {
                std::string out = std::format("float{}(", f.items.size());
                for (size_t i = 0; i < f.items.size(); ++i) out += (i ? ", " : "") + Expr(f.items[i], code);
                return out + ")";
            }
            case FormKind::Symbol: {
                auto it = m_params.find(f.text);
                if (it == m_params.end()) Fail(f, std::format("`{}` is not a parameter", f.text));
                std::string field = "prm." + FieldName(f.text);
                return it->second.boolean ? "(" + field + " != 0u)" : field;
            }
            case FormKind::List: return Call(f, code);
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
                if (h == "cross") return 3;
                if (h == "surface-texture" || h == "surface-position" || h == "surface-normal" || h == "surface-cells" ||
                    h == "surface-warp")
                    return 3;
                if (h == "surface-blur" || h == "surface-grow") return Dim(f.items[3]);
                if (h.starts_with("surface-")) return 1;
                if (h == "if") return Dim(f.items[2]);
                int d = 1;
                for (size_t i = 1; i < f.items.size(); ++i) d = std::max(d, Dim(f.items[i]));
                return d;
            }
            default: return 1;
        }
    }

    // Half of a size: folded for a constant.
    std::string Half(const Form& f, Code* code) const {
        if (f.IsNumber()) return Number(Form::Float(f.number * 0.5));
        if (f.IsVector() && std::all_of(f.items.begin(), f.items.end(), [](const Form& c) { return c.IsNumber(); })) {
            Form half = f;
            for (Form& item : half.items) item = Form::Float(item.number * 0.5);
            return Expr(half, code);
        }
        return "(" + Expr(f, code) + ") * 0.5";
    }

    // A 2D vector of a profile's as a 3D one in its plane.
    std::string Flat(const Form& v, Code* code) const { return std::format("float3({}, 0.0)", Expr(v, code)); }

    uint32_t Slot(const std::string& name) const {
        return (uint32_t)(std::find(m_materials.begin(), m_materials.end(), name) - m_materials.begin());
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
    };

    std::string m_source;
    std::string m_name;
    std::map<std::string, Param> m_params;
    std::vector<std::string> m_order;
    std::vector<std::pair<std::string, std::vector<double>>> m_defaults;
    Form m_body;
    std::vector<std::string> m_materials = {"default"};
    mutable bool m_differentiable = false;  // whether the function being written is
    // The procedural material whose code is being written, which its textures, cavity and edge are noted in, and the
    // functions its blur and grow call, which read a value again around the point.
    mutable SlangMaterial* m_surface = nullptr;
    mutable std::string m_helpers;
    mutable int m_helperCount = 0;  // the blur and grow functions written so far, which number the next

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

    // The box of a part in the box overlap of two.
    static Aabb overlap(Aabb a, Aabb b) { return Aabb(max(a.lo, b.lo), min(a.hi, b.hi)); }
)slang";

    // A run-time expression's call. It comes from the parameters alone, so it has a zero derivative: in a
    // differentiable function each call is no_diff, which Slang needs for one it cannot differentiate (smoothstep).
    std::string Call(const Form& f, Code* code) const {
        const std::string& h = f.Head();
        if (h.starts_with("surface-")) return SurfaceCall(f, code);
        std::vector<std::string> a;
        for (size_t i = 1; i < f.items.size(); ++i) a.push_back(Expr(f.items[i], code));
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
        if (h == "mod") {
            // modulo (slang/sdf/core.slang), on vectors of the result's size, a number among them spread.
            int n = Dim(f);
            std::string type = n == 1 ? "float" : std::format("float{}", n);
            return NoDiff(std::format("modulo({0}({1}), {0}({2}))", type, a[0], a[1]));
        }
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
        if (h == "if") return std::format("({} ? {} : {})", a[0], a[1], a[2]);
        return call(h);
    }

    // A value of the surface point, in a procedural material's code, where s is its SurfaceInput.
    std::string SurfaceCall(const Form& f, Code* code) const {
        const std::string& h = f.Head();
        if (!m_surface) Fail(f, "a value of the surface point goes only into a material");
        auto radius = [&](double& noted, const char* name) {
            double r = f.items[1].number;
            if (noted != 0.0 && noted != r)
                Fail(f, std::format("a material reads ({}) at one :radius, not {} and {}", name, PrintNumber(noted), PrintNumber(r)));
            noted = r;
        };
        if (h == "surface-texture") {
            std::vector<std::string>& textures = m_surface->textures;
            const std::string& path = f.items[1].text;
            size_t k = std::find(textures.begin(), textures.end(), path) - textures.begin();
            if (k == textures.size()) textures.push_back(path);
            if (f.items.size() > 3)
                return std::format("s.textureColorAt({}u, {}, {})", k, Expr(f.items[2], code), Expr(f.items[3], code));
            return std::format("s.textureColor({}u, {})", k, Expr(f.items[2], code));
        }
        if (h == "surface-noise") {
            std::string at = f.items.size() > 5 ? Expr(f.items[5], code) : "s.p";
            return std::format("fractalNoise({}, {}, {}u, {}, {})", at, Expr(f.items[1], code), (int64_t)f.items[2].number,
                               Expr(f.items[3], code), Expr(f.items[4], code));
        }
        if (h == "surface-ridges") {
            std::string at = f.items.size() > 4 ? Expr(f.items[4], code) : "s.p";
            return std::format("ridgedNoise({}, {}, {}u, {})", at, Expr(f.items[1], code), (int64_t)f.items[2].number, Expr(f.items[3], code));
        }
        if (h == "surface-cells") {
            std::string at = f.items.size() > 4 ? Expr(f.items[4], code) : "s.p";
            return std::format("cellNoise({}, {}, {}, {})", at, Expr(f.items[1], code), Expr(f.items[2], code), Expr(f.items[3], code));
        }
        if (h == "surface-warp")
            return std::format("warpPoint({}, {}, {}, {}u, {})", Expr(f.items[1], code), Expr(f.items[2], code), Expr(f.items[3], code),
                               (int64_t)f.items[4].number, Expr(f.items[5], code));
        if (h == "surface-blur" || h == "surface-grow") {
            // The value as a function of the point, and one that reads it at the samples around it: their mean or their
            // greatest, the point's own among them for grow.
            bool blur = h == "surface-blur";
            int n = Dim(f.items[3]);
            std::string type = n == 1 ? "float" : std::format("float{}", n);
            std::string name = std::format("{}{}", blur ? "blurred" : "grown", m_helperCount++);
            int64_t samples = (int64_t)f.items[2].number;
            Code inner(*this, 2);
            std::string value = Expr(f.items[3], &inner);
            m_helpers += std::format("\n    static {0} {1}Value(SurfaceInput s, Params prm) {{\n{2}        return {3};\n    }}\n",
                                              type, name, inner.text, value);
            m_helpers += std::format(
                "\n    static {0} {1}(SurfaceInput s, Params prm, float radius) {{\n"
                "        {0} acc = {2};\n"
                "        [loop]\n        for (uint i = 0; i < {3}u; ++i) {{\n"
                "            {0} v = {1}Value(s.around(i, {3}u, radius), prm);\n"
                "            acc = {4};\n        }}\n"
                "        return {5};\n    }}\n",
                type, name, blur ? type + "(0.0)" : name + "Value(s, prm)", samples, blur ? "acc + v" : "max(acc, v)",
                blur ? std::format("acc / {}.0", samples) : "acc");
            return std::format("{}(s, prm, {})", name, Expr(f.items[1], code));
        }
        if (h == "surface-volume") {
            std::vector<std::string>& volumes = m_surface->volumes;
            std::string name = FieldName(f.items[1].text);
            size_t k = std::find(volumes.begin(), volumes.end(), name) - volumes.begin();
            if (k == volumes.size()) volumes.push_back(name);
            std::string at = f.items.size() > 6 ? Expr(f.items[6], code) : "s.p";
            return std::format("surfaceVolume(s, kVolumeBase + {}u, {}, {}, {}, {}, {})", k, at, Expr(f.items[4], code), Expr(f.items[5], code),
                               Expr(f.items[2], code), Expr(f.items[3], code));
        }
        if (h == "surface-displacement") return "s.displacement";
        if (h == "surface-random") return std::format("randomValue({}, {})", Expr(f.items[1], code), Expr(f.items[2], code));
        if (h == "surface-cavity") {
            radius(m_surface->cavity, "cavity");
            return "s.cavity";
        }
        if (h == "surface-edge") {
            radius(m_surface->edge, "edge");
            return "s.edge";
        }
        if (h == "surface-height") return "s.world.y";
        if (h == "surface-position") return "s.p";
        if (h == "surface-normal") return "s.n";
        Fail(f, std::format("no Slang for `{}`", h));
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

    std::string BoxBody(const Form& node, int indent) const {
        m_differentiable = false;
        Code code(*this, indent);
        std::string box = code.Box(node);
        code.Line("return " + box + ";");
        return code.text;
    }

    // A function body that picks the part's own body by its number: each part's in a block of its own, the last's after
    // them, so that every path returns.
    std::string PartwiseBody(const std::vector<Form>& parts, const std::function<std::string(const Form&, int)>& body) const {
        std::string out;
        for (size_t i = 0; i + 1 < parts.size(); ++i)
            out += std::format("        if (part == {}u) {{\n", i) + body(parts[i], 3) + "        }\n";
        return out + body(parts.back(), 2);
    }

    std::string EvalBody(const Form& node, const std::string& value, int indent) const {
        m_differentiable = value == "R";
        Code code(*this, indent);
        std::string result = code.Shape(node, "p", value, 0);
        code.Line("return " + result + ";");
        return code.text;
    }

    friend class Code;
};

// --- Values

std::string Code::E(const Form& f) { return m_g.Expr(f, this); }
std::string Code::H(const Form& f) { return m_g.Half(f, this); }
std::string Code::F(const Form& v) { return m_g.Flat(v, this); }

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
        Open(std::format("if ({}) {{", E(node.items[1])));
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
    auto arg = [&](size_t i) { return E(*a.args[i]); };
    auto option = [&](const char* name) { return E(*a.keywords.at(name)); };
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
    if (h == "box" && chamfered) return leaf(std::format("sdfChamferBox<{}>({}, {}, {}, {})", R, p, H(*a.args[0]), option("chamfer"), s));
    if (h == "box") return leaf(std::format("sdfBox<{}>({}, {}, {}, {})", R, p, H(*a.args[0]), option("round"), s));
    if (h == "ellipsoid") return leaf(std::format("sdfEllipsoid<{}>({}, {}, {})", R, p, arg(0), s));
    if (h == "capsule") {
        if (fromTo) return leaf(std::format("sdfCapsule<{}>({}, {}, {}, {}, {})", R, p, from, to, arg(0), s));
        return leaf(std::format("sdfCapsule<{}>({}, {}, max({} - {}, 0.0), {})", R, p, arg(0), H(*a.args[1]), arg(0), s));
    }
    if (h == "cylinder" && chamfered) {
        if (fromTo) return leaf(std::format("sdfChamferCylinder<{}>({}, {}, {}, {}, {}, {})", R, p, from, to, arg(0), option("chamfer"), s));
        return leaf(std::format("sdfChamferCylinder<{}>({}, {}, {}, {}, {})", R, p, arg(0), H(*a.args[1]), option("chamfer"), s));
    }
    if (h == "cylinder") {
        if (fromTo) return leaf(std::format("sdfCylinder<{}>({}, {}, {}, {}, {}, {})", R, p, from, to, arg(0), option("round"), s));
        return leaf(std::format("sdfCylinder<{}>({}, {}, {}, {}, {})", R, p, arg(0), H(*a.args[1]), option("round"), s));
    }
    if (h == "cone") {
        if (fromTo) return leaf(std::format("sdfCone<{}>({}, {}, {}, {}, {}, {})", R, p, from, to, arg(0), arg(1), s));
        return leaf(std::format("sdfCone<{}>({}, {}, {}, {}, {})", R, p, H(*a.args[2]), arg(0), arg(1), s));
    }
    if (h == "round-cone") {
        if (fromTo) return leaf(std::format("sdfRoundCone<{}>({}, {}, {}, {}, {}, {})", R, p, from, to, arg(0), arg(1), s));
        return leaf(std::format("sdfRoundCone<{}>({}, {}, {}, {}, {})", R, p, arg(0), arg(1), H(*a.args[2]), s));
    }
    if (h == "torus") return leaf(std::format("sdfTorus<{}>({}, {}, {}, {})", R, p, arg(0), H(*a.args[1]), s));
    if (h == "hex-prism") return leaf(std::format("sdfHexPrism<{}>({}, {}, {}, {})", R, p, H(*a.args[0]), H(*a.args[1]), s));
    if (h == "pyramid") return leaf(std::format("sdfPyramid<{}>({}, {}, {}, {})", R, p, H(*a.args[0]), H(*a.args[1]), s));
    if (h == "octahedron") return leaf(std::format("sdfOctahedron<{}>({}, {}, {})", R, p, arg(0), s));
    if (h == "capped-torus")
        return leaf(std::format("sdfCappedTorus<{}>({}, {}, {}, {}, {})", R, p, arg(0), H(*a.args[1]), H(*a.args[2]), s));
    if (h == "tube") return leaf(std::format("sdfTube<{}>({}, {}, {}, {}, {})", R, p, arg(0), H(*a.args[1]), H(*a.args[2]), s));
    if (h == "bowl") return leaf(std::format("sdfBowl<{}>({}, {}, {}, {}, {})", R, p, arg(0), arg(1), H(*a.args[2]), s));
    if (h == "helix")
        return leaf(std::format("sdfHelix<{}>({}, {}, {}, {}, {}, {})", R, p, arg(0), arg(1), H(*a.args[2]), H(*a.args[3]), s));
    if (h == "wire") {
        std::string q = Name("q");
        Line(std::format("float3 {} = {};", q, p));
        std::string hit = Hit(Segments(*a.children[0]), q);
        return leaf(std::format("sdfWire<{}>({}, {}, {}, {} * {}, {})", R, q, hit, arg(0), arg(0), arg(1), s));
    }
    if (h == "beam" && chamfered)
        return leaf(std::format("sdfChamferBeam<{}>({}, {}, {}, {}, {}, {})", R, p, arg(0), arg(1), H(*a.args[2]), option("chamfer"), s));
    if (h == "beam") return leaf(std::format("sdfBeam<{}>({}, {}, {}, {}, {}, {})", R, p, arg(0), arg(1), H(*a.args[2]), option("round"), s));
    if (h == "half-space") return leaf(std::format("sdfPlane<{}>({}, {}, {}, {})", R, p, arg(0), option("offset"), s));

    // Profiles
    if (h == "circle") return leaf(std::format("sdfCircle<{}>({}, {}, {})", R, p, arg(0), s));
    if (h == "rectangle" && chamfered)
        return leaf(std::format("sdfChamferRectangle<{}>({}, {}, {}, {})", R, p, H(*a.args[0]), option("chamfer"), s));
    if (h == "rectangle") return leaf(std::format("sdfRectangle<{}>({}, {}, {}, {})", R, p, H(*a.args[0]), option("round"), s));
    if (h == "triangle") return leaf(std::format("sdfTriangle<{}>({}, {}, {}, {}, {})", R, p, arg(0), arg(1), arg(2), s));
    if (h == "trapezoid")
        return leaf(std::format("sdfIsoscelesTrapezoid<{}>({}, {}, {}, {}, {})", R, p, H(*a.args[0]), H(*a.args[1]),
                                H(*a.args[2]), s));
    if (h == "regular-polygon") return leaf(std::format("sdfRegularPolygon<{}>({}, {}, uint({}), {})", R, p, arg(0), arg(1), s));
    if (h == "ellipse") return leaf(std::format("sdfEllipse<{}>({}, {}, {})", R, p, arg(0), s));
    if (h == "star") return leaf(std::format("sdfStar<{}>({}, {}, {}, uint({}), {})", R, p, arg(0), arg(1), arg(2), s));
    if (h == "stairs") return leaf(std::format("sdfStairs<{}>({}, {}, float({}), {})", R, p, arg(0), arg(1), s));
    if (h == "fill" || h == "stroke") {
        std::string q = Name("q");
        Line(std::format("float3 {} = float3(({}).xy, 0.0);", q, p));
        std::string hit = Hit(ConversionSegments(node), q);
        if (h == "fill") return leaf(std::format("sdfFill<{}>({}, {}, {})", R, q, hit, s));
        return leaf(std::format("sdfStroke<{}>({}, {}, {}, {} * {}, {})", R, q, hit, H(*a.args[0]), H(*a.args[0]), arg(1), s));
    }
    if (h == "squircle") return leaf(std::format("sdfSquircle<{}>({}, {}, {}, {})", R, p, H(*a.args[0]), arg(1), s));
    if (h == "lens") return leaf(std::format("sdfLens<{}>({}, {}, {}, {})", R, p, H(*a.args[0]), H(*a.args[1]), s));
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
        Line(h == "extrude" ? std::format("Extrusion {} = extruded({}, {}{});", f, p, H(*a.args[0]), edges)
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
            if (n > 1) at.push_back(atList.items.empty() ? E(Form::Float((double)i / (double)(n - 1))) : E(atList.items[i]));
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
        Line(std::format("Extrusion {} = extruded({}, {});", e, p, H(*a.args[0])));
        Line(std::format("float {} = saturate((({}).z + {}) / ({}));", z, p, H(*a.args[0]), arg(0)));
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
    if (h == "union") return Fold("opUnion", children(slot), R, "");
    // :paint, unless it is 1, the materials' share of the blend.
    auto blend = [&] {
        const Form& paint = *a.keywords.at("paint");
        return paint.IsNumber() && paint.number == 1.0 ? arg(0) : arg(0) + ", " + E(paint);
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
    if (h == "translate") return moved(std::format("{} - {}", p, profile ? F(*a.args[0]) : arg(0)));
    // :align: moved so that the anchor's point of the child's own box is at the origin.
    if (h == "align") {
        std::string b = Box(child);
        return moved(std::format("{0} + ({1}.lo + {1}.hi) * 0.5 + {2} * ({1}.hi - {1}.lo) * 0.5", p, b, profile ? F(*a.args[0]) : arg(0)));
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
            Line(std::format("Frame {} = mirrorAcross({}, {});", f, q, profile ? F(*n) : E(*n)));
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
                head == "xor") {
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
    if (h == "elongate") return moved(std::format("elongated({}, {})", p, H(*a.args[0])));
    if (h == "shear") return framed("Frame", std::format("sheared({}, {})", p, arg(0)));
    if (h == "taper") {
        // The factor that keeps the distance an underestimate comes from how far the part reaches from the Y axis.
        std::string box = Box(child);
        std::string reach = std::format("length(max(abs({0}.lo.xz), abs({0}.hi.xz)))", box);
        std::string factor = std::format("taperFactor({}, {}, {}, {})", arg(0), arg(1), H(*a.args[2]), reach);
        return framed("Frame", std::format("tapered({}, {}, {}, {}, {})", p, arg(0), arg(1), H(*a.args[2]), g.NoDiff(factor)));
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
    if (h == "skin") return leaf(std::format("skinned({}, {}, {}.0)", Shape(child, p, value, slot), H(*a.args[0]), arg(1)));
    if (h == "displace")
        return leaf(std::format("displacedByVolume({}, {}, prm.volume_{}, {}, {}, {}, {}, {})", Shape(child, p, value, slot), p,
                                FieldName(a.args[0]->text), arg(1), arg(2), arg(3), arg(4), arg(5)));
    if (h == "ripple") return leaf(std::format("displaced({}, {}, {}, {})", Shape(child, p, value, slot), p, arg(0), arg(1)));
    if (h == "displace-noise")
        return leaf(std::format("withNoise3({0}, {1}, {2}, {3}, {4}, noise3Factor({2}, {3}, {4}))", Shape(child, p, value, slot), p, arg(0),
                                arg(1), arg(2)));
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
            points.push_back(variable(g.Dim(*a.args[i]) == 2 ? F(*a.args[i]) : E(*a.args[i])));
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
                std::string radius = E(r);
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
        s.r = E(*a.args[0]);
        s.from = E(*a.args[1]);
        s.to = E(*a.args[2]);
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
        std::string offset = variable(g.Dim(*a.args[0]) == 2 ? F(*a.args[0]) : E(*a.args[0]));
        return mapped(Segments(*a.children[0]), [&](const std::string& x) { return std::format("({} + {})", x, offset); });
    }
    if (h == "rotate") {
        bool flat = a.args.size() == 1;
        std::string axis = flat ? "float3(0.0, 0.0, 1.0)" : E(*a.args[0]);
        std::string degrees = E(*a.args[flat ? 0 : 1]);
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
        std::string k = dim == 1 ? E(*a.args[0]) : dim == 2 ? std::format("float3({}, 1.0)", E(*a.args[0])) : E(*a.args[0]);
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

// One statement per segment: a single chained expression nests a call per segment, past Slang's limit near 190.
std::string Code::SegmentsBox(const std::vector<Segment>& segments) {
    std::string b = Name("b");
    bool first = true;
    for (const Segment& s : segments) {
        std::string one;
        switch (s.kind) {
            case Segment::Kind::Line: one = std::format("Aabb.around({}, {}, 0.0)", s.a, s.b); break;
            case Segment::Kind::Quadratic:
                one = std::format("Aabb.around({}, {}, 0.0).join(Aabb.around({}, {}, 0.0))", s.a, s.b, s.control, s.control);
                break;
            case Segment::Kind::Arc: one = std::format("Aabb.centered({}, float3({}, {}, 0.0))", s.a, s.r, s.r); break;
        }
        Line(first ? std::format("Aabb {} = {};", b, one) : std::format("{0} = {0}.join({1});", b, one));
        first = false;
    }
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
        return box(std::format("{} ? {} : {}", E(node.items[1]), yes, no));
    }
    const std::string& h = node.Head();
    NodeArgs a = Split(node);
    auto arg = [&](size_t i) { return E(*a.args[i]); };
    auto option = [&](const char* name) { return E(*a.keywords.at(name)); };
    auto centered = [&](const std::string& half) { return box(std::format("Aabb.centered(float3(0.0), {})", half)); };
    if (a.keywords.contains("from")) {
        // A primitive between two points: the segment, grown by its widest radius.
        std::string r = h == "cone" || h == "round-cone" ? std::format("max({}, {})", arg(0), arg(1)) : arg(0);
        return box(std::format("Aabb.around({}, {}, {})", option("from"), option("to"), r));
    }

    // Primitives
    if (h == "sphere") return centered(std::format("float3({})", arg(0)));
    if (h == "box") return centered(H(*a.args[0]));
    if (h == "ellipsoid") return centered(arg(0));
    if (h == "capsule") return centered(std::format("float3({0}, max({1}, {0}), {0})", arg(0), H(*a.args[1])));
    if (h == "cylinder") return centered(std::format("float3({0}, {1}, {0})", arg(0), H(*a.args[1])));
    if (h == "cone") return centered(std::format("float3(max({0}, {1}), {2}, max({0}, {1}))", arg(0), arg(1), H(*a.args[2])));
    // Its balls' centers at -half and +half the height: each end reaches as far as its own ball.
    if (h == "round-cone")
        return box(std::format("Aabb(float3(-max({0}, {1}), -{2} - {0}, -max({0}, {1})), float3(max({0}, {1}), {2} + {1}, max({0}, {1})))", arg(0),
                               arg(1), H(*a.args[2])));
    if (h == "torus") return centered(std::format("float3({0} + {1}, {1}, {0} + {1})", arg(0), H(*a.args[1])));
    if (h == "hex-prism") return centered(std::format("float3({0} * 1.15470054, {1}, {0})", H(*a.args[0]), H(*a.args[1])));
    if (h == "pyramid") return centered(std::format("float3({0}, {1}, {0})", H(*a.args[0]), H(*a.args[1])));
    if (h == "octahedron") return centered(std::format("float3({})", arg(0)));
    if (h == "capped-torus") return centered(std::format("float3({0} + {1}, {1}, {0} + {1})", arg(0), H(*a.args[1])));
    if (h == "tube") return centered(std::format("float3({0} + {1}, {2}, {0} + {1})", arg(0), H(*a.args[1]), H(*a.args[2])));
    if (h == "bowl") {
        std::string r = std::format("({} + {})", arg(0), H(*a.args[2]));
        return box(std::format("Aabb(float3(-{0}), float3({0}, min({1} + {2}, {0}), {0}))", r, arg(1), H(*a.args[2])));
    }
    if (h == "helix") return centered(std::format("float3({0} + {2}, {1}, {0} + {2})", arg(0), H(*a.args[2]), H(*a.args[3])));
    if (h == "wire") {
        std::string r = std::format("({} * max(1.0, {}))", arg(0), arg(1));
        return box(std::format("{}.grown(float3({}))", SegmentsBox(Segments(*a.children[0])), r));
    }
    if (h == "beam") return box(std::format("Aabb.around({}, {}, length({}))", arg(0), arg(1), H(*a.args[2])));
    // Infinite: a box as far as any shape goes, which an intersect or subtract cuts back.
    if (h == "half-space") return centered("float3(1e5)");

    // Profiles, in XY
    auto flat = [&](const std::string& halfXY) { return centered(std::format("float3({}, 0.0)", halfXY)); };
    if (h == "circle") return flat(std::format("float2({})", arg(0)));
    if (h == "rectangle") return flat(H(*a.args[0]));
    if (h == "trapezoid") return flat(std::format("float2(max({}, {}), {})", H(*a.args[0]), H(*a.args[1]), H(*a.args[2])));
    if (h == "regular-polygon" || h == "star" || h == "pie") return flat(std::format("float2({})", arg(0)));
    if (h == "ellipse") return flat(arg(0));
    if (h == "stairs") return box(std::format("Aabb(float3(0.0), float3({0} * float({1}), 0.0))", arg(0), arg(1)));
    if (h == "squircle") return flat(H(*a.args[0]));
    if (h == "lens") return flat(std::format("float2({}, {})", H(*a.args[0]), H(*a.args[1])));
    if (h == "egg")
        return box(std::format("Aabb(float3(-{0}, -{0}, 0.0), float3({0}, 1.7320508 * ({0} - {1}) + {1}, 0.0))", arg(0), arg(1)));
    if (h == "fill") return SegmentsBox(ConversionSegments(node));
    if (h == "stroke") {
        std::string half = std::format("({} * max(1.0, {}))", H(*a.args[0]), arg(1));
        return box(std::format("{}.grown(float3({}, {}, 0.0))", SegmentsBox(ConversionSegments(node)), half, half));
    }
    if (h == "triangle" || h == "polygon") {
        // A statement per corner, as in SegmentsBox, to keep the nesting flat.
        std::string b = box(std::format("Aabb(float3({0}, 0.0), float3({0}, 0.0))", arg(0)));
        for (size_t i = 1; i < a.args.size(); ++i) Line(std::format("{0} = {0}.join(Aabb(float3({1}, 0.0), float3({1}, 0.0)));", b, arg(i)));
        return b;
    }

    // Solids from profiles
    if (h == "extrude") {
        std::string b = Box(*a.children[0]);
        return box(std::format("Aabb(float3({0}.lo.xy, -{1}), float3({0}.hi.xy, {1}))", b, H(*a.args[0])));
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
        return box(std::format("Aabb(float3({0}.lo.xy, -{1}), float3({0}.hi.xy, {1}))", b, H(*a.args[0])));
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
    if (h == "union") return join(children());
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
    if (h == "translate") return box(std::format("{}.moved({})", b, profile ? F(*a.args[0]) : arg(0)));
    if (h == "align")
        return box(std::format("{0}.moved(-(({0}.lo + {0}.hi) * 0.5 + {1} * ({0}.hi - {0}.lo) * 0.5))", b, profile ? F(*a.args[0]) : arg(0)));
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
    if (h == "elongate") return box(std::format("{}.grown({})", b, H(*a.args[0])));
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
    if (h == "skin") return box(std::format("{}.grown(float3({} * {}.0))", b, H(*a.args[0]), a.args[1]->number + 1.0));
    if (h == "ripple" || h == "displace-noise") return box(std::format("{}.grown(float3(abs({})))", b, arg(0)));
    if (h == "displace") return box(std::format("{}.grown(float3(max({}, 0.0)))", b, arg(1)));
    g.Fail(node, std::format("no bounds for `{}`", h));
}

}  // namespace

SlangShape GenerateSlang(const Form& output, const std::string& source) {
    if (output.Head() != "shape") throw Error(ErrorKind::Argument, output.at, "not a shape's output: (shape name (params ...) body)");
    return Generator(output, source).Generate();
}

SlangMaterial GenerateMaterialSlang(const Form& output, const std::string& source) {
    if (output.Head() != "material") throw Error(ErrorKind::Argument, output.at, "not a material's output: (material name (params ...) {...})");
    return Generator(output, source).GenerateMaterial();
}

}  // namespace slime
