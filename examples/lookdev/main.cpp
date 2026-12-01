// A look-development scene: everything the renderer draws, side by side, to judge by eye whether it looks right.
// Around a black mirror pool in the middle stand five areas:
// - north: the material chart, spheres on steps, one row per material and one column per roughness from 0 (mirror) to 1;
// - east: the glass gallery, clear, tinted, frosted, half-transparent and stained glass before a checkered wall;
// - west: the mirror hall, two mirrors facing each other with rigged knights between them, tilted mirrors and a
//   Newton's cradle;
// - south: every texture of the examples on a sphere and a cube, and the object library's props;
// - all around: a ring of the gallery's stations and two rings of some 260 primitives of random sizes and materials.
// Kinematic Objects move everywhere: balls orbit the pool, mirror panels turn, a glass lift rises east of the chart (ride
// it), sliding glass doors open the mirror hall, the car turns on its turntable and shapes float over the ring.
// 1 to 7 jump to a view of each area, Tab orbits the whole scene; F1 to F3 choose how to move.

#include "Engine.h"

#include <cmath>
#include <cstdio>
#include <format>
#include <functional>
#include <iterator>
#include <random>
#include <string>

namespace {

constexpr float kFloorSize = 92.0f;
constexpr float kPoolSize = 14.0f;

// Digit keys on the main row, by scan code.
constexpr uint32_t kDigit1 = 0x02;

struct Random {
    std::mt19937 engine{1234};
    float operator()(float low, float high) { return std::uniform_real_distribution<float>(low, high)(engine); }
    int Int(int low, int high) { return std::uniform_int_distribution<int>(low, high)(engine); }
};

// A camera at position looking at target, as Scene::AddCamera makes it.
Camera View(float3 position, float3 target) {
    Camera camera;
    camera.position = position;
    float3 forward = Normalize(target - position);
    camera.yaw = std::atan2(-forward.x, -forward.z);
    camera.pitch = std::asin(forward.y);
    return camera;
}

float Smoothstep(float x) {
    x = std::fmin(std::fmax(x, 0.0f), 1.0f);
    return x * x * (3 - 2 * x);
}

// An Object that update moves: its transform at a time, and so dynamic. Its colliders, if any, follow it.
struct Mover {
    uint32_t object;
    std::function<Transform(float)> at;
};

Object Moving(Object object) {
    object.dynamic = true;
    return object;
}

// A primitive of random kind and size, with how far its origin sits above its lowest point and how far it reaches
// from its origin at most.
struct Primitive {
    const char* name;
    ShapeWithParams shape;
    float lift;
    float reach;
};

Primitive RandomPrimitive(Random& random) {
    float s = random(0.25f, 0.75f);  // about half its size
    switch (random.Int(0, 13)) {
    case 0: return {"Sphere", Primitives::Sphere(s), s, s};
    case 1: {
        float3 size = {random(0.4f, 1.6f) * s, random(0.4f, 2.4f) * s, random(0.4f, 1.6f) * s};
        return {"Box", Primitives::Box(size, random(0.0f, 0.3f) * s), size.y * 0.5f, Length(size) * 0.5f};
    }
    case 2: {
        float height = random(1.5f, 3.5f) * s;
        return {"Capsule", Primitives::Capsule(s * random(0.25f, 0.5f), height), height * 0.5f, height * 0.5f};
    }
    case 3: {
        float height = random(0.4f, 2.5f) * s;
        float radius = s * random(0.4f, 0.9f);
        return {"Cylinder", Primitives::Cylinder(radius, height, random(0.0f, 0.1f) * s), height * 0.5f, std::hypot(radius, height * 0.5f)};
    }
    case 4: {
        float minor = s * random(0.12f, 0.35f);
        return {"Torus", Primitives::Torus(s, minor), minor, s + minor};
    }
    case 5: {
        float height = random(1.2f, 3.0f) * s;
        return {"Cone", Primitives::Cone(height, s, random(0.0f, 0.5f) * s), height * 0.5f, std::hypot(s, height * 0.5f)};
    }
    case 6: {
        float3 radii = {s * random(0.5f, 1.3f), s * random(0.5f, 1.8f), s * random(0.5f, 1.3f)};
        return {"Ellipsoid", Primitives::Ellipsoid(radii), radii.y, MaxComponent(radii)};
    }
    case 7: {
        float minor = s * random(0.1f, 0.25f);
        return {"Capped torus", Primitives::CappedTorus(s, minor, random(60.0f, 300.0f)), minor, s + minor};
    }
    case 8: {
        float3 size = float3{random(1.0f, 2.0f), random(1.0f, 2.5f), random(1.0f, 2.0f)} * s;
        return {"Box frame", Primitives::BoxFrame(size, s * random(0.06f, 0.15f)), size.y * 0.5f, Length(size) * 0.5f};
    }
    case 9: {
        float height = random(0.4f, 2.5f) * s;
        return {"Hex prism", Primitives::HexPrism(s * 0.8f, height), height * 0.5f, std::hypot(s, height * 0.5f)};
    }
    case 10: {
        float bottom = s * random(0.4f, 0.7f);
        float top = s * random(0.1f, 0.4f);
        float height = s * random(0.8f, 2.0f);
        return {"Round cone", Primitives::RoundCone(bottom, top, height), (height + bottom + top) * 0.5f, height + bottom};
    }
    case 11: return {"Octahedron", Primitives::Octahedron(s * 1.2f), s * 1.2f, s * 1.2f};
    case 12: {
        float height = random(1.0f, 2.5f) * s;
        return {"Pyramid", Primitives::Pyramid(2 * s, height), height * 0.5f, std::hypot(s * 1.42f, height * 0.5f)};
    }
    default: {
        // A torus standing on its edge is left to the caller to turn; here it lies flat, thin.
        float minor = s * 0.08f;
        return {"Ring", Primitives::Torus(s * 1.2f, minor), minor, s * 1.2f + minor};
    }
    }
}

}  // namespace

