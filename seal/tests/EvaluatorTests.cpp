#include <doctest/doctest.h>

#include "seal/Builtins.h"
#include "seal/Docs.h"
#include "seal/Error.h"
#include "seal/Evaluator.h"
#include "seal/Math.h"
#include "seal/Printer.h"
#include "seal/Reader.h"

#include <map>

using namespace seal;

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

// The output of text as the file at path, on one line.
std::string Output(const std::string& text, const std::string& path = "test.seal") {
    Files files;
    files.texts[path] = text;
    return Flat(Evaluate(path, files.Reader()));
}

// The body of the output alone: what (shape name params body) holds third.
std::string Body(const std::string& text) {
    Files files;
    files.texts["test.seal"] = text;
    return Flat(Evaluate("test.seal", files.Reader()).items[3]);
}

struct Caught {
    ErrorKind kind = ErrorKind::File;
    std::string what;
};

Caught ErrorOf(const std::string& text, const std::string& path = "test.seal", Files files = {}) {
    files.texts[path] = text;
    try {
        Evaluate(path, files.Reader());
    } catch (const Error& e) {
        return {e.Kind(), e.what()};
    }
    FAIL("no error");
    return {};
}

}  // namespace

TEST_CASE("pick takes the item at a constant index, any kind of value") {
    std::string out = Output(R"((defshape row []
        (for [i (range 3)] (materialize :material (pick i "red" "green" "blue") (translate :offset (vec3 (pick i 0 1 2.5) 0 0) (sphere :r 0.1))))))", "row.seal");
    CHECK(out.find("(materialize \"green\" (translate [1 0 0]") != std::string::npos);
    CHECK(out.find("(materialize \"blue\" (translate [2.5 0 0]") != std::string::npos);
    CHECK_THROWS_WITH_AS(Output("(defshape row [] (pick 3 (sphere :r 1) (sphere :r 2)))", "row.seal"), doctest::Contains("2 items"), Error);
    CHECK_THROWS_WITH_AS(Output("(defshape row [(i 0.0)] (pick i (sphere :r 1) (sphere :r 2)))", "row.seal"),
                         doctest::Contains("must be constant"), Error);
}

TEST_CASE("no built-in shares its name with a math function, which would shadow it") {
    for (const NodeSpec& node : Nodes()) CHECK_MESSAGE(!IsMathFunction(node.name), node.name);
}

TEST_CASE("a shape's output") {
    CHECK(Output("(defshape test [] (materialize :material \"stone\" (sphere :r 0.5)))") ==
          "(shape \"test\" (params) (materialize \"stone\" (sphere 0.5)))");
}

TEST_CASE("defaults are written out, ints where floats go are floats") {
    CHECK(Body("(defshape test [] (materialize :material \"m\" (box :size [1 2 3])))") == "(materialize \"m\" (box [1 2 3] :round 0 :chamfer 0))");
    CHECK(Body("(defshape test [] (materialize :material \"m\" (cylinder :r 1 :height 2 :round 0.1)))") == "(materialize \"m\" (cylinder 1 2 :round 0.1 :chamfer 0))");
}

TEST_CASE("an edge is rounded or chamfered, not both, within half the smallest size") {
    CHECK(Body("(defshape test [] (box :size [1 2 3] :chamfer 0.1))") == "(box [1 2 3] :round 0 :chamfer 0.1)");
    CHECK(Body("(defshape test [] (extrude :depth 0.2 :round 0.02 (circle)))") == "(extrude 0.2 :round 0.02 :chamfer 0 (circle 0.5))");
    CHECK(ErrorOf("(defshape test [] (box :round 0.1 :chamfer 0.1))").what ==
          "test.seal:1: argument error in test, (box :round 0.1 :chamfer 0.1): `round` and `chamfer` together: give one");
    // Given as 0, either is not given; at run time, it is.
    CHECK_NOTHROW(Output("(defshape test [] (box :round 0 :chamfer 0.1))"));
    CHECK(ErrorOf("(defshape test [(c 0.1)] (cylinder :round 0.1 :chamfer c))").kind == ErrorKind::Argument);
    CHECK(ErrorOf("(defshape test [] (cylinder :r 0.1 :height 1 :chamfer 0.2))").what ==
          "test.seal:1: limit error in test, (cylinder :r 0.1 :height 1 :chamfer 0.2): `chamfer` must be at most half the smallest size, 0.1");
    CHECK(ErrorOf("(defshape test [] (beam :section [0.1 0.2] :chamfer 0.06))").kind == ErrorKind::Limit);
    CHECK(ErrorOf("(defshape test [] (extrude :depth 0.1 :chamfer 0.06 (circle)))").kind == ErrorKind::Limit);
}

