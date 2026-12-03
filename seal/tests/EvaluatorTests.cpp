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
        (for [i (range 3)] (materialize (pick i "red" "green" "blue") (translate (vec3 (pick i 0 1 2.5) 0 0) (sphere 0.1))))))", "row.seal");
    CHECK(out.find("(materialize \"green\" (translate [1 0 0]") != std::string::npos);
    CHECK(out.find("(materialize \"blue\" (translate [2.5 0 0]") != std::string::npos);
    CHECK_THROWS_WITH_AS(Output("(defshape row [] (pick 3 (sphere 1) (sphere 2)))", "row.seal"), doctest::Contains("2 items"), Error);
    CHECK_THROWS_WITH_AS(Output("(defshape row [(i 0.0)] (pick i (sphere 1) (sphere 2)))", "row.seal"),
                         doctest::Contains("must be constant"), Error);
}

TEST_CASE("no built-in shares its name with a math function, which would shadow it") {
    for (const NodeSpec& node : Nodes()) CHECK_MESSAGE(!IsMathFunction(node.name), node.name);
}

TEST_CASE("a shape's output") {
    CHECK(Output("(defshape test [] (materialize \"stone\" (sphere 0.5)))") ==
          "(shape \"test\" (params) (materialize \"stone\" (sphere 0.5)))");
}

TEST_CASE("defaults are written out, ints where floats go are floats") {
    CHECK(Body("(defshape test [] (materialize \"m\" (box [1 2 3])))") == "(materialize \"m\" (box [1 2 3] :round 0))");
    CHECK(Body("(defshape test [] (materialize \"m\" (cylinder 1 2 :round 0.1)))") == "(materialize \"m\" (cylinder 1 2 :round 0.1))");
}

TEST_CASE("a body and a modifier's shapes are a union") {
    CHECK(Body("(defshape test [] (materialize \"m\" (sphere 1) (sphere 2)))") ==
          "(materialize \"m\" (union (sphere 1) (sphere 2)))");
    CHECK(Body("(defshape test [] (materialize \"m\" ((sphere 1) (sphere 2))))") ==
          "(materialize \"m\" (union (sphere 1) (sphere 2)))");
    CHECK(Body("(defshape test [] (materialize \"a\" (sphere 1)) (materialize \"b\" (sphere 2)))") ==
          "(union (materialize \"a\" (sphere 1)) (materialize \"b\" (sphere 2)))");
}

TEST_CASE("for, let and if expand") {
    CHECK(Body("(defshape test [] (materialize \"m\" (for [i (range 3)] (translate [i 0 0] (sphere 0.1)))))") ==
          "(materialize \"m\" (union (translate [0 0 0] (sphere 0.1)) (translate [1 0 0] (sphere 0.1)) (translate [2 0 0] (sphere 0.1))))");
    // Inside an operation the copies are separate arguments.
    CHECK(Body("(defshape test [] (materialize \"m\" (smooth-union 0.1 (for [x [-1 1]] (translate [x 0 0] (sphere 0.5))))))") ==
          "(materialize \"m\" (smooth-union 0.1 (translate [-1 0 0] (sphere 0.5)) (translate [1 0 0] (sphere 0.5))))");
    CHECK(Body("(defshape test [] (materialize \"m\" (for [p [[1 2 3] [0 0.5 0]]] (translate p (sphere (y p))))))") ==
          "(materialize \"m\" (union (translate [1 2 3] (sphere 2)) (translate [0 0.5 0] (sphere 0.5))))");
    CHECK(Body("(defshape test [] (let [r 0.5 d (* r 2)] (materialize \"m\" (sphere d))))") == "(materialize \"m\" (sphere 1))");
    CHECK(Body("(defshape test [] (materialize \"m\" (sphere (if (> 2 1) 0.5 0.25))))") == "(materialize \"m\" (sphere 0.5))");
    CHECK(Body("(defshape test [] (materialize \"m\" (for [i (range 1 7 3)] (sphere i))))") ==
          "(materialize \"m\" (union (sphere 1) (sphere 4)))");
}

TEST_CASE("defs and helpers inline") {
    const char* text = R"(
        (def wall 0.02)
        (defshape hollow [s (t wall)] (onion t s))
        (defshape test [] (materialize "m" (hollow (sphere 1)) (hollow (sphere 2) :t 0.1))))";
    CHECK(Body(text) == "(materialize \"m\" (union (onion 0.02 (sphere 1)) (onion 0.1 (sphere 2))))");
}

