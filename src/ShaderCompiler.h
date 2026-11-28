#pragma once

#include "Common.h"

#include <slang-com-ptr.h>
#include <slang.h>

#include <string>
#include <utility>

// Compiles Slang modules from the shader directory to DXIL through the Slang C++ API.
//
// With a cache directory, compiled code is kept there and reused while every input is the same:
// the shader directory's files, the generated modules, the entry point and the Slang version. Any
// change to them compiles afresh.
class ShaderCompiler {
public:
    // Without cacheDir, every Compile compiles.
    void Init(const char* shaderDir, const std::string& cacheDir = {});

    // Adds a module whose source is generated at run time (e.g. the scene's shapes); other
    // modules can then import it by name.
    void AddSourceModule(const char* moduleName, const std::string& source);

    // Returns DXIL bytecode for one entry point of a module (e.g. "march/march", "csMain").
    std::vector<uint8_t> Compile(const char* moduleName, const char* entryPoint);

    // Compile for several entry points (module, entry point) at once: those not cached each on a
    // thread of their own, with a Slang session of their own (a session is not thread-safe).
    std::vector<std::vector<uint8_t>> CompileAll(const std::vector<std::pair<std::string, std::string>>& entries);

    // With the environment variable ENGINE_SHADER_TIMING set, compiles skip the cache and run one at a time, and
    // each prints the time of every stage: module loading, linking, code generation and, within it, DXC.
    bool Timing() const { return m_timing; }

private:
    struct Session {
        Slang::ComPtr<slang::IGlobalSession> global;
        Slang::ComPtr<slang::ISession> session;
    };
    // A session over the shader directory, with the generated modules added so far.
    Session CreateSession() const;
    void LoadSourceModule(slang::ISession* session, const std::string& moduleName, const std::string& source) const;
    std::vector<uint8_t> CompileWith(slang::ISession* session, const char* moduleName, const char* entryPoint) const;

    // Where an entry point's code is cached; empty without a cache.
    std::string CachePath(const char* moduleName, const char* entryPoint) const;
    static bool ReadCached(const std::string& path, std::vector<uint8_t>& code);
    static void WriteCached(const std::string& path, const std::vector<uint8_t>& code);

    std::string m_shaderDir;
    Session m_main;
    std::vector<std::pair<std::string, std::string>> m_sourceModules;  // name, source
    std::string m_cacheDir;
    uint64_t m_inputsHash = 0;  // the shader directory, the Slang version and the generated modules so far
    bool m_timing = false;
};
