#include "core/FileWatcher.h"
#include "core/Scene.h"

#include <doctest/doctest.h>

#include <chrono>
#include <filesystem>
#include <fstream>

namespace {

ShapeFile File(const std::string& text) { return ShapeFile::Parse(text, "thing.sdf"); }

}  // namespace

TEST_CASE("Objects from one object file share a shape entry while their compiled-in parameters agree") {
    // $r is live and $n is compiled in (a count).
    ShapeFile file = File("(repeat-polar $n (move 1 0 0 (sphere $r)))");
    Scene scene;
    uint32_t material = scene.AddMaterial({});
    uint32_t a = scene.Add(Object("A", file, {material}, {{"n", 6.0f}, {"r", 0.5f}}));
    uint32_t b = scene.Add(Object("B", file, {material}, {{"n", 6.0f}, {"r", 0.2f}}));
    uint32_t c = scene.Add(Object("C", file, {material}, {{"n", 8.0f}, {"r", 0.5f}}));
    CHECK(scene.objects[a].shape->index == scene.objects[b].shape->index);
    CHECK(scene.objects[a].shape->index != scene.objects[c].shape->index);
    CHECK(scene.shapes.size() == 2);
    CHECK(scene.live[scene.objects[a].shape->index].params == std::vector<std::string>{"r"});
    // Each Object keeps a shape of its own, for its bounds.
    CHECK(scene.objects[b].shape->shape.Bounds().HalfSize().y == doctest::Approx(0.2f));
    CHECK(scene.ShapeFiles() == std::vector<std::string>{"thing.sdf"});
}

TEST_CASE("a change of a compiled-in parameter moves the Object to an entry of its own, and a live one does not") {
    ShapeFile file = File("(repeat-polar $n (move 1 0 0 (sphere $r)))");
    Scene scene;
    uint32_t material = scene.AddMaterial({});
    uint32_t a = scene.Add(Object("A", file, {material}, {{"n", 6.0f}, {"r", 0.5f}}));
    uint32_t b = scene.Add(Object("B", file, {material}, {{"n", 6.0f}, {"r", 0.5f}}));

    ShapeParams before = scene.objects[b].shape->params;
    scene.objects[b].shape->params["r"] = 0.3f;
    CHECK_FALSE(scene.ChangesCode(b, before));
    scene.RebuildLive(b);
    CHECK(scene.objects[b].shape->shape.Bounds().HalfSize().y == doctest::Approx(0.3f));

    before = scene.objects[b].shape->params;
    scene.objects[b].shape->params["n"] = 4.0f;
    CHECK(scene.ChangesCode(b, before));
    Scene rebuilt = scene.Rebuilt({b});
    CHECK(rebuilt.objects[b].shape->index != rebuilt.objects[a].shape->index);
    CHECK(rebuilt.shapes.size() == 2);
    // Back to A's count, B shares A's entry again, and the one it left is free for the next to take.
    rebuilt.objects[b].shape->params["n"] = 6.0f;
    rebuilt = rebuilt.Rebuilt({b});
    CHECK(rebuilt.objects[b].shape->index == rebuilt.objects[a].shape->index);
    rebuilt.objects[b].shape->params["n"] = 5.0f;
    CHECK(rebuilt.Rebuilt({b}).shapes.size() == 2);
}

TEST_CASE("a reloaded Scene builds the file's shapes again and leaves the rest") {
    Scene scene;
    uint32_t material = scene.AddMaterial({});
    uint32_t box = scene.Add(Object("Box", Sdf::Box(1, 1, 1), {material}));
    uint32_t small = scene.Add(Object("Small", File("(sphere $r)"), {material}, {{"r", 0.5f}}));
    uint32_t large = scene.Add(Object("Large", File("(sphere $r)"), {material}, {{"r", 1.0f}}));

    Scene reloaded = scene.Reloaded("thing.sdf", File("(box $r $r $r)"));
    CHECK(reloaded.objects[small].shape->shape.Distance({0, 0, 0}) == doctest::Approx(-0.25f));
    CHECK(reloaded.objects[large].shape->shape.Distance({0, 0, 0}) == doctest::Approx(-0.5f));
    CHECK(reloaded.objects[large].shape->index == reloaded.objects[small].shape->index);  // $r is live
    CHECK(reloaded.objects[box].shape->shape.Id() == scene.objects[box].shape->shape.Id());
    // The scene it came from is untouched.
    CHECK(scene.objects[small].shape->shape.Distance({0, 0, 0}) == doctest::Approx(-0.5f));
}

TEST_CASE("a reload that leaves the Scene inconsistent is refused") {
    Scene scene;
    uint32_t material = scene.AddMaterial({});
    scene.Add(Object("Thing", File("(sphere $r)"), {material}, {{"r", 0.5f}}));
    CHECK_THROWS_WITH_AS(scene.Reloaded("thing.sdf", File("(slot 1 (sphere $r))")), "thing.sdf: object 0 (Thing) has no material for slot 1",
                         ShapeFileError);
    CHECK_THROWS_WITH_AS(scene.Reloaded("thing.sdf", File("(sphere $radius)")), "thing.sdf: there is no $r in the file", ShapeFileError);
}

TEST_CASE("the file watcher reports a file once per write") {
    std::filesystem::path path = std::filesystem::temp_directory_path() / "engine_watch_test.sdf";
    std::ofstream(path) << "(sphere 1)";
    FileWatcher watcher;
    watcher.Watch({path.string()});
    CHECK(watcher.Changed().empty());

    std::ofstream(path) << "(sphere 2)";
    // File times can be coarse, so the write is dated clearly later.
    std::filesystem::last_write_time(path, std::filesystem::last_write_time(path) + std::chrono::seconds(2));
    CHECK(watcher.Changed() == std::vector<std::string>{path.string()});
    CHECK(watcher.Changed().empty());

    std::filesystem::remove(path);
    CHECK(watcher.Changed().empty());
}
