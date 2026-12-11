#include <doctest/doctest.h>

#include "slime/Builtins.h"
#include "slime/Docs.h"
#include "slime/Error.h"
#include "slime/Evaluator.h"
#include "slime/Math.h"
#include "slime/Printer.h"
#include "slime/Reader.h"

#include <map>

using namespace slime;

namespace {

// Files in memory, by path.
struct Files {
    std::map<std::string, std::string> texts;

    FileReader Reader() const {
        return [this](const std::string& path) {
            auto it = texts.find(path);
            if (it == texts.end()) throw Error(ErrorKind::File, {path}, "cannot read the file");
            return it->second;
        };
    }
};

std::string Flat(const Form& f) { return Print(f, 1000000); }

// A material file's path: its output is EvaluateMaterial's.
const char* const kMaterial = "materials/test.slime";

// The output of the file at path, a shape's or a material file's.
Form Evaluated(const std::string& path, const FileReader& read) {
    return IsMaterialFile(path) ? EvaluateMaterial(path, read) : Evaluate(path, read);
}

// The output of text as the file at path, on one line.
std::string Output(const std::string& text, const std::string& path = "test.slime") {
    Files files;
    files.texts[path] = text;
    return Flat(Evaluated(path, files.Reader()));
}

// The output without the materials the file defines: (shape name params body).
std::string Shape(const std::string& text, const std::string& path = "test.slime") {
    Files files;
    files.texts[path] = text;
    Form out = Evaluate(path, files.Reader());
    out.items.resize(4);
    return Flat(out);
}

// The body of the output alone: what (shape name params body) holds third.
std::string Body(const std::string& text) {
    Files files;
    files.texts["test.slime"] = text;
    return Flat(Evaluate("test.slime", files.Reader()).items[3]);
}

struct Caught {
    ErrorKind kind = ErrorKind::File;
    std::string what;
};

Caught ErrorOf(const std::string& text, const std::string& path = "test.slime", Files files = {}) {
    files.texts[path] = text;
    try {
        Evaluated(path, files.Reader());
    } catch (const Error& e) {
        return {e.Kind(), e.what()};
    }
    FAIL("no error");
    return {};
}

}  // namespace

TEST_CASE("pick takes the item at a constant index, any kind of value") {
    std::string out = Output(R"((defn row []
        (for [i (range 3)] (paint (pick i @red @green @blue) (translate :offset (vec3 (pick i 0 1 2.5) 0 0) (sphere :r 0.1))))))", "row.slime");
    CHECK(out.find("(materialize \"green\" (translate [1 0 0]") != std::string::npos);
    CHECK(out.find("(materialize \"blue\" (translate [2.5 0 0]") != std::string::npos);
    CHECK_THROWS_WITH_AS(Output("(defn row [] (pick 3 (sphere :r 1) (sphere :r 2)))", "row.slime"), doctest::Contains("2 items"), Error);
    CHECK_THROWS_WITH_AS(Output("(defn row [(i 0.0)] (pick i (sphere :r 1) (sphere :r 2)))", "row.slime"),
                         doctest::Contains("must be constant"), Error);
}

TEST_CASE("-> threads a value through calls as the first argument of each, ->> as the last") {
    const char* nested = R"((def red {}) (defn row [(h 1.0)]
        (paint @red (translate :offset (vec3 0 h 0) (sphere :r 0.1)))))";
    CHECK(Output(R"((def red {}) (defn row [(h 1.0)]
        (-> (sphere :r 0.1) (translate :offset (vec3 0 h 0)) (paint @red))))", "row.slime") == Output(nested, "row.slime"));
    CHECK(Output(R"((def red {}) (defn row [(h 1.0)]
        (->> (sphere :r 0.1) (translate :offset (vec3 0 h 0)) (paint @red))))", "row.slime") == Output(nested, "row.slime"));
    // First or last matters to math and to a function's required arguments, in order.
    CHECK(Body("(defn test [] (sphere :r (-> 1 (- 0.25))))") == "(sphere 0.75)");
    CHECK(Body("(defn test [] (sphere :r (->> 0.25 (- 1))))") == "(sphere 0.75)");
    CHECK(Output("(defn lift [s] (translate :offset [0 1 0] s)) (defn row [] (-> (sphere :r 0.1) lift))", "row.slime") ==
          Output("(defn lift [s] (translate :offset [0 1 0] s)) (defn row [] (lift (sphere :r 0.1)))", "row.slime"));
    CHECK(Output("(defn row [] (-> (sphere :r 0.1)))", "row.slime") == Output("(defn row [] (sphere :r 0.1))", "row.slime"));
    CHECK_THROWS_WITH_AS(Output("(defn row [] (->))", "row.slime"), doctest::Contains("-> takes a value"), Error);
    CHECK_THROWS_WITH_AS(Output("(defn row [] (->> (sphere) 3))", "row.slime"), doctest::Contains("a step of ->>"), Error);
}

TEST_CASE("keywords go anywhere among the required arguments, and paint's material anywhere among its shapes") {
    CHECK(Body("(defn test [] (translate (sphere) :offset [0 1 0]))") == Body("(defn test [] (translate :offset [0 1 0] (sphere)))"));
    CHECK(Body("(defn test [] (smooth-union (sphere) :k 0.1 (box)))") == Body("(defn test [] (smooth-union :k 0.1 (sphere) (box)))"));
    CHECK(Body("(defn part [r (h 2)] (cylinder :r r :height h)) (defn test [] (part 0.2 :h 3))") ==
          "(cylinder 0.2 3 :round 0 :chamfer 0)");
    CHECK(Body("(defn test [] (paint (sphere) @wood))") == "(materialize \"wood\" (sphere 0.5))");
    CHECK(Body("(defn test [] (paint (sphere) @wood :region (box)))") == Body("(defn test [] (paint :region (box) @wood (sphere)))"));
    CHECK_THROWS_WITH_AS(Output("(defn test [] (paint @a (sphere) @b))"), doctest::Contains("paint takes one slot, got @a and @b"), Error);
}

TEST_CASE("no built-in shares its name with a math function, which would shadow it") {
    for (const NodeSpec& node : Nodes()) CHECK_MESSAGE(!IsMathFunction(node.name), node.name);
}

TEST_CASE("a shape's output") {
    CHECK(Shape("(def stone {}) (defn test [] (paint @stone (sphere :r 0.5)))") ==
          "(shape \"test\" (params) (materialize \"stone\" (sphere 0.5)))");
}

TEST_CASE("defaults are written out, ints where floats go are floats") {
    CHECK(Body("(def m {}) (defn test [] (paint @m (box :size [1 2 3])))") == "(materialize \"m\" (box [1 2 3] :round 0 :chamfer 0))");
    CHECK(Body("(def m {}) (defn test [] (paint @m (cylinder :r 1 :height 2 :round 0.1)))") == "(materialize \"m\" (cylinder 1 2 :round 0.1 :chamfer 0))");
}

TEST_CASE("an edge is rounded or chamfered, not both, within half the smallest size") {
    CHECK(Body("(defn test [] (box :size [1 2 3] :chamfer 0.1))") == "(box [1 2 3] :round 0 :chamfer 0.1)");
    CHECK(Body("(defn test [] (extrude :depth 0.2 :round 0.02 (circle)))") == "(extrude 0.2 :round 0.02 :chamfer 0 (circle 0.5))");
    CHECK(ErrorOf("(defn test [] (box :round 0.1 :chamfer 0.1))").what ==
          "test.slime:1: argument error in test, (box :round 0.1 :chamfer 0.1): `round` and `chamfer` together: give one");
    // Given as 0, either is not given; at run time, it is.
    CHECK_NOTHROW(Output("(defn test [] (box :round 0 :chamfer 0.1))"));
    CHECK(ErrorOf("(defn test [(c 0.1)] (cylinder :round 0.1 :chamfer c))").kind == ErrorKind::Argument);
    CHECK(ErrorOf("(defn test [] (cylinder :r 0.1 :height 1 :chamfer 0.2))").what ==
          "test.slime:1: limit error in test, (cylinder :r 0.1 :height 1 :chamfer 0.2): `chamfer` must be at most half the smallest size, 0.1");
    CHECK(ErrorOf("(defn test [] (beam :section [0.1 0.2] :chamfer 0.06))").kind == ErrorKind::Limit);
    CHECK(ErrorOf("(defn test [] (extrude :depth 0.1 :chamfer 0.06 (circle)))").kind == ErrorKind::Limit);
}

