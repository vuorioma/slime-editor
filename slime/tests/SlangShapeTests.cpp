#include <doctest/doctest.h>

#include "slime/Docs.h"
#include "slime/Error.h"
#include "slime/Evaluator.h"
#include "slime/Reader.h"
#include "slime/SlangShape.h"

#include <format>
#include <map>

using namespace slime;

namespace {

SlangShape Generate(const std::string& text, const std::string& path) {
    FileReader read = [&](const std::string& p) {
        if (p != path) throw Error(ErrorKind::File, {p}, "cannot read the file");
        return text;
    };
    return GenerateSlang(Evaluate(path, read), path);
}

// A material file's material, from text, as if at path.
SlangMaterial Material(const std::string& text, const std::string& path = "materials/oak.slime") {
    FileReader read = [&](const std::string& p) {
        if (p != path) throw Error(ErrorKind::File, {p}, "cannot read the file");
        return text;
    };
    return GenerateMaterialSlang(EvaluateMaterial(path, read), path);
}

std::map<std::string, std::string> DocsExamples() {
    std::map<std::string, std::string> examples;
    for (const auto& [name, text] : DocExamples(Documentation())) examples[name] = text;
    return examples;
}

bool Has(const std::string& text, const std::string& part) { return text.find(part) != std::string::npos; }

}  // namespace

TEST_CASE("a shape is a struct, its slots named in the order the output names them, after the fallback") {
    SlangShape shape = Generate(R"((def oak {}) (def brass {}) (defn two-tone [(size [1 1 1]) (open false)]
        (paint @oak (box :size size))
        (paint @brass (sphere :r 0.1))
        (paint @oak (sphere :r 0.2))))", "two_tone.slime");
    CHECK(shape.type == "SlimeTwoTone");
    CHECK(shape.materials == std::vector<std::string>{"default", "oak", "brass"});
    CHECK(!shape.fallback);
    CHECK(Has(shape.source, "public struct SlimeTwoTone : IShapeParts {"));
    CHECK(Has(shape.source, "public float3 size;"));
    CHECK(Has(shape.source, "public uint open;"));
    // Full sizes become the library's half sizes; slot 1 is oak, 2 brass.
    CHECK(Has(shape.source, "sdfBox<R>(p, (prm.size) * 0.5, 0.0, 1u)"));
    CHECK(Has(shape.source, "sdfSphere<R>(p, 0.1, 2u)"));
}

TEST_CASE("a part inside no materialize is painted with the fallback, slot 0") {
    SlangShape plain = Generate("(def brass {}) (defn plain [] (box :size [1 1 1]) (paint @brass (sphere :r 0.1)))", "plain.slime");
    CHECK(plain.materials == std::vector<std::string>{"default", "brass"});
    CHECK(plain.fallback);
    CHECK(Has(plain.source, "sdfBox<R>(p, float3(0.5, 0.5, 0.5), 0.0, 0u)"));
    CHECK(Has(plain.source, "sdfSphere<R>(p, 0.1, 1u)"));
    // Named, it is slot 0 too; a paint's region is painted with nothing.
    SlangShape named = Generate("(def default {}) (defn named [] (paint @default (sphere :r 1)))", "named.slime");
    CHECK(named.materials == std::vector<std::string>{"default"});
    CHECK(named.fallback);
    SlangShape region = Generate("(def m {}) (def n {}) (defn region [] (paint @m (paint :region (box :size [1 1 1]) @n (sphere :r 1))))", "region.slime");
    CHECK(!region.fallback);
}

