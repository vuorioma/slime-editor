// A material test: one row of cubes per texture set, with the full set, the same set without its
// normal map, and the same set without its ORM, each again without its base color. Columns are the
// texture sets. Space switches between
// moving (F1 to F3) and orbiting the grid.

#include "Engine.h"
#include "core/MaterialBuilders.h"

#include <cmath>
#include <iterator>
#include <string>

int main(int argc, char** argv) {
    Scene scene;

    struct Set {
        const char* name;
        const char* stem;
        float textureScale;
    };
    const Set sets[] = {
        {"Parquet", "Parquet", 2.0f},  {"Marble", "Marble", 1.5f},   {"Brick", "Brick", 1.2f},
        {"Bark", "Bark", 1.0f},        {"Rusty metal", "RustyMetal", 0.6f}, {"Moss rock", "MossRock", 1.0f},
    };
    const int columns = (int)std::size(sets);
    const float spacing = 1.6f;

    // Rows: the full set, the set with its normal map removed, and the set with its ORM removed. The
    // last three rows are the same without the base color texture, so only the maps show. Without an
    // ORM the Pbr factors would make the cube metal, so roughness and metalness go back to plain values.
    const int rows = 6;
    std::vector<uint32_t> rowMaterials[rows];
    for (const Set& set : sets) {
        Material full = Pbr(set.name, set.stem, set.textureScale);
        Material noNormal = full;
        noNormal.name = std::string(set.name) + " (no normal)";
        noNormal.normalTexture.clear();
        Material noOrm = full;
        noOrm.name = std::string(set.name) + " (no ORM)";
        noOrm.ormTexture.clear();
        noOrm.roughness = 0.6f;
        noOrm.metallic = 0.0f;
        const Material variants[3] = {full, noNormal, noOrm};
        for (int row = 0; row < 3; ++row) {
            rowMaterials[row].push_back(scene.AddMaterial(variants[row]));
            Material white = variants[row];
            white.name += " (white)";
            white.baseColor = {1, 1, 1};
            white.baseColorTexture.clear();
            rowMaterials[3 + row].push_back(scene.AddMaterial(white));
        }
    }

    Object floor("Floor", Primitives::Box(30, 1, 12), {scene.AddMaterial(Plain("Floor", {0.12f, 0.12f, 0.13f}, 0.8f))});
    floor.colliders = {Collider::Box({30, 1, 12})};
    scene.Add(floor.At({0, -1.0f, -2.5f}));

    // One cube per cell. Each cell's Object is named by its position so the scene keeps them apart.
    for (int row = 0; row < rows; ++row) {
        for (int col = 0; col < columns; ++col) {
            float x = (col - (columns - 1) * 0.5f) * spacing;
            float z = -row * spacing;
            std::string name = "Cube " + std::to_string(row) + "," + std::to_string(col);
            Object cube(name, Primitives::Box(0.5f, 0.5f, 0.5f), {rowMaterials[row][col]});
            scene.Add(cube.At({x, 0.5f, z}));
        }
    }

    // No sky: the sky's light and backdrop are off, and a directional light shining straight down is the sun.
    scene.environment.skyIntensity = 0.0f;
    scene.AddSun({0, 1, 0}, {2, 2, 2});
    scene.AddPointLight({0, 3.0f, 2.5f}, {2.0f, 1.9f, 1.7f}, 10, 0.1f);
    scene.AddCamera({0, 4.6f, 8.5f}, {0, 0.5f, -3.2f});

    // The game loop: runs once per frame, before the frame is drawn.
    bool orbiting = false;
    float angle = 0;
    PlayerController player(scene.Add(PlayerAvatar(scene)), Collider::Capsule(0.3f, 1.8f));
    auto update = [&](Frame& frame) {
        player.Update(frame);
        if (frame.KeyPressed(ScanCode::Tab)) orbiting = !orbiting;
        if (orbiting) {
            angle += 0.2f * frame.dt;  // radians per second
            frame.camera.position = {10 * std::sin(angle), 4.5f, -3.2f + 10 * std::cos(angle)};
            frame.camera.yaw = angle;  // keeps the grid straight ahead
            frame.camera.pitch = Radians(-15);
        }
    };

    return RunApp(argc, argv, scene, {.title = "Materials"}, update);
}