TEST_CASE("inflate and shrink move the surface; skin makes a shell on a side of it") {
    CHECK(Body("(defn test [] (inflate :d 0.1 (box)))") == "(inflate 0.1 (box [1 1 1] :round 0 :chamfer 0))");
    CHECK(Body("(defn test [] (extrude (shrink :d 0.1 (circle))))") == "(extrude 1 :round 0 :chamfer 0 (shrink 0.1 (circle 0.5)))");
    CHECK(Body("(defn test [] (skin :side 1 (sphere)))") == "(skin 0.05 1 (sphere 0.5))");
    CHECK(ErrorOf("(defn test [] (skin :side 2 (sphere)))").kind == ErrorKind::Limit);
    CHECK(ErrorOf("(defn test [(s -1)] (skin :side s (sphere)))").kind == ErrorKind::Constant);
    CHECK(ErrorOf("(defn test [] (shrink :d -0.1 (sphere)))").kind == ErrorKind::Limit);
}

TEST_CASE("a polyline's corners are rounded by one radius, or each by its own") {
    CHECK(Body("(defn test [] (wire :curve (polyline :round 0.1 :points [[0 0] [1 0] [1 1]])))") ==
          "(wire 0.02 1 (polyline false 0.1 [0 0] [1 0] [1 1]))");
    CHECK(Body("(defn test [(r 0.1)] (wire :curve (polyline :round [0 r 0] :points [[0 0] [1 0] [1 1]])))") ==
          "(wire 0.02 1 (polyline false [0 r 0] [0 0] [1 0] [1 1]))");
    CHECK_THROWS_WITH_AS(Output("(defn test [] (wire :curve (polyline :round [0 0.1] :points [[0 0] [1 0] [1 1]])))"),
                         doctest::Contains("`round` gives one per point: 3 points, 2 given"), Error);
    CHECK(ErrorOf("(defn test [] (wire :curve (polyline :round [0 -0.1 0] :points [[0 0] [1 0] [1 1]])))").kind == ErrorKind::Limit);
}

TEST_CASE("smooth blends take :paint, the materials' share of the blend") {
    CHECK(Body("(defn test [] (smooth-union :k 0.1 :paint 0 (sphere) (box)))") ==
          "(smooth-union 0.1 :paint 0 (sphere 0.5) (box [1 1 1] :round 0 :chamfer 0))");
    CHECK(ErrorOf("(defn test [] (smooth-intersect :paint 1.5 (sphere) (box)))").kind == ErrorKind::Limit);
}

TEST_CASE("a bend's frame is turned onto :axis and :up") {
    CHECK(Body("(defn test [] (bend :deg-per-meter 10 (sphere)))") == "(bend 10 (sphere 0.5))");
    // Along Y, curling toward -X: a quarter turn about Z.
    CHECK(Body("(defn test [] (bend :deg-per-meter 10 :axis [0 1 0] :up [-1 0 0] (sphere)))") ==
          "(rotate [0 0 1] 90 (bend 10 (rotate [0 0 1] -90 (sphere 0.5))))");
    // :up is made square to :axis.
    CHECK(Body("(defn test [] (bend :deg-per-meter 10 :up [0.5 1 0] (sphere)))") == "(bend 10 (sphere 0.5))");
    CHECK(ErrorOf("(defn test [] (bend :axis [0 1 0] (sphere)))").kind == ErrorKind::Limit);
}

TEST_CASE("loft places its profiles along Z, evenly or at the fractions given") {
    CHECK(Body("(defn test [] (loft :length 2 (rectangle) (circle)))") == "(loft 2 [] (rectangle [1 1] :round 0 :chamfer 0) (circle 0.5))");
    CHECK(Body("(defn test [] (loft :at [0 0.3 1] (circle) (circle :r 0.2) (circle)))") ==
          "(loft 1 [0 0.3 1] (circle 0.5) (circle 0.2) (circle 0.5))");
    CHECK(ErrorOf("(defn test [] (loft :at [0 1] (circle) (circle) (circle)))").kind == ErrorKind::Argument);
    CHECK(ErrorOf("(defn test [] (loft :at [0.5 0.2] (circle) (circle)))").kind == ErrorKind::Limit);
    CHECK(ErrorOf("(defn test [] (loft :at [0 1.5] (circle) (circle)))").kind == ErrorKind::Limit);
    CHECK(ErrorOf("(defn test [] (loft (circle)))").kind == ErrorKind::Argument);
}

TEST_CASE("sweep moves its profiles along a curve") {
    CHECK(Body("(defn test [] (sweep (circle :r 0.1)))") ==
          "(sweep (polyline false 0 [0 0 -0.5] [0 0 0.5]) [0 1 0] 0 [1 1] [] (circle 0.1))");
    CHECK(Body("(defn test [] (sweep :curve (arc-curve) :up [0 0 1] :twist 90 :scale [1 2] (circle) (rectangle)))") ==
          "(sweep (arc-curve 0.5 0 180) [0 0 1] 90 [1 2] [] (circle 0.5) (rectangle [1 1] :round 0 :chamfer 0))");
    CHECK(ErrorOf("(defn test [] (sweep :curve (circle) (circle)))").kind == ErrorKind::Type);
    CHECK(ErrorOf("(defn test [] (sweep :at [0 1] (circle)))").kind == ErrorKind::Argument);
}

TEST_CASE("repeat-along copies along a curve") {
    CHECK(Body("(defn test [] (repeat-along (sphere)))") == "(repeat-along (polyline false 0 [0 0 -0.5] [0 0 0.5]) 8 [0 1 0] (sphere 0.5))");
    CHECK(ErrorOf("(defn test [(n 3)] (repeat-along :count n (sphere)))").kind == ErrorKind::Constant);
}

TEST_CASE(":align places a node by its box, after :axis turns it") {
    CHECK(Body("(defn test [] (box :size [1 2 1] :align [0 -1 0]))") == "(align [0 -1 0] (box [1 2 1] :round 0 :chamfer 0))");
    CHECK(Body("(defn test [] (box :align [0 0 0]))") == "(box [1 1 1] :round 0 :chamfer 0)");
    CHECK(Body("(defn test [] (cylinder :axis [1 0 0] :align [-1 0 0]))") ==
          "(align [-1 0 0] (rotate [0 0 -1] 90 (cylinder 0.5 1 :round 0 :chamfer 0)))");
    CHECK(Body("(defn test [] (extrude (rectangle :size [2 1] :align [-1 -1])))") ==
          "(extrude 1 :round 0 :chamfer 0 (align [-1 -1] (rectangle [2 1] :round 0 :chamfer 0)))");
    CHECK(ErrorOf("(defn test [] (box :align [0 -2 0]))").kind == ErrorKind::Limit);
    CHECK(ErrorOf("(defn test [] (cylinder :from [0 0 0] :to [1 0 0] :align [1 0 0]))").kind == ErrorKind::Argument);
    CHECK(ErrorOf("(defn test [] (align :anchor [0 1 0] (box)))").kind == ErrorKind::Name);
    CHECK(ErrorOf("(defn test [] (half-space :align [0 1 0]))").kind == ErrorKind::Argument);
}

TEST_CASE("a vec2 where a position, offset or direction in 3D goes lies in the XY plane") {
    CHECK(Body("(defn test [] (translate :offset [1 2] (sphere)))") == "(translate [1 2 0] (sphere 0.5))");
    CHECK(Body("(defn test [] (mirror :normal [1 0] (sphere)))") == "(mirror [1 0 0] (sphere 0.5))");
    CHECK(Body("(defn test [] (box :align [0 -1]))") == "(align [0 -1 0] (box [1 1 1] :round 0 :chamfer 0))");
    CHECK(Body("(defn test [(o [1 2])] (translate :offset o (sphere)))") == "(translate (vec3 o 0) (sphere 0.5))");
    // Not a size or a scale, which have no plane.
    CHECK(ErrorOf("(defn test [] (box :size [1 1]))").kind == ErrorKind::Type);
}

std::vector<Warning> WarningsOf(const std::string& text) {
    FileReader read = [&](const std::string&) { return text; };
    std::vector<Warning> warnings;
    Evaluate("test.slime", read, &warnings);
    return warnings;
}

