// Slime shapes in the engine: a .slime file loads as a shape whose Slang the compiler generated (core/Shape.cpp), written
// beside it as the .slang of the same name, its slots named.

#include <doctest/doctest.h>

#include "GpuShapes.h"
#include "objects/Objects.h"

#include <filesystem>
#include <fstream>
#include <iterator>

namespace {

std::string ReadAll(const std::filesystem::path& path) {
    std::ifstream in(path, std::ios::binary);
    return {std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>()};
}

// A folder of its own for a test's files.
std::filesystem::path Folder(const char* name) {
    std::filesystem::path folder = std::filesystem::temp_directory_path() / "slime_shape_tests" / name;
    std::filesystem::remove_all(folder);
    std::filesystem::create_directories(folder);
    return folder;
}

}  // namespace

TEST_CASE("a .slang file with a .slime file beside it is the .slime file's, written again when it differs") {
    std::filesystem::path folder = Folder("written");
    std::ofstream(folder / "plain.slime") << "(def brass {}) (defn plain [] (box :size [1 1 1]) (paint brass (sphere :r 0.1)))";
    std::ofstream(folder / "plain.slang") << "// out of date";
    Shape plain = Shape::Load((folder / "plain.slang").string());
    CHECK(plain.Path().ends_with("plain.slime"));
    CHECK(plain.Module() == "plain");
    CHECK(plain.MaterialSlots() == std::vector<std::string>{"default", "brass"});
    CHECK(plain.Source().find("public struct SlimePlain : IShape") != std::string::npos);
    CHECK(ReadAll(folder / "plain.slang") == plain.Source());
    // Up to date, it is left alone.
    auto written = std::filesystem::last_write_time(folder / "plain.slang");
    Shape::Load((folder / "plain.slime").string());
    CHECK(std::filesystem::last_write_time(folder / "plain.slang") == written);
}

TEST_CASE("an Object of a Slime shape takes its materials by name") {
    Scene scene;
    uint32_t wood = scene.AddMaterial({});
    uint32_t stone = scene.AddMaterial({});
    // The chair paints nothing with the fallback, so slot 0 needs no material of its own.
    uint32_t added = scene.Add(Object("Chair", Objects::LoadShape("chair"), MaterialNames{{"wood", wood}}));
    CHECK(scene.objects[added].materials == std::vector<uint32_t>{wood, wood});
    added = scene.Add(Object("Chair", Objects::LoadShape("chair"), MaterialNames{{"default", stone}, {"wood", wood}}));
    CHECK(scene.objects[added].materials == std::vector<uint32_t>{stone, wood});
    CHECK_THROWS_AS(scene.Add(Object("Chair", Objects::LoadShape("chair"), MaterialNames{{"oak", wood}})), ShapeError);
    CHECK_THROWS_AS(scene.Add(Object("Chair", Objects::LoadShape("chair"), MaterialNames{{"wood", wood}, {"iron", wood}})), ShapeError);
}

TEST_CASE("a Slime shape with unpainted parts needs the fallback material") {
    std::filesystem::path folder = Folder("fallback");
    std::ofstream(folder / "plain.slime") << "(def brass {}) (defn plain [] (box :size [1 1 1]) (paint brass (sphere :r 0.1)))";
    Shape plain = Shape::Load((folder / "plain.slime").string());
    CHECK(plain.PaintsFallback());
    Scene scene;
    uint32_t stone = scene.AddMaterial({});
    uint32_t brass = scene.AddMaterial({});
    uint32_t added = scene.Add(Object("Plain", plain, MaterialNames{{"default", stone}, {"brass", brass}}));
    CHECK(scene.objects[added].materials == std::vector<uint32_t>{stone, brass});
    CHECK_THROWS_AS(scene.Add(Object("Plain", plain, MaterialNames{{"brass", brass}})), ShapeError);
    // Or a list of slots, as for a Slang shape: slot 0 first.
    added = scene.Add(Object("Plain", plain, std::vector<uint32_t>{stone, brass}));
    CHECK(scene.objects[added].materials == std::vector<uint32_t>{stone, brass});
}