TEST_CASE("inflate and shrink move the surface; skin makes a shell on a side of it") {
    CHECK(Body("(defshape test [] (inflate :d 0.1 (box)))") == "(inflate 0.1 (box [1 1 1] :round 0 :chamfer 0))");
    CHECK(Body("(defshape test [] (extrude (shrink :d 0.1 (circle))))") == "(extrude 1 :round 0 :chamfer 0 (shrink 0.1 (circle 0.5)))");
    CHECK(Body("(defshape test [] (skin :side 1 (sphere)))") == "(skin 0.05 1 (sphere 0.5))");
    CHECK(ErrorOf("(defshape test [] (skin :side 2 (sphere)))").kind == ErrorKind::Limit);
    CHECK(ErrorOf("(defshape test [(s -1)] (skin :side s (sphere)))").kind == ErrorKind::Constant);
    CHECK(ErrorOf("(defshape test [] (shrink :d -0.1 (sphere)))").kind == ErrorKind::Limit);
}

TEST_CASE("a polyline's corners are rounded by one radius, or each by its own") {
    CHECK(Body("(defshape test [] (wire :curve (polyline :round 0.1 :points [[0 0] [1 0] [1 1]])))") ==
          "(wire 0.02 1 (polyline false 0.1 [0 0] [1 0] [1 1]))");
    CHECK(Body("(defshape test [(r 0.1)] (wire :curve (polyline :round [0 r 0] :points [[0 0] [1 0] [1 1]])))") ==
          "(wire 0.02 1 (polyline false [0 r 0] [0 0] [1 0] [1 1]))");
    CHECK_THROWS_WITH_AS(Output("(defshape test [] (wire :curve (polyline :round [0 0.1] :points [[0 0] [1 0] [1 1]])))"),
                         doctest::Contains("`round` gives one per point: 3 points, 2 given"), Error);
    CHECK(ErrorOf("(defshape test [] (wire :curve (polyline :round [0 -0.1 0] :points [[0 0] [1 0] [1 1]])))").kind == ErrorKind::Limit);
}

TEST_CASE("smooth blends take :paint, the materials' share of the blend") {
    CHECK(Body("(defshape test [] (smooth-union :k 0.1 :paint 0 (sphere) (box)))") ==
          "(smooth-union 0.1 :paint 0 (sphere 0.5) (box [1 1 1] :round 0 :chamfer 0))");
    CHECK(ErrorOf("(defshape test [] (smooth-intersect :paint 1.5 (sphere) (box)))").kind == ErrorKind::Limit);
}

TEST_CASE("a bend's frame is turned onto :axis and :up") {
    CHECK(Body("(defshape test [] (bend :deg-per-meter 10 (sphere)))") == "(bend 10 (sphere 0.5))");
    // Along Y, curling toward -X: a quarter turn about Z.
    CHECK(Body("(defshape test [] (bend :deg-per-meter 10 :axis [0 1 0] :up [-1 0 0] (sphere)))") ==
          "(rotate [0 0 1] 90 (bend 10 (rotate [0 0 1] -90 (sphere 0.5))))");
    // :up is made square to :axis.
    CHECK(Body("(defshape test [] (bend :deg-per-meter 10 :up [0.5 1 0] (sphere)))") == "(bend 10 (sphere 0.5))");
    CHECK(ErrorOf("(defshape test [] (bend :axis [0 1 0] (sphere)))").kind == ErrorKind::Limit);
}

TEST_CASE("loft places its profiles along Z, evenly or at the fractions given") {
    CHECK(Body("(defshape test [] (loft :length 2 (rectangle) (circle)))") == "(loft 2 [] (rectangle [1 1] :round 0 :chamfer 0) (circle 0.5))");
    CHECK(Body("(defshape test [] (loft :at [0 0.3 1] (circle) (circle :r 0.2) (circle)))") ==
          "(loft 1 [0 0.3 1] (circle 0.5) (circle 0.2) (circle 0.5))");
    CHECK(ErrorOf("(defshape test [] (loft :at [0 1] (circle) (circle) (circle)))").kind == ErrorKind::Argument);
    CHECK(ErrorOf("(defshape test [] (loft :at [0.5 0.2] (circle) (circle)))").kind == ErrorKind::Limit);
    CHECK(ErrorOf("(defshape test [] (loft :at [0 1.5] (circle) (circle)))").kind == ErrorKind::Limit);
    CHECK(ErrorOf("(defshape test [] (loft (circle)))").kind == ErrorKind::Argument);
}

TEST_CASE("sweep moves its profiles along a curve") {
    CHECK(Body("(defshape test [] (sweep (circle :r 0.1)))") ==
          "(sweep (polyline false 0 [0 0 -0.5] [0 0 0.5]) [0 1 0] 0 [1 1] [] (circle 0.1))");
    CHECK(Body("(defshape test [] (sweep :curve (arc-curve) :up [0 0 1] :twist 90 :scale [1 2] (circle) (rectangle)))") ==
          "(sweep (arc-curve 0.5 0 180) [0 0 1] 90 [1 2] [] (circle 0.5) (rectangle [1 1] :round 0 :chamfer 0))");
    CHECK(ErrorOf("(defshape test [] (sweep :curve (circle) (circle)))").kind == ErrorKind::Type);
    CHECK(ErrorOf("(defshape test [] (sweep :at [0 1] (circle)))").kind == ErrorKind::Argument);
}

