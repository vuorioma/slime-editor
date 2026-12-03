#include "seal/Docs.h"

#include "seal/Builtins.h"
#include "seal/Math.h"
#include "seal/Version.h"

#include <algorithm>
#include <cctype>
#include <format>
#include <functional>

namespace seal {

namespace {

// --- Building blocks

// Prose as written in a raw string: its lines joined, its spaces collapsed.
std::string Prose(std::string_view text) {
    std::string out;
    bool space = false;
    for (char c : text) {
        if (c == ' ' || c == '\n' || c == '\r' || c == '\t') {
            space = !out.empty();
            continue;
        }
        if (space) out += ' ';
        space = false;
        out += c;
    }
    return out;
}

// Code as written in a raw string: without the line break after the opening quote and the one before the closing.
std::string Code(std::string_view text) {
    if (!text.empty() && text.front() == '\n') text.remove_prefix(1);
    while (!text.empty() && (text.back() == '\n' || text.back() == ' ')) text.remove_suffix(1);
    return std::string(text);
}

class Builder {
public:
    std::vector<DocBlock> blocks;

    void Heading(int level, std::string text) {
        DocBlock b;
        b.kind = DocBlock::Kind::Heading;
        b.level = level;
        b.text = std::move(text);
        blocks.push_back(std::move(b));
    }
    void Paragraph(std::string_view text) {
        DocBlock b;
        b.text = Prose(text);
        blocks.push_back(std::move(b));
    }
    void List(std::initializer_list<std::string_view> items) {
        DocBlock b;
        b.kind = DocBlock::Kind::List;
        for (std::string_view item : items) b.items.push_back(Prose(item));
        blocks.push_back(std::move(b));
    }
    void CodeBlock(std::string_view text) {
        DocBlock b;
        b.kind = DocBlock::Kind::Code;
        b.text = Code(text);
        blocks.push_back(std::move(b));
    }
    void Add(DocBlock b) { blocks.push_back(std::move(b)); }
    void Table(std::vector<std::vector<std::string>> rows) {
        DocBlock b;
        b.kind = DocBlock::Kind::Table;
        b.rows = std::move(rows);
        blocks.push_back(std::move(b));
    }
};

// --- The tables

std::string Join(const std::vector<std::string>& lines, const char* separator) {
    std::string out;
    for (size_t i = 0; i < lines.size(); ++i) out += (i ? separator : "") + lines[i];
    return out;
}

// An argument's row of its built-in's table: Argument, Type, Limits, Default, Meaning.
std::vector<std::string> ArgRow(const ArgSpec& a, bool repeats) {
    std::string type = ArgTypeName(a.type);
    if (repeats) type = std::format("a {}, or a list of them [[...] [...]]", type);
    std::vector<std::string> limits;
    if (a.limit != Limit::Any) limits.push_back(LimitName(a.limit));
    if (a.constant) limits.push_back("constant");
    std::string fallback = a.defaultSource.empty() ? "none" : "`" + a.defaultSource + "`";
    return {"`:" + a.name + "`", type, Join(limits, ", "), fallback, a.doc};
}

// What a built-in takes: its arguments, in the order the output writes them, then what it works on.
DocArgs ArgTable(const NodeSpec& n, std::string caption = "") {
    DocArgs t;
    t.caption = std::move(caption);
    t.rows = {{"Argument", "Type", "Limits", "Default", "Meaning"}};
    for (size_t i = 0; i < n.args.size(); ++i) t.rows.push_back(ArgRow(n.args[i], n.variadic && i + 1 == n.args.size()));
    for (const ArgSpec& o : n.options) t.rows.push_back(ArgRow(o, false));
    if (n.axis) t.rows.push_back(ArgRow(*n.axis, false));
    if (n.up) t.rows.push_back(ArgRow(*n.up, false));
    if (n.align) t.rows.push_back(ArgRow(*n.align, false));
    if (n.fromTo) t.rows.push_back({"`:from`, `:to`", "vec3", "", "none", "the two ends, in place of the height"});
    if (n.children != Children::None) {
        std::string what = ChildrenName(n.children);
        if (n.maxChildren == 2) what = "two shapes";
        t.rows.push_back({"*then*", what, "", "", "what it works on, after its arguments"});
    }
    return t;
}

// How a built-in is written: its arguments as keywords, then what its usage says it takes after them, as in
// (paint :material region shape).
std::string Usage(const NodeSpec& n) {
    std::string inner = n.usage.substr(1, n.usage.size() - 2);
    std::vector<std::string> words;
    for (size_t at = 0; at < inner.size();) {
        size_t end = inner.find(' ', at);
        if (end == std::string::npos) end = inner.size();
        words.push_back(inner.substr(at, end - at));
        at = end + 1;
    }
    std::string out = "(" + n.name;
    for (const ArgSpec& a : n.args) out += " :" + a.name;
    for (size_t i = 1; i < words.size(); ++i) {
        std::string word = words[i];
        if (word.ends_with("...") && word.size() > 3) word = word.substr(0, word.size() - 3);
        bool isArg = std::any_of(n.args.begin(), n.args.end(), [&](const ArgSpec& a) { return a.name == word; });
        if (!isArg) out += " " + words[i];
    }
    return out + ")";
}

std::string Capitalized(std::string text) {
    if (!text.empty()) text[0] = (char)std::toupper(text[0]);
    return text;
}

// The groups the operations are listed in, by what they take.
enum class Group { General, ProfilesAndShapes, Shapes, Curves, Conversions };

Group GroupOf(const NodeSpec& n) {
    if (n.category == Category::Solid) return Group::Conversions;
    if (n.children == Children::Curves) return Group::Curves;
    if (n.name == "translate" || n.name == "rotate" || n.name == "scale") return Group::General;
    bool profiles = FindNodes(n.name).size() > 1 || n.children == Children::Geometry;
    return profiles ? Group::ProfilesAndShapes : Group::Shapes;
}

bool InGroup(const NodeSpec& n, Group group) {
    return (n.category == Category::Operation || n.category == Category::Solid) && GroupOf(n) == group;
}

// The table of the built-ins that belong, in the registry's order, each row with its arguments; an operation's form
// for profiles shares the row of its form for shapes. An operation's description starts with its kind.
DocBlock NodeTable(const std::function<bool(const NodeSpec&)>& belongs) {
    DocBlock table;
    table.kind = DocBlock::Kind::Table;
    table.rows = {{"Form", "What it is"}};
    table.args = {{}};
    for (const NodeSpec& n : Nodes()) {
        if (!belongs(n) || n.internal) continue;
        std::vector<const NodeSpec*> forms = FindNodes(n.name);
        if (forms.size() > 1 && &n == forms[1]) continue;
        std::string usage = "`" + Usage(n) + "`";
        std::string doc = n.kind == Kind::None ? n.doc : std::format("*{}.* {}", Capitalized(KindName(n.kind)), n.doc);
        std::vector<DocArgs> args = {ArgTable(n)};
        if (forms.size() > 1) {
            const NodeSpec& profile = *forms[1];
            usage += "\n`" + Usage(profile) + "`";
            doc += " On a profile: " + std::string(1, (char)std::tolower(profile.doc[0])) + profile.doc.substr(1);
            args.push_back(ArgTable(profile, "On a profile"));
        }
        table.rows.push_back({usage, doc});
        table.args.push_back(std::move(args));
    }
    return table;
}

std::vector<std::vector<std::string>> MathTable() {
    std::vector<std::vector<std::string>> rows = {{"Group", "Functions", "Notes"}};
    for (const MathGroup& g : MathGroups()) {
        std::vector<std::string> names;
        for (const std::string& f : g.functions) names.push_back("`" + f + "`");
        rows.push_back({g.name, Join(names, " "), g.note});
    }
    return rows;
}

// --- The spec

constexpr std::string_view kMushroom = R"seal(
; mushroom.seal
(defshape mushroom []
  "A mushroom, 0.3 m tall, standing on the floor."
  (materialize :material "stem"
    (cylinder :r 0.03 :height 0.2 :align [0 -1 0]))
  (materialize :material "cap"
    (subtract (translate :offset [0 0.18 0] (sphere :r 0.12))
              (half-space :normal [0 1 0] :offset 0.18))))
)seal";

void Language(Builder& d) {
    d.Heading(1, "Part 1: The language");

    d.Heading(2, "Syntax");
    d.Paragraph("A file is a list of S-expressions: forms that are both code and data.");
    d.List({
        R"(**Calls.** `(name :arg value ... shapes...)` calls a built-in or a `defshape`: its arguments, each by its
        keyword, in any order; then the shapes the call works on: `(cylinder :r 0.1 :height 0.5 :round 0.01)`,
        `(smooth-union :k 0.02 a b)`, `(rotate :axis [0 1 0] :deg 90 s)`.)",
        R"(**Every argument is named and has a default.** Leave one out and it takes its default: `(sphere)` is a ball
        of radius 0.5, `(cylinder :height 2)` a cylinder of the default radius, 2 m tall. An argument that takes
        points takes one, or a list of them: `(mirror :normal [1 0 0] ...)`, `(mirror :normal [[1 0 0] [0 0 1]] ...)`,
        `(polygon :corners [[0 0] [1 0] [0 1]])`.)",
        R"(**Values.** `3` is an int, `0.5` a float, `[1 2 3]` a vector, `"steel"` a string, `true` a bool. `;` starts a
        comment.)",
        R"(**Shapes add up.** Shapes listed one after another make one shape, their union: a `defshape`'s body, or any
        list of shapes, `((helm) (gorget) plate)`.)",
    });

    d.Heading(2, "Data types");
    d.Table({
        {"Type", "Written", "Holds"},
        {"`int`", "`3`, `-1`", "a whole number: counts, `for` indices"},
        {"`float`", "`0.5`, `1.`, `1e3`", "a number: sizes, positions, angles"},
        {"`bool`", "`true`, `false`, `(> a b)`", "a condition, for `if`"},
        {"`vec2`, `vec3`, `vec4`", "`[1 2 3]`, `(vec3 1)`", "2 to 4 floats: points, sizes, directions"},
        {"`string`", "`\"steel\"`", "a material name"},
        {"`shape`", "`(sphere :r 0.1)`", "a 3D solid"},
        {"`profile`", "`(circle :r 0.1)`", "a 2D outline, made 3D by `extrude` or `revolve`"},
        {"`curve`", "`(polyline :points [[0 0] [1 0]])`", "a line with no inside, 2D or 3D, made into profiles and shapes"},
        {"`bone`", "a parameter", "a joint of the object's rig, given at run time"},
    });
    d.Paragraph(R"(Values convert as in GLSL: an int becomes a float where one is needed, math between a float and a
        vector applies to every component, and nothing else converts on its own. `/` on two ints divides as ints. A
        direction (an axis to turn about, a plane's normal) is a vector, normalized: `[0 1 0]` is up.)");

    d.Heading(2, "Definitions");
    d.CodeBlock(R"seal(
(defshape name [params] "doc"? body+)    ; a shape; its body is the union of its forms
(defprofile name [params] "doc"? body+)  ; a profile, the same way
(defcurve name [params] "doc"? body+)    ; a curve
(defproxy name [params] body+)           ; a cheap stand-in for shape name, used for its shadows
(def name value)                         ; a number, vector, bool or string for the whole file
(defconst name default)                  ; a constant each object may set: see Constants
(let [a 1.0  b (* a 2)] body)            ; named values for body
)seal");
    d.Paragraph(R"(The file's **main shape** is the `defshape` named like the file: `crate.seal` defines `crate`, and
        `desk_lamp.seal` defines `desk-lamp`. Every other `defshape`, `defprofile` or `defcurve` is a helper, called
        like a built-in, and its body is the kind its definition says: a shape, a profile or a curve.
        A file is all its shape: it has no imports, so a helper another file needs is copied into it. SEAL has no side
        effects: using a `def`, a `let` or a helper call twice is the same as writing its form out twice.)");
    d.Paragraph(R"(A parameter is a name and its default, in a list: `[(center [0 0 0]) (radius 0.05)]`. Types are never
        declared: a parameter's type comes from its default.)");
    d.Paragraph(R"(A helper is called like a built-in, its arguments by keyword, any left out taking their defaults:
        `(fan)`, `(fan :center [0 1 0])`, `(fan :center [0 1 0] :radius 0.08)`.)");
    d.List({
        R"(**Main shape:** its parameters are set by each object at run time. Each has a default, so the shape can be
        shown on its own, except a bone, which is a name alone.)",
        R"(**`defproxy`:** lists the same names as its `defshape`, in the same order, with no defaults.)",
    });

    d.Heading(2, "Run-time parameters");
    d.Paragraph(R"(Each object that uses a shape gives the main shape's parameters their values, which can change while it
        runs: two crates can have different sizes, and a crate can grow, without compiling the file again. The shape's
        bounds follow.)");
    d.List({
        R"(**Run time is contagious.** A value computed from a run-time parameter is run time too: `(* 0.5 size)`
        changes when `size` does. It can go anywhere a number or vector goes.)",
        R"(**What decides how many shapes there are must be constant:** `for` ranges, the corners of `polygon`, the
        counts of `repeat` and `repeat-polar`, and the `octaves` of `noise`. A defconst can go there.)",
    });

    d.Heading(2, "Constants");
    d.CodeBlock(R"seal(
(defconst kind 0)        ; 0 a small tree, 1 a big one
(defconst flutes 16)

(defshape tree []
  (if (= kind 0) (small-tree) (big-tree)))
)seal");
    d.Paragraph(R"(A **defconst** is a named value for the whole file, like a `def`, that each object may set in place of its
        default, which must be a number, a vector or a bool. It is a constant all the same: it can decide how many
        shapes there are and pick between them, and an `if` on it keeps only the branch it picks. An object that sets
        it gets a shape of its own, compiled for its value, so setting it means compiling; a run-time parameter does
        not. Use a defconst for what makes a different shape (a kind, a count, a part of a set), a parameter for what the
        object changes as it runs.)");
    d.List({
        R"(**Of the default's type.** An int defconst takes an int, a bool defconst a bool (or 0 and 1), a vector defconst a
        vector as long.)",
    });

    d.Heading(2, "Repetition and conditions");
    d.CodeBlock(R"seal(
(for [i (range 3)] body)          ; one copy per i = 0, 1, 2: their union
(for [i (range 1 4)] body)        ; i = 1, 2, 3
(for [i (range -1 2 2)] body)     ; i = -1, 1: from, to (not included), step
(for [i [-1 1]] body)             ; each element of a constant vector
(for [p [[0 1 0] [2 1 0]]] body)  ; or of a list of points: p is a vec3
(if condition then else)          ; then or else, two values of one type
(pick i a b c)                    ; the item at a constant index, from 0
)seal");
    d.Paragraph(R"(`if` picks a number, a vector, a shape or a profile, wherever one goes. On a run-time condition both
        branches are kept, and the condition picks one as the object runs. Inside an operation, the copies of `for`
        become separate arguments: `(smooth-union :k 0.01 (for [i (range 3)] ...))` blends the three copies. `pick`
        takes any kind of value, strings too, by an index known when the file compiles, such as a loop's counter:
        `(materialize :material (pick i "red" "green" "blue") ...)`.)");

    d.Heading(2, "Math");
    d.Paragraph("Math works on numbers and vectors, per component, as in GLSL: `(* 0.5 size)`, `(- radius 0.003)`.");
    d.Table(MathTable());
    d.Paragraph("Every error is found when the file compiles, and names the file, the line, the `defshape` and the form.");

}

