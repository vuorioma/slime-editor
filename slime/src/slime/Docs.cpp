#include "slime/Docs.h"

#include "slime/Builtins.h"
#include "slime/Math.h"
#include "slime/Version.h"

#include <algorithm>
#include <cctype>
#include <format>
#include <functional>

namespace slime {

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
    // A rule worth stopping for, set apart from the text around it.
    void Note(std::string_view text) {
        DocBlock b;
        b.kind = DocBlock::Kind::Note;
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
    if (a.required) return {"`" + a.name + "`", type, Join(limits, ", "), "required", a.doc};
    std::string fallback = a.defaultSource.empty() ? "none" : "`" + a.defaultSource + "`";
    return {"`:" + a.name + "`", type, Join(limits, ", "), fallback, a.doc};
}

// What a built-in takes: its arguments, in the order the output writes them, then what it works on.
// The options told once in the shared arguments, not in each built-in's table.
bool Shared(const ArgSpec& o) { return o.name == "round" || o.name == "chamfer"; }

DocArgs ArgTable(const NodeSpec& n, std::string caption = "") {
    DocArgs t;
    t.caption = std::move(caption);
    t.rows = {{"Argument", "Type", "Limits", "Default", "Meaning"}};
    for (size_t i = 0; i < n.args.size(); ++i) t.rows.push_back(ArgRow(n.args[i], n.variadic && i + 1 == n.args.size()));
    std::vector<std::string> also;
    for (const ArgSpec& o : n.options) {
        if (Shared(o)) also.push_back("`:" + o.name + "`");
        else t.rows.push_back(ArgRow(o, false));
    }
    if (n.axis) also.insert(also.begin(), std::format("`:axis` `{}`", n.axis->defaultSource));
    if (n.up) t.rows.push_back(ArgRow(*n.up, false));
    if (n.align) also.push_back("`:align`");
    if (n.fromTo) also.push_back("`:from` and `:to`");
    t.also = Join(also, ", ");
    if (n.children != Children::None) {
        std::string what = ChildrenName(n.children);
        if (n.maxChildren == 2) what = "two shapes";
        t.rows.push_back({"*then*", what, "", "", "what it works on, after its arguments"});
    }
    return t;
}

// How a built-in is written: its optional arguments as keywords, then its required ones, then what its usage says it
// takes after them, as in (paint :region material ...).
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
    for (const ArgSpec& a : n.args)
        if (!a.required) out += " :" + a.name;
    // A keyword the usage names, such as paint's :region, before the required arguments.
    for (size_t i = 1; i < words.size(); ++i)
        if (words[i].starts_with(":")) out += " " + words[i];
    for (const ArgSpec& a : n.args)
        if (a.required) out += " " + a.name;
    for (size_t i = 1; i < words.size(); ++i) {
        std::string word = words[i];
        if (word.starts_with(":")) continue;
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

// The arguments that mean the same on many built-ins, and which take them.
std::vector<std::vector<std::string>> SharedTable() {
    auto on = [](const std::function<bool(const NodeSpec&)>& takes) {
        std::vector<std::string> names;
        for (const NodeSpec& n : Nodes())
            if (!n.internal && takes(n) && std::find(names.begin(), names.end(), "`" + n.name + "`") == names.end())
                names.push_back("`" + n.name + "`");
        return Join(names, " ");
    };
    auto option = [](const char* name) {
        return [name](const NodeSpec& n) {
            return std::any_of(n.options.begin(), n.options.end(), [&](const ArgSpec& o) { return o.name == name; });
        };
    };
    return {
        {"Argument", "Type", "Meaning", "Taken by"},
        {"`:axis`", "vec3 direction, constant; vec2 on a profile",
         "Turns the node's own axis, its default, onto this direction by the shortest turn: `(cylinder :axis [1 0 0])` "
         "lies along X, `(lens :axis [1 0])` points along X. An operation works about it instead: `(repeat-polar :axis "
         "[0 0 1] ...)` copies about Z. Not with `:from` and `:to`.",
         on([](const NodeSpec& n) { return n.axis.has_value(); })},
        {"`:align`", "vec3, -1 to 1 on each axis; vec2 on a profile; default [0 0 0]",
         "Places the node by a point of its box instead of its middle, from the box's low side (-1) to its high side "
         "(1): `(box :size [1 2 1] :align [0 -1 0])` stands on the floor, `(rectangle :size [2 1] :align [-1 -1])` has "
         "its lower left corner at the origin. The box is the node's exact extent but for `pie`, `star`, "
         "`regular-polygon`, `capped-torus`, `bowl` and a `fill` or `stroke` of a curved outline, whose boxes may be "
         "larger. Not with `:from` and `:to`.",
         on([](const NodeSpec& n) { return n.align.has_value(); })},
        {"`:round`", "float, >= 0, default 0",
         "Rounds the edges with that radius, inside the size, at most half the smallest size.", on(option("round"))},
        {"`:chamfer`", "float, >= 0, default 0",
         "Bevels the edges flat at 45 degrees instead, cutting that far into each face, within the same limit: a crate, "
         "an armour plate, a pillar's base. An edge takes `:round` or `:chamfer`, not both.",
         on(option("chamfer"))},
        {"`:from`, `:to`", "vec3",
         "The two ends, in place of the height: `(capsule :r 0.05 :from a :to b)`. Not with `:axis` or `:align`.",
         on([](const NodeSpec& n) { return n.fromTo; })},
    };
}

// The keys of a material's dictionary, from their registry.
std::vector<std::vector<std::string>> MaterialTable() {
    std::vector<std::vector<std::string>> rows = {{"Key", "Type", "Default", "Meaning"}};
    for (const MaterialKeySpec& k : MaterialKeys()) {
        std::string type = MaterialValueName(k.value);
        if (k.texture) type += ", or a texture";
        rows.push_back({"`:" + k.name + "`", type, k.defaultSource.empty() ? "none" : "`" + k.defaultSource + "`", k.doc});
    }
    return rows;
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

constexpr std::string_view kMushroom = R"slime(
; mushroom.slime
(defn mushroom []
  "A mushroom, 0.3 m tall, standing on the floor."
  (paint @cream
    (cylinder :r 0.03 :height 0.2 :align [0 -1 0]))
  (paint @red
    (subtract (translate :offset [0 0.18 0] (sphere :r 0.12))
              (half-space :normal [0 1 0] :offset 0.18))))
)slime";

void Language(Builder& d) {
    d.Heading(1, "Part 1: The language");
    d.Paragraph(R"(Slime is written in S-expressions, like Lisp: a call is a list in parentheses, the function first. `(+ 1 2)`
        is 3, and `(sphere :r 0.5)` is a ball 0.5 m in radius. There are no commas, and `;` starts a comment.)");

    d.Heading(2, "Data types");
    d.Table({
        {"Type", "Written", "Holds"},
        {"`int`", "`3`, `-1`", "a whole number: counts, `for` indices"},
        {"`float`", "`0.5`, `1.`, `1e3`", "a number: sizes, positions, angles"},
        {"`bool`", "`true`, `false`, `(> a b)`", "a condition, for `if`"},
        {"`vec2`, `vec3`, `vec4`", "`[1 2 3]`, `(vec3 1)`", "2 to 4 floats: points, sizes, directions"},
        {"`string`", "`\"../textures/Rock_Albedo.jpg\"`", "a texture's path, relative to the file"},
        {"`dictionary`", "`{:color [1 0 0] :roughness 0.4}`", "keywords and their values: a material, in a material file"},
        {"`slot`", "`@wood`, `@rusty-iron/lid`", "the name of a material slot, which `paint` paints with"},
        {"`function`", "`(fn [s] (scale :factor 2 s))`", "a helper, or a curve of `t`"},
    });
    d.Paragraph(R"(Values convert as in GLSL: an int becomes a float where one is needed, and math between a number and a
        vector applies to each component. `/` on two ints divides as ints, so write `(/ 1.0 3)` for a third. Directions
        are normalized for you: `[0 1 0]` is up.)");

    d.Heading(2, "Shapes, profiles and curves");
    d.Paragraph(R"(A **shape** is a solid in 3D. A **profile** is a flat shape in the XY plane. A **curve** is a line with no
        inside, from `t` = 0 to `t` = 1. The built-ins of Parts 2 and 3 make all three, and they are values like any
        other: name them with `def` and `let`, and pass them to functions.)");
    d.Table({
        {"Kind", "What it is", "Made by"},
        {"shape", "a solid in 3D", "`(sphere :r 0.1)`"},
        {"profile", "a flat shape in the XY plane", "`(circle :r 0.1)`"},
        {"curve", "a line from t = 0 to t = 1", "`(arc-curve :r 0.1)`, `(fn [t] [t (* t t) 0])`"},
    });
    d.Note(R"(Shapes and profiles are always made of built-ins: there are no hand-written distances. Only a curve can be
        written by hand, as a function of `t` (Part 2).)");
    d.Paragraph(R"(A built-in curve called at a constant `t` gives its point: `((arc-curve :r 1) 0.5)` is `[0 1 0]`.)");

    d.Heading(2, "Definitions");
    d.CodeBlock(R"slime(
(def name value)                       ; binds a name, for the whole file, to any value
(fn [params] body+)                    ; a function
(defn name [params] "doc"? body+)      ; a named function, with its doc
(let [a 1.0  b (* a 2)] body)          ; named values for body
)slime");
    d.Paragraph(R"(The **main shape** is the function named like the file: `desk_lamp.slime` defines `desk-lamp`. Every other
        function is a **helper**, called like a built-in.)");
    d.List({
        R"(**Bodies.** A body of one form is that form's value. A body of several is their union, all shapes or all
        profiles.)",
        R"(**One file, one object.** There are no imports: copy in the helpers you need.)",
        R"(**No side effects.** Using a `def`, a `let` or a call twice is the same as writing it out twice.)",
        R"(**Functions are values.** Pass them as arguments: `(defn ring [(part (fn [] (sphere)))] ...)` calls `(part)`.
        A `fn` sees the names around where it is made. A function never calls itself.)",
        R"(**Main shape parameters** each need a default. Objects override them as they run (Part 4).)",
    });

