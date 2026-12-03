#include "seal/Builtins.h"

#include "seal/Math.h"
#include "seal/Printer.h"

#include <format>

namespace seal {

bool NodeSpec::MakesProfile(bool childrenAreProfiles) const {
    switch (category) {
        case Category::Primitive:
        case Category::Solid: return false;
        case Category::Profile: return true;
        case Category::Operation:
        case Category::Modifier: return childrenAreProfiles;
    }
    return false;
}

const char* ArgTypeName(ArgType type) {
    switch (type) {
        case ArgType::Float: return "float";
        case ArgType::Int: return "int";
        case ArgType::Vec2: return "vec2";
        case ArgType::Vec3: return "vec3";
        case ArgType::FloatOrVec2: return "float or vec2";
        case ArgType::FloatOrVec3: return "float or vec3";
        case ArgType::Direction2: return "vec2 direction";
        case ArgType::Direction3: return "vec3 direction";
        case ArgType::Counts3: return "vec3 of whole numbers";
        case ArgType::String: return "string";
        case ArgType::Bone: return "bone";
    }
    return "";
}

const char* LimitName(Limit limit) {
    switch (limit) {
        case Limit::Any: return "";
        case Limit::Positive: return "> 0";
        case Limit::NonNegative: return ">= 0";
    }
    return "";
}

const char* ChildrenName(Children children) {
    switch (children) {
        case Children::None: return "none";
        case Children::Shapes: return "shapes";
        case Children::Profiles: return "profiles";
        case Children::Geometry: return "shapes or profiles";
        case Children::OneProfile: return "one profile";
    }
    return "";
}

const char* CategoryName(Category category) {
    switch (category) {
        case Category::Primitive: return "primitive";
        case Category::Profile: return "profile";
        case Category::Solid: return "solid";
        case Category::Operation: return "operation";
        case Category::Modifier: return "modifier";
    }
    return "";
}

namespace {

ArgSpec Arg(std::string name, ArgType type, Limit limit, std::string doc) {
    ArgSpec a;
    a.name = std::move(name);
    a.type = type;
    a.limit = limit;
    a.doc = std::move(doc);
    return a;
}

ArgSpec Constant(std::string name, ArgType type, Limit limit, std::string doc) {
    ArgSpec a = Arg(std::move(name), type, limit, std::move(doc));
    a.constant = true;
    return a;
}

ArgSpec Option(std::string name, Limit limit, double defaultValue, std::string doc) {
    ArgSpec a = Arg(std::move(name), ArgType::Float, limit, std::move(doc));
    a.defaultValue = defaultValue;
    return a;
}

const ArgSpec kRound = Option("round", Limit::NonNegative, 0.0, "rounds the edges with this radius, inside the size");

NodeSpec Primitive(std::string name, std::vector<ArgSpec> args, std::string usage, std::string doc) {
    NodeSpec n;
    n.name = std::move(name);
    n.category = Category::Primitive;
    n.args = std::move(args);
    n.usage = std::move(usage);
    n.doc = std::move(doc);
    return n;
}

NodeSpec Profile(std::string name, std::vector<ArgSpec> args, std::string usage, std::string doc) {
    NodeSpec n = Primitive(std::move(name), std::move(args), std::move(usage), std::move(doc));
    n.category = Category::Profile;
    return n;
}

NodeSpec Operation(std::string name, std::vector<ArgSpec> args, Children children, uint32_t minChildren, std::string usage,
                   std::string doc) {
    NodeSpec n = Primitive(std::move(name), std::move(args), std::move(usage), std::move(doc));
    n.category = Category::Operation;
    n.children = children;
    n.minChildren = minChildren;
    return n;
}

NodeSpec Modifier(std::string name, std::vector<ArgSpec> args, Children children, std::string usage, std::string doc) {
    NodeSpec n = Operation(std::move(name), std::move(args), children, 1, std::move(usage), std::move(doc));
    n.category = Category::Modifier;
    return n;
}

std::vector<NodeSpec> MakeNodes() {
    std::vector<NodeSpec> nodes;
    auto add = [&](NodeSpec n) -> NodeSpec& { return nodes.emplace_back(std::move(n)); };

    // --- Primitives
    add(Primitive("sphere", {Arg("r", ArgType::Float, Limit::Positive, "the radius")}, "(sphere r)", "A ball of radius `r`."));
    add(Primitive("box", {Arg("size", ArgType::Vec3, Limit::Positive, "width, height and depth")}, "(box size)",
                  "A box `size` big."))
        .options = {kRound};
    add(Primitive("box-frame",
                  {Arg("size", ArgType::Vec3, Limit::Positive, "the box's width, height and depth"),
                   Arg("thickness", ArgType::Float, Limit::Positive, "the bars' thickness, at most half the smallest size")},
                  "(box-frame size thickness)", "The twelve edges of a box `size` big, as bars `thickness` thick, inside the box."));
    add(Primitive("ellipsoid", {Arg("radii", ArgType::Vec3, Limit::Positive, "the radius along X, Y and Z")}, "(ellipsoid radii)",
                  "An ellipsoid with radius `x`, `y`, `z` of `radii` along each axis."));
    {
        NodeSpec& n = add(Primitive("capsule",
                                    {Arg("r", ArgType::Float, Limit::Positive, "the radius"),
                                     Arg("height", ArgType::Float, Limit::Positive, "end to end, caps included: at least 2 * r")},
                                    "(capsule r height)",
                                    "A ball of radius `r` swept up and down, `height` tall caps included. *from/to*: the caps' centers."));
        n.fromTo = true;
    }
    {
        NodeSpec& n = add(Primitive("cylinder",
                                    {Arg("r", ArgType::Float, Limit::Positive, "the radius"),
                                     Arg("height", ArgType::Float, Limit::Positive, "bottom to top")},
                                    "(cylinder r height)", "Radius `r`, `height` tall; `:round` rounds its rims. *from/to*."));
        n.options = {kRound};
        n.fromTo = true;
    }
    {
        NodeSpec& n = add(Primitive("cone",
                                    {Arg("bottom", ArgType::Float, Limit::NonNegative, "the radius at the bottom"),
                                     Arg("top", ArgType::Float, Limit::NonNegative, "the radius at the top"),
                                     Arg("height", ArgType::Float, Limit::Positive, "bottom to top")},
                                    "(cone bottom top height)",
                                    "Radius `bottom` at the bottom and `top` at the top; one radius may be 0. *from/to*."));
        n.fromTo = true;
    }
    {
        NodeSpec& n = add(Primitive("round-cone",
                                    {Arg("bottom", ArgType::Float, Limit::NonNegative, "the bottom ball's radius"),
                                     Arg("top", ArgType::Float, Limit::NonNegative, "the top ball's radius"),
                                     Arg("height", ArgType::Float, Limit::NonNegative, "between the balls' centers")},
                                    "(round-cone bottom top height)",
                                    "A ball of radius `bottom` and one of radius `top`, their centers `height` apart, joined by a "
                                    "cone. *from/to*: the balls' centers."));
        n.fromTo = true;
    }
    add(Primitive("torus",
                  {Arg("r", ArgType::Float, Limit::NonNegative, "from the center to the middle of the tube"),
                   Arg("thickness", ArgType::Float, Limit::Positive, "the tube's thickness")},
                  "(torus r thickness)", "A ring lying flat in XZ."));
    add(Primitive("hex-prism",
                  {Arg("width", ArgType::Float, Limit::Positive, "across, from side to side"),
                   Arg("height", ArgType::Float, Limit::Positive, "bottom to top")},
                  "(hex-prism width height)", "A hexagonal prism, corners on ±X."));
    add(Primitive("pyramid",
                  {Arg("base", ArgType::Float, Limit::Positive, "the square base's width"),
                   Arg("height", ArgType::Float, Limit::Positive, "from the base to the apex")},
                  "(pyramid base height)", "A square base `base` wide, the apex `height` above it."));
    add(Primitive("half-space", {Arg("normal", ArgType::Direction3, Limit::Any, "the plane's normal")}, "(half-space normal)",
                  "Everything on the side of a plane through the origin that `normal` points away from; `:offset` moves the "
                  "plane along `normal`. Infinite: use it to cut or paint."))
        .options = {Option("offset", Limit::Any, 0.0, "moves the plane this far along the normal")};

    // --- Profiles
    add(Profile("circle", {Arg("r", ArgType::Float, Limit::Positive, "the radius")}, "(circle r)", "A circle."));
    add(Profile("rectangle", {Arg("size", ArgType::Vec2, Limit::Positive, "width and height")}, "(rectangle size)",
                "A rectangle; `:round` rounds its corners."))
        .options = {kRound};
    add(Profile("segment",
                {Arg("a", ArgType::Vec2, Limit::Any, "one end"), Arg("b", ArgType::Vec2, Limit::Any, "the other end")},
                "(segment a b)", "A line from `a` to `b`: round it for a thickness."));
    add(Profile("triangle",
                {Arg("a", ArgType::Vec2, Limit::Any, "a corner"), Arg("b", ArgType::Vec2, Limit::Any, "a corner"),
                 Arg("c", ArgType::Vec2, Limit::Any, "a corner")},
                "(triangle a b c)", "A triangle through three corners."));
    {
        NodeSpec& n = add(Profile("polygon", {Constant("corners", ArgType::Vec2, Limit::Any, "the corners, in order")},
                                  "(polygon corners...)", "A closed polygon through its corners, in order; it may be concave."));
        n.variadic = true;
        n.minVariadic = 3;
    }
    add(Profile("trapezoid",
                {Arg("bottom", ArgType::Float, Limit::NonNegative, "the width at the bottom"),
                 Arg("top", ArgType::Float, Limit::NonNegative, "the width at the top"),
                 Arg("height", ArgType::Float, Limit::Positive, "bottom to top")},
                "(trapezoid bottom top height)", "A trapezoid symmetric about Y."));
    add(Profile("arc",
                {Arg("r", ArgType::Float, Limit::Positive, "the radius, to the middle of the stroke"),
                 Arg("thickness", ArgType::Float, Limit::Positive, "the stroke's thickness"),
                 Arg("aperture", ArgType::Float, Limit::Positive, "the arc's length in degrees, at most 360")},
                "(arc r thickness aperture)", "A stroke along part of a circle, centered on +Y."));

    // --- Solids from profiles
    {
        NodeSpec& n = add(Primitive("extrude", {Arg("depth", ArgType::Float, Limit::Positive, "the thickness along Z")},
                                    "(extrude depth profile)", "A profile pushed along Z, `depth` thick, centered on Z = 0."));
        n.category = Category::Solid;
        n.children = Children::OneProfile;
        n.minChildren = n.maxChildren = 1;
    }
    {
        NodeSpec& n = add(Primitive("revolve", {Arg("offset", ArgType::Float, Limit::Any, "subtracted from the distance to the axis")},
                                    "(revolve offset profile)",
                                    "A profile spun about Y: a point `d` from the axis at height `y` reads the profile at "
                                    "`(d - offset, y)`."));
        n.category = Category::Solid;
        n.children = Children::OneProfile;
        n.minChildren = n.maxChildren = 1;
    }

    // --- Operations
    const ArgSpec k = Arg("k", ArgType::Float, Limit::Positive, "the size of the blend, in meters");
    add(Operation("union", {}, Children::Geometry, 1, "(union a b ...)", "Inside any. A plain list of shapes is a union too."));
    add(Operation("smooth-union", {k}, Children::Geometry, 1, "(smooth-union k a b ...)",
                  "A union, the joints blended, and their materials with them."));
    add(Operation("intersect", {}, Children::Geometry, 1, "(intersect a b ...)", "Inside all."));
    add(Operation("smooth-intersect", {k}, Children::Geometry, 1, "(smooth-intersect k a b ...)", "Inside all, the edges blended."));
    add(Operation("subtract", {}, Children::Geometry, 1, "(subtract a b ...)", "`a` without the rest; the cut keeps `a`'s material."));
    add(Operation("smooth-subtract", {k}, Children::Geometry, 1, "(smooth-subtract k a b ...)", "A subtract, the cut's edges blended."));
    {
        NodeSpec& n = add(Operation("paint", {Arg("material", ArgType::String, Limit::Any, "the material's name")}, Children::Shapes,
                                    2, "(paint material region shape)", "`shape`, its surface painted `material` inside `region`."));
        n.maxChildren = 2;
    }
    add(Operation("split", {}, Children::Shapes, 1, "(split a b ...)",
                  "A union, each argument a part of its own, which the engine culls one by one. Nested splits make a hierarchy. "
                  "Directly under a modifier, a union or another split it makes parts; anywhere else it is a plain union."));

    // --- Modifiers
    add(Modifier("materialize", {Arg("material", ArgType::String, Limit::Any, "the material's name")}, Children::Shapes,
                 "(materialize material ...)",
                 "Painted with the named material. The innermost wins, and every shape in the main shape must be inside one."));
    add(Modifier("translate", {Arg("v", ArgType::Vec3, Limit::Any, "the offset")}, Children::Shapes, "(translate v ...)",
                 "Moved by `v`."));
    add(Modifier("translate", {Arg("v", ArgType::Vec2, Limit::Any, "the offset")}, Children::Profiles, "(translate v profile...)",
                 "A profile moved by `v`."));
    add(Modifier("rotate",
                 {Arg("axis", ArgType::Direction3, Limit::Any, "the direction to turn about"),
                  Arg("deg", ArgType::Float, Limit::Any, "the angle, by the right-hand rule")},
                 Children::Shapes, "(rotate axis deg ...)", "Turned by `deg` degrees about `axis`. Nested ones apply innermost first."));
    add(Modifier("rotate", {Arg("deg", ArgType::Float, Limit::Any, "the angle, counterclockwise")}, Children::Profiles,
                 "(rotate deg profile...)", "A profile turned in the XY plane."));
    add(Modifier("scale", {Arg("k", ArgType::FloatOrVec3, Limit::Positive, "the factor, or one per axis")}, Children::Shapes,
                 "(scale k ...)",
                 "Scaled by `k`, a float, or a vec3 to scale each axis on its own. An uneven scale makes the march slower, the "
                 "more the farther apart its factors."));
    add(Modifier("scale", {Arg("k", ArgType::FloatOrVec2, Limit::Positive, "the factor, or one per axis")}, Children::Profiles,
                 "(scale k profile...)", "A profile scaled."));
    {
        NodeSpec& n = add(Modifier("mirror", {Arg("normal", ArgType::Direction3, Limit::Any, "a mirror plane's normal")},
                                   Children::Shapes, "(mirror normal... ...)",
                                   "The shapes and their mirror image across the plane through the origin facing each normal. "
                                   "Model them on the side the normals point to."));
        n.variadic = true;
    }
    {
        NodeSpec& n = add(Modifier("mirror", {Arg("normal", ArgType::Direction2, Limit::Any, "a mirror line's normal")},
                                   Children::Profiles, "(mirror normal... profile...)", "A profile and its mirror images."));
        n.variadic = true;
    }
    add(Modifier("repeat",
                 {Arg("spacing", ArgType::Vec3, Limit::NonNegative, "the distance between copies along each axis"),
                  Constant("counts", ArgType::Counts3, Limit::Positive, "how many copies along each axis")},
                 Children::Shapes, "(repeat spacing counts ...)",
                 "Copies on a grid, centered on the origin. A count of 1 is not repeated. Each copy must stay inside its own "
                 "cell."));
    add(Modifier("repeat-polar", {Constant("count", ArgType::Int, Limit::Positive, "how many copies")}, Children::Shapes,
                 "(repeat-polar count ...)", "Copies turned evenly about Y. Model the first copy on +X."));
    add(Modifier("elongate", {Arg("length", ArgType::Vec3, Limit::NonNegative, "how far along each axis")}, Children::Shapes,
                 "(elongate length ...)", "Pulled apart along each axis, the cross section at the origin filling the gap."));
    add(Modifier("twist", {Arg("deg-per-meter", ArgType::Float, Limit::Any, "the turn per meter along Y")}, Children::Shapes,
                 "(twist deg-per-meter ...)", "Twisted about Y."));
    add(Modifier("bend", {Arg("deg-per-meter", ArgType::Float, Limit::Any, "the turn per meter along X")}, Children::Shapes,
                 "(bend deg-per-meter ...)", "Bent along X, in the XY plane."));
    add(Modifier("round", {Arg("r", ArgType::Float, Limit::NonNegative, "how far")}, Children::Geometry, "(round r ...)",
                 "Inflated by `r`."));
    add(Modifier("onion", {Arg("thickness", ArgType::Float, Limit::Positive, "the shell's thickness")}, Children::Geometry,
                 "(onion thickness ...)", "Hollowed into a shell, centered on the surface."));
    add(Modifier("displace",
                 {Arg("amplitude", ArgType::Float, Limit::Any, "how far in and out"),
                  Arg("frequency", ArgType::Float, Limit::Positive, "waves per meter")},
                 Children::Shapes, "(displace amplitude frequency ...)", "Sine waves on the surface."));
    add(Modifier("noise",
                 {Arg("amplitude", ArgType::Float, Limit::Any, "how far in and out"),
                  Arg("frequency", ArgType::Float, Limit::Positive, "noise cells per meter"),
                  Constant("octaves", ArgType::Int, Limit::Positive, "how many layers, each twice as fine")},
                 Children::Shapes, "(noise amplitude frequency octaves ...)", "Fractal noise on the surface."));
    add(Modifier("on-bone", {Arg("b", ArgType::Bone, Limit::Any, "a bone parameter")}, Children::Shapes, "(on-bone b ...)",
                 "Follows bone `b`, rigidly. Model at rest, in the main shape's coordinates. Nothing that moves space goes "
                 "around it."));
    return nodes;
}

}  // namespace

const std::vector<NodeSpec>& Nodes() {
    static const std::vector<NodeSpec> nodes = MakeNodes();
    return nodes;
}

std::vector<const NodeSpec*> FindNodes(std::string_view name) {
    std::vector<const NodeSpec*> found;
    for (const NodeSpec& n : Nodes())
        if (n.name == name) found.push_back(&n);
    return found;
}

namespace {

std::string Json(const std::string& text) {
    std::string out = "\"";
    for (char c : text) {
        switch (c) {
            case '"': out += "\\\""; break;
            case '\\': out += "\\\\"; break;
            case '\n': out += "\\n"; break;
            default: out += c;
        }
    }
    return out + "\"";
}

std::string Json(const ArgSpec& a) {
    std::string out = std::format("{{\"name\": {}, \"type\": {}, \"limit\": {}, \"constant\": {}, \"doc\": {}", Json(a.name),
                                  Json(ArgTypeName(a.type)), Json(LimitName(a.limit)), a.constant ? "true" : "false", Json(a.doc));
    if (a.defaultValue) out += std::format(", \"default\": {}", Json(PrintNumber(*a.defaultValue)));
    return out + "}";
}

template <typename T, typename F>
std::string JsonList(const std::vector<T>& items, F each) {
    std::string out = "[";
    for (size_t i = 0; i < items.size(); ++i) out += (i ? ", " : "") + each(items[i]);
    return out + "]";
}

}  // namespace

std::string RegistryJson() {
    std::string nodes = JsonList(Nodes(), [](const NodeSpec& n) {
        return std::format("{{\"name\": {}, \"category\": {}, \"usage\": {}, \"doc\": {}, \"args\": {}, \"options\": {}, "
                           "\"variadic\": {}, \"fromTo\": {}, \"children\": {}, \"minChildren\": {}, \"maxChildren\": {}}}",
                           Json(n.name), Json(CategoryName(n.category)), Json(n.usage), Json(n.doc),
                           JsonList(n.args, [](const ArgSpec& a) { return Json(a); }),
                           JsonList(n.options, [](const ArgSpec& a) { return Json(a); }), n.variadic ? "true" : "false",
                           n.fromTo ? "true" : "false", Json(ChildrenName(n.children)), n.minChildren, n.maxChildren);
    });
    std::string math = JsonList(MathFunctionNames(), [](const std::string& name) { return Json(name); });
    return std::format("{{\"nodes\": {}, \"math\": {}}}\n", nodes, math);
}

}  // namespace seal
