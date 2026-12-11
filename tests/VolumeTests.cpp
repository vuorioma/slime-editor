// Volumes (src/Volume.h, slang/sdf/volume.slang): loading one, finding one by name, and a shape displaced by one, whose
// surface and (displacement) agree.

#include <doctest/doctest.h>

#include "GpuShapes.h"
#include "ShapeProbe.h"
#include "Volume.h"
#include "core/Mesher.h"
#include "core/Paths.h"

#include <cmath>
#include <cstring>
#include <filesystem>
#include <format>
#include <fstream>
#include <algorithm>
#include <functional>
#include <random>

namespace {

// A folder of its own for a test's files.
std::filesystem::path Folder(const char* name) {
    std::filesystem::path folder = std::filesystem::temp_directory_path() / "slime_volume_tests" / name;
    std::filesystem::remove_all(folder);
    std::filesystem::create_directories(folder);
    return folder;
}

Shape WriteShape(const std::filesystem::path& path, const std::string& text) {
    std::ofstream(path) << text;
    return Shape::Load(path.string());
}

// A volume as grunge writes one: a DDS file with a DX10 header, R16_UNORM, its first level alone.
void WriteVolume(const std::filesystem::path& path, uint32_t size, const std::function<uint16_t(uint32_t, uint32_t, uint32_t)>& texel) {
    std::filesystem::create_directories(path.parent_path());
    uint32_t header[32] = {};
    header[0] = 0x20534444;  // "DDS "
    header[1] = 124;
    header[2] = 0x1 | 0x2 | 0x4 | 0x1000 | 0x800000;  // caps, height, width, pixel format, depth
    header[3] = size;
    header[4] = size;
    header[5] = size * 2;
    header[6] = size;
    header[7] = 1;
    header[19] = 32;          // the pixel format's size
    header[20] = 0x4;         // a four-character code
    header[21] = 0x30315844;  // "DX10"
    header[27] = 0x1000;
    header[28] = 0x200000;    // a volume
    uint32_t dx10[5] = {56, 4, 0, 1, 0};  // R16_UNORM, a 3D texture, one of it
    std::vector<uint16_t> texels;
    for (uint32_t z = 0; z < size; ++z)
        for (uint32_t y = 0; y < size; ++y)
            for (uint32_t x = 0; x < size; ++x) texels.push_back(texel(x, y, z));
    std::ofstream out(path, std::ios::binary);
    out.write((const char*)header, sizeof(header));
    out.write((const char*)dx10, sizeof(dx10));
    out.write((const char*)texels.data(), texels.size() * 2);
}

// Points spread evenly over a sphere's directions (a Fibonacci spiral).
std::vector<float3> Directions(int count) {
    std::vector<float3> directions;
    for (int i = 0; i < count; ++i) {
        float y = 1.0f - 2.0f * (i + 0.5f) / count, r = std::sqrt(1.0f - y * y), a = 2.3999632f * i;
        directions.push_back({r * std::cos(a), y, r * std::sin(a)});
    }
    return directions;
}

// Each ray from origin along its direction, marched as the renderer marches an Object with refineHits (march in
// slang/march/march.slang): stepped by the shape's distance, then on by tolerance (about a pixel's size) once the
// distance is below it, until a step lands inside; the hit is where the sign changes, found by halving the step until it
// is a sixteenth of the tolerance. How far each went.
std::vector<float> March(GpuShapes& gpu, const std::vector<float3>& origins, const std::vector<float3>& directions, float tolerance = 1e-5f) {
    std::vector<float> t(origins.size(), 0.0f), outside(origins.size(), 0.0f), inside(origins.size(), -1.0f);
    std::vector<bool> done(origins.size(), false);
    for (int step = 0; step < 2000 && std::find(done.begin(), done.end(), false) != done.end(); ++step) {
        std::vector<float3> points;
        for (size_t i = 0; i < origins.size(); ++i) points.push_back(origins[i] + directions[i] * t[i]);
        std::vector<ShapeValue> values = gpu.Eval(0, points);
        for (size_t i = 0; i < origins.size(); ++i) {
            if (done[i]) continue;
            float d = values[i].distance;
            if (inside[i] >= 0.0f) {
                (d > 0.0f ? outside[i] : inside[i]) = t[i];
                if (inside[i] - outside[i] <= tolerance / 16.0f) {
                    t[i] = inside[i];
                    done[i] = true;
                } else {
                    t[i] = 0.5f * (outside[i] + inside[i]);
                }
            } else if (d <= 0.0f) {
                inside[i] = t[i];
                t[i] = 0.5f * (outside[i] + inside[i]);
            } else {
                outside[i] = t[i];
                t[i] += std::max(d, tolerance);
            }
        }
    }
    for (size_t i = 0; i < origins.size(); ++i) CHECK(done[i]);
    return t;
}

// Whether the surface is within reach of p: a step of reach against the distance's gradient there is inside.
bool NearSurface(GpuShapes& gpu, float3 p, float reach) {
    ShapeValue at = gpu.Eval(0, p);
    return at.distance <= 0.0f || gpu.Eval(0, p - Normalize(at.gradient) * reach).distance <= 0.0f;
}

}  // namespace

