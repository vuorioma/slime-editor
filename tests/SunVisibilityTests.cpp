#include "core/SunVisibility.h"
#include "core/Primitives.h"
#include "objects/Objects.h"

#include <doctest/doctest.h>

#include <filesystem>

namespace {

Scene TwoBoxes() {
    Scene scene;
    scene.AddMaterial({});
    Object box("Box", Primitives::Box(1, 1, 1), {0});
    scene.Add(box.At({0, 0.5f, 0}));
    scene.Add(box.At({4, 0.5f, 0}));
    return scene;
}

}  // namespace

TEST_CASE("the sun visibility grid covers its bounds with a voxel to spare, in whole bricks") {
    Aabb bounds = {{-0.5f, 0, -0.5f}, {4.5f, 1, 0.5f}};
    SunVisibilityGrid grid = SunVisibilityGridFor(bounds, 0.1f);
    CHECK(grid.origin.x == doctest::Approx(-0.6f));
    CHECK(grid.bricks.x == 8);  // 5.2 m in 0.7 m bricks
    CHECK(grid.bricks.y == 2);  // 1.2 m
    CHECK(grid.brickCount == 0);
    CHECK(grid.origin.x + grid.bricks.x * kBakeBrickCells * grid.voxelSize >= bounds.max.x + 0.1f - 1e-5f);
}

TEST_CASE("the sun visibility atlases hold the bricks counted, kBakeAtlasBricks a row and a slice") {
    SunVisibilityGrid grid = SunVisibilityGridFor({{0, 0, 0}, {1, 1, 1}}, 0.1f);
    CHECK(grid.AtlasBricks().x == 1);  // a brick at least
    grid.brickCount = 300;
    CHECK(grid.AtlasBricks().x == kBakeAtlasBricks);
    CHECK(grid.AtlasBricks().y == 2);
    CHECK(grid.AtlasBricks().z == 1);
    CHECK(grid.AtlasSize().y == 2 * kBakeBrickSamples);
    grid.brickCount = kBakeAtlasBricks * kBakeAtlasBricks + 1;
    CHECK(grid.AtlasBricks().y == kBakeAtlasBricks);
    CHECK(grid.AtlasBricks().z == 2);
    CHECK(grid.Bytes(3) == grid.MapBytes() + grid.AtlasSamples() * 3);
}

TEST_CASE("the sun visibility key follows static Objects, their values and the sun, not dynamic ones") {
    Scene scene = TwoBoxes();
    float3 sun = Normalize(float3{0.3f, 1, 0.2f});
    uint64_t key = SunVisibilityKey(scene, sun, 0.025f);
    CHECK(key == SunVisibilityKey(TwoBoxes(), sun, 0.025f));
    CHECK(key != SunVisibilityKey(scene, Normalize(float3{0.3f, 1, 0.25f}), 0.025f));
    CHECK(key != SunVisibilityKey(scene, sun, 0.05f));

    Scene moved = TwoBoxes();
    moved.objects[1].local.position.x += 0.01f;
    CHECK(key != SunVisibilityKey(moved, sun, 0.025f));
    Scene rounded = TwoBoxes();
    rounded.objects[1].params["rounding"] = 0.1f;
    CHECK(key != SunVisibilityKey(rounded, sun, 0.025f));

    // Moving a dynamic Object does not invalidate the bake.
    Scene withDynamic = TwoBoxes();
    withDynamic.objects[1].dynamic = true;
    uint64_t dynamicKey = SunVisibilityKey(withDynamic, sun, 0.025f);
    withDynamic.objects[1].local.position.x += 1.0f;
    CHECK(dynamicKey == SunVisibilityKey(withDynamic, sun, 0.025f));
}

TEST_CASE("the sun visibility key follows the point lights that cast shadows") {
    Scene scene = TwoBoxes();
    float3 sun = Normalize(float3{0.3f, 1, 0.2f});
    CHECK(!BakesPointLights(scene));
    scene.AddPointLight({1, 2, 0}, {1, 1, 1}, 5, 0.05f);
    CHECK(BakesPointLights(scene));
    uint64_t key = SunVisibilityKey(scene, sun, 0.025f);
    CHECK(key != SunVisibilityKey(TwoBoxes(), sun, 0.025f));

    Scene moved = scene;
    moved.lights[0].position.x += 0.01f;
    CHECK(key != SunVisibilityKey(moved, sun, 0.025f));
    Scene longer = scene;
    longer.lights[0].range = 6;
    CHECK(key != SunVisibilityKey(longer, sun, 0.025f));

    // A light without shadows is not baked: it neither needs the channel nor changes the key.
    Scene unshadowed = scene;
    unshadowed.lights[0].castsShadows = false;
    CHECK(!BakesPointLights(unshadowed));
    CHECK(SunVisibilityKey(unshadowed, sun, 0.025f) == SunVisibilityKey(TwoBoxes(), sun, 0.025f));
}

