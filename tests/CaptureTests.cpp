// A picture test: the hello example renders a fixed view (a scripted run steps a fixed time and takes no input, so
// it draws the same frames every time), and its capture is compared with the one kept in tests/captures/. Set
// ENGINE_UPDATE_CAPTURES to write the kept capture anew, after a change that is meant to change the picture.

#include <doctest/doctest.h>

#include <windows.h>

#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <string>
#include <vector>

namespace {

struct Image {
    int32_t width = 0, height = 0;
    std::vector<uint8_t> pixels;  // 24-bit BMP rows
};

Image ReadBmp(const std::filesystem::path& path) {
    std::ifstream in(path, std::ios::binary);
    std::vector<uint8_t> data{std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>()};
    Image image;
    if (data.size() < 54) return image;
    uint32_t offset;
    memcpy(&offset, &data[10], 4);
    memcpy(&image.width, &data[18], 4);
    memcpy(&image.height, &data[22], 4);
    image.pixels.assign(data.begin() + offset, data.end());
    return image;
}

std::filesystem::path BinFolder() {
    wchar_t path[MAX_PATH];
    GetModuleFileNameW(nullptr, path, MAX_PATH);
    return std::filesystem::path(path).parent_path();
}

}  // namespace

TEST_CASE("hello renders the picture it is known by") {
    std::filesystem::path exe = BinFolder() / "hello.exe";
    if (!std::filesystem::exists(exe)) {
        MESSAGE("hello.exe is not built: the picture is not checked");
        return;
    }
    std::filesystem::path folder = std::filesystem::temp_directory_path() / "engine_capture_test";
    std::filesystem::remove_all(folder);
    std::filesystem::create_directories(folder);
    // Long enough for a sun visibility bake that is not cached to finish before the last frame.
    std::string command = "\"\"" + exe.string() + "\" --frames 150 --size 480x360 --upscaler off --no-vsync --capture \"" + folder.string() + "\" > nul 2>&1\"";
    REQUIRE(std::system(command.c_str()) == 0);
    std::filesystem::path captured = folder / "upscaler0_skip0_view0.bmp";
    REQUIRE(std::filesystem::exists(captured));

    std::filesystem::path kept = std::filesystem::path(ENGINE_ROOT_DIR) / "tests" / "captures" / "hello.bmp";
    if (std::getenv("ENGINE_UPDATE_CAPTURES")) {
        std::filesystem::create_directories(kept.parent_path());
        std::filesystem::copy_file(captured, kept, std::filesystem::copy_options::overwrite_existing);
        MESSAGE("wrote " << kept.string());
    }
    Image now = ReadBmp(captured), before = ReadBmp(kept);
    REQUIRE(before.width > 0);
    REQUIRE(now.width == before.width);
    REQUIRE(now.height == before.height);
    REQUIRE(now.pixels.size() == before.pixels.size());
    // Drivers and GPUs round differently, so the pictures need not be equal: nearly so, on average and pixel by pixel.
    double total = 0;
    size_t wrong = 0;
    for (size_t i = 0; i < now.pixels.size(); ++i) {
        int difference = std::abs((int)now.pixels[i] - (int)before.pixels[i]);
        total += difference;
        if (difference > 32) ++wrong;
    }
    CHECK(total / (double)now.pixels.size() < 2.0);
    CHECK((double)wrong / (double)now.pixels.size() < 0.01);
}