TEST_CASE("a chamfer calls the library's chamfer forms; a rounded or chamfered extrusion passes its edges") {
    SlangShape shape = Generate(R"((defn bevels []
        (box :size [1 1 1] :chamfer 0.1)
        (cylinder :r 0.5 :height 1 :chamfer 0.05)
        (cylinder :r 0.5 :chamfer 0.05 :from [0 0 0] :to [1 0 0])
        (beam :chamfer 0.02)
        (extrude :depth 0.2 :chamfer 0.01 (rectangle :size [1 1] :chamfer 0.1))
        (extrude :depth 0.2 :round 0.01 (circle))
        (extrude :depth 0.2 (circle))))", "bevels.slime");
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
    SlangShape shape = Generate(R"((defn surfaces []
        (inflate :d 0.1 (sphere :r 1))
        (shrink :d 0.1 (sphere :r 1))
        (skin :thickness 0.2 (sphere :r 1))
        (skin :thickness 0.2 :side 1 (sphere :r 1))))", "surfaces.slime");
    CHECK(Has(shape.source, ", 0.1)"));
    CHECK(Has(shape.source, ", -(0.1))"));
    CHECK(Has(shape.source, ", 0.1, -1.0)"));
    CHECK(Has(shape.source, ", 0.1, 1.0)"));
    CHECK(Has(shape.source, ".grown(float3(0.1 * 0.0))"));
    CHECK(Has(shape.source, ".grown(float3(0.1 * 2.0))"));
}

TEST_CASE("a polyline's corner rounded by 0 stays sharp") {
    SlangShape shape = Generate(R"((defn corners []
        (wire :curve (polyline :closed true :round [0 0.1 0.2 0] :points [[0 0] [1 0] [1 1] [0 1]]))))", "corners.slime");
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

TEST_CASE("the docs' examples each generate, named slots included") {
    std::map<std::string, std::string> examples = DocsExamples();
    for (const auto& [name, text] : examples) {
        INFO(name);
        if (IsMaterialFile(name)) CHECK_NOTHROW(Material(text, name));
        else CHECK_NOTHROW(Generate(text, name));
    }
    SlangShape crate = Generate(examples["crate.slime"], "crate.slime");
    CHECK(Has(crate.source, "public struct SlimeCrate : IShapeParts {"));
    CHECK(crate.parts == 2);
    CHECK(crate.materials == std::vector<std::string>{"default", "oak", "dark-wood", "iron"});
    SlangShape boulder = Generate(examples["boulder.slime"], "boulder.slime");
    CHECK(boulder.materials == std::vector<std::string>{"default", "moss", "granite"});
}

TEST_CASE("a translate that moves a repeat's copies out of their cells is an error that says to move it outside") {
    CHECK_THROWS_WITH_AS(Generate(R"((defn row [] (repeat :spacing [0.2 0 0] :counts [5 1 1] (translate :offset [0.3 0 0] (sphere :r 0.05)))))", "row.slime"),
                         doctest::Contains("put the translate outside the repeat"), Error);
    // Within half a cell, or along an axis not repeated, a copy stays in its cell.
    CHECK_NOTHROW(Generate(R"((defn row [] (repeat :spacing [0.2 0 0] :counts [5 1 1] (translate :offset [0.05 0.5 0] (sphere :r 0.05)))))", "row.slime"));
    CHECK_NOTHROW(Generate(R"((defn row [] (translate :offset [0.3 0 0] (repeat :spacing [0.2 0 0] :counts [5 1 1] (sphere :r 0.05)))))", "row.slime"));
    // Through a material and an intersection whose every part is moved; not through one with a part left in place.
    CHECK_THROWS_WITH_AS(Generate(R"((def oak {}) (defn row [] (repeat :spacing [0 0.1 0] :counts [1 3 1]
        (paint @oak (intersect (translate :offset [0 0.6 0] (sphere :r 0.2)) (translate :offset [0 0.6 0] (box :size [0.1 0.1 0.1])))))))", "row.slime"),
                         doctest::Contains("put the translate outside the repeat"), Error);
    CHECK_NOTHROW(Generate(R"((defn row [] (repeat :spacing [0 0.1 0] :counts [1 3 1]
        (intersect (translate :offset [0 0.6 0] (sphere :r 0.7)) (box :size [0.1 0.05 0.1])))))", "row.slime"));
}