    d.Heading(3, "Arguments");
    d.Paragraph(R"(**Optional arguments have a keyword and a default. Required arguments have neither, and go in order.**
        Keywords may go anywhere: `(rotate :axis [0 1 0] :deg 90 s)` is `(rotate s :axis [0 1 0] :deg 90)`. An
        operation's shapes are required, and so is `paint`'s slot; everything else a built-in takes is optional.
        Math and the forms `let`, `for`, `if`, `pick`, `get`, `->` and `->>` take their arguments in order.)");
    d.List({
        R"(**Defaults.** A left-out argument takes its default: `(sphere)` is a ball of radius 0.5.)",
        R"(**Points.** One point, or a list of them: `:normal [1 0 0]` or `:normal [[1 0 0] [0 0 1]]`.)",
        R"(**Parameters.** `(radius 0.05)` is optional, with its default; a bare name is required.
        `(defn rock [shape (wet 0.0)] ...)` is called `(rock s)` or `(rock :wet 0.5 s)`. Types are never declared.)",
    });

    d.Heading(2, "Repetition and conditions");
    d.CodeBlock(R"slime(
(for [i (range 3)] body)          ; one copy per i = 0, 1, 2: their union
(for [i (range 1 4)] body)        ; i = 1, 2, 3
(for [i (range -1 2 2)] body)     ; i = -1, 1: from, to (not included), step
(for [i [-1 1]] body)             ; each element of a constant vector
(for [p [[0 1 0] [2 1 0]]] body)  ; or of a list of points: p is a vec3
(if condition then else)          ; then or else, two values of one type
(pick i a b c)                    ; the item at a constant index, from 0
)slime");
    d.Paragraph(R"(Inside an operation, a `for`'s copies are separate arguments: `(smooth-union :k 0.01 (for ...))` blends
        them. An `if` on a parameter keeps both branches and picks one as the object runs. `pick` takes any value,
        slots too: `(paint (pick i @red @green @blue) ...)`.)");

    d.Heading(2, "Threading");
    d.CodeBlock(R"slime(
(-> (box :size [1 0.2 1])
    (translate :offset [0 0.1 0])
    (rotate :axis [0 1 0] :deg 30)
    (paint @wood))
; is
(paint (rotate (translate (box :size [1 0.2 1]) :offset [0 0.1 0]) :axis [0 1 0] :deg 30) @wood)

(->> 2 (* size) (- 1))           ; (- 1 (* size 2))
)slime");
    d.Paragraph(R"(`->` writes nesting as steps, top to bottom: each result becomes the next call's first argument. `->>`
        makes it the last. A bare name is called with the value: `(-> s lift)` is `(lift s)`.)");

    d.Heading(2, "Dictionaries");
    d.CodeBlock(R"slime(
{:color [0.8 0.2 0.1] :roughness 0.4}  ; keywords and their values, in pairs
(get d :color)                         ; a key's value: an error when d has none
(get d :color [1 1 1])                 ; or the default given
(merge a b)                            ; every key of both, b's value where both have it
)slime");
    d.Paragraph(R"(In a material file, a dictionary is the material: `(merge (oak-planks) {:color [0.3 0.2 0.1]})` is oak,
        darker (Part 5).)");

    d.Heading(2, "Math");
    d.Paragraph(R"(Math works per component, as in GLSL: `(* 0.5 size)`, `(- radius 0.003)`.)");
    d.Table(MathTable());
    d.Paragraph(R"(Every error names the file, the line, the function and the form.)");
}

