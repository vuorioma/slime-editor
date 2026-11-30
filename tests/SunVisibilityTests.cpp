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

TEST_CASE("the sun visibility grid covers its bounds with a voxel to spare") {
    Aabb bounds = {{-0.5f, 0, -0.5f}, {4.5f, 1, 0.5f}};
    SunVisibilityGrid grid = SunVisibilityGridFor(bounds, 0.1f);
    CHECK(grid.origin.x == doctest::Approx(-0.6f));
    CHECK(grid.size.x == 52);  // 5.2 m
    CHECK(grid.size.y == 12);
    CHECK(grid.origin.x + grid.size.x * grid.voxelSize >= bounds.max.x + 0.1f - 1e-5f);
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

TEST_CASE("a sun visibility grid over its budget gets coarser voxels until it fits") {
    Aabb bounds = {{0, 0, 0}, {10, 4, 10}};
    SunVisibilityGrid fine = SunVisibilityGridWithin(bounds, 0.1f, 1ull << 30);
    CHECK(fine.voxelSize == 0.1f);  // within budget: unchanged

    uint64_t budget = fine.Bytes() / 8;
    SunVisibilityGrid coarse = SunVisibilityGridWithin(bounds, 0.1f, budget);
    CHECK(coarse.Bytes() <= budget);
    // About twice the size for an eighth of the voxels, and not much more.
    CHECK(coarse.voxelSize > 0.19f);
    CHECK(coarse.voxelSize < 0.22f);
    CHECK(coarse.origin.x + coarse.size.x * coarse.voxelSize >= bounds.max.x + coarse.voxelSize - 1e-4f);
}

TEST_CASE("a sun visibility grid counts the point light and tint channels against its budget") {
    Aabb bounds = {{0, 0, 0}, {10, 4, 10}};
    uint64_t budget = SunVisibilityGridFor(bounds, 0.1f).Bytes();
    SunVisibilityGrid sunOnly = SunVisibilityGridWithin(bounds, 0.1f, budget);
    CHECK(sunOnly.voxelSize == 0.1f);

    uint32_t bytesPerVoxel = SunVisibilityBytesPerVoxel(true, true);
    CHECK(bytesPerVoxel == kSunVisibilityChannels + kSunLightChannels + kSunTintChannels);
    SunVisibilityGrid everything = SunVisibilityGridWithin(bounds, 0.1f, budget, bytesPerVoxel);
    CHECK(everything.bytesPerVoxel == bytesPerVoxel);
    CHECK(everything.Bytes() <= budget);
    // 3.5 times the bytes a voxel: about the cube root of that coarser.
    CHECK(everything.voxelSize > 0.15f);
    CHECK(everything.voxelSize < 0.17f);
}

TEST_CASE("sun visibility files round-trip and reject other bakes") {
    SunVisibility visibility;
    visibility.grid = SunVisibilityGridFor({{0, 0, 0}, {1, 0.5f, 0.3f}}, 0.1f);
    for (uint64_t i = 0; i < visibility.grid.VoxelCount() * kSunVisibilityChannels; ++i) visibility.voxels.push_back((uint8_t)(i * 7));
    std::string path = (std::filesystem::temp_directory_path() / "sdf_engine_test.vis").string();
    REQUIRE(WriteSunVisibility(path, visibility, 42));

    SunVisibility read;
    std::string error;
    REQUIRE(ReadSunVisibility(path, 42, read, error));
    CHECK(read.grid.size.x == visibility.grid.size.x);
    CHECK(read.grid.origin == visibility.grid.origin);
    CHECK(read.voxels == visibility.voxels);
    CHECK(read.lightVoxels.empty());
    CHECK(!ReadSunVisibility(path, 43, read, error));

    // With the point light channel.
    for (uint64_t i = 0; i < visibility.grid.VoxelCount(); ++i) visibility.lightVoxels.push_back((uint8_t)(i * 3));
    REQUIRE(WriteSunVisibility(path, visibility, 42));
    REQUIRE(ReadSunVisibility(path, 42, read, error));
    CHECK(read.voxels == visibility.voxels);
    CHECK(read.lightVoxels == visibility.lightVoxels);

    std::filesystem::resize_file(path, std::filesystem::file_size(path) - 1);
    CHECK(!ReadSunVisibility(path, 42, read, error));
    CHECK(error == "truncated");
    std::filesystem::remove(path);
}
