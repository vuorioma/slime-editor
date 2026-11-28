// A dense downtown of box buildings on a 100 m square, in daylight, static, after ref.jpg: tall glass
// curtain-wall towers and concrete towers beside older, lower brick buildings. Windows and doorways are
// cut into every face with thin dark metal frames around them, glass panes and doors set in them. The
// buildings have a tiled foundation, a dark metal cornice, corner pilasters and a string course at each
// floor: all of it is one shape, shapes/building.slang, whose side, height and kind each building sets. A lamp
// post on each block. Fly around with the right mouse button and WASD. Textures are
// albedo only, from the texture library (tools/omni-slurp).

#include "Engine.h"
#include "core/MaterialBuilders.h"
#include "shapes/Shapes.h"

#include <algorithm>
#include <cmath>
#include <iterator>
#include <random>
#include <string>

int main(int argc, char** argv) {
    Scene scene;

    // The layout: a 4 x 4 grid of blocks with wide streets between them.
    constexpr int kBlocks = 4;
    constexpr float kSize = 100;
    constexpr float kPitch = kSize / kBlocks;  // distance between block centers
    constexpr float kStreet = 7;               // street width
    constexpr float kBlock = kPitch - kStreet; // block width
    constexpr float kPavement = 0.2f;          // sidewalk height above the street
    constexpr float kSetback = 1;              // sidewalk width around each building

    // Materials. Textures are scaled to meters per repeat, close to their real sizes.
    uint32_t asphalt = scene.AddMaterial(Textured("Asphalt", "Asphalt02", 1.5f, 0.9f));
    uint32_t pavement = scene.AddMaterial(Textured("Pavement", "ConcreteBlocks004", 1.5f, 0.9f));
    const uint32_t facades[] = {
        scene.AddMaterial(Textured("Tile facade", "ConcreteTileFacade", 2.1f, 0.7f)),
        scene.AddMaterial(Textured("Cladding", "ExteriorWallCladding03", 3, 0.8f)),
        scene.AddMaterial(Textured("Concrete", "Concrete016", 3, 0.85f)),
        scene.AddMaterial(Textured("Stucco", "WhiteStuccoWall01", 3, 0.8f)),
    };
    uint32_t brick = scene.AddMaterial(Textured("Brick", "BricksTerracotta003", 1.5f, 0.8f));
    uint32_t curtainGlass = scene.AddMaterial(Plain("Curtain glass", {0.07f, 0.1f, 0.13f}, 0.08f, 0.5f));
    uint32_t foundation = scene.AddMaterial(Textured("Foundation", "ConcreteTileFacade", 2.1f, 0.7f));
    uint32_t glass = scene.AddMaterial(Plain("Window glass", {0.08f, 0.11f, 0.14f}, 0.1f));
    uint32_t door = scene.AddMaterial(Plain("Door", {0.22f, 0.14f, 0.08f}, 0.6f));
    uint32_t metal = scene.AddMaterial(Plain("Dark metal", {0.07f, 0.07f, 0.08f}, 0.35f, 1.0f));
    uint32_t lampMetal = scene.AddMaterial(Plain("Lamp metal", {0.05f, 0.05f, 0.06f}, 0.5f, 1.0f));
    uint32_t bulb = scene.AddMaterial(Glowing("Lamp bulb", {8, 6.5f, 4.5f}));

    // The street: one slab under everything, its top at y = 0.
    Object street("Street", Shapes::Box({kSize, 1, kSize}), {asphalt});
    street.colliders = {Collider::Box({kSize, 1, kSize})};
    scene.Add(street.At({0, -0.5f, 0}));

    // One lamp post, placed at a corner of every block, and the buildings' shape.
    Shape buildingShape = Shape::Load(ENGINE_ROOT_DIR "/examples/city/shapes/building.slang");
    Object lamp("Lamp post", Shapes::LampPost(), {lampMetal, bulb});

    // Seeded, so the city is the same every run.
    std::mt19937 rng(7);
    std::uniform_real_distribution<float> unit(0, 1);

    for (int row = 0; row < kBlocks; ++row) {
        for (int col = 0; col < kBlocks; ++col) {
            float x = (col - (kBlocks - 1) * 0.5f) * kPitch;
            float z = (row - (kBlocks - 1) * 0.5f) * kPitch;
            std::string cell = std::to_string(row) + "," + std::to_string(col);

            // A sidewalk slab under the whole block.
            Object sidewalk("Sidewalk " + cell, Shapes::Box({kBlock, kPavement, kBlock}), {pavement});
            sidewalk.colliders = {Collider::Box({kBlock, kPavement, kBlock})};
            scene.Add(sidewalk.At({x, kPavement / 2, z}));

            float corner = kBlock / 2 - 0.3f;
            scene.Add(lamp.At({x + corner, kPavement, z + corner}));

            // Towers rise toward the middle of the city, with some variety in height. Older, lower brick
            // buildings are more likely toward the edges, and some of the towers are glass.
            float distance = std::sqrt(x * x + z * z);
            float centrality = std::clamp(1 - distance / 55, 0.0f, 1.0f);
            float side = kBlock - 2 * kSetback;
            bool older = unit(rng) < 0.6f * (1 - centrality);
            bool curtainWall = !older && unit(rng) < 0.4f;
            float height = older ? 14 + 16 * unit(rng) : 12 + 150 * std::pow(centrality, 1.5f) * (0.5f + 0.5f * unit(rng));
            uint32_t facade = older ? brick : curtainWall ? curtainGlass : facades[rng() % std::size(facades)];
            Object building("Building " + cell, {buildingShape, {{"side", side}, {"height", height}, {"curtainWall", curtainWall ? 1 : 0}}},
                            {facade, glass, door, metal, foundation});
            scene.Add(building.At({x, kPavement, z}));
        }
    }

    scene.AddCamera({-60, 30, 60}, {0, 20, 0});

    return RunApp(argc, argv, scene, {.title = "City"});
}
