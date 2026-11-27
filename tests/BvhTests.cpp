#include "content/Hall.h"
#include "core/Bvh.h"
#include "core/Scene.h"

#include <doctest/doctest.h>

#include <random>

namespace {

std::vector<Aabb> RandomBoxes(uint32_t count, uint32_t seed) {
    std::mt19937 random(seed);
    std::uniform_real_distribution<float> position(-50.0f, 50.0f), size(0.05f, 3.0f);
    std::vector<Aabb> boxes;
    for (uint32_t i = 0; i < count; ++i)
        boxes.push_back(Aabb::FromCenter({position(random), position(random), position(random)}, {size(random), size(random), size(random)}));
    return boxes;
}

void CheckValid(const std::vector<GpuBvhNode>& nodes, const std::vector<Aabb>& leaves) {
    std::vector<std::string> problems = ValidateBvh(nodes, leaves);
    CHECK(problems.empty());
    if (!problems.empty()) MESSAGE(problems[0]);
}

}  // namespace

TEST_CASE("Morton codes interleave the axes, x highest") {
    CHECK(MortonCode({0, 0, 0}) == 0);
    CHECK(MortonCode({1, 1, 1}) == 0x3FFFFFFF);
    CHECK(MortonCode({1, 0, 0}) == 0x24924924);
    CHECK(MortonCode({0, 0, 1}) == 0x09249249);
    CHECK(MortonCode({-1, 2, 0}) == MortonCode({0, 1, 0}));  // clamped to the unit cube
}

TEST_CASE("a BVH of no boxes is empty and of one box is a leaf") {
    CHECK(BuildBvh({}).empty());
    CheckValid({}, {});

    std::vector<Aabb> one = {Aabb::FromCenter({1, 2, 3}, {1, 1, 1})};
    std::vector<GpuBvhNode> nodes = BuildBvh(one);
    REQUIRE(nodes.size() == 1);
    CHECK(nodes[0].left == 0);
    CHECK(nodes[0].right == kInvalidIndex);
    CheckValid(nodes, one);
}

TEST_CASE("a BVH of random boxes holds each once and bounds them all") {
    for (uint32_t count : {2u, 3u, 7u, 64u, 1000u}) {
        CAPTURE(count);
        std::vector<Aabb> boxes = RandomBoxes(count, count);
        std::vector<GpuBvhNode> nodes = BuildBvh(boxes);
        CheckValid(nodes, boxes);

        Aabb all = boxes[0];
        for (const Aabb& box : boxes) all = all.Union(box);
        CHECK(nodes[0].min == all.min);
        CHECK(nodes[0].max == all.max);
    }
}

TEST_CASE("boxes with equal Morton codes split by position, not into a chain") {
    // 256 copies of one box: all codes equal, so the tree splits on the leaf positions and is balanced.
    std::vector<Aabb> boxes(256, Aabb::FromCenter({0, 0, 0}, {1, 1, 1}));
    boxes.push_back(Aabb::FromCenter({10, 0, 0}, {1, 1, 1}));
    CheckValid(BuildBvh(boxes), boxes);
}

TEST_CASE("the hall's objects build a valid BVH") {
    Scene hall = BuildHall();
    std::vector<Transform> world = hall.WorldTransforms();
    std::vector<Aabb> boxes;
    for (size_t i = 0; i < hall.objects.size(); ++i)
        if (hall.objects[i].shape) boxes.push_back(hall.WorldBounds(hall.objects[i], world[i]));
    std::vector<GpuBvhNode> nodes = BuildBvh(boxes);
    CHECK(nodes.size() == 2 * boxes.size() - 1);
    CheckValid(nodes, boxes);
}

TEST_CASE("validation finds broken trees") {
    std::vector<Aabb> boxes = RandomBoxes(16, 7);
    std::vector<GpuBvhNode> nodes = BuildBvh(boxes);

    std::vector<GpuBvhNode> shrunk = nodes;
    shrunk[0].max.x -= 1.0f;
    CHECK(!ValidateBvh(shrunk, boxes).empty());

    std::vector<GpuBvhNode> shared = nodes;
    shared[0].right = shared[0].left;
    CHECK(!ValidateBvh(shared, boxes).empty());

    std::vector<GpuBvhNode> wrongObject = nodes;
    wrongObject[15].left = (wrongObject[15].left + 1) % 16;
    CHECK(!ValidateBvh(wrongObject, boxes).empty());

    nodes.pop_back();
    CHECK(!ValidateBvh(nodes, boxes).empty());
}