TEST_CASE("warnings: folded copies that reach out of their own region") {
    CHECK(WarningsOf("(defn test [] (repeat :spacing [1 0 0] :counts [3 1 1] (sphere :r 0.4)))").empty());
    std::vector<Warning> cell = WarningsOf("(defn test [] (repeat :spacing [1 0 0] :counts [3 1 1] (translate :offset [0.2 0 0] (sphere :r 0.4))))");
    REQUIRE(cell.size() == 1);
    CHECK(cell[0].Text().starts_with("test.slime:1: warning in test, (repeat [1 0 0] [3 1 1] "));
    CHECK(cell[0].message.starts_with("a copy reaches 0.6 along X from its cell's middle, past half the spacing, 0.5"));
    CHECK(WarningsOf("(defn test [] (repeat-polar :count 6 (translate :offset [1 0 0] (sphere :r 0.3))))").empty());
    CHECK(WarningsOf("(defn test [] (repeat-polar :count 6 (translate :offset [1 0 0] (sphere :r 0.6))))").size() == 1);
}

TEST_CASE("counts are whole numbers") {
    CHECK(Body("(defn test [] (extrude (stairs :count 3)))") == "(extrude 1 :round 0 :chamfer 0 (stairs [0.25 0.2] 3))");
    CHECK(ErrorOf("(defn test [] (extrude (stairs :count 2.5)))").kind == ErrorKind::Type);
    CHECK(ErrorOf("(defn test [] (scatter :seed 1.5 (sphere)))").kind == ErrorKind::Type);
}

TEST_CASE("a body and the shapes of an operation that takes one thing are a union") {
    CHECK(Body("(def m {}) (defn test [] (paint @m (sphere :r 1) (sphere :r 2)))") ==
          "(materialize \"m\" (union (sphere 1) (sphere 2)))");
    // A list of shapes is no union: a shape is not a function.
    CHECK_THROWS_WITH_AS(Body("(def m {}) (defn test [] (paint @m ((sphere :r 1) (sphere :r 2))))"),
                         doctest::Contains("shapes together are (union a b)"), Error);
    CHECK(Body("(def a {}) (def b {}) (defn test [] (paint @a (sphere :r 1)) (paint @b (sphere :r 2)))") ==
          "(union (materialize \"a\" (sphere 1)) (materialize \"b\" (sphere 2)))");
}

TEST_CASE("for, let and if expand") {
    CHECK(Body("(def m {}) (defn test [] (paint @m (for [i (range 3)] (translate :offset [i 0 0] (sphere :r 0.1)))))") ==
          "(materialize \"m\" (union (translate [0 0 0] (sphere 0.1)) (translate [1 0 0] (sphere 0.1)) (translate [2 0 0] (sphere 0.1))))");
    // Inside an operation the copies are separate arguments.
    CHECK(Body("(def m {}) (defn test [] (paint @m (smooth-union :k 0.1 (for [x [-1 1]] (translate :offset [x 0 0] (sphere :r 0.5))))))") ==
          "(materialize \"m\" (smooth-union 0.1 :paint 1 (translate [-1 0 0] (sphere 0.5)) (translate [1 0 0] (sphere 0.5))))");
    CHECK(Body("(def m {}) (defn test [] (paint @m (for [p [[1 2 3] [0 0.5 0]]] (translate :offset p (sphere :r (y p))))))") ==
          "(materialize \"m\" (union (translate [1 2 3] (sphere 2)) (translate [0 0.5 0] (sphere 0.5))))");
    CHECK(Body("(def m {}) (defn test [] (let [r 0.5 d (* r 2)] (paint @m (sphere :r d))))") == "(materialize \"m\" (sphere 1))");
    CHECK(Body("(def m {}) (defn test [] (paint @m (sphere :r (if (> 2 1) 0.5 0.25))))") == "(materialize \"m\" (sphere 0.5))");
    CHECK(Body("(def m {}) (defn test [] (paint @m (for [i (range 1 7 3)] (sphere :r i))))") ==
          "(materialize \"m\" (union (sphere 1) (sphere 4)))");
}

TEST_CASE("defs and helpers inline") {
    const char* text = R"((def m {}) 
        (def wall 0.02)
        (defn hollow [(s (sphere :r 0.1)) (t wall)] (skin :thickness t s))
        (defn test [] (paint @m (hollow :s (sphere :r 1)) (hollow :s (sphere :r 2) :t 0.1))))";
    CHECK(Body(text) == "(materialize \"m\" (union (skin 0.02 -1 (sphere 1)) (skin 0.1 -1 (sphere 2))))");
}

TEST_CASE("run-time parameters stay as expressions; constants fold") {
    CHECK(Shape("(def m {}) (defn test [(size [1 2 3]) (open 0)] (paint @m (box :size (* 0.5 2 size)) (sphere :r (+ 1 open -1))))") ==
          "(shape \"test\" (params (size [1 2 3]) (open 0)) (materialize \"m\" (union (box size :round 0 :chamfer 0) (sphere open))))");
    CHECK(Body("(def m {}) (defn test [(h 1.0)] (paint @m (translate :offset (vec3 0 (* 0.2 -2 h) 0) (sphere :r 0.1))))") ==
          "(materialize \"m\" (translate (vec3 0 (* -0.4 h) 0) (sphere 0.1)))");
    CHECK(Body("(def m {}) (defn test [(h 1.0)] (paint @m (translate :offset [0 (* 0 h) 0] (sphere :r 0.1))))") ==
          "(materialize \"m\" (translate [0 0 0] (sphere 0.1)))");
    CHECK(Body("(def m {}) (defn test [(open false)] (paint @m (if open (sphere :r 1) (sphere :r 2))))") ==
          "(materialize \"m\" (if open (sphere 1) (sphere 2)))");
    CHECK(Body("(def m {}) (defn test [(s [1 1 1])] (paint @m (box :size (vec3 (+ (x s) 0.1) 0.5 1))))") ==
          "(materialize \"m\" (box (vec3 (+ (x s) 0.1) 0.5 1) :round 0 :chamfer 0))");
}

TEST_CASE("math on constants") {
    CHECK(Body("(def m {}) (defn test [] (paint @m (sphere :r (/ 7 2))))") == "(materialize \"m\" (sphere 3))");
    CHECK(Body("(def m {}) (defn test [] (paint @m (sphere :r (/ 7.0 2))))") == "(materialize \"m\" (sphere 3.5))");
    CHECK(Body("(def m {}) (defn test [] (paint @m (box :size (* [1 2 3] 0.5))))") == "(materialize \"m\" (box [0.5 1 1.5] :round 0 :chamfer 0))");
    CHECK(Body("(def m {}) (defn test [] (paint @m (sphere :r (length [3 4]))))") == "(materialize \"m\" (sphere 5))");
    CHECK(Body("(def m {}) (defn test [] (paint @m (sphere :r (max 0.1 (- 0.5) (abs -0.3)))))") == "(materialize \"m\" (sphere 0.3))");
    CHECK(Body("(def m {}) (defn test [] (paint @m (box :size (vec3 1))))") == "(materialize \"m\" (box [1 1 1] :round 0 :chamfer 0))");
}

TEST_CASE("paint is optional") {
    CHECK(Shape("(def m {}) (defn test [] (box :size [1 1 1]) (paint @m (sphere :r 1)))") ==
          "(shape \"test\" (params) (union (box [1 1 1] :round 0 :chamfer 0) (materialize \"m\" (sphere 1))))");
}

TEST_CASE("from/to replaces the height") {
    CHECK(Body("(def m {}) (defn test [] (paint @m (capsule :r 0.1 :from [0 0 0] :to [0 1 0])))") ==
          "(materialize \"m\" (capsule 0.1 :from [0 0 0] :to [0 1 0]))");
}

TEST_CASE("directions are normalized; profiles take their own forms") {
    CHECK(Body("(def m {}) (defn test [] (paint @m (rotate :axis [0 2 0] :deg 90 (sphere :r 1))))") ==
          "(materialize \"m\" (rotate [0 1 0] 90 (sphere 1)))");
    CHECK(Body("(def m {}) (defn test [] (paint @m (extrude :depth 0.1 (rotate :deg 30 (translate :offset [1 0] (circle :r 0.5))))))") ==
          "(materialize \"m\" (extrude 0.1 :round 0 :chamfer 0 (rotate 30 (translate [1 0] (circle 0.5)))))");
    CHECK(Body("(def m {}) (defn test [] (paint @m (scale :factor [1 0.5 1] (sphere :r 1))))") ==
          "(materialize \"m\" (scale [1 0.5 1] (sphere 1)))");
}