TEST_CASE("Objects of a Slime shape share it, whatever their values: a choice is a bool Param") {
    std::filesystem::path folder = Folder("choice");
    std::ofstream(folder / "post.slime") << "(defn post [(round true)] (if round (sphere :r 0.2) (box :size [0.4 0.4 0.4])))";
    Shape post = Shape::Load((folder / "post.slime").string());
    Scene scene;
    uint32_t stone = scene.AddMaterial({});
    scene.Add(Object("Round", post, std::vector<uint32_t>{stone}));
    scene.Add(Object("Square", post, {{"round", 0}}, std::vector<uint32_t>{stone}));
    REQUIRE(scene.shapes.size() == 1);
    CHECK(scene.objects[0].shapeIndex == scene.objects[1].shapeIndex);
    CHECK(scene.objects[0].params.at("round") == ParamValue(1));
    CHECK(scene.objects[1].params.at("round") == ParamValue(0));
    // Both branches are compiled; the Object's value picks one.
    CHECK(post.Source().find("(prm.round != 0u)") != std::string::npos);
}

TEST_CASE("chamfered and rounded edges stand where their sizes say") {
    // Each a meter across, 3 m apart along X, its edges cut back 0.1.
    std::filesystem::path folder = Folder("edges");
    std::ofstream(folder / "edges.slime") << R"((defn edges []
        (box :size [1 1 1] :chamfer 0.1)
        (translate :offset [3 0 0] (cylinder :r 0.5 :height 1 :chamfer 0.1))
        (translate :offset [6 0 0] (beam :from [0 -0.5 0] :to [0 0.5 0] :section [1 1] :chamfer 0.1))
        (translate :offset [9 0 0] (extrude :depth 1 (rectangle :size [1 1] :chamfer 0.1)))
        (translate :offset [12 0 0] (extrude :depth 1 :chamfer 0.1 (circle :r 0.5)))
        (translate :offset [15 0 0] (extrude :depth 1 :round 0.1 (circle :r 0.5)))))";
    GpuShapes gpu({Object("Edges", Shape::Load((folder / "edges.slime").string()), std::vector<uint32_t>{0})});
    auto at = [&](float x, float3 p) { return gpu.Eval(0, p + float3{x, 0, 0}).distance; };
    const float flat = 0.1f * 0.70710678f;  // from an edge's corner to its bevel
    for (float x : {0.0f, 6.0f}) {
        CAPTURE(x);
        CHECK(at(x, {0.45f, 0.45f, 0}) == doctest::Approx(0).epsilon(1e-4));
        CHECK(at(x, {0.45f, 0, 0.45f}) == doctest::Approx(0).epsilon(1e-4));
        CHECK(at(x, {0, 0.45f, 0.45f}) == doctest::Approx(0).epsilon(1e-4));
        CHECK(at(x, {0.5f, 0.5f, 0}) == doctest::Approx(flat).epsilon(1e-4));
        CHECK(at(x, {0.6f, 0, 0}) == doctest::Approx(0.1f).epsilon(1e-4));
    }
    ShapeValue bevel = gpu.Eval(0, {0.5f, 0.5f, 0});
    CHECK(Length(bevel.gradient - float3{0.70710678f, 0.70710678f, 0}) < 1e-3f);
    // The cylinder's rims, and past the bevel's lower end the side.
    CHECK(at(3, {0.45f, 0.45f, 0}) == doctest::Approx(0).epsilon(1e-4));
    CHECK(at(3, {0, -0.45f, 0.45f}) == doctest::Approx(0).epsilon(1e-4));
    CHECK(at(3, {0.7f, 0.3f, 0}) == doctest::Approx(0.2f).epsilon(1e-4));
    CHECK(at(3, {0, 0.6f, 0}) == doctest::Approx(0.1f).epsilon(1e-4));
    // A chamfered rectangle's corners; the extrusion's own edges stay square.
    CHECK(at(9, {0.45f, 0.45f, 0}) == doctest::Approx(0).epsilon(1e-4));
    CHECK(at(9, {0.5f, 0.5f, 0}) == doctest::Approx(flat).epsilon(1e-4));
    CHECK(at(9, {0.6f, 0, 0.6f}) == doctest::Approx(0.1f * 1.41421356f).epsilon(1e-4));
    // An extrusion's edges, chamfered and rounded.
    CHECK(at(12, {0.45f, 0, 0.45f}) == doctest::Approx(0).epsilon(1e-4));
    CHECK(at(12, {0.5f, 0, 0.5f}) == doctest::Approx(flat).epsilon(1e-4));
    CHECK(at(12, {0, 0, 0.6f}) == doctest::Approx(0.1f).epsilon(1e-4));
    CHECK(at(15, {0.5f, 0, 0.5f}) == doctest::Approx(0.1f * 1.41421356f - 0.1f).epsilon(1e-4));
    CHECK(at(15, {0, 0, 0.6f}) == doctest::Approx(0.1f).epsilon(1e-4));
}

