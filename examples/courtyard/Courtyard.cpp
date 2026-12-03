#include "Courtyard.h"

#include "core/MaterialBuilders.h"
#include "core/Primitives.h"
#include "objects/Objects.h"

#include <string>

namespace {

// Half the courtyard's width: the buildings' courtyard faces are this far from the center.
constexpr float kHalf = 20;
constexpr float kWingDepth = 8;
// Where the wings' and towers' centers are: the middle of the wings' depth.
constexpr float kRing = kHalf + kWingDepth / 2;

// A shape of the courtyard, from shapes/<name>.slang beside this file (made from shapes/<name>.seal), with values for
// its Params.
ShapeWithParams Part(const char* name, ShapeParams params = {}) {
    return {Shape::Load(ContentPath(std::string("examples/courtyard/shapes/") + name + ".slang")), std::move(params)};
}

// --- The garden: four lawns, each its own Objects ------------------------------------------------
//
// Each lawn and its hedges are modeled in place in the +Z half (the courtyard's coordinates), on the side of X that side
// says (1 or -1), and turned 180 degrees about the center for the opposite lawn in the -Z half. Every part is its
// own compact Object: one spanning the garden would be marched across all of it.

// Where a lawn starts from the center (the cross path is twice this wide) and ends (the border is the rest).
constexpr float kLawnFrom = 2;
constexpr float kLawnTo = kHalf - 2.5f;
constexpr float kLawnCenter = (kLawnFrom + kLawnTo) / 2;

// Adds a part of the garden, modeled in place, as an Object standing at center, the middle of the part, and a copy
// turned 180 degrees about the courtyard's center.
void AddWithOpposite(Scene& scene, const char* name, ShapeWithParams shape, float3 center, MaterialNames materials,
                     ShapeConstants constants = {}) {
    shape.params["origin"] = center;
    Object object(name, std::move(shape), std::move(materials));
    object.constants = std::move(constants);
    scene.Add(object.At(center));
    scene.Add(object.At({-center.x, center.y, -center.z}, 180));
}

// The middles of the pieces of the hedge around a lawn, part 0 to 5 of shapes/hedge.seal: its four sides, then the
// two halves of its curve along the plaza.
std::vector<float3> HedgeCenters(float side) {
    constexpr float height = 1.1f;
    constexpr float thickness = 0.9f;
    constexpr float nearSide = kLawnFrom + thickness;
    constexpr float farSide = kLawnTo - thickness;
    auto middle = [&](float x0, float z0, float x1, float z1) { return float3{side * (x0 + x1) / 2, height / 2, (z0 + z1) / 2}; };
    return {
        middle(kLawnFrom, 6.0f, nearSide, 12.6f),
        middle(farSide, kLawnFrom, kLawnTo, kLawnTo),
        middle(6.0f, kLawnFrom, kLawnTo, nearSide),
        middle(5.4f, farSide, kLawnTo, kLawnTo),
        {side * 3.8f, 0.5f, 6.15f},
        {side * 6.15f, 0.5f, 3.8f},
    };
}

// Two trees per lawn, each its own Object, the east half's four mirrored into the west half, of the two kinds of
// shapes/tree.seal: where each stands, how it leans and turns and how big it is are the Objects' own.
void AddTrees(Scene& scene, MaterialNames materials) {
    struct Spot {
        bool big;
        float x, z, size, lean, yaw;  // lean about Z, then turn about Y, degrees
    };
    const Spot spots[] = {
        {true, 13.5f, 7, 1.35f, 3, 30},
        {false, 7.5f, 13, 0.75f, -7, 115},
        {false, 13.5f, -7, 1, 5, 200},
        {true, 7.5f, -13, 1.15f, -4, 290},
    };
    Object small("Tree", Part("tree"), materials);
    Object big = small;
    big.constants = {{"kind", 1}};
    for (const Spot& spot : spots) {
        // The west copy leans and turns the other way, like a mirror image (the tree itself is not mirrored).
        for (float sx : {1.0f, -1.0f}) {
            Object tree = (spot.big ? big : small).At({sx * spot.x, 0, spot.z});
            tree.local.rotation = AxisAngle({0, 1, 0}, Radians(sx * spot.yaw)) * AxisAngle({0, 0, 1}, Radians(sx * spot.lean));
            tree.local.scale = spot.size;
            scene.Add(tree);
        }
    }
}

// Twenty torches around the courtyard, each lit by a point light at its flame: four on each wing's face, on the piers
// between its arches 10 and 15 m either side of its middle (the gatehouses cover the piers 5 m out), and one each
// side of each gatehouse's doorway, at the same height above its threshold (1.2 m up the steps).
void AddTorches(Scene& scene) {
    constexpr float height = 2.3f;
    Object torch = Objects::WallTorch(scene);
    auto add = [&](float3 mount, float3 normal, float yaw) {
        scene.Add(torch.At(mount, yaw));
        float3 flame = normal * Objects::kWallTorchFlame.z + float3{0, Objects::kWallTorchFlame.y, 0};
        scene.AddPointLight(mount + flame, {4.8f, 2.6f, 0.9f}, 14, Objects::kWallTorchFlameRadius);
    };
    // Each face: the wall's normal, toward the center, and the yaw that turns the torch (made for a wall facing +Z)
    // to it.
    const std::pair<float3, float> faces[] ={{{0, 0, 1}, 0}, {{0, 0, -1}, 180}, {{1, 0, 0}, 90}, {{-1, 0, 0}, -90}};
    for (auto [normal, yaw] : faces) {
        float3 along = {normal.z, 0, -normal.x};
        for (float offset : {-15.0f, -10.0f, 10.0f, 15.0f}) add(normal * -kHalf + along * offset + float3{0, height, 0}, normal, yaw);
    }
    // The gatehouses' fronts stand 4 m out of the north and south faces; their doorways are 3.6 m wide.
    for (auto [normal, yaw] : {faces[0], faces[1]}) {
        for (float x : {-3.0f, 3.0f}) add(normal * -(kHalf - 4) + float3{x, 1.2f + height, 0}, normal, yaw);
    }
}

}  // namespace