TEST_CASE("defconst, defproxy, split, defshape, defprofile and defcurve are gone from the language") {
    CHECK(ErrorOf("(defconst n 2) (defn test [] (sphere :r 1))").kind == ErrorKind::Argument);
    CHECK(ErrorOf("(defn test [] (sphere :r 1)) (defproxy test [] (sphere :r 1))").kind == ErrorKind::Argument);
    CHECK(ErrorOf("(defn test [] (split (sphere :r 1) (box)))").kind == ErrorKind::Name);
    CHECK(ErrorOf("(defshape test [] (sphere :r 1))").kind == ErrorKind::Argument);
    CHECK(ErrorOf("(defprofile ring [] (circle)) (defn test [] (sphere :r 1))").kind == ErrorKind::Argument);
    CHECK(ErrorOf("(defcurve rail [] (polyline)) (defn test [] (sphere :r 1))").kind == ErrorKind::Argument);
    // Their names are free for a file's own definitions.
    CHECK_NOTHROW(Output("(def split 0.5) (defn test [] (sphere :r split))"));
}

TEST_CASE("the main shape is named like the file, _ read as -") {
    CHECK(Shape("(def m {}) (defn desk-lamp [] (paint @m (sphere :r 1)))", "desk_lamp.slime") ==
          "(shape \"desk-lamp\" (params) (materialize \"m\" (sphere 1)))");
}

TEST_CASE("every argument is named; a built-in's and a parameter's default fills in for one left out") {
    CHECK(Body("(defn test [] (box))") == "(box [1 1 1] :round 0 :chamfer 0)");
    CHECK(Body("(defn test [] (cylinder :height 2))") == "(cylinder 0.5 2 :round 0 :chamfer 0)");
    CHECK(Body("(defn test [] (extrude (polygon :corners [[0 0] [1 0] [0 1]])))") == "(extrude 1 :round 0 :chamfer 0 (polygon [0 0] [1 0] [0 1]))");
    CHECK(Body("(defn test [] (mirror :normal [1 0 0] (sphere)))") == "(mirror [1 0 0] (sphere 0.5))");
    CHECK(Body("(defn test [] (mirror :normal [[1 0 0] [0 0 1]] (sphere)))") == "(mirror [1 0 0] [0 0 1] (sphere 0.5))");
    CHECK(Body("(def default {}) (defn test [] (paint @default (sphere)))") == "(materialize \"default\" (sphere 0.5))");
    CHECK(Body("(defn part [(r 0.1) (h 2)] (cylinder :r r :height h)) (defn test [] (part :h 3))") ==
          "(cylinder 0.1 3 :round 0 :chamfer 0)");
    // A parameter with no default is required: every call gives it, without a keyword, in order.
    CHECK(Body("(defn part [r (h 2)] (cylinder :r r :height h)) (defn test [] (part 0.2))") == "(cylinder 0.2 2 :round 0 :chamfer 0)");
    CHECK(Body("(defn part [r (h 2) w] (box :size (vec3 r h w))) (defn test [] (part :h 3 0.2 0.4))") == "(box [0.2 3 0.4] :round 0 :chamfer 0)");
    CHECK_THROWS_WITH_AS(Output("(defn part [r] (sphere :r r)) (defn test [] (part))"),
                         doctest::Contains("part takes 1 required argument, got 0: (part r)"), Error);
}

TEST_CASE("a function's body is of the kind its forms are, and def binds any value") {
    CHECK(Body("(defn outline [(r 0.2)] (circle :r r)) (defn test [] (extrude :depth 0.1 (outline :r 0.3)))") ==
          "(extrude 0.1 :round 0 :chamfer 0 (circle 0.3))");
    CHECK(Body("(defn outline [] (sphere)) (defn test [] (outline))") == "(sphere 0.5)");
    CHECK(Body("(defn outline [] (circle)) (defn test [] (extrude (outline)))") == "(extrude 1 :round 0 :chamfer 0 (circle 0.5))");
    CHECK(Body("(defn half [(x 1.0)] (* 0.5 x)) (defn test [] (sphere :r (half :x 0.6)))") == "(sphere 0.3)");
    CHECK(Body("(defn pair [] (sphere) (box)) (defn test [] (pair))") == "(union (sphere 0.5) (box [1 1 1] :round 0 :chamfer 0))");
    CHECK(ErrorOf("(defn pair [] (sphere) 1) (defn test [] (pair))").kind == ErrorKind::Type);
    CHECK(ErrorOf("(defn test [] (circle))").kind == ErrorKind::Type);
    CHECK(Body("(def ball (sphere)) (defn test [] ball)") == "(sphere 0.5)");
    CHECK(Body("(def r 0.25) (defn test [] (sphere :r r))") == "(sphere 0.25)");
}

TEST_CASE("fn makes a function: a value that sees the names around it") {
    // Bound by let, closing over the let's names.
    CHECK(Body("(defn test [] (let [r 0.2 ball (fn [(k 1.0)] (sphere :r (* k r)))] (ball :k 2)))") == "(sphere 0.4)");
    // Passed as an argument.
    CHECK(Body("(defn moved [(part (fn [] (sphere)))] (translate :offset [1 0 0] (part))) (defn test [] (moved :part (fn [] (box))))") ==
          "(translate [1 0 0] (box [1 1 1] :round 0 :chamfer 0))");
    // In a for, each copy's own.
    CHECK(Body("(defn test [] (for [i (range 2)] (let [f (fn [] (sphere :r (+ 1 i)))] (f))))") == "(union (sphere 1) (sphere 2))");
    // Called where it is made.
    CHECK(Body("(defn test [] ((fn [(r 0.3)] (sphere :r r))))") == "(sphere 0.3)");
    // The main shape may be a def of a fn.
    CHECK(Output("(def test (fn [(r 0.5)] (sphere :r r)))") == "(shape \"test\" (params (r 0.5)) (sphere r))");
    CHECK(ErrorOf("(def test 1)").kind == ErrorKind::Definition);
    // A function never calls itself, however it is named.
    CHECK(ErrorOf("(def a (fn [] (a))) (defn test [] (a))").kind == ErrorKind::Definition);
    // A function where a shape goes is no shape: it is called, (part).
    CHECK(ErrorOf("(defn test [] (fn [] (sphere)))").kind == ErrorKind::Type);
}

TEST_CASE("operations have kinds") {
    CHECK(FindNodes("translate")[0]->kind == Kind::MovesSpace);
    CHECK(FindNodes("smooth-union")[0]->kind == Kind::Combines);
    CHECK(FindNodes("skin")[0]->kind == Kind::ChangesSurface);
    CHECK(FindNodes("materialize")[0]->kind == Kind::Paints);
    CHECK(FindNodes("translate")[0]->single);
    CHECK(!FindNodes("subtract")[0]->single);
}

TEST_CASE("curves are 2D or 3D by their points, and have no inside") {
    CHECK(Body("(defn rail [(h 0.5)] (polyline :points [[0 h 0] [1 h 0]])) (defn test2 [] (rail)) (defn test [] (sphere))") ==
          "(sphere 0.5)");
    CHECK(ErrorOf("(defn test [] (polyline :points [[0 0] [1 0 0]]))").kind == ErrorKind::Type);
    CHECK(ErrorOf("(defn test [] (polyline))").what ==
          "test.slime:1: type error in test, (defn test): the main shape is a 2D curve: make a shape of it, with wire or sweep");
    CHECK(ErrorOf("(defn test [] (union (polyline) (polyline)))").kind == ErrorKind::Type);
    CHECK(ErrorOf("(defn test [] (skin (polyline)))").kind == ErrorKind::Type);
    CHECK(ErrorOf("(defn test [] (bezier :points [[0 0] [1 1] [2 0] [3 1]]))").kind == ErrorKind::Argument);
    CHECK_NOTHROW(Body("(defn rail [] (polyline :points [[0 0 0] [1 0 0]])) (defn test [] (wire :curve (rail)))"));
    CHECK(ErrorOf("(def rail (polyline)) (defn test [] (translate rail))").kind == ErrorKind::Type);
    CHECK(Body("(defn test [] (sphere))") == "(sphere 0.5)");
}

TEST_CASE("fill and stroke make profiles of 2D curves") {
    CHECK(Body("(defn test [] (extrude (fill (polyline :closed true :points [[0 0] [1 0] [0 1]]))))") ==
          "(extrude 1 :round 0 :chamfer 0 (fill (polyline true 0 [0 0] [1 0] [0 1])))");
    CHECK(Body("(defn test [] (extrude (stroke :taper 0.5 (spline))))") == "(extrude 1 :round 0 :chamfer 0 (stroke 0.02 0.5 (spline false [0 0] [0.5 0.5] [1 0])))");
    CHECK(Body("(defn test [] (extrude (fill (translate :offset [1 0] (arc-curve :to-deg 360)))))") ==
          "(extrude 1 :round 0 :chamfer 0 (fill (translate [1 0] (arc-curve 0.5 0 360))))");
    CHECK(ErrorOf("(defn test [] (extrude (fill (polyline :points [[0 0 0] [1 0 0]]))))").what ==
          "test.slime:1: type error in test, (fill (polyline :points [[0 0 0] [1 0 0]])): fill takes 2D curves, got a 3D one");
    CHECK(ErrorOf("(defn test [] (extrude (stroke (polyline) (polyline))))").kind == ErrorKind::Argument);
}

