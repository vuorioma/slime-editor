#include "ShaderCompiler.h"

#include <cstdio>

namespace {

void PrintDiagnostics(slang::IBlob* diagnostics) {
    if (diagnostics) fprintf(stderr, "%s\n", (const char*)diagnostics->getBufferPointer());
}

}  // namespace

void ShaderCompiler::Init(const char* shaderDir) {
    if (SLANG_FAILED(slang::createGlobalSession(m_globalSession.writeRef()))) Fatal("Failed to create Slang global session");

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
}

std::vector<uint8_t> ShaderCompiler::Compile(const char* moduleName, const char* entryPoint) {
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