int main(int argc, char** argv) {
    Scene scene;
    Random random;
    std::vector<Mover> movers;
    auto addMoving = [&](const Object& object, std::function<Transform(float)> at) {
        Object placed = Moving(object);
        placed.local = at(0);
        uint32_t index = scene.Add(placed);
        movers.push_back({index, std::move(at)});
        return index;
    };

    // --- Materials ------------------------------------------------------------------------------------------------

    uint32_t tiles = scene.AddMaterial(Textured("Floor tiles", "FloorTiles", 2.0f, 0.4f));
    uint32_t plinth = scene.AddMaterial(Plain("Plinth", {0.08f, 0.08f, 0.09f}, 0.7f));
    uint32_t rim = scene.AddMaterial(Pbr("Rim marble", "Marble", 1.5f));
    uint32_t checker = scene.AddMaterial(Textured("Checker", "Checker", 1.0f, 0.6f));
    uint32_t matteRed = scene.AddMaterial(Plain("Matte red", {0.7f, 0.04f, 0.03f}, 0.8f));
    uint32_t matteGreen = scene.AddMaterial(Plain("Matte green", {0.05f, 0.55f, 0.08f}, 0.8f));
    uint32_t matteBlue = scene.AddMaterial(Plain("Matte blue", {0.04f, 0.1f, 0.7f}, 0.8f));

    // The chart: a row per material, a column per roughness. Column 0 is a mirror, which reflects the scene.
    const float roughnesses[] = {0.0f, 0.05f, 0.15f, 0.3f, 0.5f, 0.75f, 1.0f};
    struct ChartRow {
        const char* name;
        float3 color;
        float metallic;
    };
    const ChartRow chartRows[] = {
        {"Gold", {1.0f, 0.78f, 0.34f}, 1},          {"Copper", {0.95f, 0.64f, 0.54f}, 1},
        {"Silver", {0.97f, 0.96f, 0.91f}, 1},       {"Iron", {0.56f, 0.57f, 0.58f}, 1},
        {"Red plastic", {0.7f, 0.05f, 0.04f}, 0},   {"White plastic", {0.85f, 0.85f, 0.85f}, 0},
        {"Black plastic", {0.02f, 0.02f, 0.022f}, 0}, {"Blue paint", {0.05f, 0.2f, 0.7f}, 0},
    };
    const int chartColumns = (int)std::size(roughnesses);
    const int chartRowCount = (int)std::size(chartRows);
    std::vector<std::vector<uint32_t>> chart(chartRowCount);
    for (int row = 0; row < chartRowCount; ++row)
        for (float roughness : roughnesses)
            chart[row].push_back(scene.AddMaterial(Plain(std::format("{} {:.2f}", chartRows[row].name, roughness).c_str(),
                                                         chartRows[row].color, roughness, chartRows[row].metallic)));
    uint32_t goldMirror = chart[0][0];
    uint32_t copperMirror = chart[1][0];
    uint32_t silverMirror = chart[2][0];
    uint32_t blackMirror = chart[6][0];
    uint32_t whiteGloss = chart[5][0];
    uint32_t redGloss = chart[4][0];

    // Glass: clear; tinted by thickness, from dark at 5 cm to faint at 3 m; jellies; frosted; partly transparent;
    // stained (its base color tints what passes).
    uint32_t clearGlass = scene.AddMaterial(Glass("Clear glass"));
    std::vector<uint32_t> tintedGlass;
    for (float distance : {0.05f, 0.15f, 0.4f, 1.0f, 3.0f})
        tintedGlass.push_back(scene.AddMaterial(Glass(std::format("Blue glass {} m", distance).c_str(), {0.25f, 0.55f, 1.0f}, distance)));
    const uint32_t jellies[] = {
        scene.AddMaterial(Glass("Red jelly", {1.0f, 0.25f, 0.2f}, 0.3f)),
        scene.AddMaterial(Glass("Green jelly", {0.3f, 1.0f, 0.35f}, 0.3f)),
        scene.AddMaterial(Glass("Amber", {1.0f, 0.6f, 0.15f}, 0.5f)),
    };
    std::vector<uint32_t> frosted;
    for (float roughness : {0.08f, 0.2f, 0.4f, 0.7f})
        frosted.push_back(scene.AddMaterial(Glass(std::format("Frosted glass {}", roughness).c_str(), {1, 1, 1}, 0, roughness)));
    std::vector<uint32_t> partial;
    for (float transmission : {0.25f, 0.5f, 0.75f}) {
        Material m = Plain(std::format("Milky {}", transmission).c_str(), {0.9f, 0.92f, 0.95f}, 0.05f);
        m.transmission = transmission;
        partial.push_back(scene.AddMaterial(m));
    }
    std::vector<uint32_t> stained;
    for (float3 color : {float3{1.0f, 0.15f, 0.1f}, float3{1.0f, 0.85f, 0.1f}, float3{0.1f, 0.3f, 1.0f}, float3{0.15f, 0.9f, 0.25f},
                         float3{0.6f, 0.15f, 0.9f}}) {
        Material m = Glass("Stained glass");
        m.baseColor = color;
        stained.push_back(scene.AddMaterial(m));
    }

    // Glowing: lit only by themselves. They light nothing else, so a point light stands by most of them.
    const uint32_t neon[] = {
        scene.AddMaterial(Glowing("Red neon", {8.0f, 0.5f, 0.3f})),     scene.AddMaterial(Glowing("Cyan neon", {0.3f, 4.0f, 6.0f})),
        scene.AddMaterial(Glowing("Magenta neon", {6.0f, 0.4f, 5.0f})), scene.AddMaterial(Glowing("Green neon", {0.5f, 6.0f, 0.8f})),
        scene.AddMaterial(Glowing("Warm white", {5.0f, 4.2f, 3.2f})),   scene.AddMaterial(Glowing("Amber neon", {6.0f, 2.6f, 0.3f})),
    };

    // Every texture of the examples this one takes its textures from (see CMakeLists.txt) and a few of the library's.
    struct TextureSet {
        const char* stem;
        bool pbr;  // with _ORM and _Normal maps
        float scale;
    };
    const TextureSet textureSets[] = {
        {"Bark", true, 1.0f}, {"Brick", true, 1.2f}, {"Marble", true, 1.5f}, {"MossRock", true, 1.0f}, {"Parquet", true, 2.0f},
        {"RustyMetal", true, 0.6f}, {"BeamWood", false, 1.0f}, {"Concrete", false, 1.0f}, {"FloorTiles", false, 1.0f},
        {"MetalPlates", false, 1.0f}, {"Plaster", false, 1.0f}, {"BarkPine002", false, 1.0f}, {"ClayRoofTiles02", false, 1.0f},
        {"CobblestoneFloor01", false, 1.0f}, {"Grass005", false, 1.0f}, {"Hedge001", false, 1.0f}, {"MarbleWhite006", false, 1.0f},
        {"WhiteSandstoneBricks03", false, 1.0f}, {"Asphalt02", false, 1.0f}, {"BricksTerracotta003", false, 1.0f},
        {"Concrete016", false, 1.0f}, {"ConcreteBlocks004", false, 1.0f}, {"ConcreteTileFacade", false, 1.0f},
        {"ExteriorWallCladding03", false, 1.0f}, {"WhiteStuccoWall01", false, 1.0f}, {"Checker", false, 0.5f},
        {"crate/CrateWood", false, 1.0f}, {"chair/DarkWood", false, 1.0f}, {"knight/Steel", false, 1.0f},
    };
    std::vector<uint32_t> textured;
    for (const TextureSet& set : textureSets)
        textured.push_back(scene.AddMaterial(set.pbr ? Pbr(set.stem, set.stem, set.scale) : Textured(set.stem, set.stem, set.scale, 0.55f)));

    // The ring's shapes pick from all of the above but the floor's.
    std::vector<uint32_t> palette;
    for (const auto& row : chart) palette.insert(palette.end(), row.begin(), row.end());
    palette.push_back(clearGlass);
    palette.insert(palette.end(), tintedGlass.begin(), tintedGlass.end());
    palette.insert(palette.end(), std::begin(jellies), std::end(jellies));
    palette.insert(palette.end(), frosted.begin(), frosted.end());
    palette.insert(palette.end(), partial.begin(), partial.end());
    palette.insert(palette.end(), stained.begin(), stained.end());
    palette.insert(palette.end(), std::begin(neon), std::end(neon));
    palette.insert(palette.end(), textured.begin(), textured.end());
    auto pick = [&] { return palette[random.Int(0, (int)palette.size() - 1)]; };

    // --- Floor and pool --------------------------------------------------------------------------------------------

    // The floor's top is at y = 0. The pool, a black mirror, sits just over it, in a marble rim.
    Object floor("Floor", Primitives::Box({kFloorSize, 1, kFloorSize}), {tiles});
    floor.colliders = {Collider::Box({kFloorSize, 1, kFloorSize})};
    scene.Add(floor.At({0, -0.5f, 0}));

    Object pool("Pool", Primitives::Box({kPoolSize, 0.06f, kPoolSize}), {blackMirror});
    scene.Add(pool.At({0, 0, 0}));
    const float rimWidth = 0.5f;
    Object rimSide("Rim", Primitives::Box({kPoolSize + 2 * rimWidth, 0.3f, rimWidth}, 0.04f), {rim});
    rimSide.colliders = {Collider::Box({kPoolSize + 2 * rimWidth, 0.3f, rimWidth})};
    for (float side : {-1.0f, 1.0f}) {
        float offset = side * (kPoolSize + rimWidth) * 0.5f;
        scene.Add(rimSide.At({0, 0.15f, offset}));
        scene.Add(rimSide.At({offset, 0.15f, 0}, 90));
    }

    // The centerpiece: a chrome ball on a marble column, in a gyroscope of a gold and a copper ring, under a glowing
    // halo.
    Object pedestal("Centerpiece column", Primitives::Cylinder(0.6f, 1.0f, 0.05f), {rim});
    pedestal.colliders = {Collider::Box({1.2f, 1.0f, 1.2f})};
    scene.Add(pedestal.At({0, 0.5f, 0}));
    scene.Add(Object("Chrome ball", Primitives::Sphere(0.7f), {silverMirror}).At({0, 1.7f, 0}));
    const float3 hub = {0, 1.7f, 0};
    addMoving(Object("Gold ring", Primitives::Torus(1.2f, 0.08f), {goldMirror}), [hub](float t) {
        return Transform{hub, AxisAngle({0, 1, 0}, 0.7f * t) * AxisAngle({1, 0, 0}, Radians(90)), 1.0f};
    });
    addMoving(Object("Copper ring", Primitives::Torus(1.0f, 0.07f), {copperMirror}), [hub](float t) {
        return Transform{hub, AxisAngle({1, 0, 0}, -0.9f * t) * AxisAngle({0, 0, 1}, Radians(90)), 1.0f};
    });
    addMoving(Object("Halo", Primitives::Torus(1.6f, 0.06f), {neon[1]}), [](float t) {
        return Transform{{0, 4.2f + 0.2f * std::sin(t), 0}, AxisAngle({1, 0, 0}, 0.15f * std::sin(0.5f * t)), 1.0f};
    });
    scene.AddPointLight({0, 4.2f, 0}, {0.6f, 1.6f, 2.2f}, 9, 0.1f);

    // Sixteen balls of every kind orbiting the pool, bobbing, each pushing the player out of its way.
    const uint32_t orbitMaterials[] = {clearGlass, silverMirror, jellies[0], goldMirror, frosted[1], neon[0], tintedGlass[2], redGloss,
                                       stained[1], whiteGloss, jellies[1], copperMirror, partial[1], neon[3], jellies[2], blackMirror};
    for (int i = 0; i < 16; ++i) {
        const float radius = 0.35f;
        Object ball("Orbit ball", Primitives::Sphere(radius), {orbitMaterials[i]});
        ball.colliders = {Collider::Box({2 * radius, 2 * radius, 2 * radius})};
        float phase = 2 * kPi * i / 16;
        addMoving(ball, [phase](float t) {
            float angle = 0.3f * t + phase;
            float3 position = {5 * std::sin(angle), 1.2f + 0.5f * std::sin(1.3f * t + 3 * phase), 5 * std::cos(angle)};
            return Transform{position, AxisAngle({0, 1, 0}, 2 * t), 1.0f};
        });
    }

    // Four mirror panels at the pool's corners, turning: the room swings through them.
    Object panel("Mirror panel", Primitives::Box({2.0f, 3.0f, 0.08f}), {silverMirror});
    panel.colliders = {Collider::Box({2.0f, 3.0f, 0.08f})};
    for (int i = 0; i < 4; ++i) {
        float3 corner = {(i & 1 ? 1 : -1) * 5.5f, 1.55f, (i & 2 ? 1 : -1) * 5.5f};
        float speed = (i % 2 ? 0.25f : -0.2f);
        addMoving(panel, [corner, speed, i](float t) { return Transform{corner, AxisAngle({0, 1, 0}, speed * t + i), 1.0f}; });
    }

    // --- North: the material chart ---------------------------------------------------------------------------------

    // Rows step up away from the pool so each can be seen over the one before; a checkered wall behind them gives
    // the mirrors something sharp to show.
    const float chartSpacing = 1.15f;
    const float chartFront = -13.0f;
    const float stepDepth = 1.2f;
    const float stepRise = 0.35f;
    for (int row = 0; row < chartRowCount; ++row) {
        float z = chartFront - row * stepDepth;
        float top = 0.3f + row * stepRise;
        float width = chartColumns * chartSpacing + 0.6f;
        Object step("Chart step", Primitives::Box({width, top, stepDepth}), {plinth});
        step.colliders = {Collider::Box({width, top, stepDepth})};
        scene.Add(step.At({0, top * 0.5f, z}));
        for (int column = 0; column < chartColumns; ++column) {
            float x = (column - (chartColumns - 1) * 0.5f) * chartSpacing;
            scene.Add(Object("Chart ball", Primitives::Sphere(0.42f), {chart[row][column]}).At({x, top + 0.42f, z}));
        }
    }
    float chartBack = chartFront - chartRowCount * stepDepth - 0.5f;
    scene.Add(Object("Chart wall", Primitives::Box({12, 7, 0.3f}), {checker}).At({0, 3.5f, chartBack}));
    scene.AddPointLight({0, 5.5f, chartFront + 2}, {3.0f, 2.9f, 2.7f}, 16, 0.1f);

    // A lift of frosted glass beside the chart, from the floor to 6 m and back. Stand on it and look down.
    Object lift("Lift", Primitives::Box({3.0f, 0.2f, 3.0f}, 0.03f), {frosted[0]});
    lift.colliders = {Collider::Box({3.0f, 0.2f, 3.0f})};
    addMoving(lift, [](float t) {
        float height = 3.0f * (1 - std::cos(0.35f * t));
        return Transform{{9.5f, 0.1f + height, -12.0f}, {}, 1.0f};
    });

    // --- East: the glass gallery -----------------------------------------------------------------------------------

    // A checkered wall with red, green and blue posts before it, seen through every piece.
    const float glassWall = 27.0f;
    Object glassBackdrop("Glass backdrop", Primitives::Box({0.3f, 5, 20}), {checker});
    glassBackdrop.colliders = {Collider::Box({0.3f, 5, 20})};
    scene.Add(glassBackdrop.At({glassWall, 2.5f, 0}));
    const uint32_t posts[] = {matteRed, matteGreen, matteBlue};
    for (int i = 0; i < 9; ++i)
        scene.Add(Object("Post", Primitives::Box({0.25f, 4.0f, 0.25f}), {posts[i % 3]}).At({glassWall - 1.2f, 2.0f, -8.0f + 2.0f * i}));

    // Row 1: clear glass in every primitive.
    const float row1 = 16.0f;
    const ShapeWithParams clearShapes[] = {
        Primitives::Sphere(0.55f),           Primitives::Box({1.0f, 1.0f, 1.0f}, 0.05f), Primitives::Cylinder(0.45f, 1.1f),
        Primitives::Capsule(0.35f, 1.3f),    Primitives::Octahedron(0.65f),             Primitives::HexPrism(0.45f, 1.1f),
        Primitives::Cone(1.2f, 0.55f),       Primitives::Pyramid(1.0f, 1.1f),           Primitives::Ellipsoid({0.7f, 0.45f, 0.4f}),
    };
    const float clearLifts[] = {0.55f, 0.5f, 0.55f, 0.65f, 0.65f, 0.55f, 0.6f, 0.55f, 0.45f};
    for (int i = 0; i < (int)std::size(clearShapes); ++i)
        scene.Add(Object("Clear glass", clearShapes[i], {clearGlass}).At({row1, 0.3f + clearLifts[i], -8.0f + 2.0f * i}));
    // A glass torus on its edge.
    Object glassTorus("Glass torus", Primitives::Torus(0.6f, 0.2f), {clearGlass});
    glassTorus.local = {{row1, 0.8f, 10.0f}, AxisAngle({1, 0, 0}, Radians(90)), 1.0f};
    scene.Add(glassTorus);
    Object low("Glass plinth", Primitives::Box({1.4f, 0.3f, 1.4f}), {plinth});
    low.colliders = {Collider::Box({1.4f, 0.3f, 1.4f})};
    for (int i = 0; i < 9; ++i) scene.Add(low.At({row1, 0.15f, -8.0f + 2.0f * i}));

    // Row 2: blue glass by thickness, as spheres and as slabs, then the jellies.
    const float row2 = 19.0f;
    for (int i = 0; i < (int)tintedGlass.size(); ++i) {
        scene.Add(Object("Tinted sphere", Primitives::Sphere(0.5f), {tintedGlass[i]}).At({row2, 0.5f, -8.0f + 2.0f * i}));
        scene.Add(Object("Tinted slab", Primitives::Box({0.2f, 1.6f, 1.2f}), {tintedGlass[i]}).At({row2 + 1.2f, 0.8f, -8.0f + 2.0f * i}));
    }
    for (int i = 0; i < 3; ++i) {
        scene.Add(Object("Jelly", Primitives::RoundCone(0.55f, 0.3f, 0.6f), {jellies[i]}).At({row2, 0.55f, 2.0f + 2.0f * i}));
        scene.Add(Object("Jelly ring", Primitives::Torus(0.5f, 0.2f), {jellies[i]}).At({row2 + 1.2f, 0.2f, 2.0f + 2.0f * i}));
    }

    // Row 3: frosted cubes and spheres, the milky ones and stained panes, the near ones overlapping the far ones.
    const float row3 = 22.5f;
    for (int i = 0; i < (int)frosted.size(); ++i) {
        scene.Add(Object("Frosted cube", Primitives::Box({0.9f, 0.9f, 0.9f}, 0.05f), {frosted[i]}).At({row3, 0.45f, -8.0f + 1.6f * i}, 20));
        scene.Add(Object("Frosted sphere", Primitives::Sphere(0.45f), {frosted[i]}).At({row3, 1.4f, -8.0f + 1.6f * i}));
    }
    for (int i = 0; i < (int)partial.size(); ++i)
        scene.Add(Object("Milky", Primitives::Cylinder(0.45f, 1.6f, 0.05f), {partial[i]}).At({row3, 0.8f, -1.0f + 1.4f * i}));
    for (int i = 0; i < (int)stained.size(); ++i) {
        Object pane("Stained pane", Primitives::Box({0.03f, 2.0f, 1.2f}), {stained[i]});
        pane.local = {{row3 + (i % 2 ? 0.4f : -0.4f), 1.2f, 3.6f + 0.9f * i}, AxisAngle({0, 1, 0}, Radians(-25)), 1.0f};
        scene.Add(pane);
    }

    // A display case: a glass box with a glowing ball and a gold knot inside, the box on a mirror.
    scene.Add(Object("Case mirror", Primitives::Box({2.6f, 0.05f, 2.6f}), {silverMirror}).At({row1 - 3.0f, 0.025f, -5.0f}));
    scene.Add(Object("Case", Primitives::BoxFrame({2.2f, 1.6f, 2.2f}, 0.04f), {goldMirror}).At({row1 - 3.0f, 0.85f, -5.0f}));
    scene.Add(Object("Case glass", Primitives::Box({2.12f, 1.52f, 2.12f}), {clearGlass}).At({row1 - 3.0f, 0.85f, -5.0f}));
    scene.Add(Object("Case light", Primitives::Sphere(0.25f), {neon[4]}).At({row1 - 3.0f, 0.4f, -5.4f}));
    scene.Add(Object("Case knot", Primitives::CappedTorus(0.4f, 0.1f, 270), {goldMirror}).At({row1 - 3.0f, 0.6f, -4.5f}));
    // A glass ball on a mirror, and a mirror ball in a glass cylinder.
    scene.Add(Object("Glass on mirror", Primitives::Sphere(0.6f), {clearGlass}).At({row1 - 3.0f, 0.65f, 0}));
    scene.Add(Object("Mirror plate", Primitives::Cylinder(1.0f, 0.05f), {silverMirror}).At({row1 - 3.0f, 0.025f, 0}));
    scene.Add(Object("Mirror in glass", Primitives::Sphere(0.4f), {silverMirror}).At({row1 - 3.0f, 0.4f, 5.0f}));
    scene.Add(Object("Glass tube", Primitives::Cylinder(0.6f, 1.8f), {tintedGlass[4]}).At({row1 - 3.0f, 0.9f, 5.0f}));
    scene.AddPointLight({20, 4.5f, 0}, {1.6f, 2.0f, 2.6f}, 16, 0.1f);

    // --- West: the mirror hall -------------------------------------------------------------------------------------

    // Two mirrors 14 m long face each other across the hall, a gold mirror closes its far end; neon runs along the
    // top of each. Sliding glass doors at its mouth open and close.
    const float hallNear = -14.0f;
    const float hallLength = 14.0f;
    const float hallMiddle = hallNear - hallLength * 0.5f;
    const float hallHalfWidth = 3.0f;
    Object mirrorWall("Hall mirror", Primitives::Box({hallLength, 4.0f, 0.1f}), {silverMirror});
    mirrorWall.colliders = {Collider::Box({hallLength, 4.0f, 0.1f})};
    Object neonStrip("Hall neon", Primitives::Capsule(0.05f, hallLength), {neon[2]});
    neonStrip.local.rotation = AxisAngle({0, 0, 1}, Radians(90));
    for (float side : {-1.0f, 1.0f}) {
        scene.Add(mirrorWall.At({hallMiddle, 2.0f, side * hallHalfWidth}));
        Object strip = neonStrip;
        strip.local.position = {hallMiddle, 4.1f, side * (hallHalfWidth - 0.1f)};
        scene.Add(strip);
    }
    Object endMirror("Gold end mirror", Primitives::Box({0.1f, 4.0f, 2 * hallHalfWidth}), {goldMirror});
    endMirror.colliders = {Collider::Box({0.1f, 4.0f, 2 * hallHalfWidth})};
    scene.Add(endMirror.At({hallNear - hallLength, 2.0f, 0}));
    scene.AddPointLight({hallMiddle, 3.5f, 0}, {2.2f, 1.2f, 2.0f}, 12, 0.1f);

    Object door("Hall door", Primitives::Box({0.05f, 2.8f, 1.5f}), {clearGlass});
    door.colliders = {Collider::Box({0.05f, 2.8f, 1.5f})};
    for (float side : {-1.0f, 1.0f}) {
        addMoving(door, [side, hallNear](float t) {
            float open = Smoothstep(1.5f * std::sin(0.5f * t) + 0.5f);
            return Transform{{hallNear + 0.2f, 1.4f, side * (0.75f + 1.45f * open)}, {}, 1.0f};
        });
    }

    // Between the mirrors: glossy balls, a neon pillar and four knights, each playing a clip of the walking knight.
    const uint32_t hallBalls[] = {redGloss, whiteGloss, chart[7][1], chart[0][2], blackMirror, jellies[2]};
    for (int i = 0; i < (int)std::size(hallBalls); ++i) {
        float x = hallNear - 1.5f - 2.2f * i;
        scene.Add(Object("Hall ball", Primitives::Sphere(0.35f), {hallBalls[i]}).At({x, 0.35f, (i % 2 ? 1.6f : -1.6f)}));
    }
    scene.Add(Object("Neon pillar", Primitives::Cylinder(0.12f, 3.0f), {neon[1]}).At({hallMiddle, 1.5f, 0}));

    RigAsset knightRig;
    bool haveRig = true;
    try {
        knightRig = Objects::WalkingKnightRig();
    } catch (const std::exception& error) {
        fprintf(stderr, "%s; the hall's knights stand still\n", error.what());
        haveRig = false;
    }
    struct Performer {
        uint32_t object;
        float offset;
    };
    std::vector<Performer> knights;
    {
        Object knight = Objects::WalkingKnight(scene);
        const float spots[] = {hallNear - 2.5f, hallNear - 5.0f, hallNear - 9.0f, hallNear - 11.5f};
        for (int i = 0; i < 4; ++i) {
            Object placed = knight.At({spots[i], 0, 0}, i % 2 ? -90.0f : 90.0f);
            if (haveRig) {
                uint32_t clip = (uint32_t)(i * 2 + 1) % (uint32_t)knightRig.clips.size();
                if (knightRig.clips[clip].name == "move") clip = 0;
                placed.rig = Rig{&knightRig, clip};
            }
            knights.push_back({scene.Add(placed), 1.3f * i});
        }
    }

    // Outside the hall: three mirrors tilted about each axis, and a cluster of mirror balls that show each other.
    const float3 tilts[] = {{1, 0, 0}, {0, 0, 1}, {1, 0, 1}};
    for (int i = 0; i < 3; ++i) {
        Object tilted("Tilted mirror", Primitives::Box({2.2f, 2.2f, 0.06f}), {i == 1 ? copperMirror : silverMirror});
        tilted.local = {{-17.0f - 3.2f * i, 1.8f, -8.5f}, AxisAngle({0, 1, 0}, Radians(20.0f * i)) * AxisAngle(Normalize(tilts[i]), Radians(30)), 1.0f};
        scene.Add(tilted);
    }
    const float3 cluster = {-20.0f, 0, -13.0f};
    scene.Add(Object("Mirror ball", Primitives::Sphere(0.8f), {silverMirror}).At(cluster + float3{0, 0.8f, 0}));
    for (int i = 0; i < 6; ++i) {
        float angle = 2 * kPi * i / 6;
        float radius = 0.3f + 0.08f * i;
        uint32_t material = i % 3 == 0 ? goldMirror : i % 3 == 1 ? silverMirror : copperMirror;
        float3 at = cluster + float3{(0.8f + radius) * std::sin(angle), radius, (0.8f + radius) * std::cos(angle)};
        scene.Add(Object("Mirror ball", Primitives::Sphere(radius), {material}).At(at));
    }
    scene.Add(Object("Mirror cube", Primitives::Box({1.2f, 1.2f, 1.2f}), {silverMirror}).At({-26.0f, 0.6f, -12.0f}, 30));
    scene.Add(Object("Mirror cylinder", Primitives::Cylinder(0.5f, 2.0f), {goldMirror}).At({-24.0f, 1.0f, -15.0f}));

    // A Newton's cradle south of the hall: five chrome balls on strings, the end ones swinging in turn.
    const float3 cradle = {-21.0f, 0, 10.0f};
    const float stringLength = 1.6f;
    const float pivotHeight = 2.4f;
    const float ballRadius = 0.2f;
    scene.Add(Object("Cradle frame", Primitives::BoxFrame({2.6f, pivotHeight, 0.8f}, 0.06f), {chart[3][2]}).At(cradle + float3{0, pivotHeight * 0.5f, 0}));
    for (int i = 0; i < 5; ++i) {
        float3 pivot = cradle + float3{(i - 2) * 2 * ballRadius, pivotHeight, 0};
        auto swing = [i](float t) {
            float s = std::sin(2.5f * t);
            if (i == 0) return std::fmin(0.0f, s) * 0.7f;
            if (i == 4) return std::fmax(0.0f, s) * 0.7f;
            return 0.0f;
        };
        addMoving(Object("Cradle ball", Primitives::Sphere(ballRadius), {silverMirror}), [pivot, swing, stringLength](float t) {
            float angle = swing(t);
            return Transform{pivot + float3{std::sin(angle), -std::cos(angle), 0} * stringLength, {}, 1.0f};
        });
        addMoving(Object("Cradle string", Primitives::Cylinder(0.008f, stringLength), {plinth}), [pivot, swing, stringLength](float t) {
            float angle = swing(t);
            return Transform{pivot + float3{std::sin(angle), -std::cos(angle), 0} * (stringLength * 0.5f), AxisAngle({0, 0, 1}, angle), 1.0f};
        });
    }

    // --- South: textures and the object library --------------------------------------------------------------------

    // A sphere and a cube of every texture, on one long plinth.
    const float swatchRow = 12.5f;
    const float swatchSpacing = 1.2f;
    float swatchWidth = textured.size() * swatchSpacing;
    Object swatchPlinth("Swatch plinth", Primitives::Box({swatchWidth + 0.6f, 0.4f, 2.6f}), {plinth});
    swatchPlinth.colliders = {Collider::Box({swatchWidth + 0.6f, 0.4f, 2.6f})};
    scene.Add(swatchPlinth.At({0, 0.2f, swatchRow + 0.6f}));
    for (size_t i = 0; i < textured.size(); ++i) {
        float x = (i - (textured.size() - 1) * 0.5f) * swatchSpacing;
        scene.Add(Object("Swatch sphere", Primitives::Sphere(0.42f), {textured[i]}).At({x, 0.82f, swatchRow}));
        scene.Add(Object("Swatch cube", Primitives::Box({0.75f, 0.75f, 0.75f}), {textured[i]}).At({x, 0.775f, swatchRow + 1.3f}, 30));
    }

    // The car on a turntable of mirror, turning.
    const float3 turntable = {9.0f, 0, 22.0f};
    Object disc("Turntable", Primitives::Cylinder(3.0f, 0.2f, 0.02f), {chart[6][1]});
    disc.colliders = {Collider::Box({4.2f, 0.2f, 4.2f})};
    addMoving(disc, [turntable](float t) { return Transform{turntable + float3{0, 0.1f, 0}, AxisAngle({0, 1, 0}, 0.25f * t), 1.0f}; });
    addMoving(Objects::YellowSportsCar(scene), [turntable](float t) { return Transform{turntable + float3{0, 0.2f, 0}, AxisAngle({0, 1, 0}, 0.25f * t), 1.0f}; });

    // A knight in a glass case.
    scene.Add(Objects::Knight(scene).At({1.0f, 0.3f, 21.0f}));
    scene.Add(Object("Knight plinth", Primitives::Box({1.4f, 0.3f, 1.4f}), {rim}).At({1.0f, 0.15f, 21.0f}));
    scene.Add(Object("Knight case", Primitives::Box({1.3f, 2.2f, 1.3f}), {clearGlass}).At({1.0f, 1.4f, 21.0f}));

    // A room's worth of furniture, a storeroom and a stone court.
    scene.Add(Objects::DiningTable(scene).At({-4.0f, 0, 20.0f}));
    Object chair = Objects::Chair(scene);
    for (int i = 0; i < 4; ++i) scene.Add(chair.At({-4.0f + (i < 2 ? -0.7f : 0.7f), 0, 20.0f + (i % 2 ? 0.9f : -0.9f)}, i % 2 ? 180.0f : 0.0f));
    scene.Add(Objects::Bookshelf(scene, 3).At({-7.5f, 0, 25.5f}));
    scene.Add(Objects::Bookshelf(scene, 8).At({-5.5f, 0, 25.5f}));
    scene.Add(Objects::Table(scene).At({-1.5f, 0, 25.0f}, 15));
    Object crate = Objects::Crate(scene);
    for (int i = 0; i < 6; ++i) scene.Add(crate.At({-12.0f + (i % 3) * 0.75f, 0.35f + (i / 3) * 0.7f, 21.0f}, 7.0f * i));
    Object barrel = Objects::Barrel(scene);
    for (int i = 0; i < 4; ++i) scene.Add(barrel.At({-12.5f + i * 0.9f, 0, 23.0f}, 40.0f * i));
    Object urn = Objects::Urn(scene);
    Object fluted = Objects::FlutedColumn(scene, 0.3f, 3.5f);
    for (int i = 0; i < 4; ++i) {
        scene.Add(fluted.At({-16.0f + 3.0f * i, 0, 27.0f}));
        scene.Add(urn.At({-14.5f + 3.0f * i, 0, 27.0f}));
    }
    scene.Add(Objects::WeaponRack(scene).At({14.5f, 0, 27.0f}, 180));
    scene.Add(Objects::Banner(scene).At({17.0f, 0, 26.0f}, 180));
    scene.Add(Objects::Banner(scene, {0.08f, 0.15f, 0.5f}, {0.9f, 0.9f, 0.85f}).At({12.0f, 0, 26.5f}, 180));

    // The blob breathes and the slime sits by it.
    Object blob = Objects::Blob(scene, 0.6f, 0.2f);
    blob.dynamic = true;
    uint32_t blobObject = scene.Add(blob.At({4.5f, 0, 18.5f}));
    scene.Add(Objects::Slime(scene).At({6.0f, 0, 17.5f}, -30));

    // A wall with a doorway closing the south, its torches lit, and lamp posts along the props.
    const float southWall = 29.0f;
    scene.Add(Objects::WallWithDoorway(scene, 12, 4, 0.5f, 1.6f, 2.6f, true).At({0, 0, southWall}, 90));  // along X
    Object torch = Objects::WallTorch(scene);
    for (float x : {-3.0f, 3.0f}) {
        scene.Add(torch.At({x, 2.0f, southWall - 0.25f}, 180));
        float3 flame = float3{x, 2.0f, southWall - 0.25f} + Rotate(AxisAngle({0, 1, 0}, kPi), Objects::kWallTorchFlame);
        scene.AddPointLight(flame, Objects::kTorchFlame * 0.4f, 7, Objects::kWallTorchFlameRadius);
    }
    Object lamp = Objects::LampPost(scene);
    for (float x : {-9.0f, 2.5f, 16.0f}) {
        scene.Add(lamp.At({x, 0, 18.0f}));
        scene.AddPointLight({x, Objects::kLampPostBulbHeight, 18.0f}, {2.2f, 1.6f, 1.0f}, 8, Objects::kLampPostBulbRadius);
    }

    // --- All around: the gallery's stations and the ring of primitives ----------------------------------------------

    // The stations, as in the gallery, each on a plinth, in materials taken in turn from the palette.
    struct Station {
        const char* name;
        float lift;
    };
    const Station stations[] = {
        {"Sphere", 0.4f}, {"Box", 0.35f}, {"Capsule", 0.45f}, {"Cylinder", 0.4f}, {"Torus", 0.12f}, {"Cone", 0.4f},
        {"Ellipsoid", 0.3f}, {"Plane", 0.495f}, {"Transform", 0.4673f}, {"Repeat", 0.3f}, {"RepeatPolar", 0.2f},
        {"Mirror", 0.0f}, {"Twist", 0.6f}, {"Bend", 0.5196f}, {"Displace", 0.45f}, {"Noise", 0.28f}, {"Round", 0.3f},
        {"Onion", 0.45f}, {"Slot", 0.1f}, {"Union", 0.0f}, {"SmoothUnion", 0.05f}, {"Subtract", 0.35f},
        {"SmoothSubtract", 0.35f}, {"Intersect", 0.35f}, {"SmoothIntersect", 0.4f}, {"UnionList", 0.0f},
        {"SmoothUnionList", 0.0575f}, {"Extrude", 0.2f}, {"ExtrudeArc", 0.2521f}, {"ExtrudeTriangle", 0.27f},
        {"Revolve", 0.2f}, {"RevolveGoblet", 0.4f}, {"RevolveSmooth", 0.225f}, {"ExtrudeSegment", 0.26f},
    };
    Shape stationShape = Shape::Load(ContentPath("examples/gallery/shapes/stations.slang"));
    const float stationRing = 33.0f;
    const float stationScale = 1.5f;
    Object stationPlinth("Station plinth", Primitives::Cylinder(0.9f, 0.4f, 0.03f), {plinth});
    stationPlinth.colliders = {Collider::Box({1.6f, 0.4f, 1.6f})};
    for (uint32_t i = 0; i < std::size(stations); ++i) {
        float angle = 2 * kPi * (i + 0.5f) / std::size(stations);
        float3 at = {stationRing * std::sin(angle), 0, stationRing * std::cos(angle)};
        scene.Add(stationPlinth.At(at + float3{0, 0.2f, 0}));
        Object station(stations[i].name, {stationShape, {{"station", i}}}, {pick(), goldMirror});
        station.local = {at + float3{0, 0.4f + stations[i].lift * stationScale, 0}, AxisAngle({0, 1, 0}, angle + kPi), stationScale};
        scene.Add(station);
    }

    // Two rings of primitives, shuffled in kind, size, turn and material; every eleventh one floats and spins.
    int floating = 0;
    for (int ring = 0; ring < 2; ++ring) {
        const float radius = 37.5f + 4.0f * ring;
        const int count = 120 + 20 * ring;
        for (int i = 0; i < count; ++i) {
            Primitive primitive = RandomPrimitive(random);
            float angle = 2 * kPi * (i + 0.5f * ring) / count;
            float out = radius + random(-1.2f, 1.2f);
            float3 at = {out * std::sin(angle), 0, out * std::cos(angle)};
            Object object(primitive.name, primitive.shape, {pick()});
            float yaw = random(0.0f, 2 * kPi);
            if (i % 11 == 5) {
                ++floating;
                float reach = primitive.reach;
                object.colliders = {Collider::Box({2 * reach, 2 * reach, 2 * reach})};
                float height = 2.5f + random(0.0f, 2.5f);
                float3 axis = Normalize(float3{random(-1.0f, 1.0f), 1.0f, random(-1.0f, 1.0f)});
                float speed = random(0.3f, 1.2f);
                float phase = random(0.0f, 2 * kPi);
                addMoving(object, [at, height, axis, speed, phase](float t) {
                    return Transform{at + float3{0, height + 0.4f * std::sin(0.8f * t + phase), 0}, AxisAngle(axis, speed * t + phase), 1.0f};
                });
                continue;
            }
            // A ring of the last kind stands on its edge.
            if (std::string(primitive.name) == "Ring") {
                object.local = {at + float3{0, primitive.reach, 0}, AxisAngle({0, 1, 0}, yaw) * AxisAngle({1, 0, 0}, Radians(90)), 1.0f};
            } else {
                object.local = {at + float3{0, primitive.lift, 0}, AxisAngle({0, 1, 0}, yaw), 1.0f};
            }
            scene.Add(object);
        }
    }

    // Colored lights around the ring, where the sky's light is all there is otherwise.
    const float3 ringLights[] = {{3.0f, 1.0f, 0.5f}, {0.5f, 1.2f, 3.0f}, {0.6f, 3.0f, 0.8f}, {3.0f, 0.6f, 2.4f}};
    for (int i = 0; i < 4; ++i) {
        float angle = 2 * kPi * (i + 0.125f) / 4;
        scene.AddPointLight({37.5f * std::sin(angle), 3.0f, 37.5f * std::cos(angle)}, ringLights[i], 12, 0.1f);
    }

    printf("Lookdev: %zu objects, %zu materials, %zu lights, %zu moving (%d floating)\n", scene.objects.size(),
           scene.materials.size(), scene.lights.size(), movers.size(), floating);

    // --- Views and the game loop -----------------------------------------------------------------------------------

    const Camera views[] = {
        View({0, 9, 22}, {0, 0.5f, 0}),           // 1: the pool and everything around it
        View({0, 4.0f, -6.5f}, {0, 2.0f, -18}),   // 2: the material chart
        View({11, 2.2f, 0}, {22, 0.8f, 0}),       // 3: the glass gallery
        View({-12.5f, 1.7f, 0}, {-28, 1.5f, 0}),  // 4: down the mirror hall
        View({0, 4.0f, 6.5f}, {0, 0.8f, 20}),     // 5: textures and props
        View({3, 1.0f, 3}, {0, 1.6f, 0}),         // 6: the centerpiece, from low over the pool
        View({22, 5, 22}, {34, 1, 34}),           // 7: the ring
    };
    scene.cameras.push_back(views[0]);

    bool orbiting = false;
    float orbitAngle = 0;
    PlayerController player(scene.Add(PlayerAvatar(scene)), Collider::Capsule(0.3f, 1.8f));
    auto update = [&](Frame& frame) {
        player.Update(frame);
        for (uint32_t i = 0; i < std::size(views); ++i)
            if (frame.KeyPressed(kDigit1 + i)) {
                frame.camera = views[i];
                orbiting = false;
            }
        if (frame.KeyPressed(ScanCode::Tab)) orbiting = !orbiting;
        if (orbiting) {
            orbitAngle += 0.12f * frame.dt;
            frame.camera.position = {26 * std::sin(orbitAngle), 10, 26 * std::cos(orbitAngle)};
            frame.camera.yaw = orbitAngle;
            frame.camera.pitch = Radians(-20);
        }

        for (const Mover& mover : movers) frame.scene.objects[mover.object].local = mover.at(frame.time);
        if (haveRig)
            for (const Performer& knight : knights) {
                Rig& rig = *frame.scene.objects[knight.object].rig;
                rig.time = std::fmod(frame.time + knight.offset, knightRig.clips[rig.clip].duration);
            }
        frame.scene.objects[blobObject].params["radius"] = 0.6f + 0.15f * std::sin(2 * frame.time);
    };

    return RunApp(argc, argv, scene, {.title = "Lookdev"}, update);
}
