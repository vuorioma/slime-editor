#include <doctest/doctest.h>

#include "seal/Docs.h"
#include "seal/Error.h"
#include "seal/Evaluator.h"
#include "seal/Reader.h"
#include "seal/SlangShape.h"

#include <map>

using namespace seal;

namespace {

SlangShape Generate(const std::string& text, const std::string& path) {
    FileReader read = [&](const std::string& p) {
        if (p != path) throw Error(ErrorKind::File, {p}, "cannot read the file");
        return text;
    };
    return GenerateSlang(Evaluate(path, read), path);
}

std::map<std::string, std::string> DocsExamples() {
    std::map<std::string, std::string> examples;
    for (const auto& [name, text] : DocExamples(Documentation())) examples[name] = text;
    return examples;
}

bool Has(const std::string& text, const std::string& part) { return text.find(part) != std::string::npos; }

}  // namespace

TEST_CASE("a shape is one struct, its slots named in the order the output names them, after the fallback") {
    SlangShape shape = Generate(R"((defshape two-tone [(size [1 1 1]) (open false)]
        (materialize :material "oak" (box :size size))
        (materialize :material "brass" (sphere :r 0.1))
        (materialize :material "oak" (sphere :r 0.2))))", "two_tone.seal");
    CHECK(shape.type == "SealTwoTone");
    CHECK(shape.materials == std::vector<std::string>{"default", "oak", "brass"});
    CHECK(!shape.fallback);
    CHECK(shape.parts == 0);
    CHECK(Has(shape.source, "public struct SealTwoTone : IShape {"));
    CHECK(Has(shape.source, "public float3 size;"));
    CHECK(Has(shape.source, "public uint open;"));
    // Full sizes become the library's half sizes; slot 1 is oak, 2 brass.
    CHECK(Has(shape.source, "sdfBox<R>(p, (prm.size) * 0.5, 0.0, 1u)"));
    CHECK(Has(shape.source, "sdfSphere<R>(p, 0.1, 2u)"));
}

TEST_CASE("a part inside no materialize is painted with the fallback, slot 0") {
    SlangShape plain = Generate("(defshape plain [] (box :size [1 1 1]) (materialize :material \"brass\" (sphere :r 0.1)))", "plain.seal");
    CHECK(plain.materials == std::vector<std::string>{"default", "brass"});
    CHECK(plain.fallback);
    CHECK(Has(plain.source, "sdfBox<R>(p, float3(0.5, 0.5, 0.5), 0.0, 0u)"));
    CHECK(Has(plain.source, "sdfSphere<R>(p, 0.1, 1u)"));
    // Named, it is slot 0 too; a paint's region is painted with nothing.
    SlangShape named = Generate("(defshape named [] (materialize :material \"default\" (sphere :r 1)))", "named.seal");
    CHECK(named.materials == std::vector<std::string>{"default"});
    CHECK(named.fallback);
    SlangShape region = Generate("(defshape region [] (materialize :material \"m\" (paint :material \"n\" (box :size [1 1 1]) (sphere :r 1))))", "region.seal");
    CHECK(!region.fallback);
}

TEST_CASE("a chamfer calls the library's chamfer forms; a rounded or chamfered extrusion passes its edges") {
    SlangShape shape = Generate(R"((defshape bevels []
        (box :size [1 1 1] :chamfer 0.1)
        (cylinder :r 0.5 :height 1 :chamfer 0.05)
        (cylinder :r 0.5 :chamfer 0.05 :from [0 0 0] :to [1 0 0])
        (beam :chamfer 0.02)
        (extrude :depth 0.2 :chamfer 0.01 (rectangle :size [1 1] :chamfer 0.1))
        (extrude :depth 0.2 :round 0.01 (circle))
        (extrude :depth 0.2 (circle))))", "bevels.seal");
    CHECK(Has(shape.source, "sdfChamferBox<R>(p, float3(0.5, 0.5, 0.5), 0.1, 0u)"));
    CHECK(Has(shape.source, "sdfChamferCylinder<R>(p, 0.5, 0.5, 0.05, 0u)"));
    CHECK(Has(shape.source, "sdfChamferCylinder<R>(p, float3(0.0, 0.0, 0.0), float3(1.0, 0.0, 0.0), 0.5, 0.05, 0u)"));
    CHECK(Has(shape.source, "sdfChamferBeam<R>("));
    CHECK(Has(shape.source, "sdfChamferRectangle<R>("));
    CHECK(Has(shape.source, "extruded(p, 0.1, 0.0, 0.01)"));
    CHECK(Has(shape.source, "extruded(p, 0.1, 0.01, 0.0)"));
    CHECK(Has(shape.source, "extruded(p, 0.1)"));
}

TEST_CASE("inflate and shrink move the surface, skin makes a shell on its side, and their bounds follow") {
    SlangShape shape = Generate(R"((defshape surfaces []
        (inflate :d 0.1 (sphere :r 1))
        (shrink :d 0.1 (sphere :r 1))
        (skin :thickness 0.2 (sphere :r 1))
        (skin :thickness 0.2 :side 1 (sphere :r 1))))", "surfaces.seal");
    CHECK(Has(shape.source, ", 0.1)"));
    CHECK(Has(shape.source, ", -(0.1))"));
    CHECK(Has(shape.source, ", 0.1, -1.0)"));
    CHECK(Has(shape.source, ", 0.1, 1.0)"));
    CHECK(Has(shape.source, ".grown(float3(0.1 * 0.0))"));
    CHECK(Has(shape.source, ".grown(float3(0.1 * 2.0))"));
}

