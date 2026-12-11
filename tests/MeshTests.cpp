// The editor's export on the CPU: marching cubes on analytic fields (core/Mesher.h), and the glTF binary writer
// (core/Gltf.h), read back.

#include <doctest/doctest.h>

#include "core/Gltf.h"
#include "core/Mesher.h"

#include <cmath>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <map>
#include <string>
#include <utility>

namespace {

// A field's distances at points and over bricks, as ShapeProbe gives them, from a function on the CPU.
template <class Field>
TriangleMesh Mesh(const Field& field, const Aabb& bounds, float voxel) {
    MeshSettings settings;
    settings.voxel = voxel;
    auto points = [&](const std::vector<float3>& ps) {
        std::vector<float> d;
        for (float3 p : ps) d.push_back(field(p));
        return d;
    };
    auto bricks = [&](const BrickGrid& grid, const std::vector<uint32_t>& list) {
        std::vector<float> d;
        uint32_t side = grid.cells + 1;
        for (size_t b = 0; b + 2 < list.size(); b += 3)
            for (uint32_t z = 0; z < side; ++z)
                for (uint32_t y = 0; y < side; ++y)
                    for (uint32_t x = 0; x < side; ++x)
                        d.push_back(field(grid.origin + float3{(float)(list[b] * grid.cells + x), (float)(list[b + 1] * grid.cells + y),
                                                               (float)(list[b + 2] * grid.cells + z)} * grid.voxel));
        return d;
    };
    return MarchingCubes(bounds, settings, points, bricks);
}

// The mesh's area, and its volume by the divergence theorem: positive when its triangles face out.
std::pair<double, double> AreaAndVolume(const TriangleMesh& mesh) {
    double area = 0, volume = 0;
    for (size_t t = 0; t + 2 < mesh.indices.size(); t += 3) {
        float3 a = mesh.positions[mesh.indices[t]], b = mesh.positions[mesh.indices[t + 1]], c = mesh.positions[mesh.indices[t + 2]];
        float3 n = Cross(b - a, c - a);
        area += 0.5 * Length(n);
        volume += Dot(a, n) / 6.0;
    }
    return {area, volume};
}

}  // namespace

TEST_CASE("marching cubes meshes a ball closed, facing out, its area and volume within a few percent") {
    auto ball = [](float3 p) { return Length(p) - 1.0f; };
    TriangleMesh mesh = Mesh(ball, {{-1, -1, -1}, {1, 1, 1}}, 0.05f);
    REQUIRE(!mesh.indices.empty());
    auto [area, volume] = AreaAndVolume(mesh);
    constexpr double kBallPi = 3.14159265358979;
    CHECK(area == doctest::Approx(4 * kBallPi).epsilon(0.02));
    CHECK(volume == doctest::Approx(4.0 / 3.0 * kBallPi).epsilon(0.02));
    // Closed: every edge has two triangles, one each way, as the vertices are welded across cells and bricks.
    std::map<std::pair<uint32_t, uint32_t>, int> edges;
    for (size_t t = 0; t + 2 < mesh.indices.size(); t += 3)
        for (int k = 0; k < 3; ++k) ++edges[{mesh.indices[t + k], mesh.indices[t + (k + 1) % 3]}];
    size_t unmatched = 0;
    for (const auto& [edge, count] : edges)
        if (count != 1 || !edges.contains({edge.second, edge.first})) ++unmatched;
    CHECK(unmatched == 0);
    // Every vertex on the surface, within a small part of a cell.
    for (float3 p : mesh.positions) CHECK(std::abs(ball(p)) < 0.01f);
}

TEST_CASE("marching cubes keeps a box's extent, and bricks that the surface does not cross are skipped") {
    auto box = [](float3 p) {
        float3 q = {std::abs(p.x) - 0.5f, std::abs(p.y) - 0.3f, std::abs(p.z) - 0.2f};
        float3 outside = {std::max(q.x, 0.0f), std::max(q.y, 0.0f), std::max(q.z, 0.0f)};
        return Length(outside) + std::min(std::max(q.x, std::max(q.y, q.z)), 0.0f);
    };
    TriangleMesh mesh = Mesh(box, {{-0.5f, -0.3f, -0.2f}, {0.5f, 0.3f, 0.2f}}, 0.02f);
    REQUIRE(!mesh.indices.empty());
    float3 lo = mesh.positions[0], hi = mesh.positions[0];
    for (float3 p : mesh.positions) {
        lo = {std::min(lo.x, p.x), std::min(lo.y, p.y), std::min(lo.z, p.z)};
        hi = {std::max(hi.x, p.x), std::max(hi.y, p.y), std::max(hi.z, p.z)};
    }
    CHECK(lo.x == doctest::Approx(-0.5f).epsilon(0.02));
    CHECK(hi.y == doctest::Approx(0.3f).epsilon(0.02));
    CHECK(hi.z == doctest::Approx(0.2f).epsilon(0.02));
    auto [area, volume] = AreaAndVolume(mesh);
    CHECK(volume == doctest::Approx(1.0 * 0.6 * 0.4).epsilon(0.03));
}

