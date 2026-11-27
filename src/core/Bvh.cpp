#include "core/Bvh.h"

#include <algorithm>
#include <bit>
#include <utility>

namespace {

// Spreads the low 10 bits of v so two zero bits follow each.
uint32_t ExpandBits(uint32_t v) {
    v = (v * 0x00010001u) & 0xFF0000FFu;
    v = (v * 0x00000101u) & 0x0F00F00Fu;
    v = (v * 0x00000011u) & 0xC30C30C3u;
    v = (v * 0x00000005u) & 0x49249249u;
    return v;
}

// Length of the common prefix of the keys at sorted positions i and j, -1 when j is out of range.
// Equal codes are told apart by their positions, as if each key were its code followed by its position.
int Delta(const std::vector<uint32_t>& keys, int i, int j) {
    if (j < 0 || j >= (int)keys.size()) return -1;
    if (keys[i] == keys[j]) return 32 + std::countl_zero((uint32_t)(i ^ j));
    return std::countl_zero(keys[i] ^ keys[j]);
}

// The children of internal node i (Karras 2012, section 4): the node's range of keys runs from i
// in direction d to j, and splits where the common prefix gets longer.
std::pair<uint32_t, uint32_t> InternalChildren(const std::vector<uint32_t>& keys, int i) {
    int leafStart = (int)keys.size() - 1;
    int d = Delta(keys, i, i + 1) > Delta(keys, i, i - 1) ? 1 : -1;
    int deltaMin = Delta(keys, i, i - d);
    int lengthMax = 2;
    while (Delta(keys, i, i + lengthMax * d) > deltaMin) lengthMax *= 2;
    int length = 0;
    for (int t = lengthMax / 2; t >= 1; t /= 2)
        if (Delta(keys, i, i + (length + t) * d) > deltaMin) length += t;
    int j = i + length * d;

    int deltaNode = Delta(keys, i, j);
    int split = 0;
    int t = length;
    do {
        t = (t + 1) / 2;
        if (Delta(keys, i, i + (split + t) * d) > deltaNode) split += t;
    } while (t > 1);
    int gamma = i + split * d + std::min(d, 0);

    uint32_t left = std::min(i, j) == gamma ? leafStart + gamma : gamma;
    uint32_t right = std::max(i, j) == gamma + 1 ? leafStart + gamma + 1 : gamma + 1;
    return {left, right};
}

Aabb NodeBounds(const GpuBvhNode& node) { return {node.min, node.max}; }

bool Encloses(const Aabb& outer, const Aabb& inner) {
    return outer.min.x <= inner.min.x && outer.min.y <= inner.min.y && outer.min.z <= inner.min.z && outer.max.x >= inner.max.x &&
           outer.max.y >= inner.max.y && outer.max.z >= inner.max.z;
}

void Refit(std::vector<GpuBvhNode>& nodes, uint32_t node, uint32_t leafStart) {
    if (node >= leafStart) return;
    GpuBvhNode& n = nodes[node];
    Refit(nodes, n.left, leafStart);
    Refit(nodes, n.right, leafStart);
    Aabb bounds = NodeBounds(nodes[n.left]).Union(NodeBounds(nodes[n.right]));
    n.min = bounds.min;
    n.max = bounds.max;
}

}  // namespace

uint32_t MortonCode(float3 unit) {
    auto quantize = [](float x) { return (uint32_t)std::clamp(x * 1023.0f, 0.0f, 1023.0f); };
    return ExpandBits(quantize(unit.x)) << 2 | ExpandBits(quantize(unit.y)) << 1 | ExpandBits(quantize(unit.z));
}

MortonFrame MortonFrameOf(const std::vector<Aabb>& leaves) {
    if (leaves.empty()) return {};
    Aabb centers = {leaves[0].Center(), leaves[0].Center()};
    for (const Aabb& leaf : leaves) centers = centers.Union({leaf.Center(), leaf.Center()});
    float3 size = centers.max - centers.min;
    auto inverse = [](float s) { return s > 0.0f ? 1.0f / s : 0.0f; };
    return {centers.min, {inverse(size.x), inverse(size.y), inverse(size.z)}};
}