TEST_CASE("repeat-along copies along a curve") {
    CHECK(Body("(defshape test [] (repeat-along (sphere)))") == "(repeat-along (polyline false 0 [0 0 -0.5] [0 0 0.5]) 8 [0 1 0] (sphere 0.5))");
    CHECK(ErrorOf("(defshape test [(n 3)] (repeat-along :count n (sphere)))").kind == ErrorKind::Constant);
    CHECK(ErrorOf("(defshape test [b] (repeat-along (on-bone :b b (sphere))))").kind == ErrorKind::Argument);
}

TEST_CASE(":align places a node by its box, after :axis turns it") {
    CHECK(Body("(defshape test [] (box :size [1 2 1] :align [0 -1 0]))") == "(align [0 -1 0] (box [1 2 1] :round 0 :chamfer 0))");
    CHECK(Body("(defshape test [] (box :align [0 0 0]))") == "(box [1 1 1] :round 0 :chamfer 0)");
    CHECK(Body("(defshape test [] (cylinder :axis [1 0 0] :align [-1 0 0]))") ==
          "(align [-1 0 0] (rotate [0 0 -1] 90 (cylinder 0.5 1 :round 0 :chamfer 0)))");
    CHECK(Body("(defshape test [] (extrude (rectangle :size [2 1] :align [-1 -1])))") ==
          "(extrude 1 :round 0 :chamfer 0 (align [-1 -1] (rectangle [2 1] :round 0 :chamfer 0)))");
    CHECK(ErrorOf("(defshape test [] (box :align [0 -2 0]))").kind == ErrorKind::Limit);
    CHECK(ErrorOf("(defshape test [] (cylinder :from [0 0 0] :to [1 0 0] :align [1 0 0]))").kind == ErrorKind::Argument);
    CHECK(ErrorOf("(defshape test [] (align :anchor [0 1 0] (box)))").kind == ErrorKind::Name);
    CHECK(ErrorOf("(defshape test [] (half-space :align [0 1 0]))").kind == ErrorKind::Argument);
}

TEST_CASE("a vec2 where a position, offset or direction in 3D goes lies in the XY plane") {
    CHECK(Body("(defshape test [] (translate :offset [1 2] (sphere)))") == "(translate [1 2 0] (sphere 0.5))");
    CHECK(Body("(defshape test [] (mirror :normal [1 0] (sphere)))") == "(mirror [1 0 0] (sphere 0.5))");
    CHECK(Body("(defshape test [] (box :align [0 -1]))") == "(align [0 -1 0] (box [1 1 1] :round 0 :chamfer 0))");
    CHECK(Body("(defshape test [(o [1 2])] (translate :offset o (sphere)))") == "(translate (vec3 o 0) (sphere 0.5))");
    // Not a size or a scale, which have no plane.
    CHECK(ErrorOf("(defshape test [] (box :size [1 1]))").kind == ErrorKind::Type);
}

std::vector<Warning> WarningsOf(const std::string& text) {
    FileReader read = [&](const std::string&) { return text; };
    std::vector<Warning> warnings;
    Evaluate("test.seal", read, {}, &warnings);
    return warnings;
}

TEST_CASE("warnings: a split that makes no parts, and folded copies that reach out of their own region") {
    CHECK(WarningsOf("(defshape test [] (split (sphere) (box)))").empty());
    CHECK(WarningsOf("(defshape test [] (translate :offset [0 1 0] (split (sphere) (box))))").empty());
    std::vector<Warning> split = WarningsOf("(defshape test []\n  (smooth-union (split (sphere) (box)) (sphere)))");
    REQUIRE(split.size() == 1);
    CHECK(split[0].Text().starts_with("test.seal:2: warning in test, (split (sphere 0.5) (box [1 1 1] :round 0 ...): this split makes no parts here"));
    CHECK(WarningsOf("(defshape test [] (repeat :spacing [1 0 0] :counts [3 1 1] (sphere :r 0.4)))").empty());
    std::vector<Warning> cell = WarningsOf("(defshape test [] (repeat :spacing [1 0 0] :counts [3 1 1] (translate :offset [0.2 0 0] (sphere :r 0.4))))");
    REQUIRE(cell.size() == 1);
    CHECK(cell[0].message.starts_with("a copy reaches 0.6 along X from its cell's middle, past half the spacing, 0.5"));
    CHECK(WarningsOf("(defshape test [] (repeat-polar :count 6 (translate :offset [1 0 0] (sphere :r 0.3))))").empty());
    CHECK(WarningsOf("(defshape test [] (repeat-polar :count 6 (translate :offset [1 0 0] (sphere :r 0.6))))").size() == 1);
}

TEST_CASE("counts are whole numbers") {
    CHECK(Body("(defshape test [] (extrude (stairs :count 3)))") == "(extrude 1 :round 0 :chamfer 0 (stairs [0.25 0.2] 3))");
    CHECK(ErrorOf("(defshape test [] (extrude (stairs :count 2.5)))").kind == ErrorKind::Type);
    CHECK(ErrorOf("(defshape test [] (scatter :seed 1.5 (sphere)))").kind == ErrorKind::Type);
}

