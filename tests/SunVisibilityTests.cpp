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

TEST_CASE("live point lights may move: nothing of theirs is baked") {
    Scene scene = TwoBoxes();
    float3 sun = Normalize(float3{0.3f, 1, 0.2f});
    scene.AddPointLight({1, 2, 0}, {1, 1, 1}, 5, 0.05f);
    BakeChannels channels = BakeChannelsFor(scene, true);
    CHECK(!channels.pointVisibility);
    CHECK(!channels.light);
    uint64_t key = SunVisibilityKey(scene, sun, 0.025f);
    CHECK(key == SunVisibilityKey(TwoBoxes(), sun, 0.025f));
    Scene moved = scene;
    moved.lights[0].position.x += 1.0f;
    CHECK(key == SunVisibilityKey(moved, sun, 0.025f));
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
    for (uint64_t i = 0; i < visibility.grid.AtlasSamples() * SunVisibilityChannels(false); ++i) visibility.voxels.push_back((uint8_t)(i * 7));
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
    CHECK(read.tintVoxels.empty());
    CHECK(read.bakedLightVoxels.empty());
    CHECK(!ReadSunVisibility(path, 43, read, error));

    // With the tint and light channels: the first atlas holds the AO distance alone.
    visibility.voxels.resize(visibility.grid.AtlasSamples() * SunVisibilityChannels(true));
    for (uint64_t i = 0; i < visibility.grid.AtlasSamples() * kSunTintChannels; ++i) visibility.tintVoxels.push_back((uint8_t)(i * 5));
    for (uint64_t i = 0; i < visibility.grid.AtlasSamples() * kBakedLightBytes; ++i) visibility.bakedLightVoxels.push_back((uint8_t)(i * 3));
    for (uint64_t i = 0; i < visibility.grid.AtlasSamples() * kBakedDirectionBytes; ++i)
        visibility.bakedDirectionVoxels.push_back((uint8_t)(i * 11));
    REQUIRE(WriteSunVisibility(path, visibility, 42));
    REQUIRE(ReadSunVisibility(path, 42, read, error));
    CHECK(read.voxels == visibility.voxels);
    CHECK(read.tintVoxels == visibility.tintVoxels);
    CHECK(read.bakedLightVoxels == visibility.bakedLightVoxels);
    CHECK(read.bakedDirectionVoxels == visibility.bakedDirectionVoxels);

    std::filesystem::resize_file(path, std::filesystem::file_size(path) - 1);
    CHECK(!ReadSunVisibility(path, 42, read, error));
    CHECK(error == "truncated");
    std::filesystem::remove(path);
}

TEST_CASE("baked lights bake their visibility, emissive static Objects the light channel, and both change the key") {
    Scene scene = TwoBoxes();
    float3 sun = Normalize(float3{0.3f, 1, 0.2f});
    BakeChannels plainChannels = BakeChannelsFor(scene, true);
    CHECK(plainChannels.sun);
    CHECK(!plainChannels.pointVisibility);
    CHECK(!plainChannels.directionalVisibility);
    CHECK(!plainChannels.light);
    CHECK(plainChannels.BytesPerVoxel() == 2);
    CHECK(BakeChannelsFor(scene, false).BytesPerVoxel() == 1);
    uint64_t plain = SunVisibilityKey(scene, sun, 0.05f);

    // A baked point light: a slot in the point visibility channel.
    Scene baked = TwoBoxes();
    uint32_t lamp = baked.AddPointLight({1, 2, 0}, {1, 1, 1}, 5, 0.05f);
    baked.lights[lamp].baked = true;
    BakeChannels bakedChannels = BakeChannelsFor(baked, true);
    CHECK(bakedChannels.pointVisibility);
    CHECK(!bakedChannels.light);
    CHECK(BakedLightSlots(baked) == std::vector<uint32_t>{0});
    CHECK(!BakesEmitters(baked));
    // Without shadows, it needs no slot.
    Scene unshadowed = baked;
    unshadowed.lights[lamp].castsShadows = false;
    CHECK(BakedLightSlots(unshadowed) == std::vector<uint32_t>{kBakedSlotUnshadowed});
    CHECK(!BakeChannelsFor(unshadowed, true).pointVisibility);
    uint64_t key = SunVisibilityKey(baked, sun, 0.05f);
    CHECK(key != plain);
    // Its color is in the bake, so it is in the key; a live light's is not.
    Scene brighter = baked;
    brighter.lights[lamp].color = {2, 2, 2};
    CHECK(SunVisibilityKey(brighter, sun, 0.05f) != key);
    Scene live = baked;
    live.lights[lamp].baked = false;
    Scene liveBrighter = live;
    liveBrighter.lights[lamp].color = {2, 2, 2};
    CHECK(SunVisibilityKey(live, sun, 0.05f) == SunVisibilityKey(liveBrighter, sun, 0.05f));

    // A baked directional light.
    Scene directional = TwoBoxes();
    uint32_t moon = directional.AddDirectionalLight({0, -1, 0.5f}, {0.2f, 0.2f, 0.3f});
    CHECK(!BakeChannelsFor(directional, true).directionalVisibility);
    directional.lights[moon].baked = true;
    CHECK(BakeChannelsFor(directional, true).directionalVisibility);
    CHECK(!BakeChannelsFor(directional, true).light);

    // An emissive material on a static Object, but not on a dynamic one.
    Scene glowing = TwoBoxes();
    glowing.materials[0].emissive = {3, 2, 1};
    CHECK(BakesEmitters(glowing));
    CHECK(BakeChannelsFor(glowing, true).light);
    CHECK(SunVisibilityKey(glowing, sun, 0.05f) != plain);
    for (Object& object : glowing.objects) object.dynamic = true;
    CHECK(!BakesEmitters(glowing));
}