TEST_CASE("run-time parameters stay as expressions; constants fold") {
    CHECK(Output("(defshape test [(size [1 2 3]) (open 0)] (materialize \"m\" (box (* 0.5 2 size)) (sphere (+ 1 open -1))))") ==
          "(shape \"test\" (params (size [1 2 3]) (open 0)) (materialize \"m\" (union (box size :round 0) (sphere open))))");
    CHECK(Body("(defshape test [(h 1.0)] (materialize \"m\" (translate (vec3 0 (* 0.2 -2 h) 0) (sphere 0.1))))") ==
          "(materialize \"m\" (translate (vec3 0 (* -0.4 h) 0) (sphere 0.1)))");
    CHECK(Body("(defshape test [(h 1.0)] (materialize \"m\" (translate [0 (* 0 h) 0] (sphere 0.1))))") ==
          "(materialize \"m\" (translate [0 0 0] (sphere 0.1)))");
    CHECK(Body("(defshape test [(open false)] (materialize \"m\" (if open (sphere 1) (sphere 2))))") ==
          "(materialize \"m\" (if open (sphere 1) (sphere 2)))");
    CHECK(Body("(defshape test [(s [1 1 1])] (materialize \"m\" (box (vec3 (+ (x s) 0.1) 0.5 1))))") ==
          "(materialize \"m\" (box (vec3 (+ (x s) 0.1) 0.5 1) :round 0))");
}

TEST_CASE("math on constants") {
    CHECK(Body("(defshape test [] (materialize \"m\" (sphere (/ 7 2))))") == "(materialize \"m\" (sphere 3))");
    CHECK(Body("(defshape test [] (materialize \"m\" (sphere (/ 7.0 2))))") == "(materialize \"m\" (sphere 3.5))");
    CHECK(Body("(defshape test [] (materialize \"m\" (box (* [1 2 3] 0.5))))") == "(materialize \"m\" (box [0.5 1 1.5] :round 0))");
    CHECK(Body("(defshape test [] (materialize \"m\" (sphere (length [3 4]))))") == "(materialize \"m\" (sphere 5))");
    CHECK(Body("(defshape test [] (materialize \"m\" (sphere (max 0.1 (- 0.5) (abs -0.3)))))") == "(materialize \"m\" (sphere 0.3))");
    CHECK(Body("(defshape test [] (materialize \"m\" (box (vec3 1))))") == "(materialize \"m\" (box [1 1 1] :round 0))");
}

TEST_CASE("materialize is optional") {
    CHECK(Output("(defshape test [] (box [1 1 1]) (materialize \"m\" (sphere 1)))") ==
          "(shape \"test\" (params) (union (box [1 1 1] :round 0) (materialize \"m\" (sphere 1))))");
}

TEST_CASE("from/to replaces the height") {
    CHECK(Body("(defshape test [] (materialize \"m\" (capsule 0.1 :from [0 0 0] :to [0 1 0])))") ==
          "(materialize \"m\" (capsule 0.1 :from [0 0 0] :to [0 1 0]))");
}

TEST_CASE("directions are normalized; profiles take their own forms") {
    CHECK(Body("(defshape test [] (materialize \"m\" (rotate [0 2 0] 90 (sphere 1))))") ==
          "(materialize \"m\" (rotate [0 1 0] 90 (sphere 1)))");
    CHECK(Body("(defshape test [] (materialize \"m\" (extrude 0.1 (rotate 30 (translate [1 0] (circle 0.5))))))") ==
          "(materialize \"m\" (extrude 0.1 (rotate 30 (translate [1 0] (circle 0.5)))))");
    CHECK(Body("(defshape test [] (materialize \"m\" (scale [1 0.5 1] (sphere 1))))") ==
          "(materialize \"m\" (scale [1 0.5 1] (sphere 1)))");
}

TEST_CASE("split stays") {
    CHECK(Body("(defshape test [] (materialize \"m\" (split (sphere 1) (split (sphere 2) (sphere 3)))))") ==
          "(materialize \"m\" (split (sphere 1) (split (sphere 2) (sphere 3))))");
}