TEST_CASE(":axis turns a node's own axis, by the shortest turn") {
    CHECK(Body("(defn test [] (cylinder :axis [1 0 0]))") == "(rotate [0 0 -1] 90 (cylinder 0.5 1 :round 0 :chamfer 0))");
    CHECK(Body("(defn test [] (cylinder :axis [0 1 0]))") == "(cylinder 0.5 1 :round 0 :chamfer 0)");
    CHECK(Body("(defn test [] (cylinder :axis [0 -1 0]))") == "(rotate [0 0 -1] 180 (cylinder 0.5 1 :round 0 :chamfer 0))");
    CHECK(Body("(defn test [] (extrude :axis [0 1 0] (circle)))") == "(rotate [-1 0 0] 90 (extrude 1 :round 0 :chamfer 0 (circle 0.5)))");
    CHECK(Body("(defn test [] (repeat-polar :axis [0 0 1] :count 4 (sphere)))") ==
          "(rotate [1 0 0] 90 (repeat-polar 4 :mirror false (rotate [1 0 0] -90 (sphere 0.5))))");
    CHECK(Body("(defn test [] (extrude (lens :axis [1 0])))") == "(extrude 1 :round 0 :chamfer 0 (rotate -90 (lens 0.4 1)))");
    CHECK(ErrorOf("(defn test [] (cylinder :axis [1 0 0] :from [0 0 0] :to [1 0 0]))").kind == ErrorKind::Argument);
    CHECK(ErrorOf("(defn test [(a [1 0 0])] (cylinder :axis a))").kind == ErrorKind::Constant);
    CHECK(ErrorOf("(defn test [] (box :axis [1 0 0]))").kind == ErrorKind::Argument);
}

TEST_CASE("errors name their kind, place, shape and form") {
    CHECK(ErrorOf("(def m {}) (defn test [] (paint @m (spere 0.1)))").what ==
          "test.slime:1: name error in test, spere: unknown `spere`, did you mean `sphere`?");
    CHECK(ErrorOf("(def m {}) (defn test []\n  (paint @m (cylinder :r 0.1 :height 0.5 :round 0.01 :round 0.02)))").what ==
          "test.slime:2: argument error in test, (cylinder :r 0.1 :height 0.5 :round 0.01 :round ...): :round given twice");
    CHECK(ErrorOf("(def m {}) (defn test [] (paint @m (sphere :r [1 2 3])))").what ==
          "test.slime:1: type error in test, [1 2 3]: `r` expects float, got vec3");
    CHECK(ErrorOf("(def m {}) (defn test [] (paint @m (cylinder :r -0.1 :height 0.5)))").what ==
          "test.slime:1: limit error in test, -0.1: `r` must be > 0, got -0.1");
    CHECK(ErrorOf("(def m {}) (defn test [] (paint @m (box [1 1 1])))").what ==
          "test.slime:1: argument error in test, [1 1 1]: optional arguments have keywords: (box :size ...)");
    CHECK(ErrorOf("(defn part [(r 0.1)] (sphere :r r)) (defn test [] (part 0.2))").what ==
          "test.slime:1: argument error in test, (part 0.2): part takes 0 required arguments, got 1: (part :r ...)");
    CHECK(ErrorOf("(defn part [r] (sphere :r r)) (defn test [] (part :r 0.2))").what ==
          "test.slime:1: argument error in test, (part :r 0.2): `r` is required, so it has no keyword: (part r)");
    CHECK(ErrorOf("(defn test [] (sphere :radius 1))").what ==
          "test.slime:1: argument error in test, (sphere :radius 1): unknown :radius; sphere takes :r, :align");
    CHECK(ErrorOf("(def m {}) (defn test [(n 3)] (paint @m (repeat-polar :count n (sphere :r 1))))").kind == ErrorKind::Constant);
    CHECK(ErrorOf("(def m {}) (defn test [(n 3)] (paint @m (for [i (range n)] (sphere :r 1))))").kind == ErrorKind::Constant);
    CHECK(ErrorOf("(def m {}) (defn a [] (a)) (defn test [] (paint @m (a)))").kind == ErrorKind::Definition);
    CHECK(ErrorOf("(defn other [] (sphere :r 1))").what == "test.slime: name error: the file has no main shape: a defn named test");
    CHECK(ErrorOf("(defn test [] (sphere :r 1)) (defn test [] (sphere :r 2))").kind == ErrorKind::Name);
    CHECK(ErrorOf("(defn box [] (sphere :r 1))").kind == ErrorKind::Name);
    CHECK(ErrorOf("(def m {}) (defn test [] (paint @m (box :size 1)))").kind == ErrorKind::Type);
    CHECK(ErrorOf("(def m {}) (defn test [] (paint @m (capsule :r 0.5 :height 0.6)))").kind == ErrorKind::Limit);
    CHECK(ErrorOf("(def m {}) (defn test [] (paint @m (box :size [1 1 1] :round 0.6)))").kind == ErrorKind::Limit);
    CHECK(ErrorOf("(def m {}) (defn test [] (paint @m (capsule :r 0.1 :height 1 :from [0 0 0] :to [0 1 0])))").kind == ErrorKind::Argument);
    CHECK(ErrorOf("(def m {}) (defn test [] (paint @m (capsule :r 0.1 :from [0 0 0])))").kind == ErrorKind::Argument);
    CHECK(ErrorOf("(def m {}) (defn test [] (paint @m (union (sphere :r 1) (circle :r 1))))").kind == ErrorKind::Type);
    CHECK(ErrorOf("(def m {}) (defn test [] (paint @m (extrude :depth 0.1 (sphere :r 1))))").kind == ErrorKind::Type);
    CHECK(ErrorOf("(def m {}) (defn test [] (paint @m (sphere :r 1) 0.5))").kind == ErrorKind::Type);
    CHECK(ErrorOf("(def m {}) (defn test [] (paint @m (repeat :spacing [1 0 0] :counts [2.5 1 1] (sphere :r 0.1))))").kind == ErrorKind::Limit);
    CHECK(ErrorOf("(def m {}) (defn test [] (paint @m (mirror :normal [0 0 0] (sphere :r 1))))").kind == ErrorKind::Limit);
    CHECK(ErrorOf("(def m {}) (defn test [] (paint @m (sphere :r (/ 1 0))))").kind == ErrorKind::Limit);
    // A file is all its shape: it imports nothing.
    CHECK(ErrorOf("(import \"b\") (defn test [] (sphere :r 1))").kind == ErrorKind::Argument);
}

TEST_CASE("the examples in the docs evaluate") {
    std::vector<DocBlock> doc = Documentation();
    std::map<std::string, std::string> examples;
    for (const auto& [name, text] : DocExamples(doc)) examples[name] = text;
    REQUIRE(examples.contains("crate.slime"));
    REQUIRE(examples.contains("coil.slime"));
    REQUIRE(examples.contains("boulder.slime"));
    REQUIRE(examples.contains("mushroom.slime"));
    REQUIRE(examples.contains("lantern.slime"));
    REQUIRE(examples.contains("stool.slime"));
    REQUIRE(examples.contains("fan.slime"));
    for (const auto& [path, text] : examples) {
        INFO(path);
        CHECK_NOTHROW(Output(text, path));
    }
}