TEST_CASE("baked point lights whose ranges overlap get different slots, and the faintest past four go into the light channel") {
    Scene scene = TwoBoxes();
    auto add = [&](float3 position, float brightness, float range) {
        uint32_t light = scene.AddPointLight(position, {brightness, brightness, brightness}, range, 0.05f);
        scene.lights[light].baked = true;
    };
    // Five lights around one point, all overlapping, the brightest last; and one far away.
    for (int i = 0; i < 5; ++i) add({(float)i, 2, 0}, 1.0f + (float)i, 5);
    add({100, 2, 0}, 1, 5);
    std::vector<uint32_t> slots = BakedLightSlots(scene);
    REQUIRE(slots.size() == 6);
    CHECK(slots[4] == 0);
    CHECK(slots[3] == 1);
    CHECK(slots[2] == 2);
    CHECK(slots[1] == 3);
    CHECK(slots[0] == kBakedSlotInLight);
    CHECK(slots[5] == 0);  // overlaps none: the first slot
    BakeChannels channels = BakeChannelsFor(scene, false);
    CHECK(channels.pointVisibility);
    CHECK(channels.light);
}

TEST_CASE("the sun a scene sets is its environment's, not a light") {
    Scene scene = TwoBoxes();
    scene.AddSun({0, 2, 0}, {2, 2, 2});
    CHECK(scene.lights.empty());
    CHECK(scene.environment.towardSun == float3{0, 1, 0});
    CHECK(scene.environment.sunColor == float3{2, 2, 2});
}

TEST_CASE("emitter patches are grouped by Object, with each one's share of its group's power") {
    auto patch = [](float x, uint32_t object, float3 radiance) {
        GpuEmitter e = {};
        e.position = {x, 0, 0};
        e.area = 0.01f;
        e.normal = {0, 1, 0};
        e.group = object;
        e.radiance = radiance;
        return e;
    };
    // Found in no order, one of them dark.
    std::vector<GpuEmitter> emitters = {patch(1, 7, {1, 1, 1}), patch(0, 3, {2, 2, 2}), patch(2, 7, {3, 3, 3}), patch(5, 3, {0, 0, 0}),
                                        patch(-1, 3, {2, 2, 2})};
    std::vector<GpuEmitterGroup> groups = GroupEmitters(emitters);
    REQUIRE(emitters.size() == 4);
    REQUIRE(groups.size() == 2);
    // Object 3's two patches first, sorted by position.
    CHECK(groups[0].first == 0);
    CHECK(groups[0].count == 2);
    CHECK(emitters[0].position.x == -1.0f);
    CHECK(emitters[0].group == 0);
    CHECK(emitters[0].cumulative == doctest::Approx(0.5f));
    CHECK(emitters[1].cumulative == 1.0f);
    CHECK(groups[0].center.x == doctest::Approx(-0.5f));
    CHECK(groups[0].radius >= 0.5f);
    CHECK(groups[0].power.x == doctest::Approx(0.04f));
    // Object 7's: a quarter of its power in the first.
    CHECK(groups[1].first == 2);
    CHECK(emitters[2].group == 1);
    CHECK(emitters[2].cumulative == doctest::Approx(0.25f));
    CHECK(emitters[3].cumulative == 1.0f);
}