Scene BuildCourtyard() {
    Scene scene;
    // Albedo textures from the shared texture library (textures/, see CREDITS.md there). The demo had
    // color only, so roughness values here are picked by eye.
    uint32_t sandstone = scene.AddMaterial(Textured("Sandstone", "WhiteSandstoneBricks03", 2, 0.85f));
    uint32_t roofTiles = scene.AddMaterial(Textured("RoofTiles", "ClayRoofTiles02", 2.5f, 0.75f));
    uint32_t grass = scene.AddMaterial(Textured("Grass", "Grass005", 2, 0.95f));
    uint32_t cobblestone = scene.AddMaterial(Textured("Cobblestone", "CobblestoneFloor01", 2, 0.9f));
    uint32_t marble = scene.AddMaterial(Textured("Marble", "MarbleWhite006", 2, 0.3f));
    uint32_t hedge = scene.AddMaterial(Textured("Hedge", "Hedge001", 1, 0.9f));
    uint32_t foliage = scene.AddMaterial(Textured("Foliage", "Hedge001", 1.5f, 0.9f, 1.25f));
    uint32_t bark = scene.AddMaterial(Textured("Bark", "BarkPine002", 1.5f, 0.9f));
    uint32_t urnStone = scene.AddMaterial(Plain("UrnStone", {0.62f, 0.58f, 0.5f}, 0.8f));
    uint32_t flowers = scene.AddMaterial(Plain("Flowers", {0.8f, 0.2f, 0.35f}, 0.7f));
    // The demo mirrored the sky in these; here they are only dark and glossy.
    uint32_t windowGlass = scene.AddMaterial(Plain("WindowGlass", {0.08f, 0.09f, 0.1f}, 0.2f));
    uint32_t water = scene.AddMaterial(Plain("Water", {0.12f, 0.42f, 0.55f}, 0.15f));

    // Cobblestones everywhere, under raised lawns: the cross path, the plaza and the border are what the lawns leave.
    Object cobblestones("Cobblestones", Primitives::Box({2 * kHalf, 1, 2 * kHalf}), {cobblestone});
    scene.Add(cobblestones.At({0, -0.5f, 0}));
    for (float side : {1.0f, -1.0f}) {
        AddWithOpposite(scene, "Lawn", Part("lawn", {{"side", side}}), {side * kLawnCenter, 0, kLawnCenter}, {{"grass", grass}});
        std::vector<float3> centers = HedgeCenters(side);
        for (uint32_t part = 0; part < centers.size(); ++part)
            AddWithOpposite(scene, "Hedge", Part("hedge", {{"side", side}}), centers[part], {{"hedge", hedge}}, {{"part", part}});
    }
    AddTrees(scene, {{"bark", bark}, {"leaves", foliage}});

    scene.Add(Object("Fountain", Part("fountain"), MaterialNames{{"marble", marble}}));
    // Still water in the basin and the bowl, with a few ripples.
    auto still = [](float radius, float thickness, float height, float ripple, float frequency) {
        return Part("water", {{"radius", radius}, {"thickness", thickness}, {"height", height}, {"ripple", ripple}, {"frequency", frequency}});
    };
    scene.Add(Object("Fountain water", still(2.9f, 0.04f, 0.55f, 0.012f, 9), MaterialNames{{"water", water}}));
    scene.Add(Object("Fountain bowl water", still(1.15f, 0.03f, 2.45f, 0.009f, 12), MaterialNames{{"water", water}}));

    // The wings, each modeled along X with its courtyard face toward -Z, turned to face the center
    // (yaw is counter-clockwise from above: 180 turns -Z to +Z, 90 turns it to -X). The north wing,
    // which faces the camera, has the corridor behind open windows (gallery).
    Object wing("Wing", Part("wing"), MaterialNames{{"stone", sandstone}, {"roof", roofTiles}, {"glass", windowGlass}});
    Object galleryWing = wing;
    galleryWing.constants = {{"gallery", 1}};
    scene.Add(galleryWing.At({0, 0, -kRing}, 180));
    scene.Add(wing.At({0, 0, kRing}, 0));
    scene.Add(wing.At({kRing, 0, 0}, 90));
    scene.Add(wing.At({-kRing, 0, 0}, -90));

    Object gatehouse("Gatehouse", Part("gatehouse"), MaterialNames{{"stone", sandstone}, {"roof", roofTiles}, {"glass", windowGlass},
                                                                   {"urn-stone", urnStone}, {"bush", foliage}, {"flowers", flowers}});
    scene.Add(gatehouse.At({0, 0, -kRing}, 180));
    scene.Add(gatehouse.At({0, 0, kRing}, 0));

    Object tower("Tower", Part("tower"), MaterialNames{{"stone", sandstone}, {"roof", roofTiles}});
    for (float x : {-kRing, kRing}) {
        for (float z : {-kRing, kRing}) scene.Add(tower.At({x, 0, z}));
    }

    AddTorches(scene);

    scene.environment = Environment{};
    scene.environment.sky = "sky.exr";

    // The demo's spawn point on the plaza, at eye height, facing the north gatehouse.
    scene.AddCamera({0, 1.65f, 5.5f}, {0, 1.65f, 4.5f});
    return scene;
}