TEST_CASE("a body and the shapes of an operation that takes one thing are a union") {
    CHECK(Body("(defshape test [] (materialize :material \"m\" (sphere :r 1) (sphere :r 2)))") ==
          "(materialize \"m\" (union (sphere 1) (sphere 2)))");
    CHECK(Body("(defshape test [] (materialize :material \"m\" ((sphere :r 1) (sphere :r 2))))") ==
          "(materialize \"m\" (union (sphere 1) (sphere 2)))");
    CHECK(Body("(defshape test [] (materialize :material \"a\" (sphere :r 1)) (materialize :material \"b\" (sphere :r 2)))") ==
          "(union (materialize \"a\" (sphere 1)) (materialize \"b\" (sphere 2)))");
}

TEST_CASE("for, let and if expand") {
    CHECK(Body("(defshape test [] (materialize :material \"m\" (for [i (range 3)] (translate :offset [i 0 0] (sphere :r 0.1)))))") ==
          "(materialize \"m\" (union (translate [0 0 0] (sphere 0.1)) (translate [1 0 0] (sphere 0.1)) (translate [2 0 0] (sphere 0.1))))");
    // Inside an operation the copies are separate arguments.
    CHECK(Body("(defshape test [] (materialize :material \"m\" (smooth-union :k 0.1 (for [x [-1 1]] (translate :offset [x 0 0] (sphere :r 0.5))))))") ==
          "(materialize \"m\" (smooth-union 0.1 :paint 1 (translate [-1 0 0] (sphere 0.5)) (translate [1 0 0] (sphere 0.5))))");
    CHECK(Body("(defshape test [] (materialize :material \"m\" (for [p [[1 2 3] [0 0.5 0]]] (translate :offset p (sphere :r (y p))))))") ==
          "(materialize \"m\" (union (translate [1 2 3] (sphere 2)) (translate [0 0.5 0] (sphere 0.5))))");
    CHECK(Body("(defshape test [] (let [r 0.5 d (* r 2)] (materialize :material \"m\" (sphere :r d))))") == "(materialize \"m\" (sphere 1))");
    CHECK(Body("(defshape test [] (materialize :material \"m\" (sphere :r (if (> 2 1) 0.5 0.25))))") == "(materialize \"m\" (sphere 0.5))");
    CHECK(Body("(defshape test [] (materialize :material \"m\" (for [i (range 1 7 3)] (sphere :r i))))") ==
          "(materialize \"m\" (union (sphere 1) (sphere 4)))");
}

TEST_CASE("defs and helpers inline") {
    const char* text = R"(
        (def wall 0.02)
        (defshape hollow [(s (sphere :r 0.1)) (t wall)] (skin :thickness t s))
        (defshape test [] (materialize :material "m" (hollow :s (sphere :r 1)) (hollow :s (sphere :r 2) :t 0.1))))";
    CHECK(Body(text) == "(materialize \"m\" (union (skin 0.02 -1 (sphere 1)) (skin 0.1 -1 (sphere 2))))");
}

TEST_CASE("run-time parameters stay as expressions; constants fold") {
    CHECK(Output("(defshape test [(size [1 2 3]) (open 0)] (materialize :material \"m\" (box :size (* 0.5 2 size)) (sphere :r (+ 1 open -1))))") ==
          "(shape \"test\" (params (size [1 2 3]) (open 0)) (materialize \"m\" (union (box size :round 0 :chamfer 0) (sphere open))))");
    CHECK(Body("(defshape test [(h 1.0)] (materialize :material \"m\" (translate :offset (vec3 0 (* 0.2 -2 h) 0) (sphere :r 0.1))))") ==
          "(materialize \"m\" (translate (vec3 0 (* -0.4 h) 0) (sphere 0.1)))");
    CHECK(Body("(defshape test [(h 1.0)] (materialize :material \"m\" (translate :offset [0 (* 0 h) 0] (sphere :r 0.1))))") ==
          "(materialize \"m\" (translate [0 0 0] (sphere 0.1)))");
    CHECK(Body("(defshape test [(open false)] (materialize :material \"m\" (if open (sphere :r 1) (sphere :r 2))))") ==
          "(materialize \"m\" (if open (sphere 1) (sphere 2)))");
    CHECK(Body("(defshape test [(s [1 1 1])] (materialize :material \"m\" (box :size (vec3 (+ (x s) 0.1) 0.5 1))))") ==
          "(materialize \"m\" (box (vec3 (+ (x s) 0.1) 0.5 1) :round 0 :chamfer 0))");
}

TEST_CASE("math on constants") {
    CHECK(Body("(defshape test [] (materialize :material \"m\" (sphere :r (/ 7 2))))") == "(materialize \"m\" (sphere 3))");
    CHECK(Body("(defshape test [] (materialize :material \"m\" (sphere :r (/ 7.0 2))))") == "(materialize \"m\" (sphere 3.5))");
    CHECK(Body("(defshape test [] (materialize :material \"m\" (box :size (* [1 2 3] 0.5))))") == "(materialize \"m\" (box [0.5 1 1.5] :round 0 :chamfer 0))");
    CHECK(Body("(defshape test [] (materialize :material \"m\" (sphere :r (length [3 4]))))") == "(materialize \"m\" (sphere 5))");
    CHECK(Body("(defshape test [] (materialize :material \"m\" (sphere :r (max 0.1 (- 0.5) (abs -0.3)))))") == "(materialize \"m\" (sphere 0.3))");
    CHECK(Body("(defshape test [] (materialize :material \"m\" (box :size (vec3 1))))") == "(materialize \"m\" (box [1 1 1] :round 0 :chamfer 0))");
}