std::vector<GpuBvhNode> BuildBvh(const std::vector<Aabb>& leaves) {
    uint32_t count = (uint32_t)leaves.size();
    if (count == 0) return {};

    // Leaves in Morton order, ties in Object order, as the GPU's sort leaves them.
    MortonFrame frame = MortonFrameOf(leaves);
    std::vector<std::pair<uint32_t, uint32_t>> sorted;
    for (uint32_t i = 0; i < count; ++i) sorted.push_back({MortonCode((leaves[i].Center() - frame.min) * frame.scale), i});
    std::sort(sorted.begin(), sorted.end());
    std::vector<uint32_t> keys;
    for (auto [key, object] : sorted) keys.push_back(key);

    uint32_t leafStart = count - 1;
    std::vector<GpuBvhNode> nodes(2 * count - 1);
    for (uint32_t i = 0; i < count; ++i) {
        uint32_t object = sorted[i].second;
        nodes[leafStart + i] = {leaves[object].min, object, leaves[object].max, kInvalidIndex};
    }
    for (uint32_t i = 0; i < leafStart; ++i) {
        auto [left, right] = InternalChildren(keys, (int)i);
        nodes[i].left = left;
        nodes[i].right = right;
    }
    Refit(nodes, 0, leafStart);
    return nodes;
}

std::vector<std::string> ValidateBvh(const std::vector<GpuBvhNode>& nodes, const std::vector<Aabb>& leaves) {
    std::vector<std::string> problems;
    uint32_t count = (uint32_t)leaves.size();
    if (count == 0) {
        if (!nodes.empty()) problems.push_back("no leaves but " + std::to_string(nodes.size()) + " nodes");
        return problems;
    }
    if (nodes.size() != 2 * count - 1) {
        problems.push_back(std::to_string(nodes.size()) + " nodes for " + std::to_string(count) + " leaves");
        return problems;
    }

    uint32_t leafStart = count - 1;
    std::vector<uint32_t> visits(nodes.size(), 0), objects(count, 0);
    std::vector<std::pair<uint32_t, uint32_t>> stack = {{0, 1}};  // node, depth
    while (!stack.empty()) {
        auto [node, depth] = stack.back();
        stack.pop_back();
        std::string name = "node " + std::to_string(node);
        if (++visits[node] > 1) {
            problems.push_back(name + " is reached more than once");
            continue;
        }
        if (depth > kBvhMaxDepth) problems.push_back(name + " is deeper than kBvhMaxDepth");

        const GpuBvhNode& n = nodes[node];
        if (node >= leafStart) {
            if (n.left >= count) {
                problems.push_back(name + " holds Object " + std::to_string(n.left) + " of " + std::to_string(count));
                continue;
            }
            ++objects[n.left];
            const Aabb& leaf = leaves[n.left];
            if (!(n.min == leaf.min && n.max == leaf.max)) problems.push_back(name + "'s box is not its Object's");
            continue;
        }
        for (uint32_t child : {n.left, n.right}) {
            if (child == 0 || child >= nodes.size()) {
                problems.push_back(name + " has child " + std::to_string(child));
                continue;
            }
            if (!Encloses(NodeBounds(n), NodeBounds(nodes[child])))
                problems.push_back(name + "'s box does not contain child " + std::to_string(child) + "'s");
            stack.push_back({child, depth + 1});
        }
    }
    for (uint32_t i = 0; i < nodes.size(); ++i)
        if (visits[i] == 0) problems.push_back("node " + std::to_string(i) + " is not reached from the root");
    for (uint32_t i = 0; i < count; ++i)
        if (objects[i] != 1) problems.push_back("Object " + std::to_string(i) + " is in " + std::to_string(objects[i]) + " leaves");
    return problems;
}
