// SEAL shapes in the engine: a .seal file loads as a shape whose Slang the compiler generated (core/Shape.cpp), written
// beside it as the .slang of the same name, its slots named.

#include <doctest/doctest.h>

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
    std::filesystem::path folder = std::filesystem::temp_directory_path() / "seal_shape_tests" / name;
    std::filesystem::remove_all(folder);
    std::filesystem::create_directories(folder);
    return folder;
}

}  // namespace

TEST_CASE("a .slang file with a .seal file beside it is the .seal file's, written again when it differs") {
    std::filesystem::path folder = Folder("written");
    std::ofstream(folder / "plain.seal") << "(defshape plain [] (box :size [1 1 1]) (materialize :material \"brass\" (sphere :r 0.1)))";
    std::ofstream(folder / "plain.slang") << "// out of date";
    Shape plain = Shape::Load((folder / "plain.slang").string());
    CHECK(plain.Path().ends_with("plain.seal"));
    CHECK(plain.Module() == "plain");
    CHECK(plain.MaterialSlots() == std::vector<std::string>{"default", "brass"});
    CHECK(plain.Source().find("public struct SealPlain : IShape") != std::string::npos);
    CHECK(ReadAll(folder / "plain.slang") == plain.Source());
    // Up to date, it is left alone.
    auto written = std::filesystem::last_write_time(folder / "plain.slang");
    Shape::Load((folder / "plain.seal").string());
    CHECK(std::filesystem::last_write_time(folder / "plain.slang") == written);
}

TEST_CASE("an Object of a SEAL shape takes its materials by name") {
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

TEST_CASE("a SEAL shape with unpainted parts needs the fallback material") {
    std::filesystem::path folder = Folder("fallback");
    std::ofstream(folder / "plain.seal") << "(defshape plain [] (box :size [1 1 1]) (materialize :material \"brass\" (sphere :r 0.1)))";
    Shape plain = Shape::Load((folder / "plain.seal").string());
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

TEST_CASE("an Object's defconsts make a variant of its SEAL shape, compiled on its own") {
    std::filesystem::path folder = Folder("consts");
    std::ofstream(folder / "post.seal") << "(defconst sides 4) (defshape post [] (repeat-polar :count sides (translate :offset [0.2 0 0] (sphere :r 0.05))))";
    Shape post = Shape::Load((folder / "post.seal").string());
    Scene scene;
    uint32_t stone = scene.AddMaterial({});
    Object four("Post", post, std::vector<uint32_t>{stone});
    Object six = four;
    six.constants = {{"sides", 6}};
    scene.Add(four);
    scene.Add(six);
    scene.Add(six);
    // Two shapes: the default, and the variant both six-sided Objects share.
    REQUIRE(scene.shapes.size() == 2);
    CHECK(scene.shapes[0].Module() == "post");
    CHECK(scene.shapes[1].Module() == "post_sides6");
    CHECK(scene.objects[1].shapeIndex == scene.objects[2].shapeIndex);
    CHECK(scene.shapes[1].Source().find("repeatedPolar(p, 6)") != std::string::npos);
    CHECK(std::filesystem::exists(folder / "post_sides6.slang"));
    // A defconst the file does not have, or one for a Slang shape, is an error.
    Object wrong = four;
    wrong.constants = {{"color", 1}};
    CHECK_THROWS_AS(scene.Add(wrong), ShapeError);
    Object slang("Box", Shape::FromSource((folder / "box.slang").string(), "// a Slang shape"), std::vector<uint32_t>{stone});
    slang.constants = {{"sides", 6}};
    CHECK_THROWS_AS(scene.Add(slang), ShapeError);
}