void Shapes(Builder& d) {
    d.Heading(1, "Part 2: Shapes");

    d.Heading(2, "Conventions");
    d.Paragraph(R"(A shape is a tree. Its leaves are **primitives**: a sphere, a box, a cylinder. **Operations** take shapes
        and make one of them: they combine shapes (add them, cut one from another, blend them), or move, turn, copy
        and paint the one shape they take.)");
    d.List({
        R"(**Meters, full sizes.** A `size`, `height`, `width`, `length`, `depth` or `thickness` is the whole extent,
        end to end: `(box :size [1 2 3])` is 1 m wide, 2 m tall and 3 m deep. Only `r`, `radius` and `radii` are radii.)",
        R"(**Axes.** Right-handed, Y up. +X is the shape's left, +Y up, +Z forward, the way it faces. The floor is
        Y = 0.)",
        R"(**A shape stands on the floor at its origin**, facing +Z.)",
        R"(**Primitives are centered on the origin and stand upright**, along Y: a cylinder is a post, a torus lies flat
        like a ring on a table.)",
        R"(**`:axis` turns a node's own axis**, where it has one: `(cylinder :axis [1 0 0])` lies along X,
        `(extrude :axis [0 1 0] profile)` pushes the profile up from the floor, `(repeat-polar :axis [0 0 1] ...)`
        copies about Z, `(lens :axis [1 0])` points along X. The turn is the shortest one from the node's own axis, its
        default. A constant, and not with `:from` and `:to`, which place a node themselves.)",
        R"(**`:align` places a node by its box** instead of its middle, on the primitives, the profiles and the solids
        made of profiles: each component, -1 to 1, picks a point from the box's low side to its high side, 0 its
        middle. `(box :size [1 2 1] :align [0 -1 0])` stands on the floor; `(rectangle :size [2 1] :align [-1 -1])` has
        its lower left corner at the origin. The box is the node's after `:axis` turns it. It is the node's exact
        extent but for `pie`, `star`, `regular-polygon`, `capped-torus`, `bowl` and a `fill` or `stroke` of a curved
        outline, whose boxes may be larger. Not with `:from` and `:to`.)",
        R"(**Profiles** are 2D, drawn in the XY plane as if on the shape's front.)",
        R"(**Angles are degrees**, and turn by the right-hand rule: `(rotate :axis [0 1 0] :deg 90 ...)` turns +Z to +X. Only the
        math functions take radians.)",
    });

    d.Heading(2, "Primitives");
    d.Paragraph(R"(Arguments have the same names wherever they mean the same: `:r` a radius, `:height`, `:size`,
        `:thickness`. So `cone` and `round-cone` both take `:bottom :top :height`. Those with `:from` and `:to` can
        instead be placed between two points, which replace the height: `(capsule :r 0.05 :from a :to b)`.)");
    d.Paragraph(R"(**Limits.** Sizes are never negative, and greater than 0 unless the table says otherwise. A constant
        outside the limits is an error; a run-time value is not checked, so keep it within them.)");
    d.Paragraph(R"(**Rounding** (`:round`, default 0) rounds the edges with that radius, inside the size, at most half the
        smallest size. **Chamfering** (`:chamfer`, default 0) bevels them flat at 45 degrees instead, cutting that far
        into each face, within the same limit: a crate, an armour plate, a pillar's base. An edge takes one or the
        other.)");
    d.Add(NodeTable([](const NodeSpec& n) { return n.category == Category::Primitive; }));

    d.Heading(3, "Profiles");
    d.Paragraph(R"(2D shapes in the XY plane, centered on the origin. Points and sizes are vec2. `extrude` and `revolve`
        make them 3D.)");
    d.Add(NodeTable([](const NodeSpec& n) { return n.category == Category::Profile; }));

    d.Heading(3, "Curves");
    d.Paragraph(R"(Lines with no inside, never drawn on their own: operations make profiles and shapes of them. A curve's
        points are vec2 for a **2D curve**, in the XY plane, or vec3 for a **3D curve**; mixing them is an error. It runs
        from its first point to its last, and `:closed true` joins the last back to the first. It is made of straight
        lines, circular arcs and quadratic Bezier curves, each with a cheap nearest point, and every sample visits every
        segment: keep a curve to a few dozen.)");
    d.Add(NodeTable([](const NodeSpec& n) { return n.category == Category::Curve; }));

    d.Heading(2, "Operations");
    d.Paragraph(R"(Operations take shapes or profiles and make one from them. They are grouped by what they take. Each is
        one of four kinds, which the rules below name: it **combines** several into one, **moves space** (moves,
        turns, copies or bends what it takes, about the origin), **changes the surface**, or **paints**. One that
        takes one thing and is given several takes their union: `(translate :offset v a b)` moves `a` and `b`
        together, `(subtract a b c)` cuts `b` and `c` from `a`.)");

    d.Heading(3, "General");
    d.Paragraph("Shapes, profiles and curves alike; a profile or a 2D curve moves in its plane.");
    d.Add(NodeTable([](const NodeSpec& n) { return InGroup(n, Group::General); }));

    d.Heading(3, "Profiles and shapes");
    d.Paragraph(R"(Shapes or profiles, but not both at once. The smooth ones take `:k`, the size of the blend.)");
    d.Add(NodeTable([](const NodeSpec& n) { return InGroup(n, Group::ProfilesAndShapes); }));
    d.Paragraph(R"(`mirror`, `repeat` and `repeat-polar` cost the same as one copy, because they fold space: each point is
        moved into one region of space and the shape is evaluated there. So **each copy must stay inside its own region
        of space**, or it is cut where it crosses into the next. For copies that overlap, differ or blend, use
        `for`.)");

    d.Heading(3, "Shapes");
    d.Add(NodeTable([](const NodeSpec& n) { return InGroup(n, Group::Shapes); }));
    d.Paragraph(R"(**Split** marks how a shape breaks into parts, which the engine culls one by one: a ray near the shape
        evaluates only the parts it comes near. Nested splits make a hierarchy. Split where pieces meet with a plain
        union, into parts that overlap little; anything that blends, cuts or paints across two pieces goes in one part.
        A `split` directly under an operation that takes one thing, a union or another `split` makes parts; anywhere
        else it is a plain union.)");

    d.Heading(3, "Curves");
    d.Add(NodeTable([](const NodeSpec& n) { return InGroup(n, Group::Curves); }));
    d.Paragraph(R"(Lines and arcs make one outline when joined, an arc moved into place with `translate`: an arch, a
        bracket, a slot. Each piece starts where the last ends, or a straight segment bridges the gap.)");
    d.CodeBlock(R"seal(
; arch.seal
(defshape arch []
  "An arch 0.6 m wide and 0.7 m tall, 0.2 m deep: two sides and a round top."
  (extrude :depth 0.2
    (fill (join (polyline :points [[0.3 0] [0.3 0.4]])
                (translate :offset [0 0.4] (arc-curve :r 0.3 :from-deg 0 :to-deg 180))
                (polyline :points [[-0.3 0.4] [-0.3 0]])))))
)seal");

    d.Heading(3, "Conversions");
    d.Paragraph("Curves made into profiles, and profiles into shapes.");
    d.Add(NodeTable([](const NodeSpec& n) { return InGroup(n, Group::Conversions); }));
    d.Paragraph(R"(**Revolve** reads the profile at `(d - offset, y)` for a point `d` from the Y axis at height `y`. A
        solid (a column, a vase): offset 0, the profile drawn on +X. A ring: a profile centered on X = 0, offset the
        ring's radius.)");
    d.CodeBlock(R"seal(
(revolve (trapezoid :bottom 0.14 :top 0.08 :height 0.34))  ; a solid column, 0.14 wide at the foot, 0.08 at the top
(revolve :offset 0.3 (circle :r 0.02))                     ; a ring of radius 0.3, 0.04 thick
)seal");

    d.Heading(2, "Bones");
    d.Paragraph(R"(A bone parameter is a joint of the object's rig. `(on-bone :b b s...)` makes its shapes follow that joint,
        rigidly. Model them where they are in the rest pose, in the main shape's coordinates: `(rest b)` is where the
        joint is.)");
    d.CodeBlock("(on-bone :b head (translate :offset (+ (rest head) [0 0.1 0]) (sphere :r 0.12)))");
    d.Paragraph(R"(No operation that moves space goes around `on-bone`: not `translate`, `rotate`, `scale`, `mirror`,
        `repeat` or the others, nor a helper called from inside one. Those that combine, change the surface or paint,
        `split` and `materialize` among them, may enclose it; any operation may go inside it. A rigged shape is not
        scaled as a whole.)");
}