TEST_CASE("inflate and shrink move the surface; skin's shell lies on the side it is asked for") {
    // A ball of radius 1 each, 3 m apart along X.
    std::filesystem::path folder = Folder("surfaces");
    std::ofstream(folder / "surfaces.slime") << R"((defn surfaces []
        (inflate :d 0.1 (sphere :r 1))
        (translate :offset [3 0 0] (shrink :d 0.1 (sphere :r 1)))
        (translate :offset [6 0 0] (skin :thickness 0.2 (sphere :r 1)))
        (translate :offset [9 0 0] (skin :thickness 0.2 :side 0 (sphere :r 1)))
        (translate :offset [12 0 0] (skin :thickness 0.2 :side 1 (sphere :r 1)))))";
    GpuShapes gpu({Object("Surfaces", Shape::Load((folder / "surfaces.slime").string()), std::vector<uint32_t>{0})});
    auto at = [&](float x, float3 p) { return gpu.Eval(0, p + float3{x, 0, 0}).distance; };
    CHECK(at(0, {0, 1.2f, 0}) == doctest::Approx(0.1f).epsilon(1e-4));
    CHECK(at(3, {0, 1.2f, 0}) == doctest::Approx(0.3f).epsilon(1e-4));
    // Each shell's middle, and its hollow inside.
    CHECK(at(6, {0, 0.9f, 0}) == doctest::Approx(-0.1f).epsilon(1e-4));
    CHECK(at(6, {0, 1.05f, 0}) == doctest::Approx(0.05f).epsilon(1e-4));
    CHECK(at(6, {0, 0.5f, 0}) == doctest::Approx(0.3f).epsilon(1e-4));
    CHECK(at(9, {0, 1, 0}) == doctest::Approx(-0.1f).epsilon(1e-4));
    CHECK(at(12, {0, 1.1f, 0}) == doctest::Approx(-0.1f).epsilon(1e-4));
    CHECK(at(12, {0, 0.95f, 0}) == doctest::Approx(0.05f).epsilon(1e-4));
}

TEST_CASE("a polyline's corners are rounded each by its own, and one rounded by 0 stays sharp") {
    // A metre square, extruded; only the corner at [1 0] rounded, cut back 0.2 along both sides.
    std::filesystem::path folder = Folder("corners");
    std::ofstream(folder / "corners.slime") << R"((defn corners []
        (extrude :depth 1 (fill (polyline :closed true :round [0 0.2 0 0] :points [[0 0] [1 0] [1 1] [0 1]])))))";
    GpuShapes gpu({Object("Corners", Shape::Load((folder / "corners.slime").string()), std::vector<uint32_t>{0})});
    CHECK(gpu.Eval(0, {0, 0, 0}).distance == doctest::Approx(0).epsilon(1e-4));
    CHECK(gpu.Eval(0, {1, 1, 0}).distance == doctest::Approx(0).epsilon(1e-4));
    // The rounded corner's curve passes halfway between the corner and the middle of its chord, (0.95, 0.05).
    CHECK(gpu.Eval(0, {1, 0, 0}).distance == doctest::Approx(0.05f * 1.41421356f).epsilon(1e-4));
}

