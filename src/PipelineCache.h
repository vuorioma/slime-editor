#pragma once

#include "Common.h"
#include "ShaderCompiler.h"
#include "ShapeCalls.h"

#include <d3d12.h>

#include <string>
#include <unordered_map>

// Owns the one root signature every pass uses (layout in slang/common/Shared.h) and the pipeline
// states, created on first use and keyed by module and entry points.
class PipelineCache {
public:
    // Root parameter indices.
    static constexpr UINT kRootConstants = 0;  // b0
    static constexpr UINT kFrameConstants = 1;  // b1, root CBV

    // Compiled shaders are cached in cacheDir (see ShaderCompiler); defines are the preprocessor macros of every shader.
    void Init(ID3D12Device* device, const char* shaderDir, const std::string& cacheDir, const ShaderCompiler::Defines& defines = {});

    ID3D12RootSignature* RootSignature() const { return m_rootSignature.Get(); }
    ShaderCompiler& Compiler() { return m_compiler; }

    // The passes that call the scene's shapes, and the shapes' callables (ShapeCalls), for a renderer: after Init,
    // once. gradients: with each part's analytic gradient, for analytic normals. Throws ShaderError.
    void InitShapeCalls(bool gradients) { m_calls.Init(m_device, m_rootSignature.Get(), m_compiler, gradients); }
    ShapeCalls& Calls() { return m_calls; }

    ID3D12PipelineState* Compute(const char* module, const char* entryPoint);
    // Creates the compute pipelines for several entry points (module, entry point) ahead of Compute, compiling
    // their shaders in parallel.
    void PrecompileCompute(const ShaderCompiler::Entries& entries);

    // A pipeline without depth or blending that draws into one render target.
    ID3D12PipelineState* Graphics(const char* module, const char* vsEntry, const char* psEntry, DXGI_FORMAT rtvFormat);

    // Recompiles the compute pipelines made so far from modules, with other source modules (files and what generate
    // makes from them: ShaderCompiler::StartRebuild), on threads of their own. The old pipelines stay in use until
    // FinishRebuild.
    void StartRebuild(const ShaderCompiler::Modules& files, const ShaderCompiler::Generator& generate, const std::vector<std::string>& modules);
    bool Rebuilding() const { return m_rebuild.valid(); }
    bool RebuildReady() const;
    // Once RebuildReady: puts the new pipelines in place of the old, which the GPU must be done with. When the
    // rebuild did not compile, returns its error and leaves the old ones.
    std::string FinishRebuild();

    // For another scene: drops the compiler's source modules and the compute pipelines made from modules, which
    // compile again on next use with the source modules added from then on. A rebuild under way is waited for and
    // dropped. The GPU must be done with the pipelines.
    void ClearSourceModules(const std::vector<std::string>& modules);

private:
    ID3D12Device* m_device = nullptr;
    ShaderCompiler m_compiler;
    ComPtr<ID3D12RootSignature> m_rootSignature;
    ShapeCalls m_calls;
    std::unordered_map<std::string, ComPtr<ID3D12PipelineState>> m_pipelines;
    struct Rebuild {
        ShaderCompiler::Rebuilt compiled;
        std::vector<ComPtr<ID3D12PipelineState>> pipelines;  // per entry of m_rebuildEntries
    };
    std::future<Rebuild> m_rebuild;
    ShaderCompiler::Entries m_rebuildEntries;
};