TEST_CASE("a shape's slots are named by its paints, and it holds no material") {
    SlangShape shape = Generate(R"((defn two [] (paint @red (sphere)) (paint @wood (box)) (paint @rusty-iron/lid (box))))", "two.slime");
    CHECK(shape.materials == std::vector<std::string>{"default", "red", "wood", "rusty-iron/lid"});
    CHECK(!Has(shape.source, "SurfaceValues"));
    for (const std::string& part : shape.partSources) CHECK(!Has(part, "SurfaceValues"));
}

TEST_CASE("a constant material file is its values, as data") {
    SlangMaterial red = Material("(defn oak [] {:color [1 0 0] :roughness 0.4})");
    CHECK(red.name == "oak");
    CHECK(!red.procedural);
    CHECK(red.source.empty());
    // Every key a material has a default for, in the order MaterialKeys lists them.
    REQUIRE(red.values.size() == 6);
    CHECK(red.values[0].first == "color");
    CHECK(red.values[0].second.items.size() == 3);
    CHECK(red.values[1].first == "roughness");
    CHECK(red.values[1].second.number == 0.4);
    CHECK(red.values[2].first == "metallic");
    // A texture is its path, as the file gives it.
    SlangMaterial textured = Material(R"((defn oak [] {:color "../textures/Wood.jpg" :emission "../textures/Wood_Glow.png" :scale 1.5}))");
    std::map<std::string, Form> values(textured.values.begin(), textured.values.end());
    CHECK(values["color"].text == "../textures/Wood.jpg");
    CHECK(values["emission"].text == "../textures/Wood_Glow.png");
    CHECK(values["scale"].number == doctest::Approx(1.5));
    // Helpers: other defs and defns of the file, which its main function reads.
    CHECK_NOTHROW(Material("(def base {:roughness 0.3}) (defn tint [m c] (merge m {:color c})) (defn oak [] (tint base [0.4 0.3 0.2]))"));
}

TEST_CASE("a procedural material file is a module of its own, its parameters its Params") {
    SlangMaterial rusty = Material(R"((defn rusty-iron [(rust 0.2) (seed 0) (worn false) (tint [1 1 1])]
        (mix :factor (* rust (cavity :radius 0.02)) {:color tint :metallic 1} {:color [0.4 0.2 0.1] :roughness (if worn 0.5 0.9)})))",
                                   "materials/rusty_iron.slime");
    CHECK(rusty.procedural);
    CHECK(rusty.name == "rusty-iron");
    CHECK(rusty.cavity == doctest::Approx(0.02));
    CHECK(Has(rusty.source, "public struct MaterialSurface {"));
    CHECK(Has(rusty.source, "public float rust;"));
    CHECK(Has(rusty.source, "public int seed;"));
    CHECK(Has(rusty.source, "public uint worn;"));
    CHECK(Has(rusty.source, "public float3 tint;"));
    CHECK(Has(rusty.source, "public static SurfaceValues surface(SurfaceInput s, Params prm) {"));
    CHECK(Has(rusty.source, "prm.rust"));
    REQUIRE(rusty.types.size() == 4);
    CHECK(rusty.types[3] == std::pair<std::string, std::string>{"tint", "float3"});
    REQUIRE(rusty.defaults.size() == 4);
    CHECK(rusty.defaults[0].second == std::vector<double>{0.2});
    // A parameter alone makes it procedural: its value is read as it runs.
    CHECK(Material("(defn oak [(c [1 0 0])] {:color c})").procedural);
    // Its textures by path, in the order its code numbers them; :height bends the normal.
    SlangMaterial bumpy = Material(R"((defn oak [] {:color (texture "../textures/Wood.jpg") :height (* 0.001 (noise :scale 0.1))}))");
    REQUIRE(bumpy.textures.size() == 1);
    CHECK(bumpy.textures[0] == "../textures/Wood.jpg");
    CHECK(Has(bumpy.source, "static float height(SurfaceInput s, Params prm)"));
    CHECK(Has(bumpy.source, "s.bumped("));
}