TEST_CASE("a smooth union's :paint 0 keeps a sharp line between its materials") {
    // Two balls side by side, red on the left and blue on the right, blended over 0.2 m.
    std::filesystem::path folder = Folder("seam");
    std::ofstream(folder / "seam.slime") << R"((def red {}) (def blue {}) (defn seam []
        (smooth-union :k 0.2 (paint red (translate :offset [-0.45 0 0] (sphere :r 0.5)))
                             (paint blue (translate :offset [0.45 0 0] (sphere :r 0.5))))
        (translate :offset [3 0 0]
          (smooth-union :k 0.2 :paint 0 (paint red (translate :offset [-0.45 0 0] (sphere :r 0.5)))
                                        (paint blue (translate :offset [0.45 0 0] (sphere :r 0.5)))))))";
    Shape shape = Shape::Load((folder / "seam.slime").string());
    GpuShapes gpu({Object("Seam", shape, std::vector<uint32_t>{0, 1, 2})});
    // Just left of the middle of the fillet: blended there, all red with :paint 0. The shapes are the same.
    ShapeValue blended = gpu.Eval(0, {-0.02f, 0.25f, 0}), sharp = gpu.Eval(0, {2.98f, 0.25f, 0});
    CHECK(blended.slotWeight < 0.7f);
    CHECK(sharp.slotWeight == doctest::Approx(1));
    CHECK(sharp.slot == 1);
    CHECK(sharp.distance == doctest::Approx(blended.distance).epsilon(1e-5));
}

TEST_CASE("repeat-polar's :mirror makes each copy the mirror image of itself across its middle") {
    // A ball off +X toward +Z, four times about Y: mirrored, each copy has a twin across its middle.
    std::filesystem::path folder = Folder("rosette");
    std::ofstream(folder / "rosette.slime") << R"((defn rosette []
        (repeat-polar :count 4 (translate :offset [1 0 0.2] (sphere :r 0.1)))
        (translate :offset [5 0 0] (repeat-polar :count 4 :mirror true (translate :offset [1 0 0.2] (sphere :r 0.1))))))";
    GpuShapes gpu({Object("Rosette", Shape::Load((folder / "rosette.slime").string()), std::vector<uint32_t>{0})});
    CHECK(gpu.Eval(0, {1, 0, 0.2f}).distance == doctest::Approx(-0.1f).epsilon(1e-4));
    CHECK(gpu.Eval(0, {1, 0, -0.2f}).distance > 0.2f);
    for (float3 p : {float3{1, 0, 0.2f}, float3{1, 0, -0.2f}, float3{0.2f, 0, 1}, float3{-0.2f, 0, 1}, float3{-1, 0, 0.2f}}) {
        CAPTURE(p.x);
        CAPTURE(p.z);
        CHECK(gpu.Eval(0, p + float3{5, 0, 0}).distance == doctest::Approx(-0.1f).epsilon(1e-4));
    }
}

TEST_CASE("a bend runs along :axis and curls toward :up") {
    // A bar 2 m long along Y, bent a quarter turn per meter toward +X: each end curls round toward +X.
    std::filesystem::path folder = Folder("bend");
    std::ofstream(folder / "bent.slime") << R"((defn bent []
        (bend :deg-per-meter 90 :axis [0 1 0] :up [1 0 0] (box :size [0.1 2 0.1]))))";
    GpuShapes gpu({Object("Bent", Shape::Load((folder / "bent.slime").string()), std::vector<uint32_t>{0})});
    // Each slice turned by its distance along: the bar's middle runs over x = y tan(y pi / 2), through (0.5, 0.5).
    CHECK(gpu.Eval(0, {0.5f, 0.5f, 0}).distance < 0.0f);
    CHECK(gpu.Eval(0, {0.5f, -0.5f, 0}).distance < 0.0f);
    CHECK(gpu.Eval(0, {-0.5f, 0.5f, 0}).distance > 0.1f);
    CHECK(gpu.Eval(0, {0, 0.8f, 0}).distance > 0.1f);
}

