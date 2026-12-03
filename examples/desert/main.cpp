// Desert: a sand sea 24 km across under a clear sky, to see far. Long dunes cross it in fields with flat hardpan between
// them, over swells of some 90 m; mesas and buttes stand on it kilometers apart, and boulders and saguaros are
// scattered over it, sparse, to the horizon: some 2800 Objects, all static. It is what DISTANT.md is measured on: the
// march reaches 10 km, and most of the Objects are a few pixels or less.
//
// --scatter n multiplies the boulders and saguaros (--scatter 4: some 11000 Objects). The ground has no collider, so
// the player flies (F3); F1 walks, and falls through it.

#include "Engine.h"
#include "Terrain.h"

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <random>

int main(int argc, char** argv) {
    float scatter = 1;
    for (int i = 1; i + 1 < argc; ++i)
        if (strcmp(argv[i], "--scatter") == 0) scatter = std::max(0.0f, (float)atof(argv[i + 1]));

    constexpr float kHalfSize = 12000;  // the ground is a square of twice this a side
    Scene scene;
    scene.environment.sky = "sky.hdr";
    scene.environment.fogDensity = 0.00004f;

    uint32_t sand = scene.AddMaterial(Pbr("Dune sand", "DuneSand", 3));
    uint32_t hardpan = scene.AddMaterial(Pbr("Hardpan", "Hardpan", 5, 0.9f));
    uint32_t paleRock = scene.AddMaterial(Pbr("Pale rock", "MesaRock", 12, 1.0f));
    uint32_t redRock = scene.AddMaterial(Tinted("Red rock", {0.85f, 0.55f, 0.4f}, "MesaRock", 9, 0.9f));
    uint32_t scree = scene.AddMaterial(Pbr("Scree", "Hardpan", 7, 0.8f));
    uint32_t boulderRock = scene.AddMaterial(Pbr("Boulder rock", "MesaRock", 2.5f, 0.75f));
    uint32_t cactusGreen = scene.AddMaterial(Plain("Cactus", {0.16f, 0.24f, 0.11f}, 0.7f));

    Object ground("Ground", Shape::Load(ContentPath("examples/desert/shapes/desert_terrain.slang")), {{"halfSize", kHalfSize}},
                  {sand, hardpan});
    scene.Add(ground);

    Shape mesaShape = Shape::Load(ContentPath("examples/desert/shapes/mesa.slang"));
    Shape boulderShape = Shape::Load(ContentPath("examples/desert/shapes/boulder.slang"));
    Shape saguaroShape = Shape::Load(ContentPath("examples/desert/shapes/saguaro.slang"));

    // Seeded, so the desert is the same every run.
    std::mt19937 rng(11);
    std::uniform_real_distribution<float> unit(0, 1);
    auto within = [&](float half) { return (unit(rng) * 2 - 1) * half; };

    // Mesas, wide and kilometers apart, and narrower buttes; none within 1.2 km of the start.
    int mesas = 0;
    for (int i = 0; i < 52; ++i) {
        bool butte = i >= 28;
        float x = within(kHalfSize - 1500), z = within(kHalfSize - 1500);
        if (std::hypot(x, z) < 1200) continue;
        float radius = butte ? 30 + 80 * unit(rng) : 150 + 750 * unit(rng) * unit(rng);
        float height = butte ? 50 + 110 * unit(rng) : 60 + 160 * unit(rng);
        Object mesa(butte ? "Butte" : "Mesa", mesaShape, {{"radius", radius}, {"height", height}, {"seed", unit(rng)}},
                    {paleRock, redRock, scree});
        scene.Add(mesa.At({x, desert::LowestAround(x, z, radius) - 2, z}));
        ++mesas;
    }

    // Boulders in clusters, nearer the start more often, and saguaros, on the hardpan alone.
    int boulders = 0, saguaros = 0;
    int clusters = (int)std::lround(120 * scatter);
    for (int c = 0; c < clusters; ++c) {
        float reach = c % 3 == 0 ? 1500.0f : kHalfSize - 500;
        float cx = within(reach), cz = within(reach);
        for (int i = 0; i < 10; ++i) {
            float x = cx + within(70), z = cz + within(70);
            float size = 0.4f + 3.6f * unit(rng) * unit(rng);
            Object boulder("Boulder", boulderShape, {{"size", size}, {"seed", unit(rng)}}, {boulderRock});
            scene.Add(boulder.At({x, desert::LowestAround(x, z, 0.4f * size) - 0.05f * size, z}));
            ++boulders;
        }
    }
    int wanted = (int)std::lround(1500 * scatter);
    for (int tries = 0; saguaros < wanted && tries < wanted * 20; ++tries) {
        float reach = tries % 4 == 0 ? 1200.0f : kHalfSize - 500;
        float x = within(reach), z = within(reach);
        if (desert::DuneField(x, z) > 0.25f) continue;
        Object saguaro("Saguaro", saguaroShape,
                       {{"height", 4 + 8 * unit(rng)}, {"arms", std::floor(4 * unit(rng))}, {"seed", unit(rng)}}, {cactusGreen});
        scene.Add(saguaro.At({x, desert::Height(x, z) - 0.3f, z}));
        ++saguaros;
    }
    printf("Desert: %d mesas and buttes, %d boulders, %d saguaros\n", mesas, boulders, saguaros);

    // The start: the highest ground within 600 m of the middle, 3 m above it, looking along the wind. The second
    // camera is 400 m up over the middle, looking out.
    float bestX = 0, bestZ = 0, best = desert::Height(0, 0);
    for (float x = -600; x <= 600; x += 20)
        for (float z = -600; z <= 600; z += 20)
            if (float h = desert::Height(x, z); h > best) best = h, bestX = x, bestZ = z;
    scene.AddCamera({bestX, best + 3, bestZ}, {bestX + 1000, best - 20, bestZ + 360});
    scene.AddCamera({0, desert::Height(0, 0) + 400, 0}, {3000, 0, 2000});

    PlayerController player(scene.Add(PlayerAvatar(scene)), Collider::Capsule(0.3f, 1.8f), PlayerMode::FreeFly);
    player.respawnHeight = -1000;
    AppSettings settings{.title = "Desert", .maxSteps = 200, .maxDistance = 10000, .haze = 0.00008f, .hazeColor = {0.95f, 0.88f, 0.78f}};
    return RunApp(argc, argv, scene, settings, [&](Frame& frame) { player.Update(frame); });
}
