#include "ShaderCompiler.h"

#include <algorithm>
#include <chrono>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <thread>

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
    m_shaderDir = shaderDir;
    m_main = CreateSession();

    m_cacheDir = cacheDir;
    if (!m_cacheDir.empty()) {
        m_inputsHash = Fnv1a(&kShaderCacheVersion, sizeof(kShaderCacheVersion), 0xCBF29CE484222325ull);
        m_inputsHash = Fnv1a(m_main.global->getBuildTagString(), m_inputsHash);
        m_inputsHash = HashDirectory(shaderDir, m_inputsHash);
    }
}

ShaderCompiler::Session ShaderCompiler::CreateSession() const {
    Session s;
    if (SLANG_FAILED(slang::createGlobalSession(s.global.writeRef()))) Fatal("Failed to create Slang global session");

    slang::TargetDesc target = {};
    target.format = SLANG_DXIL;
    target.profile = s.global->findProfile("sm_6_6");

    const char* searchPaths[] = {m_shaderDir.c_str()};
    slang::SessionDesc desc = {};
    desc.targets = &target;
    desc.targetCount = 1;
    desc.searchPaths = searchPaths;
    desc.searchPathCount = 1;
    // Matches the row-major storage of float4x4 in core/Math.h.
    desc.defaultMatrixLayoutMode = SLANG_MATRIX_LAYOUT_ROW_MAJOR;
    if (SLANG_FAILED(s.global->createSession(desc, s.session.writeRef()))) Fatal("Failed to create Slang session");
    for (const auto& [name, source] : m_sourceModules) LoadSourceModule(s.session, name, source);
    return s;
}

void ShaderCompiler::LoadSourceModule(slang::ISession* session, const std::string& moduleName, const std::string& source) {
    Slang::ComPtr<slang::IBlob> diagnostics;
    std::string path = moduleName + ".slang";
    slang::IModule* module = session->loadModuleFromSourceString(moduleName.c_str(), path.c_str(), source.c_str(), diagnostics.writeRef());
    PrintDiagnostics(diagnostics);
    if (!module) Fatal("Failed to load generated shader module '%s'", moduleName.c_str());
}

void ShaderCompiler::AddSourceModule(const char* moduleName, const std::string& source) {
    LoadSourceModule(m_main.session, moduleName, source);
    m_sourceModules.emplace_back(moduleName, source);
    m_inputsHash = Fnv1a(source, Fnv1a(moduleName, m_inputsHash));
}

std::string ShaderCompiler::CachePath(const char* moduleName, const char* entryPoint) const {
    if (m_cacheDir.empty()) return {};
    uint64_t key = Fnv1a(entryPoint, Fnv1a(moduleName, m_inputsHash));
    char name[48];
    snprintf(name, sizeof(name), "%016llx.dxil", (unsigned long long)key);
    return (std::filesystem::path(m_cacheDir) / "shaders" / name).string();
}

bool ShaderCompiler::ReadCached(const std::string& path, std::vector<uint8_t>& code) {
    if (path.empty()) return false;
    std::string cached = ReadFile(path);
    code.assign(cached.begin(), cached.end());
    return !code.empty();
}

void ShaderCompiler::WriteCached(const std::string& path, const std::vector<uint8_t>& code) {
    if (path.empty()) return;
    // Written under another name and then renamed, so a cut-short write is never read as code.
    std::error_code ignored;
    std::filesystem::create_directories(std::filesystem::path(path).parent_path(), ignored);
    std::string part = path + ".part";
    {
        std::ofstream out(part, std::ios::binary);
        out.write((const char*)code.data(), (std::streamsize)code.size());
    }
    std::filesystem::rename(part, path, ignored);
}

std::vector<uint8_t> ShaderCompiler::Compile(const char* moduleName, const char* entryPoint) {
    return CompileAll({{moduleName, entryPoint}})[0];
}

std::vector<std::vector<uint8_t>> ShaderCompiler::CompileAll(const std::vector<std::pair<std::string, std::string>>& entries) {
    std::vector<std::vector<uint8_t>> codes(entries.size());
    std::vector<size_t> missing;
    for (size_t i = 0; i < entries.size(); ++i) {
        const auto& [moduleName, entryPoint] = entries[i];
        if (ReadCached(CachePath(moduleName.c_str(), entryPoint.c_str()), codes[i]))
            printf("Shader %s:%s read from the cache\n", moduleName.c_str(), entryPoint.c_str());
        else
            missing.push_back(i);
    }

    auto compile = [&](size_t i, slang::ISession* session) {
        const auto& [moduleName, entryPoint] = entries[i];
        auto start = std::chrono::steady_clock::now();
        codes[i] = CompileWith(session, moduleName.c_str(), entryPoint.c_str());
        double seconds = std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count();
        WriteCached(CachePath(moduleName.c_str(), entryPoint.c_str()), codes[i]);
        printf("Shader %s:%s compiled in %.2f s%s\n", moduleName.c_str(), entryPoint.c_str(), seconds, m_cacheDir.empty() ? "" : ", cached");
    };
    // One on this thread with the main session; any others each on a thread with a new one.
    if (missing.size() == 1) {
        compile(missing[0], m_main.session);
    } else if (!missing.empty()) {
        std::vector<std::thread> threads;
        for (size_t i : missing)
            threads.emplace_back([&, i] {
                Session session = CreateSession();
                compile(i, session.session);
            });
        for (std::thread& thread : threads) thread.join();
    }
    return codes;
}

std::vector<uint8_t> ShaderCompiler::CompileWith(slang::ISession* session, const char* moduleName, const char* entryPoint) {
    Slang::ComPtr<slang::IBlob> diagnostics;

    slang::IModule* module = session->loadModule(moduleName, diagnostics.writeRef());
    PrintDiagnostics(diagnostics);
    if (!module) Fatal("Failed to load shader module '%s'", moduleName);

    Slang::ComPtr<slang::IEntryPoint> entry;
    if (SLANG_FAILED(module->findEntryPointByName(entryPoint, entry.writeRef())))
        Fatal("Entry point '%s' not found in '%s'", entryPoint, moduleName);

    slang::IComponentType* components[] = {module, entry};
    Slang::ComPtr<slang::IComponentType> program;
    SlangResult result = session->createCompositeComponentType(components, 2, program.writeRef(), diagnostics.writeRef());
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