TEST_CASE("a volume's values are evened out, so a share c of them lies above 1 - c") {
    std::vector<uint16_t> texels = {0, 100, 100, 65535};
    EvenOut(texels);
    // Each value its rank among the four, the middle of the ranks its texels take.
    CHECK(texels == std::vector<uint16_t>{8192, 32768, 32768, 57343});

    // A field drawn toward the middle, as fractal noise is, comes out even.
    std::mt19937 random(7);
    std::normal_distribution<float> normal(32768.0f, 4000.0f);
    std::vector<uint16_t> field(65536);
    for (uint16_t& v : field) v = (uint16_t)std::clamp(normal(random), 0.0f, 65535.0f);
    EvenOut(field);
    for (float c : {0.1f, 0.3f, 0.5f, 0.9f}) {
        size_t above = std::count_if(field.begin(), field.end(), [&](uint16_t v) { return v / 65535.0f > 1.0f - c; });
        CHECK((float)above / field.size() == doctest::Approx(c).epsilon(0.02));
    }
}

TEST_CASE("a volume's levels are each the mean of 2x2x2 blocks of the one above, down to one texel") {
    std::vector<uint16_t> level = {0, 8, 16, 24, 32, 40, 48, 56};  // 2x2x2
    CHECK(HalveVolume(level, 2, 2, 2) == std::vector<uint16_t>{28});

    std::filesystem::path folder = Folder("levels");
    WriteVolume(folder / "volumes" / "ramp.dds", 8, [](uint32_t x, uint32_t y, uint32_t z) { return (uint16_t)(x + 8 * y + 64 * z); });
    VolumeImage image;
    std::string error;
    REQUIRE(LoadVolume((folder / "volumes" / "ramp.dds").string(), image, error));
    CHECK(image.width == 8);
    CHECK(image.depth == 8);
    REQUIRE(image.levels.size() == 4);  // 8, 4, 2 and 1 a side
    CHECK(image.levels[0].size() == 512);
    CHECK(image.levels[3].size() == 1);
    // Evened out: every value differs, so they spread from near 0 to near 1, and their mean is the middle.
    CHECK(image.levels[0][0] < 100);
    CHECK(image.levels[0][511] > 65435);
    CHECK(image.levels[3][0] == doctest::Approx(32768).epsilon(0.01));

    WriteVolume(folder / "volumes" / "odd.dds", 6, [](uint32_t, uint32_t, uint32_t) { return (uint16_t)0; });
    CHECK_FALSE(LoadVolume((folder / "volumes" / "odd.dds").string(), image, error));
    CHECK(error.find("power of two") != std::string::npos);
}

TEST_CASE("a volume is found by name beside the shape, then beside the scene, then in the library") {
    std::filesystem::path shape = Folder("found_shape"), scene = Folder("found_scene");
    auto flat = [](uint32_t, uint32_t, uint32_t) { return (uint16_t)0; };
    WriteVolume(shape / "volumes" / "rust_spread.dds", 2, flat);
    WriteVolume(scene / "volumes" / "rust_spread.dds", 2, flat);
    WriteVolume(scene / "volumes" / "moss.dds", 2, flat);
    CHECK(std::filesystem::path(FindVolume("rust-spread", shape.string(), scene.string())) ==
          std::filesystem::weakly_canonical(shape / "volumes" / "rust_spread.dds"));
    CHECK(std::filesystem::path(FindVolume("moss", shape.string(), scene.string())) ==
          std::filesystem::weakly_canonical(scene / "volumes" / "moss.dds"));
    CHECK(std::filesystem::path(FindVolume("dents", shape.string(), scene.string())) ==
          std::filesystem::weakly_canonical(ContentPath("content/volumes/dents.dds")));
    CHECK(FindVolume("nothing", shape.string(), scene.string()).empty());
}

TEST_CASE("a shape that displaces by a volume no folder has is an error that names it") {
    std::filesystem::path folder = Folder("missing");
    Shape shape = WriteShape(folder / "lost.slime", R"((defn lost [] (displace :volume "nowhere" (sphere :r 0.3))))");
    CHECK(shape.Volumes() == std::vector<std::string>{"nowhere"});
    CHECK_THROWS_WITH_AS(GpuShapes({Object("Lost", shape, std::vector<uint32_t>{0})}), doctest::Contains("no volume 'nowhere'"), ShapeError);
}

