#include "slime/Builtins.h"

namespace slime {

bool NodeSpec::MakesProfile(bool childrenAreProfiles) const {
    switch (category) {
        case Category::Primitive: return false;
        case Category::Solid: return makes == Type::Profile;
        case Category::Profile: return true;
        case Category::Curve: return false;
        case Category::Operation: return childrenAreProfiles;
    }
    return false;
}

const char* MaterialValueName(MaterialValue value) {
    switch (value) {
        case MaterialValue::Rgb: return "vec3";
        case MaterialValue::Fraction: return "float, 0 to 1";
        case MaterialValue::Positive: return "float, > 0";
        case MaterialValue::Meters: return "float, meters";
    }
    return "";
}

const std::vector<MaterialKeySpec>& MaterialKeys() {
    static const std::vector<MaterialKeySpec> keys = {
        {"color", MaterialValue::Rgb, "[1 1 1]", "the base color, linear RGB", true},
        {"roughness", MaterialValue::Fraction, "0.6", "0 a mirror, 1 fully rough"},
        {"metallic", MaterialValue::Fraction, "0", "0 a dielectric, 1 a metal"},
        {"height", MaterialValue::Meters, "",
         "how far the surface stands out, in meters, as the light sees it: it bends the shading normal (bump mapping), and "
         "moves nothing; none: flat"},
        {"emission", MaterialValue::Rgb, "[0 0 0]", "light it gives off, linear RGB", true},
        {"alpha", MaterialValue::Fraction, "1", "how opaque: 1 opaque, 0 clear, the light it lets through tinted by its color", false, true},
        {"scale", MaterialValue::Positive, "1", "the meters one repeat of its textures given by path covers", false, true},
    };
    return keys;
}

const MaterialKeySpec* FindMaterialKey(std::string_view name) {
    for (const MaterialKeySpec& k : MaterialKeys())
        if (k.name == name) return &k;
    return nullptr;
}

const std::vector<SurfaceFunctionSpec>& SurfaceFunctions() {
    static const std::vector<SurfaceFunctionSpec> functions = {
        {"texture", "(texture path :scale 1 :at (position))",
         "A color from an image, its path relative to the file, repeating every `scale` meters: on a built-in's own texture "
         "coordinates where it has them, elsewhere projected along each axis of the shape's space. `:at` reads it at another point, always projected: `(warp :amount 0.003 (position))` distorts it."},
        {"noise", "(noise :scale 1 :octaves 3 :gain 0.5 :seed 0 :at (position))",
         "Fractal gradient noise from 0 to 1, its blobs about `scale` meters across, in the shape's space. `:octaves`, a "
         "constant int from 1 to 8, adds finer layers, each twice as fine and `gain` times as strong as the one before: "
         "0.5 soft clouds, 0.7 to 0.9 grainy breakup whose fine layers stay strong: rust, grime, stone. `:seed`, which "
         "may be a parameter, another pattern. `:at` is the point it is read at: `(* (position) [1 0.1 1])` stretches it "
         "into vertical streaks, a `(warp)` tears it."},
        {"ridges", "(ridges :scale 1 :octaves 3 :seed 0 :at (position))",
         "Ridged noise from 0 to 1: 1 along thin, branching lines about `scale` meters apart, falling away between them: "
         "cracks, veins, scratches. Its arguments are noise's, but for `:gain`."},
        {"cells", "(cells :scale 1 :jitter 1 :seed 0 :at (position))",
         "Cellular noise: a random point in each cell of a grid `scale` meters across, moved from the cell's middle by up "
         "to `jitter` of a cell (0 a regular grid). A vec3: x the distance to the nearest point and y to the second "
         "nearest, in cells, and z the nearest point's cell's own value from 0 to 1. `(- (y c) (x c))` is 0 on the border "
         "between two cells: flakes, cracks, cobbles; z colors each cell its own."},
        {"warp", "(warp :amount 0.01 :scale 0.1 :octaves 3 :seed 0 point)",
         "`point`, a vec3, moved by up to `amount` meters along each axis by smooth noise `scale` meters across: points "
         "near each other move alike. Give it to a pattern's `:at` to tear its shapes: `(noise :at (warp :amount 0.004 "
         "(position)))`. Warps nest."},
        {"blur", "(blur :radius 0.002 :samples 12 value)",
         "`value`, any number or color of the surface, averaged over a disc `radius` meters across around the point, on "
         "the surface: a mask's edges softened, a halo round it. It reads `value` again at `samples` points (a constant, 1 "
         "to 64), turned differently each pixel and frame, which the view settles; each costs as much as `value` itself. "
         "The `(cavity)` and `(edge)` in it stay the point's own."},
        {"grow", "(grow :radius 0.002 :samples 12 value)",
         "`value` at its greatest over the same disc: a mask grown by `radius` all round. `(- (grow m) m)` is a band "
         "`radius` wide just outside `m`: rust round a chip, a paint edge's lip. Read as blur reads it."},
        {"volume", "(volume name :coverage 0.5 :softness 0.1 :scale 0.25 :seed 0 :at (position))",
         "A volume, a tileable 3D field named `name` (a file in a volumes/ folder), as a mask from 0 to 1: the field "
         "thresholded so that `coverage` of the surface is in it, rising over `softness` at its edges, repeating every "
         "`scale` meters; `:seed` turns and moves it. `coverage` and `softness` may depend on the surface: "
         "`:coverage (* 0.8 (cavity))` gathers it in corners. The volumes `displace` reads, read where nothing is "
         "displaced. It reads at `(position)`, so on a moving part it swims, as `noise` does."},
        {"displacement", "(displacement)",
         "How much of its amplitude the shape's `displace` moved the surface at this point, 0 to 1: 0 where nothing "
         "is displaced. The paint follows the relief, on moving parts too: `(mix :factor (displacement) steel rust)`. "
         "With nested displaces, the innermost one's."},
        {"random", "(random :seed 0 point)",
         "A value from 0 to 1 for the unit cell `point` is in, the same all over it and unrelated to its neighbours': "
         "`(random (floor (/ (position) 0.2)))` is one value per 20 cm block."},
        {"cavity", "(cavity :radius 0.1)",
         "0 on open faces, toward 1 in corners, crevices and under overhangs, within `radius` meters: where dirt collects. "
         "Read from every object near, so a wall's foot is a cavity where it meets the floor."},
        {"edge", "(edge :radius 0.02)", "0 on flat faces, toward 1 on convex edges, within `radius` meters: where paint wears."},
        {"height", "(height)", "The point's height above the floor, Y = 0 of the world, in meters."},
        {"position", "(position)", "The point, a vec3 in the shape's space: for masks of your own."},
        {"normal", "(normal)", "The surface's normal, a vec3 in the shape's space, before any `:height` bends it."},
        {"mix", "(mix :factor 0.5 a b)",
         "`a` at 0, `b` at 1, `factor` clamped to 0 to 1 and blending in between: numbers, colors, or whole materials, "
         "key by key, a key one leaves out at its default."},
        {"remap", "(remap x lo hi)", "0 where `x` is below `lo`, 1 above `hi`, smooth between: noise into patches with edges you choose."},
    };
    return functions;
}

bool IsSurfaceFunction(std::string_view name) {
    for (const SurfaceFunctionSpec& f : SurfaceFunctions())
        if (f.name == name) return true;
    return false;
}

bool ReadsSurface(const Form& f) {
    if (!f.IsList()) return false;
    if (f.Head().starts_with("surface-")) return true;
    for (const Form& item : f.items)
        if (ReadsSurface(item)) return true;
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
        case ArgType::Bool: return "bool";
        case ArgType::Point: return "vec2 or vec3";
        case ArgType::Curve: return "curve";
        case ArgType::FloatList: return "float, or a list of them [...]";
        case ArgType::Slot: return "slot";
        case ArgType::Region: return "shape";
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
        case Children::Curves: return "curves";
    }
    return "";
}

