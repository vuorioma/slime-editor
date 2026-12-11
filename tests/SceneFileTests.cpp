// The editor's scene files (editor/SceneFile.h): written and read back, paths relative to the scene, and
// what a file of the wrong kind or from a newer editor does.

#include <doctest/doctest.h>

#include "SceneFile.h"

#include <filesystem>
#include <fstream>
#include <string>
#include <vector>

namespace {

// A folder of its own in the temp folder, removed after the test.
struct TempFolder {
    std::filesystem::path path;
    TempFolder() : path(std::filesystem::temp_directory_path() / "sdf_scene_file_test") {
        std::filesystem::remove_all(path);
        std::filesystem::create_directories(path);
    }
    ~TempFolder() {
        std::error_code error;
        std::filesystem::remove_all(path, error);
    }
};

std::string Folder() { return (std::filesystem::temp_directory_path() / "scenes").string(); }

std::string InFolder(const std::string& relative) {
    return (std::filesystem::path(Folder()) / relative).lexically_normal().string();
}

SceneFile Example() {
    SceneFile scene;
    SceneFileObject crate;
    crate.name = "crate";
    crate.file = InFolder("shapes/crate.slime");
    crate.position = {0, 0, 1.2f};
    crate.rotation = {0, 45, 0};
    crate.params["size"] = ParamValue(0.9f);
    crate.params["arched"] = ParamValue(1.0f);
    crate.bools.insert("arched");
    crate.params["tint"] = ParamValue(float3{0.1f, 0.2f, 0.3f});
    crate.slots["rusty-iron/hoops"].params["rust"] = ParamValue(0.8f);
    crate.slots["rusty-iron/lid"].material = "brass";
    crate.slots["rusty-iron/lid"].params["polished"] = ParamValue(1.0f);
    crate.slots["rusty-iron/lid"].bools.insert("polished");
    SceneFileObject column;
    column.name = "column \"left\"";
    column.file = InFolder("../column.slime");
    column.scale = 2.5f;
    scene.objects = {crate, column};
    scene.selected = 1;
    scene.camera = SceneFileCamera{{1, 2, 3}, 7.5f, -30, 15};
    scene.exportScene = true;
    scene.exportSettings.voxel = 0.002f;
    scene.exportSettings.cells = 12;
    scene.exportOptions.triangles = 5000;
    scene.exportOptions.keep = 0.3f;
    return scene;
}

}  // namespace

TEST_CASE("a scene file reads back as it was written") {
    SceneFile scene = Example();
    std::vector<std::string> warnings;
    SceneFile back = ParseSceneFile(SceneFileText(scene, Folder()), Folder(), warnings);
    CHECK(warnings.empty());
    REQUIRE(back.objects.size() == 2);
    const SceneFileObject& crate = back.objects[0];
    CHECK(crate.name == "crate");
    CHECK(crate.file == scene.objects[0].file);
    CHECK(crate.position.z == 1.2f);
    CHECK(crate.rotation.y == 45.0f);
    CHECK(crate.scale == 1.0f);
    CHECK(crate.params == scene.objects[0].params);
    CHECK(crate.bools.contains("arched"));
    // Its slots' bindings and values.
    REQUIRE(crate.slots.size() == 2);
    CHECK(crate.slots.at("rusty-iron/hoops").material.empty());
    CHECK(crate.slots.at("rusty-iron/hoops").params.at("rust") == ParamValue(0.8f));
    CHECK(crate.slots.at("rusty-iron/lid").material == "brass");
    CHECK(crate.slots.at("rusty-iron/lid").bools.contains("polished"));
    CHECK(back.objects[1].slots.empty());
    CHECK(back.objects[1].name == "column \"left\"");
    CHECK(back.objects[1].file == scene.objects[1].file);
    CHECK(back.objects[1].scale == 2.5f);
    CHECK(back.selected == 1);
    REQUIRE(back.camera);
    CHECK(back.camera->target.y == 2.0f);
    CHECK(back.camera->distance == 7.5f);
    CHECK(back.camera->yaw == -30.0f);
    CHECK(back.camera->pitch == 15.0f);
    CHECK(back.exportScene);
    CHECK(back.exportSettings.voxel == 0.002f);
    CHECK(back.exportSettings.cells == 12);
    CHECK(back.exportOptions.triangles == 5000);
    CHECK(back.exportOptions.keep == 0.3f);
}