TEST_CASE("a loft blends its profiles from one end to the other") {
    // A metre square at Z = -0.5 becoming a circle a metre across at Z = 0.5.
    std::filesystem::path folder = Folder("loft");
    std::ofstream(folder / "neck.slime") << R"((defn neck [] (loft :length 1 (rectangle :size [1 1]) (circle :r 0.5))))";
    GpuShapes gpu({Object("Neck", Shape::Load((folder / "neck.slime").string()), std::vector<uint32_t>{0})});
    CHECK(gpu.Eval(0, {0.5f, 0.5f, -0.49f}).distance == doctest::Approx(0.01f * (0.70710678f - 0.5f)).epsilon(1e-4));  // 1% of the way
    CHECK(gpu.Eval(0, {0.5f, 0, 0.49f}).distance == doctest::Approx(0).epsilon(1e-3));
    CHECK(gpu.Eval(0, {0.4f, 0.4f, 0.49f}).distance > 0.05f);
    // Halfway, halfway between the square's corner and the circle: (0 + (sqrt(0.5) - 0.5)) / 2.
    CHECK(gpu.Eval(0, {0.5f, 0.5f, 0}).distance == doctest::Approx((0.70710678f - 0.5f) * 0.5f).epsilon(1e-3));
    // Past the ends, flat.
    CHECK(gpu.Eval(0, {0, 0, 0.7f}).distance == doctest::Approx(0.2f).epsilon(1e-3));
}

TEST_CASE("a sweep moves its profile along a curve, framed by :up and scaled along it") {
    std::filesystem::path folder = Folder("sweep");
    std::ofstream(folder / "swept.slime") << R"((defn swept []
        (sweep (circle :r 0.1))
        (translate :offset [5 0 0]
          (sweep :curve (arc-curve :r 1 :from-deg 0 :to-deg 180) :up [0 0 1] :scale [1 2] (rectangle :size [0.2 0.1])))))";
    GpuShapes gpu({Object("Swept", Shape::Load((folder / "swept.slime").string()), std::vector<uint32_t>{0})});
    // A circle along a straight line is a cylinder, its ends flat.
    CHECK(gpu.Eval(0, {0.1f, 0, 0}).distance == doctest::Approx(0).epsilon(1e-4));
    CHECK(gpu.Eval(0, {0.2f, 0, 0.3f}).distance == doctest::Approx(0.1f).epsilon(1e-4));
    CHECK(gpu.Eval(0, {0, 0, 0.6f}).distance == doctest::Approx(0.1f).epsilon(1e-4));
    CHECK(gpu.Eval(0, {0, 0.05f, 0}).distance == doctest::Approx(-0.05f).epsilon(1e-4));
    // A half circle in XY, the rectangle 0.2 across it and 0.1 along Z, twice that at its end, (-1, 0, 0).
    auto at = [&](float3 p) { return gpu.Eval(0, p + float3{5, 0, 0}).distance; };
    CHECK(at({1.1f, 0, 0}) == doctest::Approx(0).epsilon(1e-3));
    CHECK(at({1, 0, 0.1f}) == doctest::Approx(0.05f).epsilon(1e-3));
    CHECK(at({0, 1, 0.075f}) == doctest::Approx(0).epsilon(1e-3));
    CHECK(at({-1, 0, 0.1f}) == doctest::Approx(0).epsilon(1e-3));
    CHECK(at({-1.2f, 0, 0}) == doctest::Approx(0).epsilon(1e-3));
}

