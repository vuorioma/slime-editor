#include "ShaderCompiler.h"

#include <algorithm>
#include <chrono>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <iterator>

namespace {

// Bump when what goes into compiled code changes outside the hashed inputs (the session options below).
constexpr uint64_t kShaderCacheVersion = 1;

void PrintDiagnostics(slang::IBlob* diagnostics) {
    if (diagnostics) fprintf(stderr, "%s\n", (const char*)diagnostics->getBufferPointer());
}

uint64_t Fnv1a(const void* data, size_t size, uint64_t hash) {
    auto bytes = (const uint8_t*)data;
    for (size_t i = 0; i < size; ++i) hash = (hash ^ bytes[i]) * 0x100000001B3ull;
    return hash;
}

// Strings are hashed with their terminator, so neighbours cannot run together.
uint64_t Fnv1a(const std::string& text, uint64_t hash) { return Fnv1a(text.c_str(), text.size() + 1, hash); }

std::string ReadFile(const std::filesystem::path& path) {
    std::ifstream in(path, std::ios::binary);
    return {std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>()};
}

// Every file under dir, by relative path and contents, in path order.
uint64_t HashDirectory(const std::filesystem::path& dir, uint64_t hash) {
    std::vector<std::filesystem::path> files;
    for (const auto& entry : std::filesystem::recursive_directory_iterator(dir))
        if (entry.is_regular_file()) files.push_back(entry.path());
    std::sort(files.begin(), files.end());
    for (const auto& file : files) {
        hash = Fnv1a(std::filesystem::relative(file, dir).generic_string(), hash);
        hash = Fnv1a(ReadFile(file), hash);
    }
    return hash;
}

}  // namespace

void ShaderCompiler::Init(const char* shaderDir, const std::string& cacheDir) {
    if (SLANG_FAILED(slang::createGlobalSession(m_globalSession.writeRef()))) Fatal("Failed to create Slang global session");

    m_cacheDir = cacheDir;
    if (!m_cacheDir.empty()) {
        m_inputsHash = Fnv1a(&kShaderCacheVersion, sizeof(kShaderCacheVersion), 0xCBF29CE484222325ull);
        m_inputsHash = Fnv1a(m_globalSession->getBuildTagString(), m_inputsHash);
        m_inputsHash = HashDirectory(shaderDir, m_inputsHash);
    }

    slang::TargetDesc target = {};
    target.format = SLANG_DXIL;
    target.profile = m_globalSession->findProfile("sm_6_6");

    const char* searchPaths[] = {shaderDir};
    slang::SessionDesc desc = {};
    desc.targets = &target;
    desc.targetCount = 1;
    desc.searchPaths = searchPaths;
    desc.searchPathCount = 1;
    // Matches the row-major storage of float4x4 in core/Math.h.
    desc.defaultMatrixLayoutMode = SLANG_MATRIX_LAYOUT_ROW_MAJOR;
    if (SLANG_FAILED(m_globalSession->createSession(desc, m_session.writeRef()))) Fatal("Failed to create Slang session");
}

void ShaderCompiler::AddSourceModule(const char* moduleName, const std::string& source) {
    Slang::ComPtr<slang::IBlob> diagnostics;
    std::string path = std::string(moduleName) + ".slang";
    slang::IModule* module = m_session->loadModuleFromSourceString(moduleName, path.c_str(), source.c_str(), diagnostics.writeRef());
    PrintDiagnostics(diagnostics);
    if (!module) Fatal("Failed to load generated shader module '%s'", moduleName);
    m_inputsHash = Fnv1a(source, Fnv1a(moduleName, m_inputsHash));
}

std::vector<uint8_t> ShaderCompiler::Compile(const char* moduleName, const char* entryPoint) {
    if (m_cacheDir.empty()) return CompileUncached(moduleName, entryPoint);

    uint64_t key = Fnv1a(entryPoint, Fnv1a(moduleName, m_inputsHash));
    char name[48];
    snprintf(name, sizeof(name), "%016llx.dxil", (unsigned long long)key);
    std::filesystem::path path = std::filesystem::path(m_cacheDir) / "shaders" / name;
    std::string cached = ReadFile(path);
    if (!cached.empty()) {
        printf("Shader %s:%s read from the cache\n", moduleName, entryPoint);
        return {cached.begin(), cached.end()};
    }

    auto start = std::chrono::steady_clock::now();
    std::vector<uint8_t> code = CompileUncached(moduleName, entryPoint);
    double seconds = std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count();
    printf("Shader %s:%s compiled in %.2f s, cached\n", moduleName, entryPoint, seconds);

    // Written under another name and then renamed, so a cut-short write is never read as code.
    std::error_code ignored;
    std::filesystem::create_directories(path.parent_path(), ignored);
    std::filesystem::path part = path;
    part += ".part";
    {
        std::ofstream out(part, std::ios::binary);
        out.write((const char*)code.data(), (std::streamsize)code.size());
    }
    std::filesystem::rename(part, path, ignored);
    return code;
}

std::vector<uint8_t> ShaderCompiler::CompileUncached(const char* moduleName, const char* entryPoint) {
    Slang::ComPtr<slang::IBlob> diagnostics;

    slang::IModule* module = m_session->loadModule(moduleName, diagnostics.writeRef());
    PrintDiagnostics(diagnostics);
    if (!module) Fatal("Failed to load shader module '%s'", moduleName);

    Slang::ComPtr<slang::IEntryPoint> entry;
    if (SLANG_FAILED(module->findEntryPointByName(entryPoint, entry.writeRef())))
        Fatal("Entry point '%s' not found in '%s'", entryPoint, moduleName);

    slang::IComponentType* components[] = {module, entry};
    Slang::ComPtr<slang::IComponentType> program;
    SlangResult result = m_session->createCompositeComponentType(components, 2, program.writeRef(), diagnostics.writeRef());
    PrintDiagnostics(diagnostics);
    if (SLANG_FAILED(result)) Fatal("Failed to compose '%s:%s'", moduleName, entryPoint);

    Slang::ComPtr<slang::IComponentType> linked;
    result = program->link(linked.writeRef(), diagnostics.writeRef());
    PrintDiagnostics(diagnostics);
    if (SLANG_FAILED(result)) Fatal("Failed to link '%s:%s'", moduleName, entryPoint);

    Slang::ComPtr<slang::IBlob> code;
    result = linked->getEntryPointCode(0, 0, code.writeRef(), diagnostics.writeRef());
    PrintDiagnostics(diagnostics);
    if (SLANG_FAILED(result)) Fatal("Failed to compile '%s:%s'", moduleName, entryPoint);

    auto bytes = (const uint8_t*)code->getBufferPointer();
    return {bytes, bytes + code->getBufferSize()};
}