void Shapes(Builder& d) {
    d.Heading(1, "Part 2: Shapes");

    d.Heading(2, "Conventions");
    d.Paragraph(R"(Every built-in follows these rules.)");
    d.List({
        R"(**Meters, full sizes.** `size`, `height`, `width`, `length`, `depth` and `thickness` measure end to end:
        `(box :size [1 2 3])` is 1 m wide, 2 m tall and 3 m deep. Only `r`, `radius` and `radii` are radii.)",
        R"(**Y is up.** Right-handed: +X is the shape's left, +Z its front. A finished shape stands on Y = 0, facing
        +Z.)",
        R"(**Built-ins are centered** on the origin, upright along Y: a cylinder is a post, a torus lies flat. Stand one
        on the floor with `:align [0 -1 0]`.)",
        R"(**2D lies in the XY plane.** Profiles, 2D curves, and a vec2 where a 3D point goes, which is `[x y 0]`.)",
        R"(**Degrees,** by the right-hand rule: `(rotate :axis [0 1 0] :deg 90 ...)` turns +Z to +X. Only the math
        functions take radians.)",
        R"(**Limits.** Sizes are greater than 0 unless a table says otherwise. A constant out of limits is an error; a
        value from a parameter is not checked.)",
    });

    d.Heading(2, "Shared arguments");
    d.Paragraph(R"(These mean the same on every built-in that takes them. Each entry below lists the ones it takes under
        *also*.)");
    d.Table(SharedTable());
    d.Paragraph(R"(`:align` uses the finished node's box: `(revolve :offset 0.3 :align [0 -1 0] (circle :r 0.02))` is a ring
        lying on the floor.)");

    d.Heading(2, "Solids");
    d.Paragraph(R"(3D shapes, centered on the origin.)");
    d.Add(NodeTable([](const NodeSpec& n) { return n.category == Category::Primitive; }));

    d.Heading(2, "Profiles");
    d.Paragraph(R"(Flat shapes in the XY plane, centered on the origin; their points and sizes are vec2. `extrude`,
        `revolve`, `loft` and `sweep` make them 3D.)");
    d.Add(NodeTable([](const NodeSpec& n) { return n.category == Category::Profile; }));

    d.Heading(2, "Curves");
    d.Paragraph(R"(Lines with no inside, for `wire`, `fill`, `stroke`, `sweep` and the like. Their points are vec2, a **2D
        curve**, or vec3, a **3D curve**, never mixed. `:closed true` joins the ends. Every sample visits every segment,
        so keep a curve to a few dozen.)");
    d.Add(NodeTable([](const NodeSpec& n) { return n.category == Category::Curve; }));

    d.Heading(2, "Custom shapes");
    d.Paragraph(R"(A shape of your own is a **helper**: a function that returns built-ins, with parameters to adjust it.
        Most files are a main shape that calls a few helpers.)");
    d.CodeBlock(R"slime(
; lantern.slime
(defn cage [(height 0.2) (r 0.06) (bars 6)]
  "Bars round a circle, r in radius, height tall, standing on the floor."
  (for [i (range bars)]
    (rotate :axis [0 1 0] :deg (* i (/ 360.0 bars))
      (cylinder :r 0.004 :from [r 0 0] :to [r height 0]))))

(defn lantern [(height 0.3)]
  "A brass lantern height tall, a glass pane inside a cage of bars, with a ring on top to hang it by."
  (let [body (- height 0.06)]
    (paint @brass
      (cylinder :r 0.075 :height 0.02 :align [0 -1 0])
      (translate :offset [0 (- body 0.02) 0] (cone :bottom 0.08 :top 0.01 :height 0.05 :align [0 -1 0]))
      (translate :offset [0 0.02 0] (cage :height (- body 0.04) :r 0.065))
      (translate :offset [0 (+ body 0.04) 0]
        (rotate :axis [1 0 0] :deg 90 (torus :r 0.02 :thickness 0.006))))
    (paint @glass
      (translate :offset [0 0.02 0] (cylinder :r 0.055 :height (- body 0.04) :align [0 -1 0])))))
)slime");
    d.Note(R"(Because shapes are only made of built-ins, every shape has an exact distance, a tight box and its parts'
        texture coordinates. For surface detail, use `displace` (by a volume), `ripple`, `displace-noise`, `twist`, `bend` or `taper`.)");

    d.Heading(3, "Hand-written curves");
    d.Paragraph(R"(Curves are the exception: a function of `t`, from 0 to 1, that gives a point.)");
    d.CodeBlock(R"slime(
; coil.slime
(defn coil [(turns 3)]
  "A wire coiled turns times round Y, 0.2 m tall, on a disc."
  (paint @steel
    (wire :r 0.008 :segments 96
      :curve (fn [t] (let [a (* 2 pi turns t)]
                       [(* 0.06 (cos a)) (* 0.2 t) (* 0.06 (sin a))])))
    (cylinder :r 0.075 :height 0.01 :align [0 -1 0])))
)slime");
    d.Paragraph(R"(It is sampled at `:segments` + 1 points, 64 by default, joined by straight lines. With every z at 0 it is
        a 2D curve; ending where it starts, it is closed.)");
}