TEST_CASE("repeat-along spaces copies evenly along a curve, each turned to it") {
    // Three copies from end to end of a line along Z, and four round a circle in XY, each a ball off its origin.
    std::filesystem::path folder = Folder("along");
    std::ofstream(folder / "along.slime") << R"((defn along []
        (repeat-along :curve (polyline :points [[0 0 -1] [0 0 1]]) :count 3 (translate :offset [0 0.2 0] (sphere :r 0.05)))
        (translate :offset [5 0 0]
          (repeat-along :curve (arc-curve :r 1 :from-deg 0 :to-deg 360) :count 4 :up [0 0 1]
            (translate :offset [0 0 0.2] (sphere :r 0.05))))))";
    GpuShapes gpu({Object("Along", Shape::Load((folder / "along.slime").string()), std::vector<uint32_t>{0})});
    for (float z : {-1.0f, 0.0f, 1.0f}) CHECK(gpu.Eval(0, {0, 0.2f, z}).distance == doctest::Approx(-0.05f).epsilon(1e-4));
    CHECK(gpu.Eval(0, {0, 0.2f, 0.4f}).distance == doctest::Approx(0.35f).epsilon(1e-4));
    // Round the circle each copy faces along it, counterclockwise: the ball 0.2 ahead of its place.
    auto at = [&](float3 p) { return gpu.Eval(0, p + float3{5, 0, 0}).distance; };
    for (float3 p : {float3{1, 0.2f, 0}, float3{-0.2f, 1, 0}, float3{-1, -0.2f, 0}, float3{0.2f, -1, 0}}) {
        CAPTURE(p.x);
        CAPTURE(p.y);
        CHECK(at(p) == doctest::Approx(-0.05f).epsilon(1e-4));
    }
}

TEST_CASE(":align puts the point of a node's box it names at the origin") {
    std::filesystem::path folder = Folder("align");
    std::ofstream(folder / "aligned.slime") << R"((defn aligned [(lift -1.0)]
        (box :size [1 2 1] :align [0 -1 0])
        (translate :offset [3 0 0] (round-cone :bottom 0.3 :top 0.1 :height 0.6 :align [0 -1 0]))
        (translate :offset [6 0 0] (extrude :depth 1 (rectangle :size [2 1] :align [-1 -1])))
        (translate :offset [10 0 0] (sphere :r 0.5 :align (vec3 0 lift 0)))))";
    GpuShapes gpu({Object("Aligned", Shape::Load((folder / "aligned.slime").string()), std::vector<uint32_t>{0})});
    // Standing on the floor.
    CHECK(gpu.Eval(0, {0, 0, 0}).distance == doctest::Approx(0).epsilon(1e-4));
    CHECK(gpu.Eval(0, {0, 2, 0}).distance == doctest::Approx(0).epsilon(1e-4));
    CHECK(gpu.Eval(0, {0, 1, 0}).distance == doctest::Approx(-0.5f).epsilon(1e-4));
    CHECK(gpu.Eval(0, {3, 0, 0}).distance == doctest::Approx(0).epsilon(1e-4));
    CHECK(gpu.Eval(0, {3, 1, 0}).distance == doctest::Approx(0).epsilon(1e-4));
    // Its lower left corner at the origin, so it spans 0 to 2 along X and 0 to 1 along Y.
    CHECK(gpu.Eval(0, {6, 0, 0}).distance == doctest::Approx(0).epsilon(1e-4));
    CHECK(gpu.Eval(0, {7, 0.5f, 0}).distance == doctest::Approx(-0.5f).epsilon(1e-4));
    // A run-time anchor.
    CHECK(gpu.Eval(0, {10, 0.5f, 0}).distance == doctest::Approx(-0.5f).epsilon(1e-4));
}

TEST_CASE("noise is not evaluated beyond the shell it reaches: there the distance is the part's less the amplitude") {
    // A ball of radius 1, its surface moved in and out by up to 0.1.
    std::filesystem::path folder = Folder("noise_shell");
    std::ofstream(folder / "lumpy.slime") << "(defn lumpy [] (displace-noise :amplitude 0.1 :frequency 2 :octaves 2 (sphere :r 1)))";
    GpuShapes gpu({Object("Lumpy", Shape::Load((folder / "lumpy.slime").string()), std::vector<uint32_t>{0})});
    // Far away, a ray steps the whole way to the shell: 4 to the ball, less 0.1.
    CHECK(gpu.Eval(0, {5, 0, 0}).distance == doctest::Approx(3.9f).epsilon(1e-4));
    CHECK(gpu.Eval(0, {0, -3, 0}).distance == doctest::Approx(1.9f).epsilon(1e-4));
    // The surface is where the noise puts it, within 0.1 of the ball's: inside, and outside past the shell.
    CHECK(gpu.Eval(0, {0, 0, 0}).distance < 0.0f);
    CHECK(gpu.Eval(0, {0.85f, 0, 0}).distance < 0.0f);
    CHECK(gpu.Eval(0, {1.15f, 0, 0}).distance > 0.0f);
    // Never more than the distance to the shell around it.
    for (int i = 0; i < 20; ++i) {
        float3 p = {1.0f + 0.05f * i, 0.3f, 0.1f};
        CAPTURE(i);
        CHECK(gpu.Eval(0, p).distance <= Length(p) - 0.9f + 1e-4f);
    }
}