TEST_CASE("a material file's main function gives a dictionary, named like the file") {
    CHECK_THROWS_WITH_AS(Material("(defn walnut [] {:color [1 0 0]})"), doctest::Contains("the file has no main material: a defn named oak"), Error);
    CHECK_THROWS_WITH_AS(Material("(defn oak [] (sphere))"), doctest::Contains("the main material gives a dictionary"), Error);
    CHECK_THROWS_WITH_AS(Material("(def oak {:color [1 0 0]})"), doctest::Contains("not a function"), Error);
    CHECK_THROWS_WITH_AS(Material("(defn oak [r] {:roughness r})"), doctest::Contains("the main material's parameter `r` has no default"), Error);
    CHECK_THROWS_WITH_AS(Material("(defn oak [] {:shine 1})"), doctest::Contains("a material has no :shine"), Error);
    CHECK(IsMaterialFile("scene/materials/oak.slime"));
    CHECK(IsMaterialFile("content/materials/woods/oak.slime"));
    CHECK(!IsMaterialFile("scene/shapes/oak.slime"));
    CHECK(MaterialFileStem("rusty-iron/lid") == "rusty_iron");
}

TEST_CASE("a parameter's math has no derivative in the distance's code") {
    SlangShape shape = Generate("(defn ball [(r 0.5)] (sphere :r (smoothstep 0 1 r)))", "ball.slime");
    CHECK(Has(shape.source, "no_diff(smoothstep(0, 1, prm.r))"));
}

TEST_CASE("a shape whose unions join several shapes comes in parts, one per shape") {
    // One shape is one part: an IShape.
    SlangShape one = Generate("(defn one [] (subtract (box) (sphere :r 0.6)))", "one.slime");
    CHECK(one.parts == 0);
    CHECK(Has(one.source, "public struct SlimeOne : IShape {"));
    CHECK(Has(one.source, "public static Aabb bounds(Params prm) {"));
    // A body of several, and the unions under it, each shape a part, with its own box and value.
    SlangShape three = Generate("(defn three [] (box) (union (sphere :r 0.1) (sphere :r 0.2)))", "three.slime");
    CHECK(three.parts == 3);
    CHECK(Has(three.source, "public static const uint kParts = 3;"));
    CHECK(Has(three.source, "public static Aabb partBounds(uint part, Params prm) {"));
    CHECK(Has(three.source, "public static R evalPart<R : ISdfValue>(uint part, float3 p, Params prm) {"));
    CHECK(Has(three.source, "if (part == 1u) {"));
    CHECK(!Has(three.source, "if (part == 2u) {"));  // the last part's is what is left
    CHECK(!Has(three.source, "opUnion"));
    // A paint, a translate, a rotate and a scale over several: each part takes them for its own.
    SlangShape moved = Generate(R"((def oak {}) (defn moved []
        (paint @oak (translate :offset [0 1 0] (rotate :deg 90 (scale :factor 2 (sphere :r 0.1) (sphere :r 0.2)))))))", "moved.slime");
    CHECK(moved.parts == 2);
    CHECK(Has(moved.source, ", 0.1, 1u)"));
    CHECK(Has(moved.source, ", 0.2, 1u)"));
    CHECK(!Has(moved.source, "opUnion"));
    // What blends, carves, folds or paints by region across its shapes is one part with them.
    for (const char* body : {"(smooth-union (box) (sphere))", "(subtract (box) (sphere) (sphere :r 0.1))",
                             "(mirror (translate :offset [1 0 0] (box) (sphere)))", "(paint :region (box) @oak (sphere) (box))",
                             "(if wide (union (box) (sphere)) (sphere))"}) {
        INFO(body);
        SlangShape whole = Generate(std::format("(def oak {{}}) (defn whole [(wide true)] {})", body), "whole.slime");
        CHECK(whole.parts == 0);
    }
}

