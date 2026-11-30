#include "core/SkyMap.h"

#include <doctest/doctest.h>
#include <tinyexr.h>

#include <filesystem>
#include <fstream>

namespace {

void CheckNear(float3 a, float3 b, float epsilon) {
    CHECK(a.x == doctest::Approx(b.x).epsilon(epsilon));
    CHECK(a.y == doctest::Approx(b.y).epsilon(epsilon));
    CHECK(a.z == doctest::Approx(b.z).epsilon(epsilon));
}

SkyMap UniformSky(uint32_t width, uint32_t height, float3 radiance) {
    SkyMap sky;
    sky.width = width;
    sky.height = height;
    sky.texels.assign((size_t)width * height, radiance);
    return sky;
}

float3 Evaluate(const std::array<float3, 9>& c, float3 n) {
    float basis[9] = {1.0f, n.x, n.y, n.z, n.x * n.y, n.y * n.z, n.z * n.x, 3.0f * n.y * n.y - 1.0f, n.z * n.z - n.x * n.x};
    float3 result;
    for (int i = 0; i < 9; ++i) result += c[i] * basis[i];
    return result;
}

std::string WriteFile(const char* name, const std::string& header, const std::vector<uint8_t>& pixels) {
    std::string path = (std::filesystem::temp_directory_path() / name).string();
    std::ofstream file(path, std::ios::binary);
    file << header;
    file.write((const char*)pixels.data(), (std::streamsize)pixels.size());
    return path;
}

}  // namespace

TEST_CASE("sky directions and uvs round trip") {
    CheckNear(SkyDirection({0.5f, 0.5f}), {0, 0, -1}, 1e-5f);
    CheckNear(SkyDirection({0.75f, 0.5f}), {1, 0, 0}, 1e-5f);
    CHECK(SkyDirection({0.3f, 0.0f}).y == doctest::Approx(1.0f));
    float3 d = Normalize(float3{0.3f, 0.5f, -0.8f});
    CheckNear(SkyDirection(SkyUv(d)), d, 1e-5f);
}

TEST_CASE("texel solid angles cover the sphere") {
    SkyMap sky = UniformSky(64, 32, {});
    float total = 0.0f;
    for (uint32_t y = 0; y < sky.height; ++y) total += TexelSolidAngle(sky, y) * (float)sky.width;
    CHECK(total == doctest::Approx(4.0f * kPi).epsilon(1e-3));
}

TEST_CASE("a uniform sky lights every normal with its radiance") {
    std::array<float3, 9> c = SkyIrradiance(UniformSky(128, 64, {0.5f, 1.0f, 2.0f}));
    for (float3 n : {float3{0, 1, 0}, float3{0, -1, 0}, Normalize(float3{1, 1, -1})}) CheckNear(Evaluate(c, n), {0.5f, 1.0f, 2.0f}, 1e-2f);
}

TEST_CASE("an upper-hemisphere sky lights up-facing surfaces and not down-facing ones") {
    SkyMap sky = UniformSky(128, 64, {});
    for (uint32_t y = 0; y < sky.height / 2; ++y)
        for (uint32_t x = 0; x < sky.width; ++x) sky.At(x, y) = {1, 1, 1};
    std::array<float3, 9> c = SkyIrradiance(sky);
    // Band 2 only approximates the hemisphere's edge, so allow a little ringing.
    CHECK(Evaluate(c, {0, 1, 0}).x == doctest::Approx(1.0f).epsilon(0.1));
    CHECK(Evaluate(c, {1, 0, 0}).x == doctest::Approx(0.5f).epsilon(0.05));
    CHECK(std::fabs(Evaluate(c, {0, -1, 0}).x) < 0.1f);
}

TEST_CASE("the sun is cut out of the sky into a directional light") {
    SkyMap sky = UniformSky(64, 32, {0.1f, 0.1f, 0.1f});
    sky.At(40, 10) = {1000, 800, 600};
    float solidAngle = TexelSolidAngle(sky, 10);
    float luminance = 0.2126f * 1000 + 0.7152f * 800 + 0.0722f * 600;

    SkySun sun = ExtractSun(sky, 5.0f);
    CheckNear(sun.direction, SkyDirection({40.5f / 64, 10.5f / 32}), 1e-4f);
    float kept = 5.0f / luminance;
    CheckNear(sun.color, float3{1000, 800, 600} * ((1.0f - kept) * solidAngle / kPi), 1e-4f);
    CheckNear(sky.At(40, 10), float3{1000, 800, 600} * kept, 1e-4f);
    CheckNear(sky.At(0, 0), {0.1f, 0.1f, 0.1f}, 1e-6f);
}