TEST_CASE("an Object of a Slime shape gets the materials its file defines, one per shape and slot") {
    // A texture's path is the file's, relative to it, in its object's textures folder.
    std::filesystem::path folder = Folder("defined");
    std::filesystem::create_directories(folder / "rock" / "textures");
    std::filesystem::create_directories(folder / "rock" / "shapes");
    std::ofstream(folder / "rock" / "textures" / "Rock_Albedo.jpg") << "";
    std::ofstream(folder / "rock" / "textures" / "Glow.png") << "";
    Shape shape = Shape::FromSlimeText((folder / "rock" / "shapes" / "defined.slime").string(), R"((def red {:color [1 0 0] :orm [0.5 0.25 1]})
        (def rock {:color "../textures/Rock_Albedo.jpg" :emission "../textures/Glow.png" :alpha 0.25 :scale 2})
        (defn defined [] (paint red (sphere)) (paint rock (box))))");
    REQUIRE(shape.DefinedMaterial("red"));
    CHECK(shape.DefinedMaterial("red")->values.at("orm").numbers == std::vector<float>{0.5f, 0.25f, 1.0f});
    CHECK(shape.DefinedMaterial("rock")->values.at("color").text == "rock/Rock_Albedo");
    CHECK(!shape.DefinedMaterial("default"));
    Scene scene;
    uint32_t first = scene.Add(Object("A", shape, MaterialNames{}));
    uint32_t second = scene.Add(Object("B", shape, MaterialNames{}));
    CHECK(scene.objects[first].materials == scene.objects[second].materials);
    REQUIRE(scene.objects[first].materials.size() == 3);
    const Material& red = scene.materials[scene.objects[first].materials[1]];
    CHECK(red.name == "red");
    CHECK(red.baseColor.x == 1.0f);
    CHECK(red.baseColor.y == 0.0f);
    CHECK(red.occlusion == 0.5f);
    CHECK(red.roughness == 0.25f);
    CHECK(red.metallic == 1.0f);
    CHECK(red.transmission == 0.0f);
    // A texture in place of a value: the texture alone, its factor 1. Alpha is what is not let through.
    const Material& rock = scene.materials[scene.objects[first].materials[2]];
    CHECK(rock.baseColorTexture == "rock/Rock_Albedo");
    CHECK(rock.emissiveTexture == "rock/Glow");
    CHECK(rock.emissive.x == 1.0f);
    CHECK(rock.textureScale == 2.0f);
    CHECK(rock.baseColor.x == 1.0f);
    CHECK(rock.transmission == 0.75f);
    // A material the Object names for a slot is its, not the file's.
    uint32_t mine = scene.AddMaterial({});
    uint32_t third = scene.Add(Object("C", shape, MaterialNames{{"red", mine}}));
    CHECK(scene.objects[third].materials[1] == mine);
}

TEST_CASE("a material's texture must be a file in an object's textures folder") {
    std::filesystem::path folder = Folder("missing");
    std::string path = (folder / "missing.slime").string();
    CHECK_THROWS_WITH_AS(Shape::FromSlimeText(path, R"((defn missing [] (paint {:color "Nowhere.jpg"} (sphere))))"),
                         doctest::Contains("material material: no texture Nowhere.jpg"), ShapeError);
    std::ofstream(folder / "Loose.jpg") << "";
    CHECK_THROWS_WITH_AS(Shape::FromSlimeText(path, R"((defn missing [] (paint {:color "Loose.jpg"} (sphere))))"),
                         doctest::Contains("is not in an object's textures folder"), ShapeError);
}