TEST_CASE("the crate's output") {
    std::map<std::string, std::string> examples;
    for (const auto& [name, text] : DocExamples(Documentation())) examples[name] = text;
    // The for's five bands, each offset an expression of the run-time size.
    const char* expected = R"slime(
        (shape "crate"
          (params (size [1 1 1]))
          (translate
            (* size [0 0.5 0])
            (union
              (materialize "oak"
                (paint "dark-wood"
                  (union
                    (translate
                      (* size [0 -0.4 0])
                      (box (+ (* size [1 0 1]) [0.1 0.006 0.1]) :round 0 :chamfer 0))
                    (translate
                      (* size [0 -0.2 0])
                      (box (+ (* size [1 0 1]) [0.1 0.006 0.1]) :round 0 :chamfer 0))
                    (translate
                      (* size [0 0 0])
                      (box (+ (* size [1 0 1]) [0.1 0.006 0.1]) :round 0 :chamfer 0))
                    (translate
                      (* size [0 0.2 0])
                      (box (+ (* size [1 0 1]) [0.1 0.006 0.1]) :round 0 :chamfer 0))
                    (translate
                      (* size [0 0.4 0])
                      (box (+ (* size [1 0 1]) [0.1 0.006 0.1]) :round 0 :chamfer 0)))
                  (box size :round 0 :chamfer 0)))
              (materialize "iron"
                (subtract
                  (box (+ size 0.01) :round 0 :chamfer 0)
                  (box (+ (* (- (+ size 0.01) 0.08) [1 1 0]) (* (+ size 0.01) [0 0 2])) :round 0 :chamfer 0)
                  (box (+ (* (- (+ size 0.01) 0.08) [1 0 1]) (* (+ size 0.01) [0 2 0])) :round 0 :chamfer 0)
                  (box (+ (* (- (+ size 0.01) 0.08) [0 1 1]) (* (+ size 0.01) [2 0 0])) :round 0 :chamfer 0))))))
    )slime";
    std::vector<Form> forms = Read(expected, "expected");
    REQUIRE(forms.size() == 1);
    CHECK(Shape(examples["crate.slime"], "crate.slime") == Flat(forms[0]));
}

TEST_CASE("every math function is in one group of the docs") {
    std::map<std::string, int> seen;
    for (const MathGroup& g : MathGroups())
        for (const std::string& f : g.functions) ++seen[f];
    for (const std::string& f : MathFunctionNames()) {
        INFO(f);
        CHECK(seen[f] == 1);
        seen.erase(f);
    }
    CHECK(seen.empty());
}

TEST_CASE("a material is a dictionary; {} is plain white") {
    const char* white = "{:color [1 1 1] :roughness 0.6 :metallic 0 :emission [0 0 0] :alpha 1 :scale 1}";
    CHECK(Output("(defn test [] {})", kMaterial) == std::string("(material \"test\" (params) ") + white + ")");
    CHECK(Output("(defn test [] {:color [1 0 0] :roughness 0.4})", kMaterial).find("{:color [1 0 0] :roughness 0.4 ") != std::string::npos);
    // A texture's path, relative to the file, in place of a value; an int where a float goes.
    CHECK(Output("(defn test [] {:color \"../textures/Rock_Albedo.jpg\" :alpha 1 :scale 2})", kMaterial)
              .find("{:color \"../textures/Rock_Albedo.jpg\" :roughness 0.6 :metallic 0 :emission [0 0 0] :alpha 1 :scale 2}") != std::string::npos);
    CHECK(Output("(defn test [] {:emission \"Glow.png\"})", kMaterial).find(":emission \"Glow.png\"") != std::string::npos);
    CHECK(ErrorOf("(defn test [] {:roughness 2})", kMaterial).kind == ErrorKind::Limit);
    CHECK(ErrorOf("(defn test [] {:alpha 1.5})", kMaterial).kind == ErrorKind::Limit);
    CHECK(ErrorOf("(defn test [] {:scale 0})", kMaterial).kind == ErrorKind::Limit);
    CHECK(ErrorOf("(defn test [] {:color [1 -1 0]})", kMaterial).kind == ErrorKind::Limit);
    CHECK(ErrorOf("(defn test [] {:color 1})", kMaterial).kind == ErrorKind::Type);
    CHECK(ErrorOf("(defn test [] {:roughness \"Rock_ORM.png\"})", kMaterial).kind == ErrorKind::Type);
    // Normal and occlusion are the shape's own: no material sets them.
    CHECK(ErrorOf("(defn test [] {:normal \"Rock_Normal.png\"})", kMaterial).kind == ErrorKind::Argument);
    CHECK(ErrorOf("(defn test [] {:orm [1 0.5 0]})", kMaterial).kind == ErrorKind::Argument);
    CHECK(ErrorOf("(defn test [] {:alpha \"Mask.png\"})", kMaterial).kind == ErrorKind::Type);
    CHECK(ErrorOf("(defn test [] {:color \"\"})", kMaterial).kind == ErrorKind::Argument);
    // :alpha and :scale are constant: never a parameter.
    CHECK(ErrorOf("(defn test [(a 0.5)] {:alpha a})", kMaterial).kind == ErrorKind::Constant);
    CHECK(ErrorOf("(defn test [(a 0.5)] {:scale a})", kMaterial).kind == ErrorKind::Constant);
    CHECK(ErrorOf("(defn test [] {:color})", kMaterial).kind == ErrorKind::Argument);
    CHECK(ErrorOf("(defn test [] {[1 0 0] 1})", kMaterial).kind == ErrorKind::Argument);
    CHECK_THROWS_WITH_AS(Output("(defn test [] {:colour [1 0 0]})", kMaterial),
                         doctest::Contains("a material has no :colour, did you mean :color?; it has :color, :roughness, :metallic, :height, "
                                           ":emission, :alpha, :scale"),
                         Error);
    CHECK(Output("(defn test [] {:roughness 0.2 :metallic 1})", kMaterial).find(":roughness 0.2 :metallic 1 ") != std::string::npos);
    CHECK(ErrorOf("(defn test [] {:roughness 2})", kMaterial).kind == ErrorKind::Limit);
}

TEST_CASE("material, blend, curvature, bones, texture and material functions are gone from the language") {
    CHECK(ErrorOf("(defn test [] (sphere :r (get (material :color [1 0 0]) :r)))").kind == ErrorKind::Name);
    CHECK(ErrorOf("(def m {}) (defn test [] (paint (blend m m 0.5) (sphere)))").kind == ErrorKind::Name);
    CHECK(ErrorOf("(defn test [] (sphere :r (curvature)))").kind == ErrorKind::Name);
    CHECK(ErrorOf("(defn test [head] (sphere))").kind == ErrorKind::Definition);
    CHECK(ErrorOf("(defn test [] (on-bone (sphere)))").kind == ErrorKind::Name);
    CHECK(ErrorOf("(defn test [] (sphere :r (x (rest 1))))").kind == ErrorKind::Name);
    CHECK_THROWS(Output("(defn test [] (sphere :r (x (lerp {:a 1} {:b 2} 0.5))))"));
    // Their names are free for a file's own definitions.
    CHECK_NOTHROW(Output("(def material {:roughness 0.2}) (def curvature 0.4) (def texture 0.1) (defn test [] (paint @material (sphere :r curvature)))"));
}

TEST_CASE("paint takes a slot, @name, required, after its optional arguments; a material goes in a material file; materialize is gone") {
    CHECK(Body("(defn test [] (paint @wood (sphere)))") == "(materialize \"wood\" (sphere 0.5))");
    CHECK(Body("(defn test [] (paint @rusty-iron/lid (sphere)))") == "(materialize \"rusty-iron/lid\" (sphere 0.5))");
    CHECK(Body("(defn test [] (paint :region (box) @wood (sphere)))").starts_with("(paint \"wood\" (box"));
    CHECK_THROWS_WITH_AS(Output("(defn test [] (paint (sphere)))"), doctest::Contains("paint takes a material slot, such as @wood"), Error);
    CHECK_THROWS_WITH_AS(Output("(defn test [] (paint @wood))"), doctest::Contains("paint takes shapes besides its slot"), Error);
    CHECK_THROWS_WITH_AS(Output("(defn test [] (paint \"wood\" (sphere)))"), doctest::Contains("\"wood\" is a string, not a slot: paint with @wood"), Error);
    CHECK(ErrorOf("(defn test [] (paint 1 (sphere)))").kind == ErrorKind::Type);
    // A material, a dictionary, is an error that says where it goes.
    CHECK_THROWS_WITH_AS(Output("(def oak {:color [0.5 0.3 0.1]}) (defn test [] (paint oak (sphere)))"),
                         doctest::Contains("not a material: put the material in a material file, materials/oak.slime, and paint with @oak"), Error);
    // A keyword is an optional argument: paint has :region alone, and a keyword is no value.
    CHECK_THROWS_WITH_AS(Output("(defn test [] (paint :wood (sphere)))"), doctest::Contains("unknown :wood; paint takes :region"), Error);
    CHECK_THROWS_WITH_AS(Output("(def wood :oak) (defn test [] (paint wood (sphere)))"), doctest::Contains("a keyword where a value goes"), Error);
    CHECK(ErrorOf("(defn test [] (paint @ (sphere)))").kind == ErrorKind::Syntax);
    CHECK(ErrorOf("(defn test [] (paint {:roughness 0.2} (sphere)))").kind == ErrorKind::Type);
    CHECK_THROWS_WITH_AS(Output("(defn test [] (materialize \"wood\" (sphere)))"),
                         doctest::Contains("materialize is now paint: (paint @slot ...)"), Error);
    // A slot's name: its material's, then a variant after one slash.
    CHECK(ErrorOf("(defn test [] (paint @a/b/c (sphere)))").kind == ErrorKind::Argument);
    CHECK(ErrorOf("(defn test [] (paint @a/ (sphere)))").kind == ErrorKind::Argument);
    // A function among paint's arguments is no shape: shapes are made of built-ins.
    CHECK_THROWS_WITH_AS(Output("(defn test [] (paint (fn [p] (- (length p) 0.5)) @wood))"), doctest::Contains("a function where a shape goes"), Error);
}