TEST_CASE("a sky without bright texels has no sun") {
    SkyMap sky = UniformSky(16, 8, {1, 1, 1});
    CHECK(ExtractSun(sky, 5.0f).color == float3{});
}

TEST_CASE("downsampling averages 2x2 blocks") {
    SkyMap sky = UniformSky(4, 2, {});
    sky.At(0, 0) = {4, 0, 0};
    sky.At(3, 1) = {0, 8, 0};
    SkyMap next = Downsample(sky);
    CHECK(next.width == 2);
    CHECK(next.height == 1);
    CheckNear(next.At(0, 0), {1, 0, 0}, 1e-6f);
    CheckNear(next.At(1, 0), {0, 2, 0}, 1e-6f);
}

TEST_CASE("flat .hdr scanlines decode") {
    std::string path = WriteFile("sky_flat.hdr", "#?RADIANCE\nFORMAT=32-bit_rle_rgbe\n\n-Y 1 +X 2\n",
                                 {128, 64, 0, 129, 0, 0, 0, 0});
    SkyMap sky;
    std::string error;
    REQUIRE(LoadHdr(path, sky, error));
    CHECK(sky.width == 2);
    CHECK(sky.height == 1);
    CheckNear(sky.At(0, 0), {1.0f, 0.5f, 0.0f}, 1e-6f);
    CheckNear(sky.At(1, 0), {}, 1e-6f);
}

TEST_CASE("run-length .hdr scanlines decode") {
    // Width 8: R is a run of 8, G is 8 literals, B a run of 8, E a run of 8.
    std::vector<uint8_t> pixels = {2, 2, 0, 8, 128 + 8, 128, 8, 0, 16, 32, 48, 64, 80, 96, 112, 128 + 8, 0, 128 + 8, 129};
    std::string path = WriteFile("sky_rle.hdr", "#?RADIANCE\n\n-Y 1 +X 8\n", pixels);
    SkyMap sky;
    std::string error;
    REQUIRE(LoadHdr(path, sky, error));
    CheckNear(sky.At(0, 0), {1.0f, 0.0f, 0.0f}, 1e-6f);
    CheckNear(sky.At(7, 0), {1.0f, 112.0f / 128.0f, 0.0f}, 1e-6f);
}

TEST_CASE("a truncated .hdr file is rejected") {
    std::string path = WriteFile("sky_truncated.hdr", "#?RADIANCE\n\n-Y 2 +X 2\n", {128, 64, 0, 129});
    SkyMap sky;
    std::string error;
    CHECK_FALSE(LoadHdr(path, sky, error));
    CHECK(!error.empty());
}

TEST_CASE(".exr skies decode, and the extension picks the reader") {
    // Two by one, RGB as half floats; tinyexr (built into the engine core) writes it.
    const float rgb[] = {1.0f, 0.5f, 0.0f, 2.0f, 4.0f, 8.0f};
    std::string path = (std::filesystem::temp_directory_path() / "sky.exr").string();
    const char* message = nullptr;
    REQUIRE(SaveEXR(rgb, 2, 1, 3, 1, path.c_str(), &message) == TINYEXR_SUCCESS);
    SkyMap sky;
    std::string error;
    REQUIRE(LoadSkyMap(path, sky, error));
    CHECK(sky.width == 2);
    CHECK(sky.height == 1);
    CheckNear(sky.At(0, 0), {1.0f, 0.5f, 0.0f}, 1e-6f);
    CheckNear(sky.At(1, 0), {2.0f, 4.0f, 8.0f}, 1e-6f);
}

TEST_CASE("a sky that is not .hdr or .exr is rejected") {
    SkyMap sky;
    std::string error;
    CHECK_FALSE(LoadSkyMap("sky.png", sky, error));
    CHECK(!error.empty());
}