TEST_CASE("a polyline's corner rounded by 0 stays sharp") {
    SlangShape shape = Generate(R"((defshape corners []
        (wire :curve (polyline :closed true :round [0 0.1 0.2 0] :points [[0 0] [1 0] [1 1] [0 1]]))))", "corners.seal");
    // The points are c0 to c3; the corners at c1 and c2 are rounded, those at c0 and c3 sharp.
    CHECK(Has(shape.source, "cornerIn(c0, c1, 0.1)"));
    CHECK(Has(shape.source, "cornerOut(c2, c3, 0.2)"));
    // Two corners rounded in each function the curve is written into.
    auto count = [&](const std::string& part) {
        size_t n = 0;
        for (size_t at = shape.source.find(part); at != std::string::npos; at = shape.source.find(part, at + 1)) ++n;
        return n;
    };
    CHECK(count("cornerIn(") == 2 * count("float3(float2(0.0, 1.0), 0.0);"));
}

TEST_CASE("a split makes parts, and a proxy a shadow shape") {
    std::map<std::string, std::string> examples = DocsExamples();
    SlangShape lamp = Generate(examples["desk_lamp.seal"], "desk_lamp.seal");
    // The base, the switch, the two arms blended into one, and the head.
    CHECK(lamp.parts == 4);
    CHECK(Has(lamp.source, "public struct SealDeskLamp : IShapeParts {"));
    CHECK(Has(lamp.source, "public Bone lower_arm;"));
    CHECK(lamp.materials ==
          std::vector<std::string>{"default", "cast-iron", "black-plastic", "switch-red", "aluminium", "green-enamel", "cream", "bulb"});
    SlangShape crate = Generate(examples["crate.seal"], "crate.seal");
    CHECK(Has(crate.source, "public struct SealCrate : IShape, IShadowShape {"));
    CHECK(Has(crate.source, "public static float shadow(float3 p, Params prm) {"));
}

TEST_CASE("parts alike but for their numbers are written once, their numbers read from a table") {
    SlangShape shape = Generate(R"((defshape twigs [(time 0.0)]
        (split (for [i [2.0 3.0 4.0 5.0]]
          (rotate :axis [0 0 1] :deg (* i 3 time)
            (wire :r (* 0.02 i) :curve (bezier :points [(vec3 i 0.5 0.5) (vec3 (+ i 0.3) 0.6 0.2) (vec3 (+ i 0.1) 1.2 (* 0.1 i))])))))
        (translate :offset [0 -1 0] (sphere :r 0.5))))", "twigs.seal");
    CHECK(shape.parts == 5);
    // The four twigs: one case for parts 0 to 3, each reading its row; the ball alone after them.
    CHECK(Has(shape.source, "// The numbers of 4 parts alike, a row each."));
    CHECK(Has(shape.source, "static const float kSealTwigsRows0[] = {"));
    CHECK(Has(shape.source, "if (part < 4) {"));
    CHECK(Has(shape.source, "uint row = part - 0;"));
    CHECK(Has(shape.source, "no_diff(kSealTwigsRows0At(row * "));
    // Where the shape the generator writes depends on a number, its value keeps parts apart: a sharp corner and a
    // rounded one are two bodies.
    SlangShape corners = Generate(R"((defshape corners []
        (split (for [r [0 0.1]] (wire :curve (polyline :round r :points [[0 0 0] [1 0 0] [1 1 0]]))))))", "corners.seal");
    CHECK(corners.parts == 2);
    CHECK(!Has(corners.source, "parts alike"));
}

TEST_CASE("a translate that moves a repeat's copies out of their cells is an error that says to move it outside") {
    CHECK_THROWS_WITH_AS(Generate(R"((defshape row [] (repeat :spacing [0.2 0 0] :counts [5 1 1] (translate :offset [0.3 0 0] (sphere :r 0.05)))))", "row.seal"),
                         doctest::Contains("put the translate outside the repeat"), Error);
    // Within half a cell, or along an axis not repeated, a copy stays in its cell.
    CHECK_NOTHROW(Generate(R"((defshape row [] (repeat :spacing [0.2 0 0] :counts [5 1 1] (translate :offset [0.05 0.5 0] (sphere :r 0.05)))))", "row.seal"));
    CHECK_NOTHROW(Generate(R"((defshape row [] (translate :offset [0.3 0 0] (repeat :spacing [0.2 0 0] :counts [5 1 1] (sphere :r 0.05)))))", "row.seal"));
    // Through a material and an intersection whose every part is moved; not through one with a part left in place.
    CHECK_THROWS_WITH_AS(Generate(R"((defshape row [] (repeat :spacing [0 0.1 0] :counts [1 3 1]
        (materialize :material "oak" (intersect (translate :offset [0 0.6 0] (sphere :r 0.2)) (translate :offset [0 0.6 0] (box :size [0.1 0.1 0.1])))))))", "row.seal"),
                         doctest::Contains("put the translate outside the repeat"), Error);
    CHECK_NOTHROW(Generate(R"((defshape row [] (repeat :spacing [0 0.1 0] :counts [1 3 1]
        (intersect (translate :offset [0 0.6 0] (sphere :r 0.7)) (box :size [0.1 0.05 0.1])))))", "row.seal"));
}

TEST_CASE("a variant's struct is named by the defconsts set") {
    FileReader read = [](const std::string&) { return std::string("(defconst kind 0) (defconst big false) (defshape tree [] (sphere :r 1))"); };
    SlangShape standard = GenerateSlang(Evaluate("tree.seal", read), "tree.seal");
    CHECK(standard.variant.empty());
    CHECK(standard.type == "SealTree");
    Constants set = {{"kind", Read("1", "test")[0]}, {"big", Read("true", "test")[0]}};
    SlangShape variant = GenerateSlang(Evaluate("tree.seal", read, set), "tree.seal");
    CHECK(variant.variant == "big1_kind1");
    CHECK(variant.type == "SealTree_big1_kind1");
}