TEST_CASE("a slot is a value: a def, a parameter of a helper, or pick's") {
    CHECK(Body("(def wood @oak) (defn test [] (paint wood (sphere)))") == "(materialize \"oak\" (sphere 0.5))");
    CHECK(Body("(defn part [m] (paint m (sphere))) (defn test [] (part @brass))") == "(materialize \"brass\" (sphere 0.5))");
    CHECK(Body("(defn test [] (paint (pick 1 @red @green) (sphere)))") == "(materialize \"green\" (sphere 0.5))");
    // A shape names no material: the scene binds each slot.
    CHECK(Output("(defn test [] (paint @wet (sphere)) (paint @wet (box)))").find("materials") == std::string::npos);
}

TEST_CASE("dictionaries: get and merge") {
    CHECK(Body("(def d {:r 0.25 :h 2}) (defn test [] (cylinder :r (get d :r) :height (get d :h)))") ==
          "(cylinder 0.25 2 :round 0 :chamfer 0)");
    CHECK(Body("(defn test [] (sphere :r (get {:a 1} :r 0.3)))") == "(sphere 0.3)");
    CHECK(Body("(defn test [] (sphere :r (get (merge {:r 0.1 :h 2} {:r 0.4}) :r)))") == "(sphere 0.4)");
    CHECK(ErrorOf("(defn test [] (sphere :r (get {:a 1} :r)))").kind == ErrorKind::Argument);
    CHECK(ErrorOf("(defn test [] (sphere :r (get 1 :r)))").kind == ErrorKind::Type);
    CHECK(ErrorOf("(defn test [] (sphere :r {:a 1 :a 2}))").kind == ErrorKind::Argument);
}

TEST_CASE("a function where a shape or a profile goes is an error: there are no hand-written distances") {
    CHECK_THROWS_WITH_AS(Output("(defn test [] (fn [p] (- (length p) 0.5)))"), doctest::Contains("a function where a shape goes"), Error);
    CHECK_THROWS_WITH_AS(Output("(defn test [] (extrude (fn [q] (- (length q) 0.25))))"), doctest::Contains("a function where a profile goes"),
                         Error);
    CHECK(ErrorOf("(defn test [] (union (box) (fn [p] (- (y p) 1))))").kind == ErrorKind::Type);
    CHECK(ErrorOf("(defn test [] (translate :offset [0 1 0] (fn [p] (- (length p) 0.5))))").kind == ErrorKind::Type);
    CHECK(ErrorOf("(defn test [(on true)] (if on (fn [p] (- (length p) 0.5)) (box)))").kind == ErrorKind::Type);
    CHECK(ErrorOf("(def m {}) (defn test [] (paint :region (fn [p] (y p)) @m (box)))").kind == ErrorKind::Type);
    // A helper that makes a shape is called, so it is no distance.
    CHECK(Body("(defn part [] (sphere)) (defn test [] (translate :offset [0 1 0] (part)))") == "(translate [0 1 0] (sphere 0.5))");
}

TEST_CASE("a built-in curve is called at a constant t; a shape or a profile is not called") {
    CHECK_THROWS_WITH_AS(Output("(defn test [] (sphere :r ((sphere) [0 0 0])))"), doctest::Contains("is a shape, not a function"), Error);
    CHECK(ErrorOf("(defn test [] (sphere :r ((circle) [0 0])))").kind == ErrorKind::Type);
    // A curve's point at a constant t: each segment an even share of t.
    CHECK(Body("(defn test [] (translate :offset ((polyline :points [[0 0 0] [1 0 0] [1 2 0]]) 0.75) (sphere)))") ==
          "(translate [1 1 0] (sphere 0.5))");
    CHECK(Body("(defn test [] (translate :offset ((arc-curve :r 2 :from-deg 0 :to-deg 180) 0.5) (sphere)))") ==
          "(translate [0 2 0] (sphere 0.5))");
    CHECK(Body("(defn test [] (translate :offset ((translate :offset [1 0] (arc-curve :r 1 :to-deg 90)) 1) (sphere)))") ==
          "(translate [1 1 0] (sphere 0.5))");
    CHECK(ErrorOf("(defn test [(t 0.5)] (translate :offset ((arc-curve) t) (sphere)))").kind == ErrorKind::Constant);
    CHECK(ErrorOf("(defn test [] (sphere :r ((sphere) 1)))").kind == ErrorKind::Type);
    CHECK(ErrorOf("(defn test [] ((sphere) (box)))").kind == ErrorKind::Type);
    CHECK_THROWS_WITH_AS(Output("(defn test [] (let [a (sphere)] (a [0 0 0] [1 0 0])))"),
                         doctest::Contains("shapes together are (union a b)"), Error);
    CHECK(ErrorOf("(defn test [] (sphere :r (1 2)))").kind == ErrorKind::Type);
}

TEST_CASE("a function where a curve goes is sampled into a polyline") {
    // 2D when every point's z is 0; closed when it ends where it starts.
    CHECK(Body("(defn test [] (extrude (fill :segments 4 (fn [t] [(cos (* 2 pi t)) (sin (* 2 pi t)) 0]))))")
              .starts_with("(extrude 1 :round 0 :chamfer 0 (fill (polyline true 0 [1 0] [0 1] [-1 "));
    CHECK(Body("(defn test [] (wire :segments 2 :curve (fn [t] [0 t (* t t)])))") ==
          "(wire 0.02 1 (polyline false 0 [0 0 0] [0 0.5 0.25] [0 1 1]))");
    // Its points follow the parameters.
    CHECK(Body("(defn test [(h 1.0)] (wire :segments 1 :curve (fn [t] [0 (* h t) 0])))") ==
          "(wire 0.02 1 (polyline false 0 [0 0] (vec2 0 h)))");
    CHECK(Body("(defn test [] (sweep :segments 1 :curve (fn [t] [t 0 1]) (circle)))").starts_with("(sweep (polyline false 0 [0 0 1] [1 0 1])"));
    CHECK(ErrorOf("(defn test [] (wire :curve (fn [t] t)))").kind == ErrorKind::Type);
    CHECK(ErrorOf("(defn test [] (wire :segments 0 :curve (fn [t] [t 0 0])))").kind == ErrorKind::Limit);
    CHECK(ErrorOf("(defn test [] (wire :curve (fn [t] [0 0 0])))").kind == ErrorKind::Argument);
    CHECK_THROWS_WITH_AS(Output("(defn test [] (wire (fn [t] [t 0 0])))"), doctest::Contains("its curve goes as :curve"), Error);
}

TEST_CASE("a material's values may depend on the surface point and on the parameters") {
    // Point-dependent values are expressions of (surface-...) forms; a material with one has its textures as expressions
    // too, and no :scale.
    std::string out = Output("(defn test [] {:color (texture \"Bricks.jpg\" :scale 1.2) :emission \"Glow.png\" :scale 2})", kMaterial);
    CHECK(out.find(":color (surface-texture \"Bricks.jpg\" 1.2) :roughness 0.6 :metallic 0 :emission (surface-texture \"Glow.png\" 2) :alpha 1}") !=
          std::string::npos);
    // A number from a texture's channel.
    CHECK(Output("(defn test [] {:roughness (y (texture \"Bricks_ORM.png\"))})", kMaterial)
              .find(":roughness (y (surface-texture \"Bricks_ORM.png\" 1))") != std::string::npos);
    CHECK(Output("(defn test [] {:color (noise :scale 0.3)})", kMaterial).find(":color (vec3 (surface-noise 0.3 3 0.5 0))") != std::string::npos);
    CHECK(Output("(defn test [] {:color [1 1 1] :roughness (* (cavity) (edge :radius 0.01))})", kMaterial)
              .find(":roughness (* (surface-cavity 0.1) (surface-edge 0.01))") != std::string::npos);
    CHECK(Output("(defn test [] {:emission (vec3 (height))})", kMaterial).find("(surface-height)") != std::string::npos);
    // A parameter: the seed of a noise, or any value.
    CHECK(Output("(defn test [(g 0.8)] {:color (vec3 (noise :gain g :octaves 5))})", kMaterial).find("(surface-noise 1 5 g 0)") != std::string::npos);
    CHECK(Output("(defn test [(seed 3) (r 0.5)] {:color (noise :seed seed) :roughness r})", kMaterial).find("(surface-noise 1 3 0.5 seed)") !=
          std::string::npos);
    // A file's own names come first: a parameter named height is not the surface's.
    CHECK_NOTHROW(Output("(defn test [(height 1.0)] (sphere :r height))"));
}