void Operations(Builder& d) {
    d.Heading(1, "Part 3: Operations");
    d.Paragraph(R"(Operations make one shape from others. Each **combines** shapes, **moves space** (moves, turns, copies
        or bends, about the origin), **changes the surface**, or **paints** (Part 5). Given several shapes where it
        takes one, an operation takes their union: `(translate :offset v a b)` moves both.)");

    d.Heading(2, "General");
    d.Paragraph("For shapes, profiles and curves alike; a profile or 2D curve moves in its plane.");
    d.Add(NodeTable([](const NodeSpec& n) { return InGroup(n, Group::General); }));

    d.Heading(2, "Profiles and shapes");
    d.Paragraph(R"(Shapes or profiles, not mixed. The smooth ones take `:k`, the size of the blend.)");
    d.Add(NodeTable([](const NodeSpec& n) { return InGroup(n, Group::ProfilesAndShapes); }));

    d.Heading(2, "Shapes only");
    d.Add(NodeTable([](const NodeSpec& n) { return InGroup(n, Group::Shapes) && n.kind != Kind::Paints; }));

    d.Heading(2, "Curves only");
    d.Add(NodeTable([](const NodeSpec& n) { return InGroup(n, Group::Curves); }));
    d.Paragraph(R"(`join` chains lines and arcs into one outline: an arch, a bracket, a slot. A gap between pieces is
        bridged by a straight segment.)");
    d.CodeBlock(R"slime(
; arch.slime
(defn arch []
  "An arch 0.6 m wide and 0.7 m tall, 0.2 m deep: two sides and a round top."
  (extrude :depth 0.2
    (fill (join (polyline :points [[0.3 0] [0.3 0.4]])
                (translate :offset [0 0.4] (arc-curve :r 0.3 :from-deg 0 :to-deg 180))
                (polyline :points [[-0.3 0.4] [-0.3 0]])))))
)slime");

    d.Heading(2, "Conversions");
    d.Paragraph("Curves into profiles, and profiles into shapes.");
    d.Add(NodeTable([](const NodeSpec& n) { return InGroup(n, Group::Conversions); }));
    d.Paragraph(R"(`revolve` spins a profile round Y. For a solid, such as a column or a vase, draw the profile on +X. For a
        ring, center it on X = 0 and set `:offset` to the ring's radius.)");
    d.CodeBlock(R"slime(
(revolve (trapezoid :bottom 0.14 :top 0.08 :height 0.34))  ; a solid column, 0.14 wide at the foot, 0.08 at the top
(revolve :offset 0.3 (circle :r 0.02))                     ; a ring of radius 0.3, 0.04 thick
)slime");

    d.Heading(2, "Folded copies");
    d.Paragraph(R"(`mirror`, `repeat`, `repeat-polar` and `repeat-along` cost one copy however many they make: they fold
        space, so every point is evaluated in a single cell, wedge or side.)");
    d.Note(R"(**Each copy must stay inside its cell.** What reaches past it is cut off. For copies that overlap, differ or
        blend, use `for`. A warning is given when a constant copy reaches out.)");

    d.Heading(2, "Example: a crate");
    d.CodeBlock(R"slime(
; crate.slime
(defn crate [(size [1 1 1])]
  "A wooden crate standing on the floor, with dark bands across its planks and iron at its edges."
  (let [lift (* size [0 0.5 0])                    ; from the crate's middle up onto the floor
        band (+ (* size [1 0 1]) [0.1 0.006 0.1])  ; a dark band 6 mm thick, 5 cm proud of each side
        rim (+ size 0.01)                          ; the iron edges sit just outside the wood
        gap (- rim 0.08)]                          ; and are 4 cm wide
    (translate :offset lift
      (paint @oak
        (paint :region (for [i (range -2 3)] (translate :offset (* size [0 0.2 0] i) (box :size band)))
          @dark-wood
          (box :size size)))
      (paint @iron
        (subtract (box :size rim)
                  (box :size (+ (* gap [1 1 0]) (* rim [0 0 2])))
                  (box :size (+ (* gap [1 0 1]) (* rim [0 2 0])))
                  (box :size (+ (* gap [0 1 1]) (* rim [2 0 0]))))))))
)slime");

    d.Heading(2, "Custom operations");
    d.Paragraph(R"(An operation of your own is a helper that takes a shape, as a required parameter, and puts it through
        built-in operations.)");
    d.CodeBlock(R"slime(
(defn around [part (count 3) (radius 0.15)]
  "count copies of part, each moved radius out along X, turned evenly round Y."
  (for [i (range count)]
    (rotate :axis [0 1 0] :deg (* i (/ 360.0 count))
      (translate :offset [radius 0 0] part))))
)slime");
    d.Paragraph(R"(`(around :count 4 leg)` is four legs, and it threads like a built-in:
        `(-> leg (around :count 4) (translate :offset [0 0.1 0]))`. To make each copy differently, take a function
        and call it:)");
    d.CodeBlock(R"slime(
(defn six-faces [part]
  "part, made on the +X face, on all six faces of a cube centered on the origin."
  (mirror :normal [[1 0 0] [0 1 0] [0 0 1]]
    (part)
    (rotate :axis [0 0 1] :deg 90 (part))
    (rotate :axis [0 1 0] :deg -90 (part))))
)slime");

    d.Heading(3, "Example: a stool");
    d.CodeBlock(R"slime(
; stool.slime
(defn around [part (count 3) (radius 0.15)]
  "count copies of part, each moved radius out along X, turned evenly round Y."
  (for [i (range count)]
    (rotate :axis [0 1 0] :deg (* i (/ 360.0 count))
      (translate :offset [radius 0 0] part))))

(defn stool [(height 0.45)]
  "A three-legged oak stool height tall, standing on the floor, its legs turned in waves."
  (paint @oak
    (translate :offset [0 (- height 0.02) 0] (cylinder :r 0.17 :height 0.04 :round 0.01))
    (around :count 3 :radius 0.12
      (ripple :amplitude 0.003 :frequency 25
        (cylinder :r 0.018 :height (- height 0.04) :align [0 -1 0])))))
)slime");
}