TEST_CASE("a ball carved by a volume: the march stops on its surface, where (displacement) is how deep it is carved") {
    // A ball of radius 0.3, carved up to 3 mm deep where the rust is.
    std::filesystem::path folder = Folder("carved");
    Shape shape = WriteShape(folder / "pitted.slime", R"((defn pitted []
        (displace :volume "rust_spread" :amplitude -0.003 :coverage 0.5 :softness 0.2 :scale 0.2 (sphere :r 0.3))))");
    GpuShapes gpu({Object("Pitted", shape, std::vector<uint32_t>{0})});

    // Carving in leaves the box as it was.
    Aabb box = gpu.Bounds(0);
    CHECK(box.min.x == doctest::Approx(-0.3f));
    CHECK(box.max.y == doctest::Approx(0.3f));
    // Far from the band the surface can be in, the distance is the ball's.
    CHECK(gpu.Eval(0, {1, 0, 0}).distance == doctest::Approx(0.7f).epsilon(1e-5));

    std::vector<float3> directions = Directions(200), origins;
    for (float3 d : directions) origins.push_back(d * 0.5f);
    std::vector<float3> inward;
    for (float3 d : directions) inward.push_back(-d);
    std::vector<float> t = March(gpu, origins, inward);

    // Where each ray first meets the surface, found by sampling it every 0.02 mm: the march never steps past it, as its
    // distance is a strict underestimate and its hit the first change of sign. (It may stop short, on a sliver of surface
    // thinner than the samples are apart: on the surface, as the check below says.)
    const float kTexel = 0.2f / 256.0f;
    std::vector<float3> samples;
    const int kSamples = 250;
    for (size_t i = 0; i < directions.size(); ++i)
        for (int k = 0; k < kSamples; ++k) samples.push_back(directions[i] * (0.301f - 0.00002f * k));
    std::vector<ShapeValue> sampled = gpu.Eval(0, samples);
    int carved = 0, bare = 0, onSurface = 0;
    std::vector<float3> hits;
    for (size_t i = 0; i < directions.size(); ++i) {
        CAPTURE(i);
        int first = 0;
        while (first < kSamples && sampled[i * kSamples + first].distance > 0.0f) ++first;
        REQUIRE(first < kSamples);
        float surface = 0.199f + 0.00002f * first;  // from the origin, along the ray
        CHECK(t[i] <= surface + 0.00003f);

        // The hit is on the surface. Where the mask is flat, bare or wholly carved, the surface is carved as deep as the
        // displacement there says. (On a pit's wall, half a texel aside is all the depth: there the depth is not along
        // the ray.)
        float3 hit = origins[i] + inward[i] * t[i];
        hits.push_back(hit);
        ShapeValue at = gpu.Eval(0, hit);
        CHECK(at.displacement >= 0.0f);
        CHECK(at.displacement <= 1.0f);
        bool flat = at.displacement < 0.01f || at.displacement > 0.99f;
        onSurface += NearSurface(gpu, hit, kTexel) && (!flat || std::abs(Length(hit) - 0.3f + 0.003f * at.displacement) < kTexel);
        carved += at.displacement > 0.99f;
        bare += at.displacement < 0.01f;
    }
    CHECK(onSurface == (int)directions.size());
    // About half of it is carved, as :coverage 0.5 says.
    CHECK(carved > 60);
    CHECK(bare > 60);

    // The normal is the distance's gradient: what autodiff gives agrees with finite differences of the distance, but
    // on the few points where the mask's blend of texels has a crease.
    int agree = 0;
    const float h = 1e-4f;
    for (float3 p : hits) {
        float3 analytic = gpu.Eval(0, p).gradient;
        std::vector<ShapeValue> taps = gpu.Eval(0, std::vector<float3>{p + float3{h, 0, 0}, p - float3{h, 0, 0}, p + float3{0, h, 0},
                                                                       p - float3{0, h, 0}, p + float3{0, 0, h}, p - float3{0, 0, h}});
        float3 differences = {taps[0].distance - taps[1].distance, taps[2].distance - taps[3].distance, taps[4].distance - taps[5].distance};
        agree += Dot(Normalize(analytic), Normalize(differences)) > 0.99f;
    }
    CHECK(agree > (int)hits.size() * 9 / 10);
}