TEST_CASE("mix blends numbers, colors and materials; remap makes patches") {
    CHECK(Output("(defn test [] {:color (mix :factor (noise) [1 0 0] [0 0 1])})", kMaterial)
              .find(":color (lerp [1 0 0] [0 0 1] (saturate (surface-noise 1 3 0.5 0)))") != std::string::npos);
    CHECK(Output("(defn test [] {:color [1 1 1] :roughness (remap (noise) 0.4 0.6)})", kMaterial)
              .find("(smoothstep 0.4 0.6 (surface-noise 1 3 0.5 0))") != std::string::npos);
    // Materials key by key, a key one leaves out at its default; alike values stay as they are.
    std::string mixed = Output("(def a {:color [1 0 0] :roughness 0.2}) (def b {:color [0 0 1] :emission \"Glow.png\"}) "
                               "(defn test [] (mix :factor (cavity) a b))",
                               kMaterial);
    CHECK(mixed.find(":color (lerp [1 0 0] [0 0 1] (saturate (surface-cavity 0.1)))") != std::string::npos);
    CHECK(mixed.find(":roughness (lerp 0.2 0.6 (saturate (surface-cavity 0.1))) :metallic 0 ") != std::string::npos);
    CHECK(mixed.find(":emission (lerp [0 0 0] (surface-texture \"Glow.png\" 1) (saturate (surface-cavity 0.1))) :alpha 1}") != std::string::npos);
    // A constant factor between constant materials folds.
    CHECK(Output("(defn test [] (mix :factor 0.5 {:color [1 0 0]} {:color [0 0 1]}))", kMaterial).find(":color [0.5 0 0.5]") !=
          std::string::npos);
    // :alpha is constant, so materials of different :alpha mix only by a constant.
    CHECK(ErrorOf("(defn test [] (mix :factor (noise) {:alpha 0.5} {}))", kMaterial).kind == ErrorKind::Constant);
    CHECK(ErrorOf("(defn test [] {:color (mix :factor 0.5 {} [1 0 0])})", kMaterial).kind == ErrorKind::Type);
}

TEST_CASE("values of the surface point go only into materials") {
    CHECK(ErrorOf("(defn test [] (sphere :r (noise)))").kind == ErrorKind::Type);
    CHECK(ErrorOf("(defn test [] (translate :offset (position) (sphere)))").kind == ErrorKind::Type);
    CHECK(ErrorOf("(defn test [] (if (> (cavity) 0.5) (sphere) (box)))").kind == ErrorKind::Type);
    CHECK(ErrorOf("(defn test [] {:alpha (noise)})", kMaterial).kind == ErrorKind::Constant);
    CHECK(ErrorOf("(defn test [] {:color (texture \"t\" [0 0])})", kMaterial).kind == ErrorKind::Argument);
    CHECK(ErrorOf("(defn test [] {:color (texture \"t\" :scale 0)})", kMaterial).kind == ErrorKind::Limit);
    CHECK(ErrorOf("(defn test [] {:color (vec3 (noise :octaves 9))})", kMaterial).kind == ErrorKind::Limit);
    CHECK(ErrorOf("(defn test [] {:color (vec3 (noise :gain 1.5))})", kMaterial).kind == ErrorKind::Limit);
    CHECK(ErrorOf("(defn test [] {:color (vec3 (noise :gain 0))})", kMaterial).kind == ErrorKind::Limit);
    CHECK(ErrorOf("(defn test [(r 0.1)] {:color (vec3 (cavity :radius r))})", kMaterial).kind == ErrorKind::Constant);
    // noise on shapes is displace-noise now.
    CHECK_THROWS_WITH_AS(Output("(defn test [] (noise :amplitude 0.1 (sphere)))"), doctest::Contains("displace-noise"), Error);
    CHECK_NOTHROW(Output("(defn test [] (displace-noise :amplitude 0.1 (sphere)))"));
}

TEST_CASE(":height bumps a material, and noise reads at a point of its own") {
    CHECK(Output("(defn test [] {:color [1 1 1] :height (* 0.001 (noise))})", kMaterial).find(":height (* 0.001 (surface-noise 1 3 0.5 0))") !=
          std::string::npos);
    // Mixed, a material without one is flat.
    CHECK(Output("(defn test [] (mix :factor (edge) {:height 0.25} {}))", kMaterial).find(":height (lerp 0.25 0 (saturate (surface-edge 0.02)))") !=
          std::string::npos);
    CHECK(ErrorOf("(defn test [] {:height [0 1 0]})", kMaterial).kind == ErrorKind::Type);
    CHECK(Output("(defn test [] {:color (vec3 (noise :at (* (position) [1 0.1 1])))})", kMaterial)
              .find("(surface-noise 1 3 0.5 0 (* (surface-position) [1 0.1 1]))") != std::string::npos);
    CHECK(ErrorOf("(defn test [] {:color (vec3 (noise :at 1))})", kMaterial).kind == ErrorKind::Type);
}

TEST_CASE("the noise library: ridges, cells, warp, random, and texture :at") {
    CHECK(Output("(defn test [] {:color (vec3 (ridges :scale 0.1))})", kMaterial).find("(surface-ridges 0.1 3 0)") != std::string::npos);
    std::string cells = Output("(defn test [] {:color (vec3 (- (y (cells :scale 0.05 :jitter 0.8)) (x (cells :scale 0.05 :jitter 0.8))))})", kMaterial);
    CHECK(cells.find("(surface-cells 0.05 0.8 0)") != std::string::npos);
    // warp's point is required, and what it gives is a point.
    CHECK(Output("(defn test [] {:color (vec3 (noise :at (warp :amount 0.004 (position))))})", kMaterial)
              .find("(surface-noise 1 3 0.5 0 (surface-warp (surface-position) 0.004 0.1 3 0))") != std::string::npos);
    CHECK(ErrorOf("(defn test [] {:color (vec3 (x (warp :amount 0.004)))})", kMaterial).kind == ErrorKind::Argument);
    CHECK(ErrorOf("(defn test [] {:color (vec3 (x (warp 1)))})", kMaterial).kind == ErrorKind::Type);
    CHECK(Output("(defn test [] {:color (vec3 (random (floor (/ (position) 0.2))))})", kMaterial).find("(surface-random (floor") !=
          std::string::npos);
    CHECK(Output("(defn test [] {:color (texture \"t.png\" :at (warp (position)))})", kMaterial)
              .find("(surface-texture \"t.png\" 1 (surface-warp") != std::string::npos);
    // Shapes take none of them.
    CHECK(ErrorOf("(defn test [] (translate :offset (warp [0 0 0]) (sphere)))").kind == ErrorKind::Type);
}

TEST_CASE("blur and grow read a value again around the point") {
    CHECK(Output("(defn test [] {:color (vec3 (blur :radius 0.003 (noise)))})", kMaterial).find("(surface-blur 0.003 12 (surface-noise 1 3 0.5 0))") !=
          std::string::npos);
    CHECK(Output("(defn test [(r 0.002)] {:color (vec3 (grow :radius r :samples 8 (noise)))})", kMaterial).find("(surface-grow r 8 (surface-noise") !=
          std::string::npos);
    // Colors too; a constant is itself.
    CHECK(Output("(defn test [] {:color (blur (texture \"t.png\"))})", kMaterial).find(":color (surface-blur 0.002 12 (surface-texture") !=
          std::string::npos);
    CHECK(Output("(defn test [] {:color (vec3 (blur 0.5))})", kMaterial).find(":color [0.5 0.5 0.5]") != std::string::npos);
    CHECK(ErrorOf("(defn test [] {:color (vec3 (blur :samples 0 (noise)))})", kMaterial).kind == ErrorKind::Limit);
    CHECK(ErrorOf("(defn test [] {:color (vec3 (blur :radius (noise) (noise)))})", kMaterial).kind == ErrorKind::Type);
    CHECK(ErrorOf("(defn test [] (sphere :r (blur (noise))))").kind == ErrorKind::Type);
}