void Examples(Builder& d) {
    d.Heading(2, "Examples");

    d.Heading(3, "A crate");
    d.CodeBlock(R"seal(
; crate.seal
(defshape crate [(size [1 1 1])]
  "A wooden crate standing on the floor, with dark bands across its planks and iron at its edges."
  (let [lift (* size [0 0.5 0])                    ; from the crate's middle up onto the floor
        band (+ (* size [1 0 1]) [0.1 0.006 0.1])  ; a dark band 6 mm thick, 5 cm proud of each side
        iron (+ size 0.01)                         ; the iron edges sit just outside the wood
        gap (- iron 0.08)]                         ; and are 4 cm wide
    (translate :offset lift
      (materialize :material "wood"
        (paint :material "dark-wood"
          (for [i (range -2 3)] (translate :offset (* size [0 0.2 0] i) (box :size band)))
          (box :size size)))
      (materialize :material "iron"
        (subtract (box :size iron)
                  (box :size (+ (* gap [1 1 0]) (* iron [0 0 2])))
                  (box :size (+ (* gap [1 0 1]) (* iron [0 2 0])))
                  (box :size (+ (* gap [0 1 1]) (* iron [2 0 0]))))))))

(defproxy crate [size]
  (translate :offset (* size [0 0.5 0]) (box :size size)))
)seal");

    d.Heading(3, "A rigged desk lamp");
    d.Paragraph(R"(Turned and extruded parts, a painted switch and band, smooth joints, and arms on the bones of a rig,
        split into parts. The rig has three joints: `lower-arm` on top of the base, `upper-arm` at the elbow and `head`
        where the shade hangs.)");
    d.CodeBlock(R"seal(
; desk_lamp.seal

(defshape base []
  "A turned base, 0.32 m across and 0.05 m tall, standing on the floor."
  (materialize :material "cast-iron"
    (revolve :offset 0 (polygon :corners [[0 0] [0.16 0] [0.16 0.015] [0.11 0.04] [0.03 0.05] [0 0.05]]))))

(defshape switch []
  "A rocker switch facing +Z: a black plate with a red rocker on its face."
  (materialize :material "black-plastic"
    (paint :material "switch-red" (translate :offset [0 0 0.006] (box :size [0.02 0.012 0.01]))
      (extrude :depth 0.012 (rectangle :size [0.05 0.03] :round 0.006)))))

(defshape arm-bar [(a [0 0 0]) (b [0 0.3 0])]
  "One arm from a to b, in the YZ plane: twin rods and a knuckle at each end."
  (materialize :material "aluminium"
    (smooth-union :k 0.01
      (mirror :normal [1 0 0] (capsule :r 0.006 :from (+ a [0.018 0 0]) :to (+ b [0.018 0 0])))
      (translate :offset a (sphere :r 0.02))
      (translate :offset b (sphere :r 0.02)))))

(defshape shade []
  "A conical shade, its pivot at its middle, open at the bottom, with a cream band and a bulb inside."
  (materialize :material "green-enamel"
    (paint :material "cream" (translate :offset [0 -0.03 0] (box :size [0.3 0.012 0.3]))
      (subtract (skin :thickness 0.004 (revolve :offset 0 (trapezoid :bottom 0.24 :top 0.08 :height 0.16)))
                (half-space :normal [0 1 0] :offset -0.075))))
  (materialize :material "bulb" (translate :offset [0 -0.04 0] (sphere :r 0.035))))

(defshape desk-lamp [lower-arm upper-arm head]
  "A desk lamp, about 0.7 m tall at rest, its arms bending at the rig's joints."
  (split
    (base)
    (translate :offset [0 0.03 0.13] (rotate :axis [1 0 0] :deg -60 (switch)))
    (smooth-union :k 0.015
      (on-bone :b lower-arm (arm-bar :a (rest lower-arm) :b (rest upper-arm)))
      (on-bone :b upper-arm (arm-bar :a (rest upper-arm) :b (rest head))))
    (on-bone :b head
      (translate :offset (rest head) (rotate :axis [1 0 0] :deg 30 (shade))))))
)seal");
    d.Paragraph("The two arms blend, so they are one part; the base, the switch and the head are three more.");
}

}  // namespace

std::vector<DocBlock> Documentation() {
    Builder d;
    d.Heading(1, "SEAL: Slime Engine Authoring Language");
    d.Paragraph(R"(SEAL describes shapes as signed distance fields, written as S-expressions: a tree of primitives
        and operations, each painted with a material.)");
    d.Paragraph(std::format("**Version {}.** The version goes up by one whenever the language changes.", kLanguageVersion));
    d.CodeBlock(kMushroom);
    Language(d);
    Shapes(d);
    Examples(d);
    return d.blocks;
}

std::vector<std::pair<std::string, std::string>> DocExamples(const std::vector<DocBlock>& doc) {
    std::vector<std::pair<std::string, std::string>> examples;
    for (const DocBlock& b : doc) {
        if (b.kind != DocBlock::Kind::Code || !b.text.starts_with("; ")) continue;
        size_t end = b.text.find('\n');
        std::string name = b.text.substr(2, end == std::string::npos ? std::string::npos : end - 2);
        if (name.ends_with(".seal")) examples.push_back({name, b.text});
    }
    return examples;
}

}  // namespace seal
