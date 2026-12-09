#pragma once

// The editor's scene files (EDITOR.md, "Scene files"): a scene as JSON, for saving it and for other tools to read.
//
// {
//   "version": 1,
//   "camera": {"target": [0, 0.5, 0], "distance": 4, "yaw": 30, "pitch": 20},
//   "selected": 0,
//   "export": {"scope": "selected", "voxel": 0.005, "padding": 0, "brickCells": 8, "triangles": 10000, "keep": 1, "error": 0.002},
//   "objects": [
//     {"name": "crate", "file": "crate.slime", "position": [0, 0, 1.2], "rotation": [0, 45, 0], "scale": 1,
//      "params": {"size": 0.9, "arched": true}}
//   ]
// }
//
// A file's path is relative to the scene file's folder (absolute when it is on another drive). Rotation is in degrees
// about X, then Y, then Z; the camera's yaw and pitch are in degrees too. An Object's params are only the ones set in
// the editor: a number, an array of 2 to 4, or true and false for a bool. Reading is lenient: a value of the wrong
// kind is a warning, and the default takes its place; only text that is not JSON, or a newer version, is an error.

#include "Export.h"

#include <optional>
#include <set>
#include <stdexcept>
#include <string>
#include <vector>

struct SceneFileObject {
    std::string name;
    std::string file;  // absolute
    float3 position;
    float3 rotation;  // degrees
    float scale = 1.0f;
    ShapeParams params;
    std::set<std::string, std::less<>> bools;  // the params written as true and false
};

// The orbit camera: the point it turns about, how far from it, and its turn about Y and above the ground, in degrees.
struct SceneFileCamera {
    float3 target = {0, 0.5f, 0};
    float distance = 4.0f;
    float yaw = 0.0f;
    float pitch = 20.0f;
};

struct SceneFile {
    std::vector<SceneFileObject> objects;
    int selected = -1;  // into objects, -1 for none
    std::optional<SceneFileCamera> camera;  // none: the editor frames the selected Object
    bool exportScene = false;  // export every Object, or the selected one
    MeshSettings exportSettings;
    ExportOptions exportOptions;
};

// Text that is not a scene: not JSON (with the line and column), or from a newer editor.
struct SceneFileError : std::runtime_error {
    using std::runtime_error::runtime_error;
};

// The scene as JSON, its files' paths relative to folder.
std::string SceneFileText(const SceneFile& scene, const std::string& folder);
// The scene text holds, its relative paths read from folder; what it holds of the wrong kind is left out, each a warning.
// SceneFileError when it is not a scene.
SceneFile ParseSceneFile(const std::string& text, const std::string& folder, std::vector<std::string>& warnings);

// Reads and writes path; the files' paths are from its folder. Read: SceneFileError when it cannot be read either.
SceneFile ReadSceneFile(const std::string& path, std::vector<std::string>& warnings);
bool WriteSceneFile(const std::string& path, const SceneFile& scene);
