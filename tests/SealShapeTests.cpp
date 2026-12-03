// SEAL shapes in the engine: a .seal file loads as a shape whose module the compiler generated (core/Shape.cpp), its
// slots named. The chair is written both ways (content/objects/chair/shapes), so the GPU can say whether they are
// one shape.

#include <doctest/doctest.h>

#include "GpuShapes.h"

#include "objects/Objects.h"

#include <cmath>
#include <filesystem>
#include <fstream>

namespace {

float Max3(float3 v) { return std::max(v.x, std::max(v.y, v.z)); }
float3 Abs3(float3 v) { return {std::fabs(v.x), std::fabs(v.y), std::fabs(v.z)}; }

}  // namespace

TEST_CASE("a SEAL file loads as a shape with named slots, in a module of its own") {
    Shape seal = Objects::LoadSealShape("chair");
    Shape slang = Objects::LoadShape("chair");
    CHECK(seal.MaterialSlots() == std::vector<std::string>{"default", "wood"});
    CHECK(!seal.PaintsFallback());
    CHECK(slang.MaterialSlots().empty());
    CHECK(seal.Module() == "chair_seal");
    CHECK(slang.Module() == "chair");
    CHECK(seal.Source().find("public struct SealChair : IShape") != std::string::npos);
}

TEST_CASE("an Object of a SEAL shape takes its materials by name") {
    Scene scene;
    uint32_t wood = scene.AddMaterial({});
    uint32_t stone = scene.AddMaterial({});
    // The chair paints nothing with the fallback, so slot 0 needs no material of its own.
    uint32_t added = scene.Add(Object("Chair", Objects::LoadSealShape("chair"), MaterialNames{{"wood", wood}}));
    CHECK(scene.objects[added].materials == std::vector<uint32_t>{wood, wood});
    added = scene.Add(Object("Chair", Objects::LoadSealShape("chair"), MaterialNames{{"default", stone}, {"wood", wood}}));
    CHECK(scene.objects[added].materials == std::vector<uint32_t>{stone, wood});
    CHECK_THROWS_AS(scene.Add(Object("Chair", Objects::LoadSealShape("chair"), MaterialNames{{"oak", wood}})), ShapeError);
    CHECK_THROWS_AS(scene.Add(Object("Chair", Objects::LoadSealShape("chair"), MaterialNames{{"wood", wood}, {"iron", wood}})), ShapeError);
    CHECK_THROWS_AS(scene.Add(Object("Chair", Objects::LoadShape("chair"), MaterialNames{{"wood", wood}})), ShapeError);
}

TEST_CASE("a SEAL shape with unpainted parts needs the fallback material") {
    std::filesystem::path folder = std::filesystem::temp_directory_path() / "seal_shape_tests";
    std::filesystem::create_directories(folder);
    std::string path = (folder / "plain.seal").string();
    std::ofstream(path) << "(defshape plain [] (box [1 1 1]) (materialize \"brass\" (sphere 0.1)))";
    Shape plain = Shape::Load(path);
    CHECK(plain.PaintsFallback());
    Scene scene;
    uint32_t stone = scene.AddMaterial({});
    uint32_t brass = scene.AddMaterial({});
    uint32_t added = scene.Add(Object("Plain", plain, MaterialNames{{"default", stone}, {"brass", brass}}));
    CHECK(scene.objects[added].materials == std::vector<uint32_t>{stone, brass});
    CHECK_THROWS_AS(scene.Add(Object("Plain", plain, MaterialNames{{"brass", brass}})), ShapeError);
    // Or a list of slots, as for a Slang shape: slot 0 first.
    added = scene.Add(Object("Plain", plain, std::vector<uint32_t>{stone, brass}));
    CHECK(scene.objects[added].materials == std::vector<uint32_t>{stone, brass});
}

TEST_CASE("the SEAL chair is the Slang chair") {
    GpuShapes gpu({Object("Slang chair", Objects::LoadShape("chair"), std::vector<uint32_t>{0}),
                   Object("SEAL chair", Objects::LoadSealShape("chair"), MaterialNames{{"wood", 0}})});

    Aabb slangBox = gpu.Bounds(0);
    Aabb sealBox = gpu.Bounds(1);
    CHECK(Max3(Abs3(sealBox.min - slangBox.min)) < 1e-5f);
    CHECK(Max3(Abs3(sealBox.max - slangBox.max)) < 1e-5f);

    // A grid through and around the chair: on its surfaces, inside and outside.
    std::vector<float3> points;
    for (int x = 0; x <= 12; ++x)
        for (int y = 0; y <= 24; ++y)
            for (int z = 0; z <= 12; ++z) points.push_back({-0.3f + 0.05f * x, -0.05f + 0.05f * y, -0.3f + 0.05f * z});
    std::vector<ShapeValue> slang = gpu.Eval(0, points);
    std::vector<ShapeValue> seal = gpu.Eval(1, points);
    float worstDistance = 0, worstGradient = 0;
    int slotsDiffer = 0;
    for (size_t i = 0; i < points.size(); ++i) {
        worstDistance = std::max(worstDistance, std::fabs(seal[i].distance - slang[i].distance));
        worstGradient = std::max(worstGradient, Max3(Abs3(seal[i].gradient - slang[i].gradient)));
        // The SEAL chair's wood is slot 1, after the fallback; the Slang chair's is 0.
        if (seal[i].slot != slang[i].slot + 1) ++slotsDiffer;
    }
    CHECK(worstDistance < 1e-5f);
    CHECK(worstGradient < 1e-3f);
    CHECK(slotsDiffer == 0);
}