TEST_CASE("materialize is optional") {
    CHECK(Output("(defshape test [] (box :size [1 1 1]) (materialize :material \"m\" (sphere :r 1)))") ==
          "(shape \"test\" (params) (union (box [1 1 1] :round 0 :chamfer 0) (materialize \"m\" (sphere 1))))");
}

TEST_CASE("from/to replaces the height") {
    CHECK(Body("(defshape test [] (materialize :material \"m\" (capsule :r 0.1 :from [0 0 0] :to [0 1 0])))") ==
          "(materialize \"m\" (capsule 0.1 :from [0 0 0] :to [0 1 0]))");
}

TEST_CASE("directions are normalized; profiles take their own forms") {
    CHECK(Body("(defshape test [] (materialize :material \"m\" (rotate :axis [0 2 0] :deg 90 (sphere :r 1))))") ==
          "(materialize \"m\" (rotate [0 1 0] 90 (sphere 1)))");
    CHECK(Body("(defshape test [] (materialize :material \"m\" (extrude :depth 0.1 (rotate :deg 30 (translate :offset [1 0] (circle :r 0.5))))))") ==
          "(materialize \"m\" (extrude 0.1 :round 0 :chamfer 0 (rotate 30 (translate [1 0] (circle 0.5)))))");
    CHECK(Body("(defshape test [] (materialize :material \"m\" (scale :factor [1 0.5 1] (sphere :r 1))))") ==
          "(materialize \"m\" (scale [1 0.5 1] (sphere 1)))");
}

TEST_CASE("split stays") {
    CHECK(Body("(defshape test [] (materialize :material \"m\" (split (sphere :r 1) (split (sphere :r 2) (sphere :r 3)))))") ==
          "(materialize \"m\" (split (sphere 1) (split (sphere 2) (sphere 3))))");
}

TEST_CASE("bones and proxies") {
    const char* text = R"(
        (defshape test [(size 1.0) head]
          (materialize :material "m" (on-bone :b head (translate :offset (rest head) (sphere :r size)))))
        (defproxy test [size head] (sphere :r size)))";
    CHECK(Output(text) ==
          "(shape \"test\" (params (size 1) head) (materialize \"m\" (on-bone head (translate (rest head) (sphere size)))) (proxy (sphere size)))");
}

TEST_CASE("the main shape is named like the file, _ read as -") {
    CHECK(Output("(defshape desk-lamp [] (materialize :material \"m\" (sphere :r 1)))", "desk_lamp.seal") ==
          "(shape \"desk-lamp\" (params) (materialize \"m\" (sphere 1)))");
}

TEST_CASE("every argument is named and has a default") {
    CHECK(Body("(defshape test [] (box))") == "(box [1 1 1] :round 0 :chamfer 0)");
    CHECK(Body("(defshape test [] (cylinder :height 2))") == "(cylinder 0.5 2 :round 0 :chamfer 0)");
    CHECK(Body("(defshape test [] (extrude (polygon :corners [[0 0] [1 0] [0 1]])))") == "(extrude 1 :round 0 :chamfer 0 (polygon [0 0] [1 0] [0 1]))");
    CHECK(Body("(defshape test [] (mirror :normal [1 0 0] (sphere)))") == "(mirror [1 0 0] (sphere 0.5))");
    CHECK(Body("(defshape test [] (mirror :normal [[1 0 0] [0 0 1]] (sphere)))") == "(mirror [1 0 0] [0 0 1] (sphere 0.5))");
    CHECK(Body("(defshape test [] (materialize (sphere)))") == "(materialize \"default\" (sphere 0.5))");
    CHECK(Body("(defshape part [(r 0.1) (h 2)] (cylinder :r r :height h)) (defshape test [] (part :h 3))") ==
          "(cylinder 0.1 3 :round 0 :chamfer 0)");
}

TEST_CASE("defprofile makes a profile, defshape a shape, and def holds plain values") {
    CHECK(Body("(defprofile outline [(r 0.2)] (circle :r r)) (defshape test [] (extrude :depth 0.1 (outline :r 0.3)))") ==
          "(extrude 0.1 :round 0 :chamfer 0 (circle 0.3))");
    CHECK(ErrorOf("(defprofile outline [] (sphere)) (defshape test [] (outline))").what ==
          "test.seal:1: type error in test, (outline): outline is a defprofile but its body is a shape: define it with defshape");
    CHECK(ErrorOf("(defshape outline [] (circle)) (defshape test [] (extrude (outline)))").kind == ErrorKind::Type);
    CHECK(ErrorOf("(defprofile test [] (circle))").kind == ErrorKind::Definition);
    CHECK(ErrorOf("(def ball (sphere)) (defshape test [] ball)").kind == ErrorKind::Type);
    CHECK(Body("(def r 0.25) (defshape test [] (sphere :r r))") == "(sphere 0.25)");
}

