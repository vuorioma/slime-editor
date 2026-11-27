#pragma once

#include "Common.h"

#include <slang-com-ptr.h>
#include <slang.h>

#include <string>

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

private:
    std::vector<uint8_t> CompileUncached(const char* moduleName, const char* entryPoint);

    Slang::ComPtr<slang::IGlobalSession> m_globalSession;
    Slang::ComPtr<slang::ISession> m_session;
    std::string m_cacheDir;
    uint64_t m_inputsHash = 0;  // the shader directory, the Slang version and the generated modules so far
};