const char* CategoryName(Category category) {
    switch (category) {
        case Category::Primitive: return "primitive";
        case Category::Profile: return "profile";
        case Category::Curve: return "curve";
        case Category::Solid: return "solid";
        case Category::Operation: return "operation";
    }
    return "";
}

const char* KindName(Kind kind) {
    switch (kind) {
        case Kind::None: return "";
        case Kind::Combines: return "combines";
        case Kind::MovesSpace: return "moves space";
        case Kind::ChangesSurface: return "changes surface";
        case Kind::Paints: return "paints";
    }
    return "";
}

namespace {

ArgSpec Arg(std::string name, ArgType type, Limit limit, std::string defaultSource, std::string doc) {
    ArgSpec a;
    a.name = std::move(name);
    a.type = type;
    a.limit = limit;
    a.defaultSource = std::move(defaultSource);
    a.doc = std::move(doc);
    return a;
}

ArgSpec Constant(std::string name, ArgType type, Limit limit, std::string defaultSource, std::string doc) {
    ArgSpec a = Arg(std::move(name), type, limit, std::move(defaultSource), std::move(doc));
    a.constant = true;
    return a;
}

// A required argument: no keyword, no default.
ArgSpec Required(std::string name, ArgType type, std::string doc) {
    ArgSpec a = Arg(std::move(name), type, Limit::Any, "", std::move(doc));
    a.required = true;
    return a;
}

ArgSpec Option(std::string name, Limit limit, std::string defaultSource, std::string doc) {
    return Arg(std::move(name), ArgType::Float, limit, std::move(defaultSource), std::move(doc));
}

const ArgSpec kRound = Option("round", Limit::NonNegative, "0", "rounds the edges with this radius, inside the size");
const ArgSpec kChamfer = Option("chamfer", Limit::NonNegative, "0",
                                "bevels the edges flat at 45 degrees, cutting this far into each face, inside the size");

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

// An operation that takes one thing, or the union of several.
NodeSpec SingleOperation(std::string name, std::vector<ArgSpec> args, Children children, std::string usage, std::string doc) {
    NodeSpec n = Operation(std::move(name), std::move(args), children, 1, std::move(usage), std::move(doc));
    n.single = true;
    return n;
}

std::vector<NodeSpec> MakeNodes() {
    std::vector<NodeSpec> nodes;
    auto add = [&](NodeSpec n) -> NodeSpec& { return nodes.emplace_back(std::move(n)); };

    // --- Primitives
    add(Primitive("sphere", {Arg("r", ArgType::Float, Limit::Positive, "0.5", "the radius")}, "(sphere r)", "A ball of radius `r`."));
    add(Primitive("box", {Arg("size", ArgType::Vec3, Limit::Positive, "[1 1 1]", "width, height and depth")}, "(box size)",
                  "A box `size` big."))
        .options = {kRound, kChamfer};
    add(Primitive("ellipsoid", {Arg("radii", ArgType::Vec3, Limit::Positive, "[0.5 0.5 0.5]", "the radius along X, Y and Z")}, "(ellipsoid radii)",
                  "An ellipsoid with radius `x`, `y`, `z` of `radii` along each axis."));
    {
        NodeSpec& n = add(Primitive("capsule",
                                    {Arg("r", ArgType::Float, Limit::Positive, "0.25", "the radius"),
                                     Arg("height", ArgType::Float, Limit::Positive, "1",
                                         "end to end, caps included: at least 2 * r")},
                                    "(capsule r height)",
                                    "A ball of radius `r` swept up and down, `height` tall caps included. *from/to*: the caps' centers."));
        n.fromTo = true;
    }
    {
        NodeSpec& n = add(Primitive("cylinder",
                                    {Arg("r", ArgType::Float, Limit::Positive, "0.5", "the radius"),
                                     Arg("height", ArgType::Float, Limit::Positive, "1", "bottom to top")},
                                    "(cylinder r height)", "Radius `r`, `height` tall; `:round` rounds its rims, `:chamfer` bevels them. *from/to*."));
        n.options = {kRound, kChamfer};
        n.fromTo = true;
    }
    {
        NodeSpec& n = add(Primitive("cone",
                                    {Arg("bottom", ArgType::Float, Limit::NonNegative, "0.5", "the radius at the bottom"),
                                     Arg("top", ArgType::Float, Limit::NonNegative, "0", "the radius at the top"),
                                     Arg("height", ArgType::Float, Limit::Positive, "1", "bottom to top")},
                                    "(cone bottom top height)",
                                    "Radius `bottom` at the bottom and `top` at the top; one radius may be 0. *from/to*."));
        n.fromTo = true;
    }
    {
        NodeSpec& n = add(Primitive("round-cone",
                                    {Arg("bottom", ArgType::Float, Limit::NonNegative, "0.3", "the bottom ball's radius"),
                                     Arg("top", ArgType::Float, Limit::NonNegative, "0.1", "the top ball's radius"),
                                     Arg("height", ArgType::Float, Limit::NonNegative, "0.6", "between the balls' centers")},
                                    "(round-cone bottom top height)",
                                    "A ball of radius `bottom` and one of radius `top`, their centers `height` apart, joined by a "
                                    "cone. *from/to*: the balls' centers."));
        n.fromTo = true;
    }
    add(Primitive("torus",
                  {Arg("r", ArgType::Float, Limit::NonNegative, "0.5", "from the center to the middle of the tube"),
                   Arg("thickness", ArgType::Float, Limit::Positive, "0.1", "the tube's thickness")},
                  "(torus r thickness)", "A ring lying flat in XZ."));
    add(Primitive("hex-prism",
                  {Arg("width", ArgType::Float, Limit::Positive, "1", "across, from side to side"),
                   Arg("height", ArgType::Float, Limit::Positive, "0.5", "bottom to top")},
                  "(hex-prism width height)", "A hexagonal prism, corners on ±X."));
    add(Primitive("pyramid",
                  {Arg("base", ArgType::Float, Limit::Positive, "1", "the square base's width"),
                   Arg("height", ArgType::Float, Limit::Positive, "1", "from the base to the apex")},
                  "(pyramid base height)", "A square base `base` wide, the apex `height` above it."));
    add(Primitive("octahedron", {Arg("r", ArgType::Float, Limit::Positive, "0.5", "from the center to each corner")}, "(octahedron r)",
                  "Eight triangles, a corner on each axis: a cut gem, two pyramids base to base."));
    add(Primitive("capped-torus",
                  {Arg("r", ArgType::Float, Limit::Positive, "0.5", "from the center to the middle of the tube"),
                   Arg("thickness", ArgType::Float, Limit::Positive, "0.1", "the tube's thickness"),
                   Arg("aperture", ArgType::Float, Limit::Positive, "180",
                       "how much of the ring is there, in degrees, at most 360")},
                  "(capped-torus r thickness aperture)",
                  "Part of a ring lying flat in XZ, centered on +Z, its ends round: a handle, a hook, a horseshoe."));
    add(Primitive("tube",
                  {Arg("r", ArgType::Float, Limit::Positive, "0.5", "from the axis to the middle of the wall"),
                   Arg("thickness", ArgType::Float, Limit::Positive, "0.05", "the wall's thickness"),
                   Arg("height", ArgType::Float, Limit::Positive, "1", "bottom to top")},
                  "(tube r thickness height)", "A pipe along Y, open at both ends: a ring, a sleeve, a can without its lids."));
    add(Primitive("bowl",
                  {Arg("r", ArgType::Float, Limit::Positive, "0.5", "the sphere's radius, to the middle of the wall"),
                   Arg("cut", ArgType::Float, Limit::Any, "0", "the rim's height above the sphere's center, from -r to r"),
                   Arg("thickness", ArgType::Float, Limit::Positive, "0.04", "the wall's thickness")},
                  "(bowl r cut thickness)",
                  "A hollow sphere cut level at `cut`, the part below kept: a bowl, a cup, a dome upside down. Its origin is "
                  "the sphere's center, its bottom at -`r`."));
    add(Primitive("helix",
                  {Arg("r", ArgType::Float, Limit::Positive, "0.3", "from the axis to the middle of the bar"),
                   Arg("pitch", ArgType::Float, Limit::Positive, "0.1", "how far it rises per turn"),
                   Arg("height", ArgType::Float, Limit::Positive, "1", "bottom to top, the ends cut flat"),
                   Arg("thickness", ArgType::Float, Limit::Positive, "0.03", "the bar's thickness, less than the pitch")},
                  "(helix r pitch height thickness)", "A coil spring along Y. Close to exact while `pitch` is small next to `r`."));
    add(Primitive("beam",
                  {Arg("from", ArgType::Vec3, Limit::Any, "[0 0 0]", "one end's middle"),
                   Arg("to", ArgType::Vec3, Limit::Any, "[0 1 0]", "the other end's middle"),
                   Arg("section", ArgType::Vec2, Limit::Positive, "[0.1 0.1]",
                       "across, level, and the other way, in the plane of the beam and the vertical")},
                  "(beam from to section)",
                  "A box from `from` to `to`, `section` its cross section: a leg, a rafter, a brace, a plank at an angle; "
                  "`:round` rounds its edges, `:chamfer` bevels them. Upright, `section` is along X and Z."))
        .options = {kRound, kChamfer};
    add(Primitive("half-space", {Arg("normal", ArgType::Direction3, Limit::Any, "[0 1 0]", "the plane's normal")}, "(half-space normal)",
                  "Everything on the side of a plane through the origin that `normal` points away from; `:offset` moves the "
                  "plane along `normal`. Infinite: use it to cut or paint."))
        .options = {Option("offset", Limit::Any, "0", "moves the plane this far along the normal")};

    // --- Profiles
    add(Profile("circle", {Arg("r", ArgType::Float, Limit::Positive, "0.5", "the radius")}, "(circle r)", "A circle."));
    add(Profile("rectangle", {Arg("size", ArgType::Vec2, Limit::Positive, "[1 1]", "width and height")}, "(rectangle size)",
                "A rectangle; `:round` rounds its corners, `:chamfer` bevels them."))
        .options = {kRound, kChamfer};
    add(Profile("triangle",
                {Arg("a", ArgType::Vec2, Limit::Any, "[-0.5 0]",
                     "a corner"), Arg("b", ArgType::Vec2, Limit::Any, "[0.5 0]", "a corner"),
                 Arg("c", ArgType::Vec2, Limit::Any, "[0 1]", "a corner")},
                "(triangle a b c)", "A triangle through three corners."));
    {
        NodeSpec& n = add(Profile("polygon", {Constant("corners", ArgType::Vec2, Limit::Any, "[[-0.5 0] [0.5 0] [0 1]]", "the corners, in order")},
                                  "(polygon corners...)", "A closed polygon through its corners, in order; it may be concave."));
        n.variadic = true;
        n.minVariadic = 3;
    }
    add(Profile("trapezoid",
                {Arg("bottom", ArgType::Float, Limit::NonNegative, "1", "the width at the bottom"),
                 Arg("top", ArgType::Float, Limit::NonNegative, "0.5", "the width at the top"),
                 Arg("height", ArgType::Float, Limit::Positive, "1", "bottom to top")},
                "(trapezoid bottom top height)", "A trapezoid symmetric about Y."));
    add(Profile("regular-polygon",
                {Arg("r", ArgType::Float, Limit::Positive, "0.5", "from the center to each corner"),
                 Constant("sides", ArgType::Int, Limit::Positive, "6", "how many sides, at least 3")},
                "(regular-polygon r sides)", "A regular polygon, a corner on +Y: 5 a pentagon, 6 a hexagon, 8 an octagon."));
    add(Profile("ellipse", {Arg("radii", ArgType::Vec2, Limit::Positive, "[0.5 0.3]", "the radius along X and along Y")}, "(ellipse radii)",
                "An ellipse."));
    add(Profile("star",
                {Arg("r", ArgType::Float, Limit::Positive, "0.5", "from the center to each tip"),
                 Arg("inner", ArgType::Float, Limit::Positive, "0.2", "from the center to each corner between two tips"),
                 Constant("points", ArgType::Int, Limit::Positive, "5", "how many tips, at least 2")},
                "(star r inner points)", "A star, a tip on +Y."));
    add(Profile("stairs",
                {Arg("step", ArgType::Vec2, Limit::Positive, "[0.25 0.2]", "each step's depth along X and height"),
                 Arg("count", ArgType::Int, Limit::Positive, "4", "how many steps")},
                "(stairs step count)",
                "A flight of steps rising toward +X from the origin, solid underneath down to y = 0 and back to its top "
                "step. Extrude it for a staircase."));
    add(Profile("squircle",
                {Arg("size", ArgType::Vec2, Limit::Positive, "[1 1]", "its width and height"),
                 Arg("n", ArgType::Float, Limit::Positive, "4",
                     "how square: 2 is an ellipse, 4 a squircle, higher squarer")},
                "(squircle size n)", "A rectangle with soft, continuously curving sides: a cushion, a tile, a screen."));
    add(Profile("lens",
                {Arg("width", ArgType::Float, Limit::Positive, "0.4", "across, along X"),
                 Arg("height", ArgType::Float, Limit::Positive, "1", "tip to tip, along Y")},
                "(lens width height)", "Pointed at both ends, where two circles meet: a leaf, a seed, an eye."));
    add(Profile("egg",
                {Arg("r", ArgType::Float, Limit::Positive, "0.5", "the round bottom's radius"),
                 Arg("top", ArgType::Float, Limit::Positive, "0.25", "the top's radius, less than `r`")},
                "(egg r top)",
                "An egg standing up: a circle of radius `r` at the origin, narrowing to a round top `top` in radius, "
                "1.73 (`r` - `top`) + `top` above the origin. Revolve it for an egg, a pear, a gourd."));
    add(Profile("pie",
                {Arg("r", ArgType::Float, Limit::Positive, "0.5", "the radius"),
                 Arg("aperture", ArgType::Float, Limit::Positive, "90", "the slice's angle, in degrees, at most 360")},
                "(pie r aperture)", "A slice of a circle, centered on +Y, its point at the origin."));

    // --- Curves
    auto curve = [&](NodeSpec n) -> NodeSpec& {
        n.category = Category::Curve;
        return add(std::move(n));
    };
    const ArgSpec closed = Arg("closed", ArgType::Bool, Limit::Any, "false", "whether the last point joins back to the first");
    {
        NodeSpec& n = curve(Primitive(
            "polyline",
            {closed, Arg("round", ArgType::FloatList, Limit::NonNegative, "0",
                         "rounds every corner: cuts it back this far along both segments and bends round by way of the "
                         "corner, a quadratic curve tangent to both. A list gives each point's corner its own, one per "
                         "point, the ends' unused on an open polyline; 0 keeps a corner sharp"),
             Arg("points", ArgType::Point, Limit::Any, "[[0 0] [1 0]]", "the points it runs through, in order")},
            "(polyline closed round points...)", "Straight segments through the points, in order."));
        n.variadic = true;
        n.minVariadic = 2;
    }
    {
        NodeSpec& n = curve(Primitive(
            "spline", {closed, Arg("points", ArgType::Point, Limit::Any, "[[0 0] [0.5 0.5] [1 0]]", "the points that guide it, in order")},
            "(spline closed points...)",
            "A smooth curve guided by its points: a hose, a tail, the outline of a leaf. It runs through the midpoint "
            "between each two points, bending toward each point between (a quadratic B-spline), and starts and ends on "
            "the first and last points. It passes near the points, not through them; `bezier` gives exact control."));
        n.variadic = true;
        n.minVariadic = 3;
    }
    {
        NodeSpec& n = curve(Primitive(
            "bezier",
            {closed, Arg("points", ArgType::Point, Limit::Any, "[[0 0] [0.5 0.5] [1 0]]",
                         "anchor, control, anchor, control, anchor...: an odd number, or an even one closed")},
            "(bezier closed points...)",
            "Quadratic Bezier segments, each from an anchor to the next, bending toward the control point between."));
        n.variadic = true;
        n.minVariadic = 3;
    }
    curve(Primitive("arc-curve",
                    {Arg("r", ArgType::Float, Limit::Positive, "0.5", "the radius"),
                     Arg("from-deg", ArgType::Float, Limit::Any, "0", "where it starts, in degrees from +X"),
                     Arg("to-deg", ArgType::Float, Limit::Any, "180", "where it ends: counterclockwise when greater")},
                    "(arc-curve r from-deg to-deg)", "Part of a circle about the origin, in the XY plane: a 2D curve."));

    // --- Conversions: curves made into profiles, profiles into shapes
    // What takes curves samples a curve that is a function into this many straight segments.
    const ArgSpec segments = Constant("segments", ArgType::Int, Limit::Positive, "64",
                                      "how many straight segments a curve that is a function is made of, sampled evenly in t");
    {
        NodeSpec& n = add(Primitive("fill", {}, "(fill curves...)",
                                    "The inside of one or more 2D curves. An open curve is closed by a straight line from its "
                                    "end back to its start, so a lathe outline can be drawn from the axis, around, and back to "
                                    "it. With several, a point is inside when an odd number of them surround it: a curve inside "
                                    "another cuts a hole, as in the letter O. Exact."));
        n.category = Category::Solid;
        n.makes = Type::Profile;
        n.children = Children::Curves;
        n.curveKind = Type::Curve2;
        n.minChildren = 1;
        n.options = {segments};
    }
    {
        NodeSpec& n = add(Primitive("stroke",
                                    {Arg("thickness", ArgType::Float, Limit::Positive, "0.02", "the band's thickness at the curve's start"),
                                     Arg("taper", ArgType::Float, Limit::NonNegative, "1",
                                         "its thickness at the end, as a fraction of the start's, changing evenly along it")},
                                    "(stroke thickness taper curve)",
                                    "A band along a 2D curve, its ends round: a line drawn with a pen, open or closed. Exact for "
                                    "an even thickness, close while it tapers gently."));
        n.category = Category::Solid;
        n.makes = Type::Profile;
        n.children = Children::Curves;
        n.curveKind = Type::Curve2;
        n.minChildren = n.maxChildren = 1;
        n.options = {segments};
    }
    {
        NodeSpec& n = add(Primitive("wire",
                                    {Arg("r", ArgType::Float, Limit::NonNegative, "0.02", "the radius at the curve's start"),
                                     Arg("taper", ArgType::Float, Limit::NonNegative, "1",
                                         "the radius at the end, as a fraction of the start's, changing evenly along it"),
                                     Arg("curve", ArgType::Curve, Limit::Any, "(polyline :points [[0 -0.5 0] [0 0.5 0]])",
                                         "the curve it runs along; a 2D one lies in the XY plane")},
                                    "(wire r taper curve)",
                                    "A round tube along a curve, its ends round: a cable, a hose, a bent pipe, a handle, a "
                                    "stem, a tail. Its joints are round where a polyline bends. Exact for an even radius, close "
                                    "while it tapers gently."));
        n.category = Category::Solid;
        n.options = {segments};
    }
    {
        NodeSpec& n = add(Primitive("extrude", {Arg("depth", ArgType::Float, Limit::Positive, "1", "the thickness along Z")},
                                    "(extrude depth profile)",
                                    "A profile pushed along Z, `depth` thick, centered on Z = 0; `:round` rounds the edges where "
                                    "its sides meet its faces, `:chamfer` bevels them."));
        n.options = {kRound, kChamfer};
        n.category = Category::Solid;
        n.children = Children::OneProfile;
        n.minChildren = n.maxChildren = 1;
    }
    {
        NodeSpec& n = add(Primitive("revolve", {Arg("offset", ArgType::Float, Limit::Any, "0", "subtracted from the distance to the axis")},
                                    "(revolve offset profile)",
                                    "A profile spun about Y: a point `d` from the axis at height `y` reads the profile at "
                                    "`(d - offset, y)`."));
        n.category = Category::Solid;
        n.children = Children::OneProfile;
        n.minChildren = n.maxChildren = 1;
    }
    {
        NodeSpec& n = add(Primitive("loft",
                                    {Arg("length", ArgType::Float, Limit::Positive, "1", "along Z, centered on Z = 0, like extrude's depth"),
                                     Arg("at", ArgType::FloatList, Limit::NonNegative, "[]",
                                         "where each profile sits, as a fraction of the length from its start, 0 to 1 and "
                                         "rising; left out, evenly spaced from end to end")},
                                    "(loft length at profiles...)",
                                    "Profiles placed along Z and blended from one to the next, its ends flat: a bottle's "
                                    "neck from square to round, a blade from its tang to its point, a column's swelling "
                                    "shaft. Close while neighbouring profiles differ gently over their distance apart; "
                                    "every sample evaluates every profile."));
        n.category = Category::Solid;
        n.children = Children::Profiles;
        n.minChildren = 2;
    }
    {
        NodeSpec& n = add(Primitive(
            "sweep",
            {Arg("curve", ArgType::Curve, Limit::Any, "(polyline :points [[0 0 -0.5] [0 0 0.5]])",
                 "the curve it runs along; a 2D one lies in the XY plane"),
             Constant("up", ArgType::Direction3, Limit::Any, "[0 1 0]", "the direction the profile's Y keeps as near as it can"),
             Arg("twist", ArgType::Float, Limit::Any, "0", "how far the profile turns about the curve from its start to its end, in degrees"),
             Arg("scale", ArgType::Vec2, Limit::Positive, "[1 1]", "the profile's scale at the curve's start and at its end"),
             Arg("at", ArgType::FloatList, Limit::NonNegative, "[]",
                 "with several profiles, where each sits along the curve, as a fraction of its length, 0 to 1 and rising; "
                 "left out, evenly spaced from end to end")},
            "(sweep curve up twist scale at profiles...)",
            "A profile moved along a curve: a moulding, a handrail, a gutter, a blade's edge, a tendril. The profile's X runs "
            "to the curve's side and its Y as near `:up` as the curve allows; an open curve's ends are flat. Several "
            "profiles blend from one to the next, as in `loft`. Exact for one profile while the curve bends more gently "
            "than the profile is wide; keep the curve from running along `:up`."));
        n.category = Category::Solid;
        n.children = Children::Profiles;
        n.minChildren = 1;
        n.options = {segments};
    }

    // --- Operations
    const ArgSpec k = Arg("k", ArgType::Float, Limit::Positive, "0.05", "the size of the blend, in meters");
    add(Operation("union", {}, Children::Geometry, 1, "(union a b ...)", "Inside any. A plain list of shapes is a union too."));
    const ArgSpec paint = Arg("paint", ArgType::Float, Limit::NonNegative, "1",
                              "how much of the blend the materials blend over, 0 to 1: 0 a sharp seam in its middle");
    add(Operation("smooth-union", {k}, Children::Geometry, 1, "(smooth-union k a b ...)",
                  "A union, the joints blended, and their materials with them; `:paint` narrows where the materials "
                  "blend, so a smooth joint can keep a sharp line between two paints."))
        .options = {paint};
    add(Operation("intersect", {}, Children::Geometry, 1, "(intersect a b ...)", "Inside all."));
    add(Operation("smooth-intersect", {k}, Children::Geometry, 1, "(smooth-intersect k a b ...)",
                  "Inside all, the edges blended, and their materials with them; `:paint` narrows where the materials "
                  "blend."))
        .options = {paint};
    add(Operation("subtract", {}, Children::Geometry, 1, "(subtract a b ...)", "`a` without the rest; the cut keeps `a`'s material."));
    add(Operation("smooth-subtract", {k}, Children::Geometry, 1, "(smooth-subtract k a b ...)", "A subtract, the cut's edges blended."));
    const ArgSpec chamfer = Arg("size", ArgType::Float, Limit::Positive, "0.05", "how wide the flat is, in meters");
    add(Operation("chamfer-union", {chamfer}, Children::Geometry, 1, "(chamfer-union size a b ...)",
                  "A union, its joints filled with a flat at 45 degrees: a weld, a fillet in wood."));
    add(Operation("chamfer-intersect", {chamfer}, Children::Geometry, 1, "(chamfer-intersect size a b ...)",
                  "Inside all, the edges cut flat at 45 degrees: a bevelled block."));
    add(Operation("chamfer-subtract", {chamfer}, Children::Geometry, 1, "(chamfer-subtract size a b ...)",
                  "A subtract, the cut's edges bevelled flat at 45 degrees: a countersunk hole."));
    add(Operation("xor", {}, Children::Geometry, 1, "(xor a b ...)", "Inside one but not both: where two overlap is empty."));
    {
        NodeSpec& n = add(Operation("morph", {Arg("t", ArgType::Float, Limit::Any, "0.5", "how far from `a` to `b`, 0 to 1")},
                                    Children::Geometry, 2, "(morph t a b)",
                                    "Partway from one shape to another, painted as `a` until halfway and as `b` after."));
        n.maxChildren = 2;
    }
    {
        // The evaluator reads paint itself: its output is a materialize, or with a region a paint of the region and
        // the shapes' union.
        NodeSpec& n = add(Operation("paint", {Required("slot", ArgType::Slot, "the material slot: @wood, @iron/hoops")},
                                    Children::Shapes, 1, "(paint :region @slot ...)",
                                    "The shapes, painted with the material slot `@slot`, which the scene binds to a material: "
                                    "by default the material file named like the slot, without its variant. Without `:region`, all "
                                    "of them, but what a paint inside paints already: the innermost wins. With it, their surface "
                                    "inside the region, over whatever paints it there already."));
        n.options = {Arg("region", ArgType::Region, Limit::Any, "", "where it paints; it adds nothing to the shape")};
    }
    add(Operation("join", {}, Children::Curves, 1, "(join a b ...)",
                  "The curves one after another. A gap between one's end and the next's start is bridged by a straight "
                  "segment."))
        .options = {segments};
    {
        NodeSpec& n = add(Operation("reverse", {}, Children::Curves, 1, "(reverse curve)",
                                    "The same curve, run from its end to its start."));
        n.maxChildren = 1;
        n.options = {segments};
    }

    // --- Operations that take one thing
    // The output's form of a paint without a region; a file writes paint.
    add(SingleOperation("materialize", {Required("material", ArgType::String, "the material's slot")}, Children::Shapes,
                        "(materialize slot ...)", "Painted with the slot's material; the innermost wins."))
        .internal = true;
    add(SingleOperation("translate", {Arg("offset", ArgType::Vec3, Limit::Any, "[0 0 0]", "the offset")}, Children::Shapes, "(translate offset ...)",
                 "Moved by `offset`."));
    add(SingleOperation("translate", {Arg("offset", ArgType::Vec2, Limit::Any, "[0 0]", "the offset")}, Children::Profiles, "(translate offset profile...)",
                 "A profile moved by `offset`."));
    add(SingleOperation("rotate",
                 {Arg("axis", ArgType::Direction3, Limit::Any, "[0 1 0]", "the direction to turn about"),
                  Arg("deg", ArgType::Float, Limit::Any, "0", "the angle, by the right-hand rule")},
                 Children::Shapes, "(rotate axis deg ...)", "Turned by `deg` degrees about `axis`. Nested ones apply innermost first."));
    add(SingleOperation("rotate", {Arg("deg", ArgType::Float, Limit::Any, "0", "the angle, counterclockwise")}, Children::Profiles,
                 "(rotate deg profile...)", "A profile turned in the XY plane."));
    add(SingleOperation("scale", {Arg("factor", ArgType::FloatOrVec3, Limit::Positive, "1", "the factor, or one per axis")}, Children::Shapes,
                 "(scale factor ...)",
                 "Scaled by `factor`, a float, or a vec3 to scale each axis on its own. An uneven scale makes the march slower, the "
                 "more the farther apart its factors."));
    add(SingleOperation("scale", {Arg("factor", ArgType::FloatOrVec2, Limit::Positive, "1", "the factor, or one per axis")}, Children::Profiles,
                 "(scale factor profile...)", "A profile scaled."));
    {
        NodeSpec& n = add(SingleOperation("mirror", {Arg("normal", ArgType::Direction3, Limit::Any, "[1 0 0]", "a mirror plane's normal")},
                                   Children::Shapes, "(mirror normal... ...)",
                                   "The shapes and their mirror image across the plane through the origin facing each normal. "
                                   "Model them on the side the normals point to."));
        n.variadic = true;
    }
    {
        NodeSpec& n = add(SingleOperation("mirror", {Arg("normal", ArgType::Direction2, Limit::Any, "[1 0]", "a mirror line's normal")},
                                   Children::Profiles, "(mirror normal... profile...)", "A profile and its mirror images."));
        n.variadic = true;
    }
    add(SingleOperation("repeat",
                 {Arg("spacing", ArgType::Vec3, Limit::NonNegative, "[1 1 1]",
                      "the distance between copies along each axis"),
                  Constant("counts", ArgType::Counts3, Limit::Positive, "[1 1 1]", "how many copies along each axis")},
                 Children::Shapes, "(repeat spacing counts ...)",
                 "Copies on a grid, centered on the origin. A count of 1 is not repeated. Each copy must stay inside its own "
                 "cell."));
    {
        NodeSpec& n = add(SingleOperation("scatter",
                                   {Arg("spacing", ArgType::Vec3, Limit::NonNegative, "[1 1 1]",
                                        "the distance between cells along each axis"),
                                    Constant("counts", ArgType::Counts3, Limit::Positive, "[1 1 1]",
                                        "how many copies along each axis"),
                                    Arg("jitter", ArgType::Vec3, Limit::NonNegative, "[0 0 0]",
                                        "how far each copy may move along each axis"),
                                    Arg("turn", ArgType::Float, Limit::NonNegative, "0",
                                        "how far each copy may turn about Y, in degrees")},
                                   Children::Shapes, "(scatter spacing counts jitter turn ...)",
                                   "Copies on a grid like `repeat`'s, each moved and turned a little, differently, by a hash "
                                   "of its place: a field of cabbages, cobblestones, a shelf of uneven books. Each copy, moved "
                                   "and turned, must stay inside its own cell; `:seed` picks another arrangement."));
        n.options = {Arg("seed", ArgType::Int, Limit::NonNegative, "0", "another seed, another arrangement")};
    }
    add(SingleOperation("repeat-polar", {Constant("count", ArgType::Int, Limit::Positive, "6", "how many copies")}, Children::Shapes,
                 "(repeat-polar count ...)",
                 "Copies turned evenly about Y. Model the first copy on +X. With `:mirror true` each copy is the mirror "
                 "image of itself across its middle: model the half toward +Z, within half a copy's turn of +X: a "
                 "rosette, a wheel's spokes, a turret's crenellations."))
        .options = {Constant("mirror", ArgType::Bool, Limit::Any, "false", "whether each copy is mirrored across its middle")};
    add(SingleOperation("repeat-along",
                        {Arg("curve", ArgType::Curve, Limit::Any, "(polyline :points [[0 0 -0.5] [0 0 0.5]])",
                             "the curve the copies are spaced along; a 2D one lies in the XY plane"),
                         Constant("count", ArgType::Int, Limit::Positive, "8", "how many copies"),
                         Constant("up", ArgType::Direction3, Limit::Any, "[0 1 0]", "the direction each copy's Y keeps as near as it can")},
                        Children::Shapes, "(repeat-along curve count up ...)",
                        "Copies spaced evenly along a curve by its length, each turned to it, from end to end of an open "
                        "curve and all round a closed one: fence posts, rivets, teeth, balusters, beads on a string. Model "
                        "one copy at the origin, facing +Z, its Y up. Costs one copy, like `repeat`, so each copy must stay "
                        "within its own stretch of curve. Along a quadratic segment, the copies are spaced by its own "
                        "parameter, close to evenly while its control point sits near the middle."))
        .options = {segments};
    add(SingleOperation("elongate", {Arg("length", ArgType::Vec3, Limit::NonNegative, "[0 0 0]", "how far along each axis")}, Children::Shapes,
                 "(elongate length ...)", "Pulled apart along each axis, the cross section at the origin filling the gap."));
    add(SingleOperation("taper",
                 {Arg("bottom", ArgType::Float, Limit::Positive, "1", "the scale across X and Z at the bottom"),
                  Arg("top", ArgType::Float, Limit::Positive, "1", "the scale across at the top"),
                  Arg("height", ArgType::Float, Limit::Positive, "1",
                      "from the bottom, y = -height / 2, to the top, +height / 2")},
                 Children::Shapes, "(taper bottom top height ...)",
                 "Scaled across X and Z by `bottom` at the bottom and `top` at the top, linearly in between, and beyond each "
                 "end as at that end: a box tapers to a plinth, a cylinder to a cone, a vase narrows to its neck."));
    add(SingleOperation("shear", {Arg("slope", ArgType::Vec2, Limit::Any, "[0 0]", "how far it slants along X and along Z per meter up")},
                 Children::Shapes, "(shear slope ...)",
                 "Slanted: each point moved along X and Z by `slope` times its height, the bottom staying put at y = 0: a "
                 "leaning tower, a parallelogram, italic letters."));
    add(SingleOperation("twist", {Arg("deg-per-meter", ArgType::Float, Limit::Any, "0", "the turn per meter along Y")}, Children::Shapes,
                 "(twist deg-per-meter ...)", "Twisted about Y."));
    {
        NodeSpec& n = add(SingleOperation("bend", {Arg("deg-per-meter", ArgType::Float, Limit::Any, "0", "the turn per meter along its axis")},
                                          Children::Shapes, "(bend deg-per-meter ...)",
                                          "Bent along its axis, X unless given, curling toward `:up`, Y unless given: an arch, "
                                          "a horn, a cape. Turn per meter `deg-per-meter`, about the origin."));
        n.up = Constant("up", ArgType::Direction3, Limit::Any, "[0 1 0]",
                        "the direction it curls toward, Y unless given: across the axis");
    }
    add(SingleOperation("inflate", {Arg("d", ArgType::Float, Limit::NonNegative, "0", "how far")}, Children::Geometry, "(inflate d ...)",
                 "Grown by `d` all round, its outside edges and corners rounded with that radius: a box 1 m across becomes "
                 "1 + 2 `d` across, its edges round."));
    add(SingleOperation("shrink", {Arg("d", ArgType::Float, Limit::NonNegative, "0", "how far")}, Children::Geometry, "(shrink d ...)",
                 "Made smaller by `d` all round, its inside corners rounded with that radius; parts thinner than 2 `d` "
                 "vanish: an inset, a lip within a plate. Exact where the distance is: primitives, `fill`, `extrude`."));
    add(SingleOperation("skin",
                 {Arg("thickness", ArgType::Float, Limit::Positive, "0.05", "the shell's thickness"),
                  Constant("side", ArgType::Int, Limit::Any, "-1", "-1 inside the surface, 0 centered on it, 1 outside it")},
                 Children::Geometry, "(skin thickness side ...)",
                 "Hollowed into a shell `thickness` thick: inside the surface, so the size stays, unless `:side` says "
                 "otherwise. A solid's shell is closed: cut it open to see in. A profile's is its outline, a frame."));
    add(SingleOperation("displace",
                        {Constant("volume", ArgType::String, Limit::Any, "\"\"", "the volume's name: a file in a volumes/ folder"),
                         Arg("amplitude", ArgType::Float, Limit::Any, "0.001",
                             "how far, in meters, where the mask is whole: out above 0, carved in below"),
                         Arg("coverage", ArgType::Float, Limit::Any, "0.5", "how much of the surface the mask covers, 0 to 1"),
                         Arg("softness", ArgType::Float, Limit::Positive, "0.1",
                             "how gradually the mask rises at its edges, as a share of the field's values: 0.02 sharp, 0.3 soft"),
                         Arg("scale", ArgType::Float, Limit::Positive, "0.25", "meters per repeat of the volume"),
                         Arg("seed", ArgType::Float, Limit::Any, "0", "another seed turns and moves the pattern")},
                        Children::Shapes, "(displace volume amplitude coverage softness scale seed ...)",
                        "The surface moved along its normal by a volume, a tileable 3D field: by `amplitude` where the "
                        "mask is whole, the mask the field thresholded so that `coverage` of the surface is in it. Rust "
                        "eating into metal, dents, pits, worn stone. The material at a hit reads how much it moved there, "
                        "`(displacement)`, so the paint follows the relief. It reads the point as it stands: put it inside "
                        "what moves, a `rotate`, `bend` or `twist`, and the relief sticks to the part. Nested ones add."));
    add(SingleOperation("ripple",
                 {Arg("amplitude", ArgType::Float, Limit::Any, "0.01", "how far in and out"),
                  Arg("frequency", ArgType::Float, Limit::Positive, "10", "waves per meter")},
                 Children::Shapes, "(ripple amplitude frequency ...)", "Sine waves on the surface."));
    add(SingleOperation("displace-noise",
                 {Arg("amplitude", ArgType::Float, Limit::Any, "0.01", "how far in and out"),
                  Arg("frequency", ArgType::Float, Limit::Positive, "10", "noise cells per meter"),
                  Constant("octaves", ArgType::Int, Limit::Positive, "2", "how many layers, each twice as fine")},
                 Children::Shapes, "(displace-noise amplitude frequency octaves ...)", "Fractal noise on the surface."));
    // The output's form of :align; a file writes :align on the node instead.
    add(SingleOperation("align", {Arg("anchor", ArgType::Vec3, Limit::Any, "[0 0 0]", "the point of the box put at the origin")},
                        Children::Shapes, "(align anchor ...)", "Moved so the anchor's point of its box is at the origin."))
        .internal = true;
    add(SingleOperation("align", {Arg("anchor", ArgType::Vec2, Limit::Any, "[0 0]", "the point of the box put at the origin")},
                        Children::Profiles, "(align anchor profile...)", "A profile moved so the anchor's point of its box is at the origin."))
        .internal = true;

    // What each operation does.
    auto kind = [&](Kind k, std::initializer_list<const char*> names) {
        for (NodeSpec& n : nodes)
            for (const char* name : names)
                if (n.name == name) n.kind = k;
    };
    kind(Kind::Combines, {"union", "smooth-union", "intersect", "smooth-intersect", "subtract", "smooth-subtract", "chamfer-union",
                          "chamfer-intersect", "chamfer-subtract", "xor", "morph", "join"});
    for (NodeSpec& n : nodes)
        if (n.name == "translate" || n.name == "rotate" || n.name == "scale") n.curves = true;
    kind(Kind::MovesSpace, {"align", "translate", "rotate", "scale", "mirror", "repeat", "scatter", "repeat-polar", "repeat-along", "elongate", "taper",
                            "shear", "twist", "bend"});
    kind(Kind::ChangesSurface, {"inflate", "shrink", "skin", "displace", "ripple", "displace-noise"});
    kind(Kind::Paints, {"materialize", "paint"});

    // :axis on the nodes built along a direction of their own, which is its default.
    auto axis = [&](std::initializer_list<const char*> names, ArgType type, const char* native, const char* doc) {
        for (NodeSpec& n : nodes)
            for (const char* name : names)
                if (n.name == name) n.axis = Constant("axis", type, Limit::Any, native, doc);
    };
    axis({"cylinder", "capsule", "cone", "round-cone", "tube", "helix", "torus", "capped-torus", "bowl", "hex-prism", "pyramid",
          "revolve"},
         ArgType::Direction3, "[0 1 0]", "the direction its axis points, Y unless given: turned by the shortest turn");
    axis({"extrude", "loft"}, ArgType::Direction3, "[0 0 1]", "the direction it is pushed along, Z unless given");
    axis({"bend"}, ArgType::Direction3, "[1 0 0]", "the direction it bends along, X unless given");
    axis({"repeat-polar", "twist", "taper"}, ArgType::Direction3, "[0 1 0]",
         "the axis it works about, Y unless given; its shapes are turned onto Y by the shortest turn, and back");
    axis({"lens", "egg", "pie", "trapezoid", "star"}, ArgType::Direction2, "[0 1]",
         "the direction its own axis points, +Y unless given");
    axis({"stairs"}, ArgType::Direction2, "[1 0]", "the direction its own axis points, +X unless given");
    // :align on what has a box of its own: the primitives but a half-space, the profiles, and the solids made of
    // profiles.
    for (NodeSpec& n : nodes) {
        bool solid = n.name == "extrude" || n.name == "revolve" || n.name == "loft";
        if ((n.category == Category::Primitive && n.name != "half-space" && n.name != "beam" && !n.internal) || solid)
            n.align = Arg("align", ArgType::Vec3, Limit::Any, "[0 0 0]",
                          "the point of its box put at the origin, -1 to 1 on each axis: [0 -1 0] stands it on the floor");
        if (n.category == Category::Profile && !n.internal)
            n.align = Arg("align", ArgType::Vec2, Limit::Any, "[0 0]",
                          "the point of its box put at the origin, -1 to 1 on each axis: [-1 -1] its lower left corner");
    }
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

}  // namespace slime