TEST_CASE("a displace inside a rotate turns with the part: the same spot of it reads the same at any angle") {
    std::filesystem::path folder = Folder("turned");
    Shape shape = WriteShape(folder / "spun.slime", R"((defn spun [(angle 0.0)]
        (rotate :axis [0 1 0] :deg angle
          (displace :volume "rust_spread" :amplitude -0.003 :coverage 0.5 :softness 0.2 :scale 0.2 (sphere :r 0.3)))))");
    GpuShapes gpu({Object("Spun", shape, std::vector<uint32_t>{0})});
    std::vector<float3> directions = Directions(40), origins, inward;
    for (float3 d : directions) {
        origins.push_back(d * 0.5f);
        inward.push_back(-d);
    }
    std::vector<float> t = March(gpu, origins, inward);
    std::vector<float3> hits;
    std::vector<ShapeValue> before;
    for (size_t i = 0; i < t.size(); ++i) {
        hits.push_back(origins[i] + inward[i] * t[i]);
        before.push_back(gpu.Eval(0, hits.back()));
    }

    // Turned 40 degrees about Y, by the right-hand rule: the spot at p is now at p turned.
    gpu.SetParams(0, {{"angle", 40.0f}});
    float c = std::cos(40.0f * 3.14159265f / 180.0f), s = std::sin(40.0f * 3.14159265f / 180.0f);
    for (size_t i = 0; i < hits.size(); ++i) {
        CAPTURE(i);
        float3 p = hits[i];
        float3 turned = {c * p.x + s * p.z, p.y, -s * p.x + c * p.z};
        ShapeValue after = gpu.Eval(0, turned);
        CHECK(std::abs(after.distance - before[i].distance) < 1e-5f);
        CHECK(std::abs(after.displacement - before[i].displacement) < 1e-3f);
    }
}

TEST_CASE("the march stops on a carved or raised surface at a pixel's tolerance, not at the band around it") {
    // A ball carved, and one raised, 1 cm where the mask is: hits taken as the renderer takes them, the distance below
    // half a millimeter (a pixel at about half a meter), lie on the surface the mask makes, not on the band about it:
    // every hit is on the surface. (A step of the tolerance may pass a sliver of the mask thinner than it: the hit is
    // then on the surface beyond.)
    for (float amplitude : {-0.01f, 0.01f}) {
        CAPTURE(amplitude);
        std::filesystem::path folder = Folder(amplitude < 0.0f ? "tolerance_carved" : "tolerance_raised");
        Shape shape = WriteShape(folder / "ball.slime", std::format(R"((defn ball []
            (displace :volume "rust_spread" :amplitude {} :coverage 0.5 :scale 0.2 (sphere :r 0.3))))",
                                                                    amplitude));
        GpuShapes gpu({Object("Ball", shape, std::vector<uint32_t>{0})});
        std::vector<float3> directions = Directions(200), origins, inward;
        for (float3 d : directions) {
            origins.push_back(d * 0.5f);
            inward.push_back(-d);
        }
        std::vector<float> t = March(gpu, origins, inward, 0.0005f);
        int moved = 0, onSurface = 0;
        for (size_t i = 0; i < t.size(); ++i) {
            float3 hit = origins[i] + inward[i] * t[i];
            ShapeValue at = gpu.Eval(0, hit);
            bool flat = at.displacement < 0.01f || at.displacement > 0.99f;
            onSurface += NearSurface(gpu, hit, 0.0015f) && (!flat || Length(hit) - 0.3f - amplitude * at.displacement < 0.0015f);
            moved += at.displacement > 0.99f;
        }
        CHECK(onSurface == (int)t.size());
        CHECK(moved > 40);
    }
}

TEST_CASE("the export meshes a shape displaced by a volume as the renderer draws it, its slots found by name") {
    // A ball carved 3 mm deep over half its surface, painted with a named slot: ShapeProbe, which the export asks for
    // distances, binds a Slime shape's slots by name and its Volume fields to the volume.
    std::filesystem::path folder = Folder("export");
    Shape shape = WriteShape(folder / "pitted.slime", R"((defn pitted []
        (paint @steel (displace :volume "rust_spread" :amplitude -0.003 :coverage 0.5 :scale 0.2 (sphere :r 0.3)))))");
    ShapeProbe probe({Object("Pitted", shape, MaterialNames{{"steel", "iron"}})});
    Aabb box = probe.Bounds(0);
    CHECK(box.max.x == doctest::Approx(0.3f));
    MeshSettings settings;
    settings.voxel = 0.001f;
    TriangleMesh mesh = MarchingCubes(
        box, settings, [&](const std::vector<float3>& points) { return probe.Distances(0, points); },
        [&](const BrickGrid& grid, const std::vector<uint32_t>& bricks) { return probe.BrickDistances(0, grid, bricks); });
    REQUIRE(!mesh.positions.empty());
    // Every vertex within the band the surface can be in, a cell's tolerance about it, and many carved deep.
    int deep = 0;
    for (float3 p : mesh.positions) {
        CHECK(Length(p) <= 0.3f + 0.001f);
        CHECK(Length(p) >= 0.297f - 0.001f);
        deep += Length(p) < 0.2975f;
    }
    CHECK(deep > (int)mesh.positions.size() / 10);
}