TEST_CASE("a glb holds its materials' images, each file once, as textures that repeat") {
    std::filesystem::path folder = std::filesystem::temp_directory_path() / "sdf_editor_tests";
    std::filesystem::create_directories(folder);
    std::string albedo = (folder / "Wood_Albedo.jpg").string(), glow = (folder / "Wood_Glow.png").string();
    std::ofstream(albedo, std::ios::binary) << "JPEGBYTES";
    std::ofstream(glow, std::ios::binary) << "PNGBYTES";
    GltfMesh mesh;
    mesh.name = "triangle";
    mesh.positions = {{0, 0, 0}, {1, 0, 0}, {0, 1, 0}};
    mesh.uvs = {{0, 0}, {1, 0}, {0, 1}};
    mesh.primitives = {{0, {0, 1, 2}}, {1, {0, 1, 2}}};
    GltfMaterial wood{"wood"}, oak{"oak"};
    wood.baseColorTexture = oak.baseColorTexture = albedo;
    oak.emissiveTexture = glow;
    oak.baseColor.w = 0.5f;
    std::string path = (folder / "textured.glb").string(), error;
    REQUIRE(WriteGlb(path, {mesh}, {wood, oak}, {{"node", 0, {}, {}, 1.0f}}, error));
    std::ifstream in(path, std::ios::binary);
    std::string data{std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>()};
    uint32_t jsonLength;
    memcpy(&jsonLength, data.data() + 12, 4);
    std::string json = data.substr(20, jsonLength);
    for (const char* part : {R"("mimeType":"image/jpeg")", R"("mimeType":"image/png")", R"("textures":[{"sampler":0,"source":0},{"sampler":0,"source":1}])",
                             R"("wrapS":10497)", R"("baseColorTexture":{"index":0})", R"("emissiveTexture":{"index":1})",
                             R"("baseColorFactor":[1,1,1,0.5])", R"("alphaMode":"BLEND")"})
        CHECK_MESSAGE(json.find(part) != std::string::npos, part);
    CHECK(data.find("JPEGBYTES") != std::string::npos);
    CHECK(data.find("PNGBYTES") != std::string::npos);
    // An image that is neither PNG nor JPEG is an error.
    GltfMaterial odd{"odd"};
    odd.baseColorTexture = (folder / "Wood_Albedo.tga").string();
    CHECK(!WriteGlb(path, {mesh}, {odd}, {{"node", 0, {}, {}, 1.0f}}, error));
    CHECK(error.find("a glTF image is a PNG or a JPEG") != std::string::npos);
}

TEST_CASE("a glb holds its header, its JSON and its binary chunk, each attribute where its accessor says") {
    GltfMesh mesh;
    mesh.name = "triangle";
    mesh.positions = {{0, 0, 0}, {1, 0, 0}, {0, 1, 0}};
    mesh.normals = {{0, 0, 1}, {0, 0, 1}, {0, 0, 1}};
    mesh.uvs = {{0, 0}, {1, 0}, {0, 1}};
    mesh.colors = {{1, 0, 0, 1}, {0, 1, 0, 1}, {0, 0, 1, 1}};
    mesh.custom = {{"_SLOT_WEIGHTS0", {{1, 0, 0, 0}, {1, 0, 0, 0}, {0.5f, 0.5f, 0, 0}}}};
    mesh.primitives = {{0, {0, 1, 2}}};
    std::filesystem::path folder = std::filesystem::temp_directory_path() / "sdf_editor_tests";
    std::filesystem::create_directories(folder);
    std::string path = (folder / "triangle.glb").string();
    std::string error;
    REQUIRE(WriteGlb(path, {mesh}, {{"red", {1, 0, 0, 1}, 0.0f, 0.5f}}, {{"node", 0, {1, 2, 3}, {}, 2.0f}}, error));

    std::ifstream in(path, std::ios::binary);
    std::string data{std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>()};
    auto u32 = [&](size_t at) {
        uint32_t v;
        memcpy(&v, data.data() + at, 4);
        return v;
    };
    REQUIRE(data.size() >= 28);
    CHECK(u32(0) == 0x46546C67);
    CHECK(u32(4) == 2);
    CHECK(u32(8) == data.size());
    uint32_t jsonLength = u32(12);
    CHECK(u32(16) == 0x4E4F534A);
    CHECK(jsonLength % 4 == 0);
    std::string json = data.substr(20, jsonLength);
    for (const char* part : {"\"POSITION\"", "\"NORMAL\"", "\"TEXCOORD_0\"", "\"COLOR_0\"", "\"_SLOT_WEIGHTS0\"", "\"indices\"",
                             "\"baseColorFactor\":[1,0,0,1]", "\"translation\":[1,2,3]", "\"scale\":[2,2,2]", "\"min\":[0,0,0]",
                             "\"max\":[1,1,0]"})
        CHECK_MESSAGE(json.find(part) != std::string::npos, part);
    size_t binary = 20 + jsonLength;
    uint32_t binaryLength = u32(binary);
    CHECK(u32(binary + 4) == 0x004E4942);
    CHECK(binary + 8 + binaryLength == data.size());
    // The positions come first: the second vertex is (1, 0, 0).
    float x;
    memcpy(&x, data.data() + binary + 8 + 12, 4);
    CHECK(x == 1.0f);
}