TEST_CASE("a scene file is plain to read") {
    std::string text = SceneFileText(Example(), Folder());
    // Paths from the scene's folder, with forward slashes; floats as they were typed; bools as bools.
    CHECK(text.find("\"file\": \"shapes/crate.slime\"") != std::string::npos);
    CHECK(text.find("\"file\": \"../column.slime\"") != std::string::npos);
    CHECK(text.find("\"position\": [0, 0, 1.2]") != std::string::npos);
    CHECK(text.find("\"arched\": true") != std::string::npos);
    CHECK(text.find("\"tint\": [0.1, 0.2, 0.3]") != std::string::npos);
    CHECK(text.find("\"version\": 2") != std::string::npos);
    // A slot's binding and values, only those set.
    CHECK(text.find("\"rusty-iron/hoops\": {\"params\": {\"rust\": 0.8}}") != std::string::npos);
    CHECK(text.find("\"rusty-iron/lid\": {\"material\": \"brass\", \"params\": {\"polished\": true}}") != std::string::npos);
}

TEST_CASE("a version 1 scene file reads as before: its slots find their materials by name") {
    std::vector<std::string> warnings;
    SceneFile scene = ParseSceneFile(R"({"version": 1, "objects": [{"file": "a.slime", "params": {"size": 2}}]})", Folder(), warnings);
    CHECK(warnings.empty());
    REQUIRE(scene.objects.size() == 1);
    CHECK(scene.objects[0].slots.empty());
    CHECK(scene.objects[0].params.at("size") == ParamValue(2.0f));
    // A slot of the wrong kind is a warning.
    scene = ParseSceneFile(R"({"version": 2, "objects": [{"file": "a.slime", "materials": {"oak": 3, "iron": {"material": 1}}}]})", Folder(), warnings);
    CHECK(warnings.size() == 2);
}

TEST_CASE("a scene file is written and read from disk") {
    TempFolder folder;
    std::string path = (folder.path / "scene.json").string();
    SceneFile scene = Example();
    scene.objects[0].file = (folder.path / "crate.slime").string();
    REQUIRE(WriteSceneFile(path, scene));
    CHECK_FALSE(std::filesystem::exists(path + ".part"));
    std::vector<std::string> warnings;
    SceneFile back = ReadSceneFile(path, warnings);
    CHECK(warnings.empty());
    REQUIRE(back.objects.size() == 2);
    CHECK(std::filesystem::path(back.objects[0].file) == std::filesystem::path(scene.objects[0].file).lexically_normal());
}

TEST_CASE("a scene file's values of the wrong kind are warnings") {
    const char* text = R"({
        // written by hand
        "camera": {"distance": -1, "yaw": 10},
        "selected": 5,
        "export": {"scope": "everything", "voxel": 0.01},
        "objects": [
            {"name": "a", "file": "a.slime", "position": [1, 2], "scale": 0, "params": {"r": "big", "on": false, "v": [1, 2]}},
            {"name": "no file"},
            7
        ]
    })";
    std::vector<std::string> warnings;
    SceneFile scene = ParseSceneFile(text, Folder(), warnings);
    REQUIRE(scene.objects.size() == 1);
    const SceneFileObject& a = scene.objects[0];
    CHECK(a.file == InFolder("a.slime"));
    CHECK(a.position.x == 0.0f);  // the default
    CHECK(a.scale == 1.0f);
    CHECK_FALSE(a.params.contains("r"));
    CHECK(a.params.at("on").v[0] == 0.0f);
    CHECK(a.params.at("v").count == 2);
    CHECK(scene.selected == -1);
    REQUIRE(scene.camera);
    CHECK(scene.camera->distance == 4.0f);
    CHECK(scene.camera->yaw == 10.0f);
    CHECK_FALSE(scene.exportScene);
    CHECK(scene.exportSettings.voxel == 0.01f);
    // camera.distance, selected, export.scope, position, scale, params.r, the Object with no file, the 7.
    CHECK(warnings.size() == 8);
}

TEST_CASE("text that is not a scene is an error") {
    std::vector<std::string> warnings;
    CHECK_THROWS_AS(ParseSceneFile("{\"objects\": [", Folder(), warnings), SceneFileError);
    CHECK_THROWS_AS(ParseSceneFile("[1, 2]", Folder(), warnings), SceneFileError);
    CHECK_THROWS_AS(ParseSceneFile("{\"version\": 3}", Folder(), warnings), SceneFileError);
    try {
        ParseSceneFile("{\n  \"objects\": [,]\n}", Folder(), warnings);
        FAIL("no error");
    } catch (const SceneFileError& error) {
        CHECK(std::string(error.what()).find("line 2") != std::string::npos);
    }
    CHECK_THROWS_AS(ReadSceneFile((std::filesystem::temp_directory_path() / "no_such_scene.json").string(), warnings), SceneFileError);
}