TEST_CASE("operations have kinds; nothing that moves space goes around on-bone") {
    CHECK(FindNodes("translate")[0]->kind == Kind::MovesSpace);
    CHECK(FindNodes("smooth-union")[0]->kind == Kind::Combines);
    CHECK(FindNodes("skin")[0]->kind == Kind::ChangesSurface);
    CHECK(FindNodes("materialize")[0]->kind == Kind::Paints);
    CHECK(FindNodes("translate")[0]->single);
    CHECK(!FindNodes("subtract")[0]->single);
    CHECK(ErrorOf("(defshape test [b] (translate :offset [0 1 0] (on-bone :b b (sphere))))").kind == ErrorKind::Argument);
    CHECK(Body("(defshape test [b] (inflate :d 0.01 (on-bone :b b (sphere))))") == "(inflate 0.01 (on-bone b (sphere 0.5)))");
}

TEST_CASE("curves are 2D or 3D by their points, and have no inside") {
    CHECK(Body("(defcurve rail [(h 0.5)] (polyline :points [[0 h 0] [1 h 0]])) (defcurve test2 [] (rail)) (defshape test [] (sphere))") ==
          "(sphere 0.5)");
    CHECK(ErrorOf("(defshape test [] (polyline :points [[0 0] [1 0 0]]))").kind == ErrorKind::Type);
    CHECK(ErrorOf("(defshape test [] (polyline))").what ==
          "test.seal:1: type error in test, (defshape test): the main shape is a 2D curve: make a shape of it, with wire or sweep");
    CHECK(ErrorOf("(defshape test [] (union (polyline) (polyline)))").kind == ErrorKind::Type);
    CHECK(ErrorOf("(defshape test [] (skin (polyline)))").kind == ErrorKind::Type);
    CHECK(ErrorOf("(defshape test [] (bezier :points [[0 0] [1 1] [2 0] [3 1]]))").kind == ErrorKind::Argument);
    CHECK(ErrorOf("(defcurve rail [] (sphere)) (defshape test [] (rail))").what ==
          "test.seal:1: type error in test, (rail): rail is a defcurve but its body is a shape: define it with defshape");
    CHECK(ErrorOf("(def rail (polyline)) (defshape test [] (translate rail))").kind == ErrorKind::Type);
    CHECK(Body("(defshape test [] (sphere))") == "(sphere 0.5)");
}

TEST_CASE("fill and stroke make profiles of 2D curves") {
    CHECK(Body("(defshape test [] (extrude (fill (polyline :closed true :points [[0 0] [1 0] [0 1]]))))") ==
          "(extrude 1 :round 0 :chamfer 0 (fill (polyline true 0 [0 0] [1 0] [0 1])))");
    CHECK(Body("(defshape test [] (extrude (stroke :taper 0.5 (spline))))") == "(extrude 1 :round 0 :chamfer 0 (stroke 0.02 0.5 (spline false [0 0] [0.5 0.5] [1 0])))");
    CHECK(Body("(defshape test [] (extrude (fill (translate :offset [1 0] (arc-curve :to-deg 360)))))") ==
          "(extrude 1 :round 0 :chamfer 0 (fill (translate [1 0] (arc-curve 0.5 0 360))))");
    CHECK(ErrorOf("(defshape test [] (extrude (fill (polyline :points [[0 0 0] [1 0 0]]))))").what ==
          "test.seal:1: type error in test, (fill (polyline :points [[0 0 0] [1 0 0]])): fill takes 2D curves, got a 3D one");
    CHECK(ErrorOf("(defshape test [] (extrude (stroke (polyline) (polyline))))").kind == ErrorKind::Argument);
}

TEST_CASE(":axis turns a node's own axis, by the shortest turn") {
    CHECK(Body("(defshape test [] (cylinder :axis [1 0 0]))") == "(rotate [0 0 -1] 90 (cylinder 0.5 1 :round 0 :chamfer 0))");
    CHECK(Body("(defshape test [] (cylinder :axis [0 1 0]))") == "(cylinder 0.5 1 :round 0 :chamfer 0)");
    CHECK(Body("(defshape test [] (cylinder :axis [0 -1 0]))") == "(rotate [0 0 -1] 180 (cylinder 0.5 1 :round 0 :chamfer 0))");
    CHECK(Body("(defshape test [] (extrude :axis [0 1 0] (circle)))") == "(rotate [-1 0 0] 90 (extrude 1 :round 0 :chamfer 0 (circle 0.5)))");
    CHECK(Body("(defshape test [] (repeat-polar :axis [0 0 1] :count 4 (sphere)))") ==
          "(rotate [1 0 0] 90 (repeat-polar 4 :mirror false (rotate [1 0 0] -90 (sphere 0.5))))");
    CHECK(Body("(defshape test [] (extrude (lens :axis [1 0])))") == "(extrude 1 :round 0 :chamfer 0 (rotate -90 (lens 0.4 1)))");
    CHECK(ErrorOf("(defshape test [] (cylinder :axis [1 0 0] :from [0 0 0] :to [1 0 0]))").kind == ErrorKind::Argument);
    CHECK(ErrorOf("(defshape test [(a [1 0 0])] (cylinder :axis a))").kind == ErrorKind::Constant);
    CHECK(ErrorOf("(defshape test [] (box :axis [1 0 0]))").kind == ErrorKind::Argument);
}

