#pragma once

// The editor's scene files: a scene as JSON, for saving it and for other tools to read.
//
// {
//   "version": 2,
//   "camera": {"target": [0, 0.5, 0], "distance": 4, "yaw": 30, "pitch": 20, "fov": 60},
//   "selected": 0,
//   "export": {"scope": "selected", "voxel": 0.005, "padding": 0, "brickCells": 8, "triangles": 10000, "keep": 1, "error": 0.002},
//   "environment": {"sky": "studio.exr", "intensity": 1, "background": [0, 0, 0], "sunThreshold": 20},
//   "objects": [
//     {"type": "shape", "name": "crate", "file": "crate.slime", "position": [0, 0, 1.2], "rotation": [0, 45, 0],
//      "scale": 1, "params": {"size": 0.9, "arched": true},
//      "materials": {"rusty-iron/hoops": {"params": {"rust": 0.8}}, "rusty-iron/lid": {"material": "brass"}}},
//     {"type": "light", "name": "lamp", "position": [0, 2.5, 0], "rotation": [0, 0, 0], "scale": 1,
//      "params": {"kind": "point", "color": [1, 0.9, 0.8], "intensity": 6, "range": 8, "radius": 0.05, "shadows": true}}
//   ]
// }
//
// The camera is the scene's one camera, the view: the point it orbits, how far from it, its turn about Y and above the
// ground, and its vertical field of view, all angles in degrees. The environment is the light around the scene: an
// equirectangular sky (.hdr or .exr, its path relative to the scene file's folder, or absolute), which lights the scene
// and shows in reflections; how bright it is; what is drawn behind the Objects, a color or "sky" for the sky itself; and
// the brightness above which the sky's texels are its sun, which casts sharp shadows. Left out: the editor's own sky,
// on black. An Object is a shape (the default when "type" is left out) or a light: each with a name, a transform and
// params. A shape's file's path is relative to the scene file's folder (absolute when it is on another drive), and its
// params are only the ones set in the editor: a number, an
// array of 2 to 4, or true and false for a bool. A shape's materials, by full slot name, are the slots the editor binds
// to another material than the one their name finds ("material", a material file's stem) or gives values for that
// material's Params ("params", only those set); a slot left out finds its material by name, its Params from the Object's
// params of the same names, else the material's defaults. Version 1 files have no materials. A light's params: point or directional, which shines along the
// Object's +Z; its color, times intensity; a point light's range and bulb radius; whether it casts shadows. Rotation
// is in degrees about X, then Y, then Z. Reading is
// lenient: a value of the wrong kind is a warning, and the default takes its place; only text that is not JSON, or a
// newer version, is an error.

#include "Export.h"

#include <map>
#include <optional>
#include <set>
#include <stdexcept>
#include <string>
#include <vector>

// What an Object is.
enum class SceneObjectType { Shape, Light };

// A light Object's params.
struct SceneLight {
    bool directional = false;
    float3 color = {1.0f, 0.92f, 0.8f};
    float intensity = 6.0f;
    float range = 8.0f;    // a point light's: it fades to nothing here
    float radius = 0.05f;  // a point light's bulb
    bool shadows = true;
};

// A shape's slot, as the scene file has it: the material it is bound to, empty for the one its name finds, and values for
// that material's Params.
struct SceneSlot {
    std::string material;
    ShapeParams params;
    std::set<std::string, std::less<>> bools;  // the params written as true and false

    bool Empty() const { return material.empty() && params.empty(); }
};
using SceneSlots = std::map<std::string, SceneSlot, std::less<>>;

struct SceneFileObject {
    SceneObjectType type = SceneObjectType::Shape;
    std::string name;
    std::string file;  // absolute
    float3 position;
    float3 rotation;  // degrees
    float scale = 1.0f;
    ShapeParams params;
    std::set<std::string, std::less<>> bools;  // the params written as true and false
    SceneSlots slots;  // a shape's, by full slot name
    SceneLight light;  // a light's
};

// The orbit camera: the point it turns about, how far from it, its turn about Y and above the ground, and its vertical
// field of view, in degrees.
struct SceneFileCamera {
    float3 target = {0, 0.5f, 0};
    float distance = 4.0f;
    float yaw = 0.0f;
    float pitch = 20.0f;
    float fov = 60.0f;
};

struct SceneFileEnvironment {
    std::string sky;  // absolute
    float intensity = 1.0f;
    std::optional<float3> background = float3{0, 0, 0};  // none: the sky shows
    float sunThreshold = 20.0f;
};

struct SceneFile {
    std::vector<SceneFileObject> objects;
    std::optional<SceneFileEnvironment> environment;  // none: the editor's own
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