void ParametersAndAnimation(Builder& d) {
    d.Heading(1, "Part 4: Parameters and animation");
    d.Paragraph(R"(The main shape's parameters are what changes per object and over time: a crate's size, an optional
        arch, a fan's spinning blades.)");

    d.Heading(2, "Parameters");
    d.Paragraph(R"(Each parameter has a default, `(defn crate [(size [1 1 1])] ...)`, which is what the shape shows on its
        own. Objects give their own values, and may change them as they run. The type comes from the default: a float,
        an int, a vec2 to vec4, or a bool.)");
    d.List({
        R"(**Parameters spread.** Anything computed from one changes with it: `(* 0.5 size)`. It goes anywhere a number
        goes; and a material's Param of the same name takes its value (Part 5), so `wear` wears the shape's
        materials too.)",
        R"(**Counts stay constant.** `for` ranges, `polygon` corners, `repeat` and `repeat-polar` counts, `displace-noise`
        octaves and a curve's `:segments` cannot come from a parameter.)",
        R"(**Choices can.** `(if arched (arch) (square))` on a bool parameter keeps both, and picks one as it runs.)",
    });

    d.Heading(2, "Animation");
    d.Paragraph(R"(Slime has no clock of its own. By convention a `time` parameter, in seconds, drives the motion, and the
        rest is math on it. The editor runs a float `time` from its clock, which plays, pauses and scrubs in place of
        the parameter's control; every object follows the same clock. A fan whose blades spin while its head swings:)");
    d.CodeBlock(R"slime(
; fan.slime
(defn fan [(time 0.0) (speed 2.0) (swing 30.0)]
  "A desk fan 0.35 m tall on a round foot, its blades turning speed times a second, its head swinging swing degrees
   each way every 8 seconds."
  (paint @steel
    (cylinder :r 0.08 :height 0.02 :align [0 -1 0])
    (cylinder :r 0.012 :height 0.27 :align [0 -1 0]))
  (translate :offset [0 0.3 0]
    (rotate :axis [0 1 0] :deg (* swing (sin (* 2 pi (/ time 8))))
      (paint @steel
        (rotate :axis [1 0 0] :deg 90 (cylinder :r 0.03 :height 0.08 :round 0.01)))
      (paint @blue-plastic
        (translate :offset [0 0 0.05]
          (rotate :axis [0 0 1] :deg (* 360 speed time)
            (for [i (range 3)]
              (rotate :axis [0 0 1] :deg (* 120 i)
                (translate :offset [0.06 0 0] (ellipsoid :radii [0.05 0.02 0.004]))))))))))
)slime");

    d.Heading(3, "Patterns of motion");
    d.Table({
        {"Motion", "Written, with t for time", "For"},
        {"Turning", "`(* 360 speed t)`, as `:deg`", "wheels, fans, clock hands"},
        {"Swinging", "`(* amount (sin (* 2 pi (/ t period))))`", "pendulums, a head looking about, a bobbing float"},
        {"A loop from 0 to 1", "`(fract (/ t period))`", "anything that repeats: a piston's stroke, a drip falling"},
        {"Back and forth, 0 to 1", "`(abs (- (* 2 (fract (/ t period))) 1))`", "a door opening and closing again"},
        {"Eased", "`(smoothstep 0 1 x)`, on a 0 to 1 `x`", "starting and stopping gently instead of at full speed"},
        {"Out of step", "`(sin (+ (* 2 pi t) i))`, in a `for` over `i`", "copies that move one after another: waves, legs"},
    });
    d.Paragraph(R"(For motion decided from outside, such as a door or a lid, use a 0 to 1 parameter instead:
        `(rotate :axis [0 1 0] :deg (* -90 open) door)`.)");

    d.Heading(3, "Rules for moving shapes");
    d.List({
        R"(**Move, don't create.** Counts are fixed: reveal a part by moving it out, growing it, or switching it with
        `if`.)",
        R"(**Materials follow the parameters.** A material's color, roughness, metal and emission may be math on its
        Params, `{:emission (* glow [1 0.8 0.5])}`, and a shape's parameter of the same name sets a Param.)",
        R"(**Keep sizes valid.** Values from parameters are not checked: keep a size above 0 with `max`.)",
    });
}

