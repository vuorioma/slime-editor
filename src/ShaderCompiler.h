#pragma once

#include "Common.h"

#include <slang-com-ptr.h>
#include <slang.h>

#include <string>

// Compiles Slang modules from the shader directory to DXIL through the Slang C++ API.
class ShaderCompiler {
public:
    void Init(const char* shaderDir);

    // Adds a module whose source is generated at run time (e.g. the scene's SdfTrees); other
    // modules can then import it by name.
    void AddSourceModule(const char* moduleName, const std::string& source);

    // Returns DXIL bytecode for one entry point of a module (e.g. "march/march", "csMain").
    std::vector<uint8_t> Compile(const char* moduleName, const char* entryPoint);

private:
    Slang::ComPtr<slang::IGlobalSession> m_globalSession;
    Slang::ComPtr<slang::ISession> m_session;
};
