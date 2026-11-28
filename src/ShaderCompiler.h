#pragma once

#include "Common.h"

#include <slang-com-ptr.h>
#include <slang.h>

#include <future>
#include <string>
#include <utility>
#include <vector>

// Compiles Slang modules from the shader directory to DXIL through the Slang C++ API.
//
// With a cache directory, compiled code is kept there and reused while every input is the same:
// the shader directory's files, the generated modules, the entry point and the Slang version. Any
// change to them compiles afresh.
class ShaderCompiler {
public:
    using Entries = std::vector<std::pair<std::string, std::string>>;  // (module, entry point)
    using Modules = std::vector<std::pair<std::string, std::string>>;  // generated modules: (name, source)

    struct Session {
        Slang::ComPtr<slang::IGlobalSession> global;
        Slang::ComPtr<slang::ISession> session;
    };

    // Without cacheDir, every Compile compiles.
    void Init(const char* shaderDir, const std::string& cacheDir = {});

    // Adds a module whose source is generated at run time (e.g. the scene's shapes); other
    // modules can then import it by name.
    void AddSourceModule(const char* moduleName, const std::string& source);

    // Returns DXIL bytecode for one entry point of a module (e.g. "march/march", "csMain").
    std::vector<uint8_t> Compile(const char* moduleName, const char* entryPoint);

    // Compile for several entry points (module, entry point) at once: those not cached each on a
    // thread of their own, with a Slang session of their own (a session is not thread-safe).
    std::vector<std::vector<uint8_t>> CompileAll(const Entries& entries);

    // A compile of entries with the source of one generated module replaced, for when it changes while the program
    // runs. StartRebuild runs it on threads of its own and leaves the compiler as it was, so the old code stays
    // in use; Adopt then makes the new module the compiler's, for every later compile.
    struct Rebuilt {
        Modules modules;
        uint64_t inputsHash = 0;
        Session main;
        std::vector<std::vector<uint8_t>> codes;  // per entry
    };
    std::future<Rebuilt> StartRebuild(const std::string& moduleName, const std::string& source, const Entries& entries) const;
    void Adopt(Rebuilt rebuilt);

    // With the environment variable ENGINE_SHADER_TIMING set, compiles skip the cache and run one at a time, and
    // each prints the time of every stage: module loading, linking, code generation and, within it, DXC.
    bool Timing() const { return m_timing; }

private:
    // A session over the shader directory, with these generated modules.
    Session CreateSession(const Modules& modules) const;
    // Every entry, from the cache or compiled: the first missing one with main, the others each on a thread with a
    // session of its own (a session is not thread-safe).
    std::vector<std::vector<uint8_t>> CompileEntries(const Entries& entries, const Modules& modules, uint64_t inputsHash,
                                                     slang::ISession* main) const;
    uint64_t InputsHash(const Modules& modules) const;
    void LoadSourceModule(slang::ISession* session, const std::string& moduleName, const std::string& source) const;
    std::vector<uint8_t> CompileWith(slang::ISession* session, const char* moduleName, const char* entryPoint) const;

    // Where an entry point's code is cached, for these inputs; empty without a cache.
    std::string CachePath(const char* moduleName, const char* entryPoint, uint64_t inputsHash) const;
    static bool ReadCached(const std::string& path, std::vector<uint8_t>& code);
    static void WriteCached(const std::string& path, const std::vector<uint8_t>& code);

    std::string m_shaderDir;
    Session m_main;
    Modules m_sourceModules;
    std::string m_cacheDir;
    uint64_t m_baseHash = 0;    // the shader directory and the Slang version
    uint64_t m_inputsHash = 0;  // and the generated modules so far
    bool m_timing = false;
};
