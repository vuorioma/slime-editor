#include "core/Paths.h"

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>

#include <filesystem>

namespace {

// The folder of the running executable, with forward slashes.
const std::string& ExecutableDir() {
    static const std::string dir = [] {
        wchar_t path[MAX_PATH * 4];
        DWORD length = GetModuleFileNameW(nullptr, path, (DWORD)std::size(path));
        return std::filesystem::path(path, path + length).parent_path().generic_string();
    }();
    return dir;
}

// In a package, the folder beside the executable; else the folder the build gave.
std::string Choose(const char* packaged, const char* dev) { return Packaged() ? ExecutableDir() + "/" + packaged : dev; }

}  // namespace

bool Packaged() {
    static const bool packaged = [] {
        std::error_code error;
        return std::filesystem::is_directory(ExecutableDir() + "/shaders", error);
    }();
    return packaged;
}

std::string ContentPath(const std::string& relative) { return (Packaged() ? ExecutableDir() : std::string(ENGINE_ROOT_DIR)) + "/" + relative; }

const std::string& ShaderDir() {
    static const std::string dir = Choose("shaders", ENGINE_SHADER_DIR);
    return dir;
}

const std::string& ResourceDir() {
    static const std::string dir = Choose("resources", ENGINE_RESOURCE_DIR);
    return dir;
}

const std::string& CacheDir() {
    static const std::string dir = Choose("cache", ENGINE_CACHE_DIR);
    return dir;
}

const std::string& ObjectTextureDir() {
    static const std::string dir = Choose("objects", ENGINE_OBJECT_TEXTURE_DIR);
    return dir;
}

std::string TextureDir(const std::string& devDir) { return Packaged() ? ExecutableDir() + "/textures" : devDir; }

std::string SoundDir(const std::string& devDir) { return Packaged() ? ExecutableDir() + "/sounds" : devDir; }
