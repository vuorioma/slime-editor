// Measures the two ways to get normals for a shape written with its own math (Slang.md, step 5): a wall of blobs
// seen up close, all of one kind, chosen by --kind:
//   library   the blob from the library's leaves, with analytic gradients (the reference)
//   raw       the same math written out in the file, gradients unknown: normals by finite differences (sdfRaw)
//   autodiff  the same math, with gradients from Slang's automatic differentiation (bwd_diff)
// Run with --frames and --capture to compare GPU times and pictures.

#include "Engine.h"

#include <cstring>
#include <string>

int main(int argc, char** argv) {
    std::string kind = "library";
    for (int i = 1; i + 1 < argc; ++i)
        if (strcmp(argv[i], "--kind") == 0) kind = argv[i + 1];
    const char* file = kind == "raw" ? "raw_blob" : kind == "autodiff" ? "ad_blob" : "lib_blob";

    Scene scene;
    uint32_t stone = scene.AddMaterial({.name = "Stone", .baseColor = {0.55f, 0.53f, 0.5f}, .roughness = 0.8f});
    uint32_t red = scene.AddMaterial({.name = "Red", .baseColor = {0.8f, 0.12f, 0.08f}, .roughness = 0.35f});

    Object floor("Floor", Shapes::Box(20, 1, 20), {stone});
    floor.colliders = {Collider::Box({20, 1, 20})};
    scene.Add(floor.At({0, -0.5f, 0}));

    Shape shape = Shape::Load(std::string(ENGINE_ROOT_DIR "/examples/rawmath/shapes/") + file + ".slang");
    Object blob("Blob", {shape, {{"radius", 0.6f}, {"blend", 0.2f}}}, {red, stone});
    for (int row = 0; row < 3; ++row)
        for (int column = -3; column <= 3; ++column) scene.Add(blob.At({column * 1.3f, 0, -row * 1.4f}, 20.0f * column));

    scene.AddCamera({0, 1.6f, 2.6f}, {0, 0.9f, 0});
    return RunApp(argc, argv, scene, {.title = "Raw math"});
}
