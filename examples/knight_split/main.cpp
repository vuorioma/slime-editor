// A prototype, to time: the knight of the object library as one Object, or (by default) as ten, one per part (body,
// helm, and each side's tassets, pauldron, arm and leg), on the viewer's checkered floor. "knight_split single"
// shows the one Object. Place the camera with --camera.

#include "Engine.h"

#include <cstring>

int main(int argc, char** argv) {
    bool single = false;
    for (int i = 1; i < argc; ++i)
        if (strcmp(argv[i], "single") == 0) single = true;

    Scene scene;
    uint32_t checker = scene.AddMaterial(Textured("Checker", "Checker", 2.0f, 0.9f));
    Object floor("Floor", Primitives::Box({30, 1, 30}), {checker});
    floor.colliders = {Collider::Box({30, 1, 30})};
    scene.Add(floor.At({0, -0.5f, 0}));

    Object knight = Objects::Knight(scene);
    if (single) {
        scene.Add(knight);
    } else {
        auto part = [&](const char* name, ShapeParams params = {}) {
            Shape shape = Shape::Load(std::string(ENGINE_ROOT_DIR "/examples/knight_split/shapes/") + name + ".slang");
            scene.Add(Object(name, shape, std::move(params), knight.materials));
        };
        part("knight_body");
        part("knight_helm");
        for (float side : {1.0f, -1.0f})
            for (uint32_t limb = 0; limb < 4; ++limb) part("knight_limb", {{"side", side}, {"part", limb}});
    }
    scene.AddCamera({0, 1.6f, 4}, {0, 0.5f, 0});
    return RunApp(argc, argv, scene, {.title = single ? "Knight, one Object" : "Knight, ten Objects"}, [](Frame&) {});
}
