#include "Wall.h"

#include "core/MaterialBuilders.h"
#include "core/Primitives.h"
#include "objects/Objects.h"

#include <cstdint>
#include <string>

namespace {

constexpr int kTowers = 6;
constexpr float kTowerSpacing = 40;
constexpr float kRoof = 24;
// The parapets' faces toward the walkway; the outer one's back.
constexpr float kOuterFace = -kWalkwayHalfWidth;
constexpr float kInnerFace = kWalkwayHalfWidth;

// Where tower i stands along X, west (-X) to east.
float TowerX(int i) { return (i - (kTowers - 1) * 0.5f) * kTowerSpacing; }

// A shape of the wall, from shapes/<name>.slang beside this file, with values for its Params.
ShapeWithParams Part(const char* name, ShapeParams params = {}) {
    return {Shape::Load(ContentPath(std::string("examples/wall2/shapes/") + name + ".slang")), std::move(params)};
}

// The same clutter on every run: a linear congruential generator.
struct Random {
    uint32_t state;
    float Next() {  // in [0, 1)
        state = state * 1664525u + 1013904223u;
        return (state >> 8) * (1.0f / 16777216);
    }
    float Range(float lo, float hi) { return lo + (hi - lo) * Next(); }
};

// The library Objects the walkway is furnished with, each built once (a builder adds its materials each call).
struct Props {
    Object torch, sentry, rack, blueRack, redBanner, blueBanner, barrel, darkBarrel, crate, darkCrate;
};

// A torch mounted on a wall facing normal (horizontal), turned there by yaw, and the point light at its flame.
void AddTorch(Scene& scene, const Props& props, float3 mount, float3 normal, float yaw) {
    scene.Add(props.torch.At(mount, yaw));
    float3 flame = normal * Objects::kWallTorchFlame.z + float3{0, Objects::kWallTorchFlame.y, 0};
    scene.AddPointLight(mount + flame, {4.8f, 2.6f, 0.9f}, 10, Objects::kWallTorchFlameRadius);
}

// One stretch of the walkway's furnishing, centered on x: torches on the outer parapet in front of four merlons and
// sentries between them; against the inner parapet two banners and eight spots 3.5 m apart, each with a rack, a row of
// barrels, crates (some stacked), a barrel by a crate, or left empty for the column to pass.
void FurnishStretch(Scene& scene, const Props& props, float x, Random& random) {
    constexpr float y = kWalkwayHeight;
    for (float dx : {-10.0f, -4.0f, 4.0f, 10.0f}) AddTorch(scene, props, {x + dx, y + 0.9f, kOuterFace}, {0, 0, 1}, 0);
    // The sentries face out over the crenels, -Z (the knight faces +Z).
    for (float dx : {-7.0f, 7.0f}) scene.Add(props.sentry.At({x + dx, y, kOuterFace + 0.45f}, 180));
    // The banners' cloths face the walkway, -Z.
    scene.Add(props.redBanner.At({x - 7, y, kInnerFace - 0.15f}, 180));
    scene.Add(props.blueBanner.At({x + 7, y, kInnerFace - 0.15f}, 180));

    for (int spot = 0; spot < 8; ++spot) {
        float sx = x + (spot - 3.5f) * 3.5f;
        // Leave the spots by the banners narrow: nothing wider than a barrel or a crate there.
        bool byBanner = spot == 1 || spot == 2 || spot == 5 || spot == 6;
        float roll = random.Next();
        int kind = roll < 0.12f ? 0 : roll < 0.35f && !byBanner ? 1 : roll < 0.6f ? 2 : roll < 0.85f ? 3 : 4;
        auto barrel = [&](float bx) {
            const Object& b = random.Next() < 0.5f ? props.barrel : props.darkBarrel;
            scene.Add(b.At({bx, y, kInnerFace - 0.42f}, random.Range(0, 360)));
        };
        auto crate = [&](float cx, float level) {
            const Object& c = random.Next() < 0.5f ? props.crate : props.darkCrate;
            scene.Add(c.At({cx, y + 0.35f + 0.7f * level, kInnerFace - 0.45f}, random.Range(-12, 12)));
        };
        if (kind == 1) {
            // Racks face the walkway: their front is +Z, so turned 180.
            scene.Add((random.Next() < 0.5f ? props.rack : props.blueRack).At({sx, y, kInnerFace - 0.3f}, 180));
        } else if (kind == 2) {
            barrel(sx - 0.42f);
            barrel(sx + 0.42f);
            if (!byBanner && random.Next() < 0.5f) barrel(sx + (random.Next() < 0.5f ? -1.26f : 1.26f));
        } else if (kind == 3) {
            crate(sx - 0.38f, 0);
            crate(sx + 0.38f, 0);
            if (random.Next() < 0.6f) crate(sx + random.Range(-0.15f, 0.15f), 1);
        } else if (kind == 4) {
            barrel(sx - 0.45f);
            crate(sx + 0.4f, 0);
        }
    }
}

// The stone around the passage of tower at x, as boxes to collide with: below the walkway, either side of the passage,
// above it, and the chamber's end wall at a blind end (wall: -1 west, 1 east, 0 none).
std::vector<Collider> TowerColliders(int wall) {
    std::vector<Collider> colliders = {
        Collider::Box({12, 15, 14}, {0, 7.5f, 0}),
        Collider::Box({12, 9, 4}, {0, 19.5f, -5}),
        Collider::Box({12, 9, 4}, {0, 19.5f, 5}),
        Collider::Box({12, 3.5f, 6}, {0, 22.25f, 0}),
    };
    if (wall != 0) colliders.push_back(Collider::Box({2, 5.5f, 6}, {wall * 5.0f, 17.75f, 0}));
    return colliders;
}

}  // namespace