TEST_CASE("bones and proxies") {
    const char* text = R"(
        (defshape test [(size 1.0) head]
          (materialize "m" (on-bone head (translate (rest head) (sphere size)))))
        (defproxy test [size head] (sphere size)))";
    CHECK(Output(text) ==
          "(shape \"test\" (params (size 1) head) (materialize \"m\" (on-bone head (translate (rest head) (sphere size)))) (proxy (sphere size)))");
}

TEST_CASE("the main shape is named like the file, _ read as -") {
    CHECK(Output("(defshape desk-lamp [] (materialize \"m\" (sphere 1)))", "desk_lamp.seal") ==
          "(shape \"desk-lamp\" (params) (materialize \"m\" (sphere 1)))");
}

TEST_CASE("errors name their kind, place, shape and form") {
    CHECK(ErrorOf("(defshape test [] (materialize \"m\" (spere 0.1)))").what ==
          "test.seal:1: name error in test, spere: unknown `spere`, did you mean `sphere`?");
    CHECK(ErrorOf("(defshape test []\n  (materialize \"m\" (cylinder 0.1 0.5 :round 0.01 :round 0.02)))").what ==
          "test.seal:2: argument error in test, (cylinder 0.1 0.5 :round 0.01 :round 0.02): :round given twice");
    CHECK(ErrorOf("(defshape test [] (materialize \"m\" (sphere [1 2 3])))").what ==
          "test.seal:1: type error in test, [1 2 3]: `r` expects float, got vec3");
    CHECK(ErrorOf("(defshape test [] (materialize \"m\" (cylinder -0.1 0.5)))").what ==
          "test.seal:1: limit error in test, -0.1: `r` must be > 0, got -0.1");
    CHECK(ErrorOf("(defshape test [] (materialize \"m\" (box)))").what ==
          "test.seal:1: argument error in test, (box): missing `size`");
    CHECK(ErrorOf("(defshape test [(n 3)] (materialize \"m\" (repeat-polar n (sphere 1))))").kind == ErrorKind::Constant);
    CHECK(ErrorOf("(defshape test [(n 3)] (materialize \"m\" (for [i (range n)] (sphere 1))))").kind == ErrorKind::Constant);
    CHECK(ErrorOf("(defshape a [] (a)) (defshape test [] (materialize \"m\" (a)))").kind == ErrorKind::Definition);
    CHECK(ErrorOf("(defshape other [] (sphere 1))").what == "test.seal: name error: the file has no main shape: a defshape named test");
    CHECK(ErrorOf("(defshape test [] (sphere 1)) (defshape test [] (sphere 2))").kind == ErrorKind::Name);
    CHECK(ErrorOf("(defshape box [] (sphere 1))").kind == ErrorKind::Name);
    CHECK(ErrorOf("(defshape test [] (materialize \"m\" (box 1)))").kind == ErrorKind::Type);
    CHECK(ErrorOf("(defshape test [] (materialize \"m\" (capsule 0.5 0.6)))").kind == ErrorKind::Limit);
    CHECK(ErrorOf("(defshape test [] (materialize \"m\" (box [1 1 1] :round 0.6)))").kind == ErrorKind::Limit);
    CHECK(ErrorOf("(defshape test [] (materialize \"m\" (capsule 0.1 1 :from [0 0 0] :to [0 1 0])))").kind == ErrorKind::Argument);
    CHECK(ErrorOf("(defshape test [] (materialize \"m\" (capsule 0.1 :from [0 0 0])))").kind == ErrorKind::Argument);
    CHECK(ErrorOf("(defshape test [] (materialize \"m\" (union (sphere 1) (circle 1))))").kind == ErrorKind::Type);
    CHECK(ErrorOf("(defshape test [] (materialize \"m\" (extrude 0.1 (sphere 1))))").kind == ErrorKind::Type);
    CHECK(ErrorOf("(defshape test [b] (materialize \"m\" (translate [0 1 0] (on-bone b (sphere 1)))))").kind == ErrorKind::Argument);
    CHECK(ErrorOf("(defshape test [] (materialize \"m\" (sphere 1) 0.5))").kind == ErrorKind::Argument);
    CHECK(ErrorOf("(defshape test [] (materialize \"m\" (repeat [1 0 0] [2.5 1 1] (sphere 0.1))))").kind == ErrorKind::Limit);
    CHECK(ErrorOf("(defshape test [] (materialize \"m\" (mirror [0 0 0] (sphere 1))))").kind == ErrorKind::Limit);
    CHECK(ErrorOf("(defproxy test [] (sphere 1)) (defshape other [] (sphere 1))", "test.seal").kind == ErrorKind::Definition);
    CHECK(ErrorOf("(defshape test [] (materialize \"m\" (sphere (/ 1 0))))").kind == ErrorKind::Limit);
    // A file is all its shape: it imports nothing.
    CHECK(ErrorOf("(import \"b\") (defshape test [] (sphere 1))").kind == ErrorKind::Argument);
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
    // The for's five bands, each offset folded; the middle one's to a constant.
    const char* expected = R"seal(
        (shape "crate"
          (params (size [1 1 1]))
          (translate (vec3 0 (* 0.5 (y size)) 0)
            (union
              (materialize "wood"
                (paint "dark-wood"
                  (union
                    (translate (vec3 0 (* -0.4 (y size)) 0) (box (vec3 (+ (x size) 0.1) 0.006 (+ (z size) 0.1)) :round 0))
                    (translate (vec3 0 (* -0.2 (y size)) 0) (box (vec3 (+ (x size) 0.1) 0.006 (+ (z size) 0.1)) :round 0))
                    (translate [0 0 0] (box (vec3 (+ (x size) 0.1) 0.006 (+ (z size) 0.1)) :round 0))
                    (translate (vec3 0 (* 0.2 (y size)) 0) (box (vec3 (+ (x size) 0.1) 0.006 (+ (z size) 0.1)) :round 0))
                    (translate (vec3 0 (* 0.4 (y size)) 0) (box (vec3 (+ (x size) 0.1) 0.006 (+ (z size) 0.1)) :round 0)))
                  (box size :round 0)))
              (materialize "iron" (box-frame (+ size 0.01) 0.04))))
          (proxy (translate (vec3 0 (* 0.5 (y size)) 0) (box size :round 0))))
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
    const char* text = "(defconst count 2) (defconst size 0.5) (defshape test [] (repeat-polar count (sphere size)))";
    CHECK(OutputWith(text, {}) == "(shape \"test\" (params) (repeat-polar 2 (sphere 0.5)))");
    // Only the values that differ from the default are listed.
    CHECK(OutputWith(text, {{"count", Constant("5")}, {"size", Constant("0.5")}}) ==
          "(shape \"test\" (params) (repeat-polar 5 (sphere 0.5)) (constants (count 5)))");
    // A defconst decides structure: a for's range, an if.
    CHECK(OutputWith("(defconst n 1) (defshape test [] (for [i (range n)] (sphere 1)))", {{"n", Constant("2")}}) ==
          "(shape \"test\" (params) (union (sphere 1) (sphere 1)) (constants (n 2)))");
    CHECK(OutputWith("(defconst big false) (defshape test [] (if big (sphere 2) (sphere 1)))", {{"big", Constant("1")}}) ==
          "(shape \"test\" (params) (sphere 2) (constants (big true)))");
    CHECK(OutputWith("(defconst at [0 0 0]) (defshape test [] (translate at (sphere 1)))", {{"at", Constant("[1 2 3]")}}) ==
          "(shape \"test\" (params) (translate [1 2 3] (sphere 1)) (constants (at [1 2 3])))");
}

TEST_CASE("defconst errors") {
    const char* text = "(defconst count 2) (defconst size 0.5) (defshape test [] (repeat-polar count (sphere size)))";
    CHECK(ConstError(text, {{"color", Constant("1")}}).kind == ErrorKind::Name);
    CHECK(ConstError(text, {{"count", Constant("2.5")}}).kind == ErrorKind::Type);
    CHECK(ConstError(text, {{"size", Constant("[1 2]")}}).kind == ErrorKind::Type);
    CHECK(ConstError("(defshape test [(n 2)] (sphere 1)) (defconst bad n)", {}).kind == ErrorKind::Name);
    CHECK(ConstError("(defconst c (sphere 1)) (defshape test [] (sphere c))", {}).kind == ErrorKind::Type);
    CHECK(ConstError("(defshape test [] (defconst c 1) (sphere 1))", {}).kind == ErrorKind::Argument);
}