void Materials(Builder& d, const std::vector<LibraryMaterial>& library) {
    d.Heading(1, "Part 5: Materials");
    d.Paragraph(R"(A shape says where its surface is painted; a material says what it is. A shape paints named **slots**,
        `(paint @wood ...)`; a **material** is a file of its own, in a `materials/` folder; and the scene binds each slot
        to a material, by default the one named like the slot. So a shape previews in color with no setup, any shape
        can be placed with any materials, and a material is written once for every shape that uses it.)");

    d.Heading(2, "Slots");
    d.Add(NodeTable([](const NodeSpec& n) { return n.kind == Kind::Paints; }));
    d.List({
        R"(**A slot is `@` and its name**: `@wood`, `@dark-green`. It is a value like any other: a helper may take one,
        `(defn leg [m] (paint m ...))`, and `(pick i @red @green @blue)` picks one.)",
        R"(**Variants**: `@rusty-iron/hoops` and `@rusty-iron/lid` both find `rusty_iron.slime`, but the scene can bind
        each to its own material, or give each its own values. The part after the slash only tells them apart.)",
        R"(**The fallback**: what is inside no `paint` is painted with the slot `default`, which finds `default.slime`, a
        neutral grey, unless its object binds it. A shape that can be any material, a shader ball or a plinth, paints
        nothing, and each object binds `default`: `"materials": {"default": {"material": "rusty-metal"}}`.)",
        R"(**A shape holds no material.** A dictionary in `paint` is an error that says to put it in a material file.)",
    });

    d.Heading(2, "Material files");
    d.Paragraph(R"(A material file is one material, a `.slime` file in a `materials/` folder: its main function, named like
        the file (`rusty_iron.slime` defines `rusty-iron`), gives a dictionary, and its parameters are the material's
        Params, each with a default. Other `def`s and `defn`s in it are helpers. Textures are relative to the file. A
        material whose values are all constant is data; one whose values change over the surface or with a Param is
        code of its own, which compiles once however many shapes use it, and apart from them: a shape's edit never
        compiles a material, nor a material's a shape.)");
    d.CodeBlock(R"slime(
; materials/rusty_iron.slime
(def iron {:color [0.25 0.24 0.23] :roughness 0.5 :metallic 1})
(def rust {:color [0.35 0.15 0.06] :roughness 0.9})

(defn rusty-iron [(rust-amount 0.2) (seed 0)]
  "Iron with rust in its crevices and in patches, more of it as rust-amount grows."
  (mix :factor (* rust-amount (max (cavity :radius 0.02) (remap (noise :scale 0.1 :seed seed) 0.6 0.8))) iron rust))
)slime");
    d.Paragraph(R"(`slime.exe materials/rusty_iron.slime --slang` checks a material file without the GPU, as it does a
        shape's.)");

    d.Heading(2, "Finding a material by name");
    d.Paragraph(R"(A slot finds the material file named like it, without its variant (`-` and `_` alike), looking in
        order in:)");
    d.List({
        R"(the shape's folder's `materials/`: its own materials,)",
        R"(the scene's folder's `materials/`: the scene's,)",
        R"(the library, `content/materials/`, and the folders in it.)",
    });
    d.Paragraph(R"(A slot whose name finds no file gets a constant color **guessed** from its name: a color word in it
        (`@red-paint`, `@dark-green`, `@pale-blue`) gives that color, a metal's word (`@gold`, `@brass`) that metal, and
        any other name a muted color of its own. The editor's Object window, `--info` and `--preview` say which slots
        are guessed: write their material files, or bind them to others. The library's materials:)");
    {
        std::vector<std::vector<std::string>> rows = {{"Slot", "Material"}};
        for (const LibraryMaterial& m : library) rows.push_back({"`@" + m.name + "`", m.doc});
        if (library.empty()) rows.push_back({"", "none"});
        d.Table(std::move(rows));
    }

    d.Heading(2, "Values per slot");
    d.Paragraph(R"(A material's Params take their values, for each slot of each object, from the first that has one: the
        slot's own value in the scene file; the object's value of **the shape's parameter of the same name**; the
        material file's default. So a crate whose shape has a `wear` parameter wears its wood and its paint alike, its
        materials each reading `wear`. In the scene file, an object's `materials` binds a slot to another material and
        gives it values:)");
    d.CodeBlock(R"json(
{"name": "barrel", "file": "shapes/barrel.slime", "params": {"rust-amount": 0.4},
 "materials": {"rusty-iron/hoops": {"params": {"rust-amount": 0.8}},
               "rusty-iron/lid": {"material": "brass"}}}
)json");

    d.Heading(2, "The dictionary");
    d.Table(MaterialTable());
    d.Paragraph(R"(Every key is optional: `{}` is plain white. Colors are linear RGB from 0 to 1. The surface's normal and
        its occlusion are the shape's own, not the material's. `:color` and `:emission` also take a texture, the image's
        path relative to the file, in a `textures/` folder. A texture repeats every `:scale` meters. It follows a
        built-in's own texture coordinates where it has them, and elsewhere is projected along each axis, with no seams.
        A number can come from a texture's channel: `:roughness (y (texture "../textures/Rock_ORM.png"))`; name such
        data textures `..._ORM`, which keeps them linear. `:alpha` below 1 lets light through, tinted by the color, and
        exports as the base color's alpha. `:alpha` and `:scale` are constant; every other value may change over the
        surface (below) or with a Param.)");

    d.Heading(2, "Values that change over the surface");
    d.Paragraph(R"(A material's value may be a function of the point being painted, not only a constant: grime in the
        corners, paint worn off the edges, moss on the top, rust in patches. These built-ins give such values, numbers
        from 0 to 1 or colors, and math, `mix` and `remap` combine them like any number. They go only into a material:
        a shape's size cannot depend on the surface.)");
    {
        std::vector<std::vector<std::string>> rows = {{"Built-in", "Gives"}};
        for (const SurfaceFunctionSpec& f : SurfaceFunctions()) rows.push_back({"`" + f.usage + "`", f.doc});
        d.Table(std::move(rows));
    }
    d.Paragraph(R"(`:height` gives a surface relief the light sees without moving it: paint 0.4 mm proud of the metal
        under it, `{:height 0.0004}`, mixed with bare metal by a chip mask, catches the light along every chip's edge;
        `(* 0.0002 (noise :scale 0.01))` roughens. It is read across a pixel, so relief finer than a pixel fades out. The
        `(cavity)` and `(edge)` in a height stay the point's own, so their slopes do not show.)");
    d.Paragraph(R"(`mix` blends whole materials key by key, so one mask can lay a whole second material over the first.
        Textures and `noise` are in the shape's own space, so a pattern moves with its object. An old crate's planks,
        dirt in their corners:)");
    d.CodeBlock(R"slime(
; materials/grimy_planks.slime
(def planks {:color "../textures/CrateWood_Albedo.jpg" :roughness 0.7 :scale 0.5})
(def dirt {:color [0.1 0.08 0.06] :roughness 0.95})

(defn grimy-planks [(seed 0)]
  "Wooden planks, dirt gathered in their corners and at their foot, in patches."
  (let [grime (* (cavity :radius 0.15) (remap (noise :scale 0.1 :seed seed) 0.3 0.7))]
    (mix :factor grime planks dirt)))
)slime");
    d.CodeBlock(R"slime(
; crate_old.slime
(defn crate-old [(size 0.8) (seed 0)]
  "An old crate standing on the floor, its planks dirty, bound by two steel bands."
  (translate :offset [0 (* 0.5 size) 0]
    (paint @grimy-planks
      (box :size (vec3 size) :round 0.01))
    (paint @steel
      (for [y [-0.3 0.3]]
        (translate :offset [0 (* y size) 0] (box :size (* size [1.02 0.08 1.02]) :round 0.004))))))
)slime");
    d.Paragraph(R"(The crate's `seed` reaches its planks by name. `@steel` finds the library's.)");
    d.Note(R"(`(cavity)` reads every object near the point, a few distances each, and `(edge)` the object's own: a material
        that reads neither costs no more than a constant one.)");

    d.Heading(2, "Volumes: relief the paint follows");
    d.Paragraph(R"(A **volume** is a tileable 3D field from 0 to 1, a file in a `volumes/` folder. A shape moves its surface
        by one with `displace`, and the material at a hit reads how much it moved there with `(displacement)`: rust eats
        into the metal exactly where it is colored, with no texture coordinates and no seams. The mask is the field
        thresholded so that `:coverage` of the surface is in it, rising over `:softness` at its edges; `:amplitude` is
        how far it moves the surface where the mask is whole, out above 0 and carved in below; `:scale` is meters per
        repeat; `:seed` turns and moves the pattern, so objects of one shape differ. All but the name may be
        parameters.)");
    d.CodeBlock(R"slime(
; shapes/rusted_ball.slime
(defn rusted-ball [(rust 0.4) (seed 0)]
  "A ball 0.6 m across on the floor, eaten 0.8 mm deep where the rust is, rust of it as rust says."
  (paint @rusty-steel
    (translate :offset [0 0.3 0]
      (displace :volume "rust_spread" :amplitude -0.0008 :coverage rust :scale 0.2 :seed seed
        (sphere :r 0.3)))))
)slime");
    d.CodeBlock(R"slime(
; materials/rusty_steel.slime
(defn rusty-steel []
  "Steel, rust where the shape is eaten."
  (mix :factor (displacement) {:color [0.6 0.6 0.58] :metallic 1 :roughness 0.4}
                              {:color [0.3 0.1 0.035] :roughness 0.9}))
)slime");
    d.List({
        R"(**Put `displace` inside what moves.** It reads the point as it stands: inside a `rotate`, `bend`, `twist` or
        `translate` the relief sticks to the part as the part moves; outside them, the part moves through a still
        pattern.)",
        R"(**`(displacement)` is the shape's own**: how much of its amplitude the shape's `displace` moved the surface at
        this point, 0 to 1, whatever its Params are called; 0 where nothing is displaced. With nested displaces,
        whose reliefs add, it is the innermost one's.)",
        R"(**`(volume name ...)` paints by a volume** in a material, where nothing is displaced. It reads at
        `(position)`, so on a moving part it swims, as `noise` does.)",
        R"(**Keep it small.** A volume's relief is for millimeters: pits, rust, dents. The steeper the relief (a large
        amplitude, a small scale or softness), the more slowly the shape draws.)",
        R"(**Finding a volume**: the shape's folder's `volumes/`, the scene's, then the library's, `content/volumes/`;
        a material's beside its `materials/` folder, then the library's. A `.dds` file of one 16-bit channel, 256 or 128
        texels a side, tiling on every side: what `grunge ... --3d --tileable` writes.)",
    });
    d.Table({{"Volume", "What it is"},
             {"`rust_spread`", "domain-warped fractal noise: rust's spreading, ragged patches; also wear and stains"},
             {"`dents`", "soft fractal clouds: dents, hammered metal, uneven plaster"}});

    d.Heading(2, "Example: a boulder");
    d.CodeBlock(R"slime(
; boulder.slime
(defn boulder [(size 1.0)]
  "A granite boulder standing on the floor, moss on its top."
  (paint :region (translate :offset (* size [0 0.95 0]) (box :size [2 0.4 2])) @moss
    (paint @granite
      (translate :offset (* size [0 0.5 0]) (displace-noise :amplitude 0.02 (sphere :r (* size 0.5)))))))
)slime");
    d.Paragraph(R"(Until `materials/granite.slime` and `materials/moss.slime` exist, both are guessed, each a muted color
        of its own. Write them, `(defn moss [] {:color [0.2 0.45 0.15] :roughness 0.9})`, and the boulder takes them.)");
}