TEST_CASE("past 32 parts, neighbouring ones share a part, as evenly as they go") {
    std::string body;
    for (int i = 0; i < 80; ++i) body += std::format(" (translate :offset [{} 0 0] (sphere :r 0.1))", i);
    SlangShape many = Generate("(defn many []" + body + ")", "many.slime");
    CHECK(many.parts == 32);
    CHECK(Has(many.source, "public static const uint kParts = 32;"));
    // 80 spheres in 32 parts: each part 2 or 3 of them, joined.
    size_t unions = 0;
    for (size_t at = many.source.find("opUnion"); at != std::string::npos; at = many.source.find("opUnion", at + 1)) ++unions;
    CHECK(unions == 80 - 32);  // each sphere past its part's first joins it
}

TEST_CASE("displace reads a volume, a field of Params named after it, and its bounds grow only outward") {
    SlangShape shape = Generate(R"((defn pitted [(rust 0.4) (seed 0)]
        (displace :volume "rust-spread" :amplitude -0.001 :coverage rust :seed seed (sphere :r 0.3))
        (translate :offset [1 0 0] (displace :volume "rust-spread" :amplitude 0.002 (displace :volume "dents" (box :size [1 1 1]))))))",
                                "pitted.slime");
    CHECK(shape.volumes == std::vector<std::string>{"rust_spread", "dents"});
    CHECK(shape.types == std::vector<std::pair<std::string, std::string>>{{"rust", "float"}, {"seed", "int"}});
    CHECK(Has(shape.source, "public Volume volume_rust_spread;"));
    CHECK(Has(shape.source, "public Volume volume_dents;"));
    CHECK(Has(shape.partSources[0], "public Volume volume_dents;"));
    CHECK(Has(shape.source, "displacedByVolume(v0, p, prm.volume_rust_spread, -0.001, prm.rust, 0.1, 0.25, prm.seed)"));
    // Carving in leaves the box as it was; standing out grows it.
    CHECK(Has(shape.source, ".grown(float3(max(-0.001, 0.0)))"));
    CHECK(Has(shape.source, ".grown(float3(max(0.002, 0.0)))"));
}

TEST_CASE("displace takes a volume's name, and its sine waves are ripple's") {
    auto error = [](const std::string& text) {
        try {
            Generate(text, "bad.slime");
        } catch (const Error& e) {
            return std::string(e.what());
        }
        return std::string();
    };
    CHECK(Has(error("(defn bad [] (displace :amplitude 0.01 :frequency 10 (sphere :r 1)))"), "its sine waves are ripple"));
    CHECK(Has(error("(defn bad [] (displace :amplitude 0.01 (sphere :r 1)))"), "displace takes :volume"));
    CHECK(Has(error("(defn bad [] (displace :volume \"rust spread\" (sphere :r 1)))"), "a volume's name is letters"));
    CHECK(Has(error("(defn bad [(v \"dents\")] (displace :volume v (sphere :r 1)))"), ""));
    SlangShape ripple = Generate("(defn wavy [] (ripple :amplitude 0.01 :frequency 10 (sphere :r 1)))", "wavy.slime");
    CHECK(Has(ripple.source, "displaced(v0, p, 0.01, 10.0)"));
    CHECK(ripple.volumes.empty());
}

TEST_CASE("a material reads a volume after its textures, and the displacement of the shape's displace") {
    SlangMaterial m = Material(R"((defn oak [(rust 0.3)]
        {:color (mix :factor (displacement) [1 1 1] (* [1 0 0] (volume "rust_spread" :coverage rust :scale 0.1)))
         :roughness (x (texture "../textures/Oak.png"))}))");
    CHECK(m.procedural);
    CHECK(m.volumes == std::vector<std::string>{"rust_spread"});
    CHECK(m.textures.size() == 1);
    CHECK(Has(m.source, "static const uint kVolumeBase = 1;"));
    CHECK(Has(m.source, "surfaceVolume(s, kVolumeBase + 0u, s.p, 0.1, 0.0, prm.rust, 0.1)"));
    CHECK(Has(m.source, "s.displacement"));
}