Scene BuildWall() {
    Scene scene;
    // Albedo textures from the courtyard example's folder (CMakeLists.txt: add_example(wall2 courtyard)).
    uint32_t stone = scene.AddMaterial(Tinted("WallStone", {0.78f, 0.76f, 0.72f}, "WhiteSandstoneBricks03", 2, 0.85f));
    uint32_t paving = scene.AddMaterial(Textured("Paving", "CobblestoneFloor01", 2, 0.9f, 0.85f));
    uint32_t grass = scene.AddMaterial(Textured("Grass", "Grass005", 2, 0.95f));

    // The sun visibility bake spans every static Object, so the field is no larger than the views need: a wider one
    // coarsens the bake's voxels over the whole wall.
    Object ground("Ground", Primitives::Box({260, 1, 160}), {grass});
    ground.colliders = {Collider::Box({260, 1, 160})};
    scene.Add(ground.At({0, -0.5f, 0}));

    // The stretches of wall between the towers, each its own Object.
    Object stretch("Wall", Part("wall_segment"), MaterialNames{{"stone", stone}, {"paving", paving}});
    stretch.colliders = {
        Collider::Box({28.4f, 15, 8}, {0, 7.5f, 0}),
        Collider::Box({28.4f, 2.7f, 1}, {0, 16.25f, -3.5f}),
        Collider::Box({28.4f, 1.2f, 1}, {0, 15.5f, 3.5f}),
    };
    for (int i = 0; i + 1 < kTowers; ++i) scene.Add(stretch.At({(TowerX(i) + TowerX(i + 1)) / 2, 0, 0}));

    // The towers: passages through the middle ones; at the ends, chambers 10 m deep open toward the wall.
    for (int i = 0; i < kTowers; ++i) {
        bool west = i == 0, east = i == kTowers - 1;
        float from = west ? -4.0f : -6.5f;
        float to = east ? 4.0f : 6.5f;
        Object tower("Tower", Part("tower", {{"tunnel_from", from}, {"tunnel_to", to}}), MaterialNames{{"stone", stone}, {"paving", paving}});
        tower.colliders = TowerColliders(west ? -1 : east ? 1 : 0);
        scene.Add(tower.At({TowerX(i), 0, 0}));
    }

    Props props = {
        .torch = Objects::WallTorch(scene),
        .sentry = Objects::Knight(scene),
        .rack = Objects::WeaponRack(scene),
        .blueRack = Objects::WeaponRack(scene, {0.12f, 0.2f, 0.45f}),
        .redBanner = Objects::Banner(scene),
        .blueBanner = Objects::Banner(scene, {0.08f, 0.14f, 0.42f}, {0.85f, 0.83f, 0.78f}),
        .barrel = Objects::Barrel(scene),
        .darkBarrel = Objects::Barrel(scene, 0.6f),
        .crate = Objects::Crate(scene),
        .darkCrate = Objects::Crate(scene, 0.7f, 0.65f),
    };
    Random random{7};
    for (int i = 0; i + 1 < kTowers; ++i) FurnishStretch(scene, props, (TowerX(i) + TowerX(i + 1)) / 2, random);

    for (int i = 0; i < kTowers; ++i) {
        float x = TowerX(i);
        // Four torches on the passage's (or chamber's) side walls, 3 m either side of the tower's middle (a torch is
        // made for a wall facing +Z: turned 180 for the wall facing -Z).
        for (float dx : {-3.0f, 3.0f}) {
            AddTorch(scene, props, {x + dx, kWalkwayHeight + 1.9f, -kWalkwayHalfWidth}, {0, 0, 1}, 0);
            AddTorch(scene, props, {x + dx, kWalkwayHeight + 1.9f, kWalkwayHalfWidth}, {0, 0, -1}, 180);
        }
        // On the roof: two sentries looking out over the outer parapet, one over the inner, and a red banner.
        for (float dx : {-2.5f, 2.5f}) scene.Add(props.sentry.At({x + dx, kRoof, -6.0f}, 180));
        scene.Add(props.sentry.At({x, kRoof, 6.0f}));
        scene.Add(props.redBanner.At({x, kRoof, 0}, 180));
    }

    scene.environment = Environment{};
    scene.environment.sky = "sky.exr";

    // On the walkway east of the column's start, looking west at it coming; then from the field outside, and from a
    // tower's roof.
    scene.AddCamera({-24, kWalkwayHeight + 1.7f, 2.2f}, {-40, kWalkwayHeight + 1.2f, 0});
    scene.AddCamera({-30, 5, -60}, {10, 14, 0});
    scene.AddCamera({-20, kRoof + 1.7f, 5}, {10, kWalkwayHeight, 0});
    return scene;
}