void BuildingAScene(Builder& d) {
    d.Heading(1, "Part 6: Building a scene");
    d.Paragraph(R"(The user keeps the Slime editor open on a scene and watches it as you build it. You build by writing
        files: the editor reads the scene file, or any `.slime` file in it, again within a quarter of a second of it
        changing on disk, and draws what changed.)");

    d.Heading(2, "The steps");
    d.Paragraph(R"(A scene is built in four steps, from the user's description of it.)");
    d.List({
        R"(**1. Greybox.** Block the scene out (Greybox first, below): every kind of object a grey box its planned size,
        placed in the scene file, and previewed from the camera and from above. Done when every object the user
        described stands in the scene as a box, nothing overlaps, and the camera frames it.)",
        R"(**2. Ask.** Show the user the greybox: each part file with its size and place, and the previews. Ask in one
        message whether the layout is right, and whether they want agents to model the main pieces, one agent per part
        file (Several agents at once, below), or you to model them yourself. Wait for the answer; move the boxes as it
        says and ask again, until the user confirms the layout.)",
        R"(**3. Build.** Replace every box with its model, as the user chose: by agents, or one by one yourself. Done
        when no grey box is left in the scene.)",
        R"(**4. Finish.** Light the scene, set its camera, fix where parts meet, and preview the whole with the default
        settings for the final look.)",
    });

    d.Heading(2, "Getting started");
    d.List({
        R"(**The program.** `editor.exe` is the Slime editor the user runs. Ask for its path once, if you do not know
        it.)",
        R"(**Find the scene** with `editor.exe --info`. It prints a table for each running editor: its process id, its
        scene's file, whether the scene is temporary, the `shapes/` folder for its parts, how many objects, shapes,
        lights and shape files it has, each file's errors (with the line) and warnings, each object's slots and the
        material file each finds (or that it is guessed), and the `.slime` files no object uses yet. The objects themselves are in the scene file. Run it before you start, and again whenever you want to
        see where the scene stands. `--info scene.json` tells the same of a scene file. With no editor running, ask the
        user to open it; with two, ask which scene is theirs.)",
        R"(**The scene file.** Every scene has one, from the moment the editor opens it. A new scene is temporary, in a
        folder of its own: when the user saves it, the folder moves where they choose, and the old paths stop working.
        A path that is gone means just that: run `--info` again for the new one.)",
        R"(**The parts.** One `.slime` file per kind of object, in `shapes/` beside the scene file; the scene's own
        materials in `materials/` beside it, one file each.)",
        R"(**A reference image**, when the user gives one: note its camera (height, direction, lens) and its light, and
        check your previews against it from the same side.)",
    });

    d.Heading(2, "The scene file");
    d.CodeBlock(R"json(
{
  "version": 2,
  "camera": {"target": [0, 1, 0], "distance": 12, "yaw": 30, "pitch": 15, "fov": 50},
  "objects": [
    {"name": "ground", "file": "shapes/ground.slime", "position": [0, 0, 0]},
    {"name": "tree 1", "file": "shapes/tree.slime", "position": [-3, 0, 1.5], "rotation": [0, 40, 0],
     "params": {"height": 4.5, "seed": 1}},
    {"name": "tree 2", "file": "shapes/tree.slime", "position": [2.5, 0, -2], "scale": 0.8, "params": {"seed": 2},
     "materials": {"leaves": {"material": "autumn_leaves"}}},
    {"type": "light", "name": "sun", "rotation": [50, 30, 0],
     "params": {"kind": "directional", "color": [1, 0.85, 0.65], "intensity": 4}},
    {"type": "light", "name": "lamp", "position": [1, 2.2, 0],
     "params": {"kind": "point", "color": [1, 0.7, 0.4], "intensity": 6, "range": 8}}
  ]
}
)json");
    d.Paragraph(R"(Meters, Y up. An object is a shape, a `file` relative to the scene file, or a `"light"`; each has a
        `name`, a `position`, a `rotation` in degrees about X, then Y, then Z, and a uniform `scale`, all optional. A
        shape's `params` are its main shape's parameters, by name; one left out takes its default. Its `materials`
        bind slots to other materials and give them values (Part 5). A light is
        `"point"` (with a `range` it fades out at, and a bulb `radius`) or `"directional"`, shining along its +Z (a rotation about X above 0 tilts it down); both
        take `color`, `intensity` and `shadows`. The `camera` orbits `target`: `distance` from it, turned `yaw` degrees
        about Y and `pitch` above the ground, with a vertical `fov`. Left out, the editor frames the scene.)");
    d.List({
        R"(**Read it before you write it.** The editor writes the user's own changes to the file a second after they
        make them: start from the file as it is, and write it whole, as valid JSON, at once.)",
        R"(**A write wins.** When the file changes on disk just as the user changes the scene, the editor takes the
        file, and the user's change comes back with Undo. Read, change and write in one go, never from a copy read long
        before.)",
        R"(**Part first, then its object.** Write a part's file and check it before adding objects that use it.)",
        R"(**Materials by name.** Paint with slot names the library has (Part 5), or write the scene's materials in
        `materials/`; `--info` and `--preview` list the slots still guessed.)",
    });

    d.Heading(2, "Checking your work");
    d.Paragraph(R"(Look at what you made. `--preview tower.png` draws a shape file or a scene with no window, framed
        whole, and writes `tower.png`. `--yaw` turns the camera about Y, 0 from the front (+Z) and 90 from the left
        (+X); `--pitch` raises it, 0 level and 90 from above. Each takes a list, for several sides in one run, written
        one image each with the side in the name: `tower_90_25.png` is yaw 90, pitch 25.)");
    d.CodeBlock(R"sh(
editor.exe work/tower.slime --preview previews/tower.png --yaw 0,90,180,270 --pitch 25 --upscaler off --frames 3
editor.exe scene.json --preview previews/scene.png --yaw 30 --pitch 15 --size 1600x900
)sh");
    d.List({
        R"(**A part alone** fails with its error, and the line, when it does not compile. `--upscaler off --frames 3` is
        quick, but its shadows and occlusion stay speckled: that is noise, not a material.)",
        R"(**The whole scene** prints the errors of its parts and draws without the ones that fail. Keep the defaults
        for the final look. For a close-up, `--target x,y,z` is the point looked at and `--extent meters` the height
        the view covers there.)",
        R"(**Sides by name.** `--from front,back,left,right,top,bottom` in place of `--yaw` and `--pitch`, each written
        with its name (`tower_front.png`); left is the shape's own, +X. `--projection orthographic` draws them
        without perspective, every side at one scale, for proportions and where parts meet.)",
        R"(**What to draw.** `--mode` takes the editor's view menu, in lower case: `rendered` by default, `normals` for
        bumps and seams, `material-ids` for which paint covers what, `cavity` and `edge` for dirt and wear masks;
        a wrong name lists them all.)",
        R"(**Never break a file the user is watching.** Draft a part in `work/` under its final name, preview it there,
        then copy it into `shapes/`. A file that does not compile keeps its last shape in the editor, its errors
        marked, until it does.)",
    });

    d.Heading(2, "Greybox first");
    d.Paragraph(R"(Before modelling anything, block the scene out. Make one part file per kind of object, its main shape
        a grey box its planned size, standing on the floor about its own origin, and place the objects that use it in
        the scene file. Preview it from the camera and from above (`--from top --projection orthographic`): the layout,
        the scale and the gaps show before any detail is made, and the user sees the scene take shape at once.)");
    d.CodeBlock(R"slime(
; teapot.slime, a greybox
(defn teapot []
  "A teapot 0.3 m wide with its spout and handle and 0.17 m tall, standing on the floor, its spout on +X."
  (paint @grey (box :size [0.3 0.17 0.17] :align [0 -1 0])))
)slime");
    d.List({
        R"(**The box is the brief.** Its size, its origin, its facing and its doc string are what the part must fill.
        Whoever models it replaces the box and keeps the file name, the function name and the parameters the scene
        uses.)",
        R"(**Fix the layout on the boxes.** Move them until nothing overlaps and the camera frames the scene: a box
        moves for free, while moving a finished part means reworking the parts around it.)",
        R"(**Then ask, then model.** With the layout fixed, ask the user (step 2) before modelling. The boxes are
        replaced one by one, by you or by agents, and the scene stays whole throughout. A greybox is new and only a
        box, so it goes straight into `shapes/`; its model is drafted in `work/` like any part.)",
    });

    d.Heading(2, "Several agents at once");
    d.Paragraph(R"(When the user chooses agents (step 2), split the main pieces among them, one agent per part file. You
        are the lead: you write the brief and the scene file; each agent writes only its part.)");
    d.List({
        R"(**A brief from the greybox.** With the layout confirmed, write a brief in a file beside the scene that every
        agent reads: the look, the layout in meters (Y up,
        the ground at y 0, where the camera stands), each part's file, size and place, and the materials: the library's
        and the scene's `materials/`, which every agent's slots find by name.)",
        R"(**Where parts are modelled.** An object that is one thing, a tree, a crate, a lamp post, stands on the floor
        about its own origin, and the scene places it: one file, many objects, varied by their params. A structure that
        must fit the layout, terrain or a wall around a town, is modelled where it goes and placed at [0 0 0].)",
        R"(**Previews take turns.** Each needs gigabytes of memory and the GPU the user's editor runs on, so one waits
        for another to finish, saying so: run them with a generous timeout. Six to eight agents is plenty.)",
        R"(**The lead checks the whole.** As parts land, preview the scene, fix where parts meet, and add the lights
        and camera.)",
    });

    d.Heading(2, "Handing over");
    d.Paragraph(R"(The user moves and tunes objects in the editor and edits files in its text editor, and may ask you
        for more: read the files again first. The Export button writes a `.glb`, as does
        `editor.exe scene.json --export scene.glb`.)");
}

}  // namespace

