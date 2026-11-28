// A dense downtown of box buildings on a 100 m square, in daylight, static, after ref.jpg: tall glass
// curtain-wall towers and concrete towers beside older, lower brick buildings. Windows and doorways are
// cut into every face with thin dark metal frames around them, glass panes and doors set in them. The
// buildings have a tiled foundation, a dark metal cornice, corner pilasters and a string course at each
// floor. A lamp post on each block. Fly around with the right mouse button and WASD. Textures are
// albedo only, from the texture library (tools/omni-slurp).

#include "Engine.h"
#include "core/MaterialBuilders.h"
#include "shapes/Shapes.h"

#include <algorithm>
#include <cmath>
#include <iterator>
#include <random>
#include <string>

namespace {

constexpr float kFloor = 3.5f;          // floor height
constexpr float kGroundFloor = 3.5f;    // the ground floor has doorways, no windows
constexpr float kWindowWidth = 1.4f;
constexpr float kWindowHeight = 1.9f;
constexpr float kWindowPitch = 2.2f;    // along a face, from one window's center to the next
constexpr float kRecess = 0.4f;         // how deep windows and doorways are set into the wall
constexpr float kFrame = 0.06f;         // how wide the metal frames around windows and doors are

// One face of a building, facing +Z, with its base at y = 0. The cuts are the windows and doorway
// openings; the fills are the glass panes (slot 1), the door (slot 2) and the metal frames (slot 3),
// set in them.
struct Face {
    Shape cuts;
    Shape fills;
};

Face BuildingFace(float side, float height) {
    float halfFace = side / 2;
    // The windows are copies centered on the face: an odd number of columns and of rows, the rows
    // from the first floor up and clear of the roof.
    int halfColumns = std::max(0, (int)std::floor(((side - 1) / kWindowPitch - 1) / 2));
    int rows = (int)((height - kGroundFloor - 1) / kFloor);
    int halfRows = std::max(0, (rows - 1) / 2);
    float middleRow = kGroundFloor + kFloor / 2 + halfRows * kFloor;
    float3 count = {(float)halfColumns, (float)halfRows, 0};
    float3 spacing = {kWindowPitch, kFloor, 0};

    Shape windows = Sdf::Box(kWindowWidth, kWindowHeight, 2 * kRecess).Repeat(spacing, count).Move(0, middleRow, halfFace);
    Shape panes = Sdf::Box(kWindowWidth * 0.9f, kWindowHeight * 0.9f, 0.1f)
                      .Repeat(spacing, count)
                      .Move(0, middleRow, halfFace - kRecess + 0.05f)
                      .Slot(1);
    Shape windowFrames = Sdf::Box(kWindowWidth + 2 * kFrame, kWindowHeight + 2 * kFrame, 0.12f)
                             .Subtract(Sdf::Box(kWindowWidth, kWindowHeight, 2 * kRecess))
                             .Repeat(spacing, count)
                             .Move(0, middleRow, halfFace)
                             .Slot(3);

    Shape doorway = Sdf::Box(1.6f, 2.6f, 2 * kRecess).Move(0, 1.3f, halfFace);
    Shape door = Sdf::Box(1.3f, 2.3f, 0.1f).Move(0, 1.15f, halfFace - kRecess + 0.05f).Slot(2);
    Shape doorFrame = Sdf::Box(1.6f + 2 * kFrame, 2.6f + kFrame, 0.12f)
                          .Subtract(Sdf::Box(1.6f, 2.6f, 2 * kRecess))
                          .Move(0, 1.3f + kFrame / 2, halfFace)
                          .Slot(3);
    return {Sdf::Union({windows, doorway}), Sdf::Union({panes, door, windowFrames, doorFrame})};
}

// The mullions of a glass curtain wall on the +Z face: vertical metal bars across the face, at the
// window spacing (slot 3).
Shape Mullions(float side, float height) {
    int halfBars = (int)std::floor((side / 2) / kWindowPitch);
    return Sdf::Box(0.12f, height, 0.3f)
        .Repeat({kWindowPitch, 0, 0}, {(float)halfBars, 0, 0})
        .Move(0, height / 2, side / 2)
        .Slot(3);
}

// A box building of width side and height, its base at y = 0 and centered on x and z. Either it has
// windows and doorways on all four faces, or, as a curtain-wall tower, its glass is the body and only
// the mullions show. Every building has a tiled foundation (slot 4), and a dark metal cornice, corner
// pilasters and a string course between the floors (slot 3).
Shape Building(float side, float height, bool curtainWall) {
    std::vector<Shape> cuts;
    std::vector<Shape> fills;
    for (float turn : {0.0f, 90.0f, 180.0f, 270.0f}) {
        if (curtainWall) {
            fills.push_back(Mullions(side, height).RotateY(turn));
            continue;
        }
        Face face = BuildingFace(side, height);
        cuts.push_back(face.cuts.RotateY(turn));
        fills.push_back(face.fills.RotateY(turn));
    }
    Shape body = Sdf::Box(side, height, side).Move(0, height / 2, 0);
    if (!curtainWall) body = body.Subtract(Sdf::Union(cuts));

    int rows = (int)((height - kGroundFloor - 1) / kFloor);
    int halfBands = std::max(0, rows / 2);
    Shape stringCourses = Sdf::Box(side + 0.3f, 0.25f, side + 0.3f)
                              .Repeat({0, kFloor, 0}, {0, (float)halfBands, 0})
                              .Move(0, kGroundFloor + halfBands * kFloor, 0)
                              .Slot(3);
    float corner = side / 2;
    Shape trim = Sdf::Union({
        Sdf::Box(side + 0.6f, 1.2f, side + 0.6f).Move(0, 0.6f, 0).Slot(4),
        Sdf::Box(side + 0.8f, 1.0f, side + 0.8f).Move(0, height - 0.5f, 0).Slot(3),
        Sdf::Box(0.6f, height, 0.6f).Move(corner, height / 2, corner).Slot(3),
        Sdf::Box(0.6f, height, 0.6f).Move(-corner, height / 2, corner).Slot(3),
        Sdf::Box(0.6f, height, 0.6f).Move(corner, height / 2, -corner).Slot(3),
        Sdf::Box(0.6f, height, 0.6f).Move(-corner, height / 2, -corner).Slot(3),
        stringCourses,
    });
    return body.Union(Sdf::Union(fills)).Union(trim);
}

}  // namespace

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
    Object street("Street", Sdf::Box(kSize, 1, kSize), {asphalt});
    street.colliders = {Collider::Box({kSize, 1, kSize})};
    scene.Add(street.At({0, -0.5f, 0}));

    // One lamp post, placed at a corner of every block.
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
            Object sidewalk("Sidewalk " + cell, Sdf::Box(kBlock, kPavement, kBlock), {pavement});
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
            Object building("Building " + cell, Building(side, height, curtainWall), {facade, glass, door, metal, foundation});
            scene.Add(building.At({x, kPavement, z}));
        }
    }

    scene.AddCamera({-60, 30, 60}, {0, 20, 0});

    return RunApp(argc, argv, scene, {.title = "City"});
}