TEST_CASE("errors name their kind, place, shape and form") {
    CHECK(ErrorOf("(defshape test [] (materialize :material \"m\" (spere 0.1)))").what ==
          "test.seal:1: name error in test, spere: unknown `spere`, did you mean `sphere`?");
    CHECK(ErrorOf("(defshape test []\n  (materialize :material \"m\" (cylinder :r 0.1 :height 0.5 :round 0.01 :round 0.02)))").what ==
          "test.seal:2: argument error in test, (cylinder :r 0.1 :height 0.5 :round 0.01 :round ...): :round given twice");
    CHECK(ErrorOf("(defshape test [] (materialize :material \"m\" (sphere :r [1 2 3])))").what ==
          "test.seal:1: type error in test, [1 2 3]: `r` expects float, got vec3");
    CHECK(ErrorOf("(defshape test [] (materialize :material \"m\" (cylinder :r -0.1 :height 0.5)))").what ==
          "test.seal:1: limit error in test, -0.1: `r` must be > 0, got -0.1");
    CHECK(ErrorOf("(defshape test [] (materialize :material \"m\" (box [1 1 1])))").what ==
          "test.seal:1: argument error in test, [1 1 1]: arguments are named: (box :size ...)");
    CHECK(ErrorOf("(defshape part [(r 0.1)] (sphere :r r)) (defshape test [] (part 0.2))").what ==
          "test.seal:1: argument error in test, 0.2: arguments are named: (part :r ...)");
    CHECK(ErrorOf("(defshape part [r] (sphere :r r)) (defshape test [] (part :r 0.2))").what ==
          "test.seal:1: definition error in test, (part :r 0.2): part's parameter `r` needs a default: (r value)");
    CHECK(ErrorOf("(defshape test [] (sphere :radius 1))").what ==
          "test.seal:1: argument error in test, (sphere :radius 1): unknown :radius; sphere takes :r, :align");
    CHECK(ErrorOf("(defshape test [(n 3)] (materialize :material \"m\" (repeat-polar :count n (sphere :r 1))))").kind == ErrorKind::Constant);
    CHECK(ErrorOf("(defshape test [(n 3)] (materialize :material \"m\" (for [i (range n)] (sphere :r 1))))").kind == ErrorKind::Constant);
    CHECK(ErrorOf("(defshape a [] (a)) (defshape test [] (materialize :material \"m\" (a)))").kind == ErrorKind::Definition);
    CHECK(ErrorOf("(defshape other [] (sphere :r 1))").what == "test.seal: name error: the file has no main shape: a defshape named test");
    CHECK(ErrorOf("(defshape test [] (sphere :r 1)) (defshape test [] (sphere :r 2))").kind == ErrorKind::Name);
    CHECK(ErrorOf("(defshape box [] (sphere :r 1))").kind == ErrorKind::Name);
    CHECK(ErrorOf("(defshape test [] (materialize :material \"m\" (box :size 1)))").kind == ErrorKind::Type);
    CHECK(ErrorOf("(defshape test [] (materialize :material \"m\" (capsule :r 0.5 :height 0.6)))").kind == ErrorKind::Limit);
    CHECK(ErrorOf("(defshape test [] (materialize :material \"m\" (box :size [1 1 1] :round 0.6)))").kind == ErrorKind::Limit);
    CHECK(ErrorOf("(defshape test [] (materialize :material \"m\" (capsule :r 0.1 :height 1 :from [0 0 0] :to [0 1 0])))").kind == ErrorKind::Argument);
    CHECK(ErrorOf("(defshape test [] (materialize :material \"m\" (capsule :r 0.1 :from [0 0 0])))").kind == ErrorKind::Argument);
    CHECK(ErrorOf("(defshape test [] (materialize :material \"m\" (union (sphere :r 1) (circle :r 1))))").kind == ErrorKind::Type);
    CHECK(ErrorOf("(defshape test [] (materialize :material \"m\" (extrude :depth 0.1 (sphere :r 1))))").kind == ErrorKind::Type);
    CHECK(ErrorOf("(defshape test [b] (materialize :material \"m\" (translate :offset [0 1 0] (on-bone :b b (sphere :r 1)))))").kind == ErrorKind::Argument);
    CHECK(ErrorOf("(defshape test [] (materialize :material \"m\" (sphere :r 1) 0.5))").kind == ErrorKind::Argument);
    CHECK(ErrorOf("(defshape test [] (materialize :material \"m\" (repeat :spacing [1 0 0] :counts [2.5 1 1] (sphere :r 0.1))))").kind == ErrorKind::Limit);
    CHECK(ErrorOf("(defshape test [] (materialize :material \"m\" (mirror :normal [0 0 0] (sphere :r 1))))").kind == ErrorKind::Limit);
    CHECK(ErrorOf("(defproxy test [] (sphere :r 1)) (defshape other [] (sphere :r 1))", "test.seal").kind == ErrorKind::Definition);
    CHECK(ErrorOf("(defshape test [] (materialize :material \"m\" (sphere :r (/ 1 0))))").kind == ErrorKind::Limit);
    // A file is all its shape: it imports nothing.
    CHECK(ErrorOf("(import \"b\") (defshape test [] (sphere :r 1))").kind == ErrorKind::Argument);
}