std::vector<DocBlock> Documentation(const std::vector<LibraryMaterial>& library) {
    Builder d;
    d.Heading(1, "Slime Engine Authoring Language (.slime)");
    d.Paragraph(R"(Slime describes 3D objects as **signed distance fields**: for any point in space, a shape tells how far
        that point is from its surface. There are no triangles to model. Start from built-in shapes, combine them with
        operations, and paint them with materials.)");
    d.Paragraph(std::format("**Version {}.** It goes up by one whenever the language changes.", kLanguageVersion));
    d.CodeBlock(kMushroom);
    Language(d);
    Shapes(d);
    Operations(d);
    ParametersAndAnimation(d);
    Materials(d, library);
    BuildingAScene(d);
    return d.blocks;
}

std::vector<std::pair<std::string, std::string>> DocExamples(const std::vector<DocBlock>& doc) {
    std::vector<std::pair<std::string, std::string>> examples;
    for (const DocBlock& b : doc) {
        if (b.kind != DocBlock::Kind::Code || !b.text.starts_with("; ")) continue;
        size_t end = b.text.find('\n');
        std::string name = b.text.substr(2, end == std::string::npos ? std::string::npos : end - 2);
        if (name.ends_with(".slime")) examples.push_back({name, b.text});
    }
    return examples;
}

}  // namespace slime
