// Kinematic Objects: 33 balls dropped into a bowl, a half sphere hollowed out of a block sunk level with the floor,
// where they roll around and knock into each other. Jolt simulates them: each is kinematic with a ball collider, and
// the bowl's inside is a ring of boxes. Jump into the bowl and let the balls run into you; its sides are too steep to
// climb, so F3 flies out. R drops the balls again; F1 to F3 choose how to move.

#include "Engine.h"

#include <algorithm>
#include <cmath>
#include <vector>

namespace {

// The bowl: a half sphere kRadius across, its center level with the floor, in a block kMargin bigger all around.
constexpr float kRadius = 4.0f;
constexpr float kMargin = 0.5f;
constexpr float kHalf = kRadius + kMargin;  // half the block's width
constexpr float kFloorSize = 30.0f;

constexpr float kBallRadius = 0.3f;

// The bowl as flat boxes: rings of them tangent to the inside, from the bottom up to the rim, about 0.8 m wide with
// their top faces on the inside; and strips 0.1 m deep over the block's top where the hollow is not.
std::vector<Collider> BowlColliders() {
    std::vector<Collider> colliders;
    const float thick = 0.2f;
    const int rings = 12;
    const float step = 0.5f * kPi / rings;
    for (int ring = 0; ring < rings; ++ring) {
        float tilt = (ring + 0.5f) * step;  // from straight down
        float around = 2 * kPi * kRadius * std::sin(tilt + step * 0.5f);
        int count = std::max(6, (int)std::ceil(around / 0.8f));
        for (int i = 0; i < count; ++i) {
            // Tilted up the bowl's side about Z, then turned about Y to its place in the ring.
            quat rotation = AxisAngle({0, 1, 0}, 2 * kPi * i / count) * AxisAngle({0, 0, 1}, tilt);
            float3 center = Rotate(rotation, {0, -(kRadius + thick * 0.5f), 0});
            colliders.push_back(Collider::Box({kRadius * step + 0.05f, thick, around / count + 0.05f}, center, rotation));
        }
    }
    const float row = 0.1f;
    for (float z0 = -kHalf; z0 < kHalf - 1e-3f; z0 += row) {
        float z1 = z0 + row;
        float nearest = z0 <= 0 && z1 >= 0 ? 0 : std::min(std::abs(z0), std::abs(z1));
        float z = (z0 + z1) * 0.5f;
        if (nearest >= kRadius) {
            colliders.push_back(Collider::Box({2 * kHalf, thick, row}, {0, -thick * 0.5f, z}));
            continue;
        }
        // Outside the hollow all along the row: past where its nearest edge meets the circle.
        float inner = std::sqrt(kRadius * kRadius - nearest * nearest);
        if (inner >= kHalf) continue;
        for (float side : {-1.0f, 1.0f})
            colliders.push_back(Collider::Box({kHalf - inner, thick, row}, {side * (kHalf + inner) * 0.5f, -thick * 0.5f, z}));
    }
    return colliders;
}

// Where ball i starts: on a spiral over the bowl, at four heights.
float3 DropPosition(size_t i) {
    float angle = 2.4f * (float)i;
    float out = 0.5f * std::sqrt((float)i + 0.5f);
    return float3{std::cos(angle), 0, std::sin(angle)} * out + float3{0, 1.0f + 0.8f * (float)(i % 4), 0};
}

// Each ball's material: every color texture at hand, from the gallery, hall, materials, courtyard and city examples
// (see CMakeLists.txt) and the object library.
std::vector<uint32_t> BallMaterials(Scene& scene) {
    struct Texture {
        const char* stem;
        bool pbr;  // with _ORM and _Normal maps
    };
    const Texture textures[] = {
        {"Checker", false}, {"Concrete", false}, {"BeamWood", false}, {"FloorTiles", false}, {"Marble", false},
        {"MetalPlates", false}, {"Plaster", false}, {"Bark", true}, {"Brick", true}, {"MossRock", true},
        {"Parquet", true}, {"RustyMetal", true}, {"BarkPine002", false}, {"ClayRoofTiles02", false},
        {"CobblestoneFloor01", false}, {"Grass005", false}, {"Hedge001", false}, {"MarbleWhite006", false},
        {"WhiteSandstoneBricks03", false}, {"Asphalt02", false}, {"BricksTerracotta003", false}, {"Concrete016", false},
        {"ConcreteBlocks004", false}, {"ConcreteTileFacade", false}, {"ExteriorWallCladding03", false},
        {"WhiteStuccoWall01", false}, {"crate/CrateWood", false}, {"chair/DarkWood", false},
        {"dining_table/TableWood", false}, {"knight/Cloth", false}, {"knight/Leather", false}, {"knight/Steel", false},
        {"wall_with_doorway/Brick", false},
    };
    std::vector<uint32_t> materials;
    for (const Texture& texture : textures)
        materials.push_back(scene.AddMaterial(texture.pbr ? Pbr(texture.stem, texture.stem, 0.5f) : Textured(texture.stem, texture.stem, 0.5f, 0.6f)));
    return materials;
}

}  // namespace

int main(int argc, char** argv) {
    Scene scene;
    uint32_t concrete = scene.AddMaterial(Textured("Concrete", "Concrete", 2, 0.85f));
    uint32_t glaze = scene.AddMaterial(Plain("Glaze", {0.75f, 0.8f, 0.85f}, 0.35f));

    // The floor around the bowl's block: four slabs, top at y = 0, leaving the block's square open.
    float side = (kFloorSize - 2 * kHalf) * 0.5f;
    float offset = kHalf + side * 0.5f;
    for (float sign : {-1.0f, 1.0f}) {
        Object northSouth("Floor", Primitives::Box({kFloorSize, 1, side}), {concrete});
        northSouth.colliders = {Collider::Box({kFloorSize, 1, side})};
        scene.Add(northSouth.At({0, -0.5f, sign * offset}));
        Object eastWest("Floor", Primitives::Box({side, 1, 2 * kHalf}), {concrete});
        eastWest.colliders = {Collider::Box({side, 1, 2 * kHalf})};
        scene.Add(eastWest.At({sign * offset, -0.5f, 0}));
    }

    ShapeParams bowlParams = {{"radius", kRadius}, {"margin", kMargin}};
    Object bowl("Bowl", {Shape::Load(ContentPath("examples/kinematic/shapes/basin.slang")), bowlParams}, {glaze});
    bowl.colliders = BowlColliders();
    scene.Add(bowl);

    // The balls: dynamic, as they move, and kinematic, so Jolt moves them.
    std::vector<uint32_t> materials = BallMaterials(scene);
    std::vector<uint32_t> ballObjects;
    for (size_t i = 0; i < materials.size(); ++i) {
        Object ball("Ball", Primitives::Sphere(kBallRadius), {materials[i]});
        ball.dynamic = true;
        ball.kinematic = true;
        ball.colliders = {Collider::Sphere(kBallRadius)};
        ballObjects.push_back(scene.Add(ball.At(DropPosition(i))));
    }

    scene.AddCamera({0, 2.5f, 9}, {0, -1.5f, 0});

    PlayerController player(scene.Add(PlayerAvatar(scene)), Collider::Capsule(0.3f, 1.8f));
    return RunApp(argc, argv, scene, {.title = "Kinematic"}, [&](Frame& frame) {
        player.Update(frame);
        // Moved by update, a kinematic Object's body is put there, at rest.
        if (frame.KeyPressed(ScanCode::R))
            for (size_t i = 0; i < ballObjects.size(); ++i) frame.scene.objects[ballObjects[i]].local.position = DropPosition(i);
    });
}
