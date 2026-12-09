#include "ShaderCompiler.h"

#include <algorithm>
#include <chrono>
#include <condition_variable>
#include <exception>
#include <format>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <map>
#include <mutex>
#include <thread>

namespace {

// Bump when what goes into compiled code changes outside the hashed inputs (the session options below).
constexpr uint64_t kShaderCacheVersion = 1;

std::string Text(slang::IBlob* diagnostics) { return diagnostics ? (const char*)diagnostics->getBufferPointer() : ""; }

// Warnings, when the step they come from worked.
void PrintDiagnostics(slang::IBlob* diagnostics) {
    if (diagnostics) fprintf(stderr, "%s\n", (const char*)diagnostics->getBufferPointer());
}

// The step failed: its diagnostics are the error, under what it was.
[[noreturn]] void Fail(const std::string& what, slang::IBlob* diagnostics) {
    std::string text = Text(diagnostics);
    while (!text.empty() && (text.back() == '\n' || text.back() == '\r')) text.pop_back();
    throw ShaderError(text.empty() ? what : what + "\n" + text);
}

double SecondsSince(std::chrono::steady_clock::time_point start) {
    return std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count();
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

// The library threads: each takes the next job of the batch under way, with a session of its own.
struct ShaderCompiler::LibraryWorker {
    Session session;
    std::map<std::string, uint64_t> loaded;  // source modules loaded into the session, by name: their source's hash
};

struct ShaderCompiler::LibraryPool {
    struct Batch {
        const std::vector<LibraryJob>* jobs = nullptr;
        std::vector<size_t> missing;  // the jobs to compile
        size_t next = 0;
        size_t remaining = 0;
        std::vector<std::vector<uint8_t>>* codes = nullptr;
        std::vector<std::string> errors;  // per job of missing
    };
    std::vector<std::thread> threads;
    std::mutex lock;
    std::condition_variable wake;
    std::condition_variable done;
    Batch* batch = nullptr;
    bool stopping = false;
    std::mutex calls;  // one CompileLibraries at a time
};

ShaderCompiler::ShaderCompiler() = default;

ShaderCompiler::~ShaderCompiler() {
    if (!m_pool) return;
    {
        std::lock_guard lock(m_pool->lock);
        m_pool->stopping = true;
    }
    m_pool->wake.notify_all();
    for (std::thread& thread : m_pool->threads) thread.join();
}

void ShaderCompiler::StartLibraryWorkers() {
    if (m_pool) return;
    m_pool = std::make_unique<LibraryPool>();
    // A session holds the Slang core module and the shape library: a thread costs memory as well as time to start.
    unsigned count = std::clamp(std::thread::hardware_concurrency(), 1u, 16u);
    for (unsigned i = 0; i < count; ++i) m_pool->threads.emplace_back([this] { RunLibraryWorker(); });
}

void ShaderCompiler::RunLibraryWorker() {
    LibraryWorker worker;
    auto warm = [&] {
        worker.session = CreateSession({}, "lib_6_6");
        worker.loaded.clear();
        Slang::ComPtr<slang::IBlob> diagnostics;
        worker.session.session->loadModule("march/shapes", diagnostics.writeRef());
    };
    try {
        warm();
    } catch (const std::exception& error) {
        fprintf(stderr, "%s\n", error.what());
    }
    LibraryPool& pool = *m_pool;
    std::unique_lock lock(pool.lock);
    while (true) {
        pool.wake.wait(lock, [&] { return pool.stopping || (pool.batch && pool.batch->next < pool.batch->missing.size()); });
        if (pool.stopping) return;
        LibraryPool::Batch& batch = *pool.batch;
        size_t m = batch.next++;
        lock.unlock();
        size_t i = batch.missing[m];
        try {
            const LibraryJob& job = (*batch.jobs)[i];
            // A module loaded before with other source (a shape file that changed) makes the session again.
            for (const Module& module : job.modules) {
                auto found = worker.loaded.find(module.name);
                if (found != worker.loaded.end() && found->second != Fnv1a(module.source, 0)) {
                    warm();
                    break;
                }
            }
            (*batch.codes)[i] = CompileLibrary(worker, job);
        } catch (const std::exception& error) {
            batch.errors[m] = error.what();
        }
        lock.lock();
        if (--batch.remaining == 0) pool.done.notify_all();
    }
}

std::vector<uint8_t> ShaderCompiler::CompileLibrary(LibraryWorker& worker, const LibraryJob& job) const {
    auto start = std::chrono::steady_clock::now();
    for (const Module& module : job.modules) {
        if (worker.loaded.contains(module.name)) continue;
        LoadSourceModule(worker.session.session, module);
        worker.loaded[module.name] = Fnv1a(module.source, 0);
    }
    std::vector<uint8_t> code = CompileWith(worker.session.session, job.module.c_str(), job.entry.c_str());
    WriteCached(CachePath(job.module.c_str(), job.entry.c_str(), InputsHash(job.modules)), code);
    if (m_timing) printf("Timing: library %s:%s compiled in %.2f s\n", job.module.c_str(), job.entry.c_str(), SecondsSince(start));
    return code;
}

std::vector<std::vector<uint8_t>> ShaderCompiler::CompileLibraries(const std::vector<LibraryJob>& jobs) {
    StartLibraryWorkers();
    std::lock_guard calls(m_pool->calls);
    std::vector<std::vector<uint8_t>> codes(jobs.size());
    LibraryPool::Batch batch;
    batch.jobs = &jobs;
    batch.codes = &codes;
    for (size_t i = 0; i < jobs.size(); ++i)
        if (m_timing || !ReadCached(CachePath(jobs[i].module.c_str(), jobs[i].entry.c_str(), InputsHash(jobs[i].modules)), codes[i]))
            batch.missing.push_back(i);
    if (batch.missing.empty()) return codes;
    batch.remaining = batch.missing.size();
    batch.errors.resize(batch.missing.size());
    {
        std::unique_lock lock(m_pool->lock);
        m_pool->batch = &batch;
        m_pool->wake.notify_all();
        m_pool->done.wait(lock, [&] { return batch.remaining == 0; });
        m_pool->batch = nullptr;
    }
    for (const std::string& error : batch.errors)
        if (!error.empty()) throw ShaderError(error);
    return codes;
}

void ShaderCompiler::Init(const char* shaderDir, const std::string& cacheDir, const Defines& defines) {
    m_shaderDir = shaderDir;
    m_defines = defines;
    m_timing = getenv("ENGINE_SHADER_TIMING") != nullptr;
    m_main = CreateSession(m_sourceModules);

    m_cacheDir = cacheDir;
    if (!m_cacheDir.empty()) {
        m_baseHash = Fnv1a(&kShaderCacheVersion, sizeof(kShaderCacheVersion), 0xCBF29CE484222325ull);
        m_baseHash = Fnv1a(m_main.global->getBuildTagString(), m_baseHash);
        m_baseHash = HashDirectory(shaderDir, m_baseHash);
        for (const auto& [name, value] : m_defines) m_baseHash = Fnv1a(value, Fnv1a(name, m_baseHash));
    }
    m_inputsHash = InputsHash(m_sourceModules);
}

uint64_t ShaderCompiler::InputsHash(const Modules& modules) const {
    uint64_t hash = m_baseHash;
    for (const Module& module : modules) hash = Fnv1a(module.source, Fnv1a(module.name, hash));
    return hash;
}

ShaderCompiler::Session ShaderCompiler::CreateSession(const Modules& modules, const char* profile) const {
    Session s;
    if (SLANG_FAILED(slang::createGlobalSession(s.global.writeRef()))) Fatal("Failed to create Slang global session");

    // Target 0 is DXIL. In timing mode target 1 is HLSL: the same code generation without DXC, timed apart.
    slang::TargetDesc targets[2] = {};
    targets[0].format = SLANG_DXIL;
    targets[0].profile = s.global->findProfile(profile);
    targets[1].format = SLANG_HLSL;
    targets[1].profile = targets[0].profile;

    const char* searchPaths[] = {m_shaderDir.c_str()};
    std::vector<slang::PreprocessorMacroDesc> macros;
    for (const auto& [name, value] : m_defines) macros.push_back({name.c_str(), value.c_str()});
    slang::SessionDesc desc = {};
    desc.targets = targets;
    desc.targetCount = m_timing ? 2 : 1;
    desc.searchPaths = searchPaths;
    desc.searchPathCount = 1;
    desc.preprocessorMacros = macros.data();
    desc.preprocessorMacroCount = (SlangInt)macros.size();
    // Matches the row-major storage of float4x4 in core/Math.h.
    desc.defaultMatrixLayoutMode = SLANG_MATRIX_LAYOUT_ROW_MAJOR;
    if (SLANG_FAILED(s.global->createSession(desc, s.session.writeRef()))) Fatal("Failed to create Slang session");
    for (const Module& module : modules) LoadSourceModule(s.session, module);
    return s;
}

void ShaderCompiler::LoadSourceModule(slang::ISession* session, const Module& module) const {
    Slang::ComPtr<slang::IBlob> diagnostics;
    std::string path = module.path.empty() ? module.name + ".slang" : module.path;
    auto start = std::chrono::steady_clock::now();
    slang::IModule* loaded = session->loadModuleFromSourceString(module.name.c_str(), path.c_str(), module.source.c_str(), diagnostics.writeRef());
    if (m_timing) printf("Timing: source module %s (%zu bytes) loaded in %.2f s\n", module.name.c_str(), module.source.size(), SecondsSince(start));
    if (!loaded) Fail(std::format("{} does not compile", path), diagnostics);
    PrintDiagnostics(diagnostics);
}

std::vector<ShapeLayout> ShaderCompiler::ReflectShapes(const Modules& files, const std::vector<const Shape*>& shapes) const {
    if (shapes.empty()) return {};
    Session session = CreateSession(files);
    std::vector<ShapeLayout> layouts;
    for (const Shape* shape : shapes) layouts.push_back(ReflectShape(session.session, *shape));
    return layouts;
}

void ShaderCompiler::AddSourceModule(const std::string& moduleName, const std::string& source, const std::string& path) {
    Module module = {moduleName, source, path};
    LoadSourceModule(m_main.session, module);
    m_sourceModules.push_back(std::move(module));
    m_inputsHash = InputsHash(m_sourceModules);
}

void ShaderCompiler::ClearSourceModules() {
    // A session keeps the modules loaded into it, so a new one starts without them.
    m_sourceModules.clear();
    m_main = CreateSession(m_sourceModules);
    m_inputsHash = InputsHash(m_sourceModules);
}

ShapeLayout ShaderCompiler::ReflectShape(slang::ISession* session, const std::string& moduleName, const std::string& type) {
    Slang::ComPtr<slang::IBlob> diagnostics;
    // A module of the shader directory is named as it is imported (sdf.primitives) and found by its path (sdf/primitives).
    std::string path = moduleName;
    std::replace(path.begin(), path.end(), '.', '/');
    slang::IModule* module = session->loadModule(path.c_str(), diagnostics.writeRef());
    if (!module) Fail(std::format("the shape module {} is not loaded", moduleName), diagnostics);
    std::string file = module->getFilePath() ? module->getFilePath() : moduleName + ".slang";

    // The shape is the struct with a Params struct in it. A shape in parts has kParts as well, and one with a shadow
    // shape a shadow function.
    ShapeLayout layout;
    layout.module = moduleName;
    slang::DeclReflection* params = nullptr;
    for (slang::DeclReflection* decl : module->getModuleReflection()->getChildren()) {
        if (decl->getKind() != slang::DeclReflection::Kind::Struct || (!type.empty() && type != decl->getName())) continue;
        slang::DeclReflection* found = nullptr;
        slang::VariableReflection* parts = nullptr;
        bool shadow = false;
        for (slang::DeclReflection* member : decl->getChildren()) {
            std::string name = member->getName() ? member->getName() : "";
            if (member->getKind() == slang::DeclReflection::Kind::Struct && name == "Params") found = member;
            if (member->getKind() == slang::DeclReflection::Kind::Variable && name == "kParts") parts = member->asVariable();
            if (member->getKind() == slang::DeclReflection::Kind::Func && name == "shadow") shadow = true;
        }
        if (!found) continue;
        if (params) throw ShaderError(std::format("{}: {} and {} both have Params: a file holds one shape", file, layout.type, decl->getName()));
        layout.type = decl->getName();
        layout.shadow = shadow;
        params = found;
        if (parts) {
            Slang::ComPtr<ISlangBlob> value;
            if (SLANG_FAILED(parts->getDefaultValueBlob(value.writeRef())) || !value || value->getBufferSize() != 4)
                throw ShaderError(std::format("{}: {}.kParts is not a static const uint with a value", file, layout.type));
            layout.parts = *(const uint32_t*)value->getBufferPointer();
            if (layout.parts == 0) throw ShaderError(std::format("{}: {}.kParts is 0: a shape in parts has one at least", file, layout.type));
        }
    }
    if (!params && !type.empty()) throw ShaderError(std::format("{}: no shape {} in the module", file, type));
    if (!params)
        throw ShaderError(std::format("{}: no shape in the file: it needs a struct with Params, bounds and eval (IShape in sdf/core.slang)", file));

    slang::TypeReflection* paramsType = params->getType();
    uint32_t offset = 0;
    for (unsigned int i = 0; i < paramsType->getFieldCount(); ++i) {
        slang::VariableReflection* variable = paramsType->getFieldByIndex(i);
        slang::TypeReflection* fieldType = variable->getType();
        ParamField field;
        field.name = variable->getName();
        field.offset = offset;
        slang::TypeReflection* scalar = fieldType;
        bool known = true;
        if (fieldType->getKind() == slang::TypeReflection::Kind::Vector) {
            field.components = (uint32_t)fieldType->getElementCount();
            scalar = fieldType->getElementType();
        }
        if (fieldType->getKind() == slang::TypeReflection::Kind::Struct && std::string(fieldType->getName()) == "Bone") {
            field.type = ParamField::Type::Bone;
        } else if (scalar->getKind() == slang::TypeReflection::Kind::Scalar) {
            switch (scalar->getScalarType()) {
                case slang::TypeReflection::ScalarType::Float32: field.type = ParamField::Type::Float; break;
                case slang::TypeReflection::ScalarType::Int32: field.type = ParamField::Type::Int; break;
                case slang::TypeReflection::ScalarType::UInt32: field.type = ParamField::Type::Uint; break;
                default: known = false;
            }
        } else {
            known = false;
        }
        if (!known)
            throw ShaderError(std::format("{}: '{}' of {}.Params is a {}: a field is a float, int, uint, float2, float3, float4 or Bone", file,
                                          field.name, layout.type, fieldType->getName() ? fieldType->getName() : "type that cannot be set"));
        offset += field.components;
        layout.fields.push_back(std::move(field));
    }
    return layout;
}

std::string ShaderCompiler::CachePath(const char* moduleName, const char* entryPoint, uint64_t inputsHash) const {
    if (m_cacheDir.empty()) return {};
    uint64_t key = Fnv1a(entryPoint, Fnv1a(moduleName, inputsHash));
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

std::vector<std::vector<uint8_t>> ShaderCompiler::CompileAll(const Entries& entries) {
    return CompileEntries(entries, m_sourceModules, m_inputsHash, m_main.session);
}

std::future<ShaderCompiler::Rebuilt> ShaderCompiler::StartRebuild(const Modules& files, const Generator& generate, const Entries& entries) const {
    return std::async(std::launch::async, [this, files, generate, entries] {
        Rebuilt rebuilt;
        try {
            rebuilt.main = CreateSession(files);
            rebuilt.modules = files;
            for (Module& module : generate(rebuilt.main.session)) {
                LoadSourceModule(rebuilt.main.session, module);
                rebuilt.modules.push_back(std::move(module));
            }
            rebuilt.inputsHash = InputsHash(rebuilt.modules);
            rebuilt.codes = CompileEntries(entries, rebuilt.modules, rebuilt.inputsHash, rebuilt.main.session);
        } catch (const std::exception& error) {
            rebuilt.error = error.what();
        }
        return rebuilt;
    });
}

void ShaderCompiler::Adopt(Rebuilt rebuilt) {
    m_sourceModules = std::move(rebuilt.modules);
    m_inputsHash = rebuilt.inputsHash;
    m_main = std::move(rebuilt.main);
}

std::vector<std::vector<uint8_t>> ShaderCompiler::CompileEntries(const Entries& entries, const Modules& modules, uint64_t inputsHash,
                                                                 slang::ISession* main) const {
    std::vector<std::vector<uint8_t>> codes(entries.size());
    std::vector<size_t> missing;
    for (size_t i = 0; i < entries.size(); ++i) {
        const auto& [moduleName, entryPoint] = entries[i];
        if (!m_timing && ReadCached(CachePath(moduleName.c_str(), entryPoint.c_str(), inputsHash), codes[i]))
            printf("Shader %s:%s read from the cache\n", moduleName.c_str(), entryPoint.c_str());
        else
            missing.push_back(i);
    }

    auto compile = [&](size_t i, slang::ISession* session) {
        const auto& [moduleName, entryPoint] = entries[i];
        auto start = std::chrono::steady_clock::now();
        codes[i] = CompileWith(session, moduleName.c_str(), entryPoint.c_str());
        double seconds = SecondsSince(start);
        WriteCached(CachePath(moduleName.c_str(), entryPoint.c_str(), inputsHash), codes[i]);
        printf("Shader %s:%s compiled in %.2f s%s\n", moduleName.c_str(), entryPoint.c_str(), seconds, m_cacheDir.empty() ? "" : ", cached");
    };
    // One on this thread with the main session; any others each on a thread with a new one. In timing mode all
    // on this thread, one after another, so their times do not overlap.
    if (m_timing) {
        for (size_t i : missing) compile(i, main);
    } else if (missing.size() == 1) {
        compile(missing[0], main);
    } else if (!missing.empty()) {
        std::vector<std::thread> threads;
        std::vector<std::exception_ptr> errors(missing.size());
        for (size_t m = 0; m < missing.size(); ++m)
            threads.emplace_back([&, m] {
                try {
                    Session session = CreateSession(modules);
                    compile(missing[m], session.session);
                } catch (...) {
                    errors[m] = std::current_exception();
                }
            });
        for (std::thread& thread : threads) thread.join();
        for (const std::exception_ptr& error : errors)
            if (error) std::rethrow_exception(error);
    }
    return codes;
}

std::vector<uint8_t> ShaderCompiler::CompileWith(slang::ISession* session, const char* moduleName, const char* entryPoint) const {
    Slang::ComPtr<slang::IBlob> diagnostics;

    auto start = std::chrono::steady_clock::now();
    slang::IModule* module = session->loadModule(moduleName, diagnostics.writeRef());
    double loaded = SecondsSince(start);
    if (!module) Fail(std::format("the shader module {} does not compile", moduleName), diagnostics);
    PrintDiagnostics(diagnostics);

    Slang::ComPtr<slang::IEntryPoint> entry;
    if (SLANG_FAILED(module->findEntryPointByName(entryPoint, entry.writeRef())))
        throw ShaderError(std::format("entry point {} not found in {}", entryPoint, moduleName));

    slang::IComponentType* components[] = {module, entry};
    Slang::ComPtr<slang::IComponentType> program;
    SlangResult result = session->createCompositeComponentType(components, 2, program.writeRef(), diagnostics.writeRef());
    if (SLANG_FAILED(result)) Fail(std::format("{}:{} does not compose", moduleName, entryPoint), diagnostics);
    PrintDiagnostics(diagnostics);

    Slang::ComPtr<slang::IComponentType> linked;
    result = program->link(linked.writeRef(), diagnostics.writeRef());
    if (SLANG_FAILED(result)) Fail(std::format("{}:{} does not link", moduleName, entryPoint), diagnostics);
    PrintDiagnostics(diagnostics);
    double linkedAt = SecondsSince(start);

    // Specialization, Slang's IR passes, HLSL emission and DXC all happen here.
    Slang::ComPtr<slang::IBlob> code;
    result = linked->getEntryPointCode(0, 0, code.writeRef(), diagnostics.writeRef());
    if (SLANG_FAILED(result)) Fail(std::format("{}:{} does not compile", moduleName, entryPoint), diagnostics);
    PrintDiagnostics(diagnostics);
    if (m_timing) {
        double generated = SecondsSince(start);
        // The same program as HLSL is Slang's share alone; the rest of the DXIL time is DXC. The HLSL is kept in
        // the working directory, to run DXC on by hand.
        Slang::ComPtr<slang::IBlob> hlsl;
        auto hlslStart = std::chrono::steady_clock::now();
        linked->getEntryPointCode(0, 1, hlsl.writeRef(), diagnostics.writeRef());
        double slangSeconds = SecondsSince(hlslStart);
        if (hlsl) {
            std::string name = std::string(moduleName) + "_" + entryPoint + ".hlsl";
            std::replace(name.begin(), name.end(), '/', '_');
            std::ofstream(name, std::ios::binary).write((const char*)hlsl->getBufferPointer(), (std::streamsize)hlsl->getBufferSize());
        }
        printf("Timing: %s:%s load %.2f s, compose and link %.2f s, code generation %.2f s (Slang %.2f s, DXC %.2f s), %zu bytes of HLSL\n",
               moduleName, entryPoint, loaded, linkedAt - loaded, generated - linkedAt, slangSeconds, generated - linkedAt - slangSeconds,
               hlsl ? hlsl->getBufferSize() : 0);
    }

    auto bytes = (const uint8_t*)code->getBufferPointer();
    return {bytes, bytes + code->getBufferSize()};
}