TEST_CASE("a sun visibility grid whose brick map is over its budget gets coarser voxels until it fits") {
    Aabb bounds = {{0, 0, 0}, {10, 4, 10}};
    SunVisibilityGrid fine = SunVisibilityGridWithin(bounds, 0.1f, 1ull << 30);
    CHECK(fine.voxelSize == 0.1f);  // within budget: unchanged

    uint64_t budget = fine.MapBytes() / 8;
    SunVisibilityGrid coarse = SunVisibilityGridWithin(bounds, 0.1f, budget);
    CHECK(coarse.MapBytes() <= budget);
    // About twice the size for an eighth of the bricks, and not much more.
    CHECK(coarse.voxelSize > 0.19f);
    CHECK(coarse.voxelSize < 0.24f);
    CHECK(coarse.origin.x + coarse.bricks.x * kBakeBrickCells * coarse.voxelSize >= bounds.max.x + coarse.voxelSize - 1e-4f);
}

TEST_CASE("sun visibility bricks over the budget call for coarser voxels by the square root of the excess") {
    SunVisibilityGrid grid = SunVisibilityGridFor({{0, 0, 0}, {10, 4, 10}}, 0.1f);
    grid.brickCount = 1000;
    uint64_t atlas = grid.AtlasSamples() * 3;
    // Four times the room it has: twice the voxel size, and a little more.
    float coarser = CoarserSunVisibilityVoxelSize(grid, 3, grid.MapBytes() + atlas / 4);
    CHECK(coarser > 0.2f);
    CHECK(coarser < 0.22f);
    // Never less than a step coarser.
    CHECK(CoarserSunVisibilityVoxelSize(grid, 3, 1ull << 40) > 0.1f);
}

TEST_CASE("sun visibility files round-trip and reject other bakes") {
    SunVisibility visibility;
    visibility.grid = SunVisibilityGridFor({{0, 0, 0}, {1, 0.5f, 0.3f}}, 0.1f);
    visibility.grid.brickCount = 3;
    for (uint64_t i = 0; i < visibility.grid.MapEntries(); ++i) visibility.map.push_back(i < 3 ? (uint32_t)i : kBakeOutside);
    for (uint64_t i = 0; i < visibility.grid.AtlasSamples() * kSunVisibilityChannels; ++i) visibility.voxels.push_back((uint8_t)(i * 7));
    std::string path = (std::filesystem::temp_directory_path() / "sdf_engine_test.vis").string();
    REQUIRE(WriteSunVisibility(path, visibility, 42));

    SunVisibility read;
    std::string error;
    REQUIRE(ReadSunVisibility(path, 42, read, error));
    CHECK(read.grid.bricks.x == visibility.grid.bricks.x);
    CHECK(read.grid.brickCount == 3);
    CHECK(read.grid.origin == visibility.grid.origin);
    CHECK(read.map == visibility.map);
    CHECK(read.voxels == visibility.voxels);
    CHECK(read.lightVoxels.empty());
    CHECK(read.tintVoxels.empty());
    CHECK(!ReadSunVisibility(path, 43, read, error));

    // With the point light and tint channels.
    for (uint64_t i = 0; i < visibility.grid.AtlasSamples(); ++i) visibility.lightVoxels.push_back((uint8_t)(i * 3));
    for (uint64_t i = 0; i < visibility.grid.AtlasSamples() * kSunTintChannels; ++i) visibility.tintVoxels.push_back((uint8_t)(i * 5));
    REQUIRE(WriteSunVisibility(path, visibility, 42));
    REQUIRE(ReadSunVisibility(path, 42, read, error));
    CHECK(read.voxels == visibility.voxels);
    CHECK(read.lightVoxels == visibility.lightVoxels);
    CHECK(read.tintVoxels == visibility.tintVoxels);

    std::filesystem::resize_file(path, std::filesystem::file_size(path) - 1);
    CHECK(!ReadSunVisibility(path, 42, read, error));
    CHECK(error == "truncated");
    std::filesystem::remove(path);
}