TEST_CASE("the examples in the docs evaluate") {
    std::vector<DocBlock> doc = Documentation();
    std::map<std::string, std::string> examples;
    for (const auto& [name, text] : DocExamples(doc)) examples[name] = text;
    REQUIRE(examples.contains("crate.seal"));
    REQUIRE(examples.contains("desk_lamp.seal"));
    REQUIRE(examples.contains("mushroom.seal"));
    for (const auto& [path, text] : examples) {
        INFO(path);
        CHECK_NOTHROW(Output(text, path));
    }
}

TEST_CASE("the crate's output") {
    std::map<std::string, std::string> examples;
    for (const auto& [name, text] : DocExamples(Documentation())) examples[name] = text;
    // The for's five bands, each offset an expression of the run-time size.
    const char* expected = R"seal(
        (shape "crate"
          (params (size [1 1 1]))
          (translate
            (* size [0 0.5 0])
            (union
              (materialize "wood"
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
                  (box (+ (* (- (+ size 0.01) 0.08) [0 1 1]) (* (+ size 0.01) [2 0 0])) :round 0 :chamfer 0)))))
          (proxy (translate (* size [0 0.5 0]) (box size :round 0 :chamfer 0))))
    )seal";
    std::vector<Form> forms = Read(expected, "expected");
    REQUIRE(forms.size() == 1);
    CHECK(Output(examples["crate.seal"], "crate.seal") == Flat(forms[0]));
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

namespace {

Form Constant(const std::string& text) { return Read(text, "test")[0]; }

std::string OutputWith(const std::string& text, Constants constants, Files files = {}) {
    files.texts["test.seal"] = text;
    return Flat(Evaluate("test.seal", files.Reader(), constants));
}

Caught ConstError(const std::string& text, Constants constants, Files files = {}) {
    files.texts["test.seal"] = text;
    try {
        Evaluate("test.seal", files.Reader(), constants);
    } catch (const Error& e) {
        return {e.Kind(), e.what()};
    }
    FAIL("no error");
    return {};
}

}  // namespace

TEST_CASE("a defconst is its default, or the value an object sets") {
    const char* text = "(defconst count 2) (defconst size 0.5) (defshape test [] (repeat-polar :count count (sphere :r size)))";
    CHECK(OutputWith(text, {}) == "(shape \"test\" (params) (repeat-polar 2 :mirror false (sphere 0.5)))");
    // Only the values that differ from the default are listed.
    CHECK(OutputWith(text, {{"count", Constant("5")}, {"size", Constant("0.5")}}) ==
          "(shape \"test\" (params) (repeat-polar 5 :mirror false (sphere 0.5)) (constants (count 5)))");
    // A defconst decides structure: a for's range, an if.
    CHECK(OutputWith("(defconst n 1) (defshape test [] (for [i (range n)] (sphere :r 1)))", {{"n", Constant("2")}}) ==
          "(shape \"test\" (params) (union (sphere 1) (sphere 1)) (constants (n 2)))");
    CHECK(OutputWith("(defconst big false) (defshape test [] (if big (sphere :r 2) (sphere :r 1)))", {{"big", Constant("1")}}) ==
          "(shape \"test\" (params) (sphere 2) (constants (big true)))");
    CHECK(OutputWith("(defconst at [0 0 0]) (defshape test [] (translate :offset at (sphere :r 1)))", {{"at", Constant("[1 2 3]")}}) ==
          "(shape \"test\" (params) (translate [1 2 3] (sphere 1)) (constants (at [1 2 3])))");
}

TEST_CASE("defconst errors") {
    const char* text = "(defconst count 2) (defconst size 0.5) (defshape test [] (repeat-polar :count count (sphere :r size)))";
    CHECK(ConstError(text, {{"color", Constant("1")}}).kind == ErrorKind::Name);
    CHECK(ConstError(text, {{"count", Constant("2.5")}}).kind == ErrorKind::Type);
    CHECK(ConstError(text, {{"size", Constant("[1 2]")}}).kind == ErrorKind::Type);
    CHECK(ConstError("(defshape test [(n 2)] (sphere :r 1)) (defconst bad n)", {}).kind == ErrorKind::Name);
    CHECK(ConstError("(defconst c (sphere :r 1)) (defshape test [] (sphere :r c))", {}).kind == ErrorKind::Type);
    CHECK(ConstError("(defshape test [] (defconst c 1) (sphere :r 1))", {}).kind == ErrorKind::Argument);
}
