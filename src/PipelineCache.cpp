#include "PipelineCache.h"

#include "common/Shared.h"

#include <algorithm>
#include <chrono>
#include <cstdio>

void PipelineCache::Init(ID3D12Device* device, const char* shaderDir, const std::string& cacheDir, const ShaderCompiler::Defines& defines) {
    m_device = device;
    m_compiler.Init(shaderDir, cacheDir, defines);

    D3D12_ROOT_PARAMETER1 params[2] = {};
    params[kRootConstants].ParameterType = D3D12_ROOT_PARAMETER_TYPE_32BIT_CONSTANTS;
    params[kRootConstants].Constants.ShaderRegister = 0;
    params[kRootConstants].Constants.Num32BitValues = kRootConstantCount;
    params[kRootConstants].ShaderVisibility = D3D12_SHADER_VISIBILITY_ALL;
    params[kFrameConstants].ParameterType = D3D12_ROOT_PARAMETER_TYPE_CBV;
    params[kFrameConstants].Descriptor.ShaderRegister = 1;
    params[kFrameConstants].Descriptor.Flags = D3D12_ROOT_DESCRIPTOR_FLAG_DATA_STATIC_WHILE_SET_AT_EXECUTE;
    params[kFrameConstants].ShaderVisibility = D3D12_SHADER_VISIBILITY_ALL;

    D3D12_VERSIONED_ROOT_SIGNATURE_DESC rootDesc = {};
    rootDesc.Version = D3D_ROOT_SIGNATURE_VERSION_1_1;
    rootDesc.Desc_1_1.NumParameters = 2;
    rootDesc.Desc_1_1.pParameters = params;
    rootDesc.Desc_1_1.Flags =
        D3D12_ROOT_SIGNATURE_FLAG_CBV_SRV_UAV_HEAP_DIRECTLY_INDEXED | D3D12_ROOT_SIGNATURE_FLAG_SAMPLER_HEAP_DIRECTLY_INDEXED;

    ComPtr<ID3DBlob> rootBlob, rootError;
    if (FAILED(D3D12SerializeVersionedRootSignature(&rootDesc, &rootBlob, &rootError)))
        Fatal("Root signature: %s", rootError ? (const char*)rootError->GetBufferPointer() : "unknown error");
    CHECK_HR(device->CreateRootSignature(0, rootBlob->GetBufferPointer(), rootBlob->GetBufferSize(),
                                         IID_PPV_ARGS(&m_rootSignature)));
}

ID3D12PipelineState* PipelineCache::Compute(const char* module, const char* entryPoint) {
    auto& pipeline = m_pipelines[std::string("cs:") + module + ":" + entryPoint];
    if (!pipeline) PrecompileCompute({{module, entryPoint}});
    return pipeline.Get();
}

void PipelineCache::PrecompileCompute(const ShaderCompiler::Entries& entries) {
    ShaderCompiler::Entries missing;
    for (const auto& [module, entryPoint] : entries)
        if (!m_pipelines["cs:" + module + ":" + entryPoint]) missing.emplace_back(module, entryPoint);
    std::vector<std::vector<uint8_t>> codes;
    try {
        codes = m_compiler.CompileAll(missing);
    } catch (const ShaderError& error) {
        Fatal("%s", error.what());
    }
    for (size_t i = 0; i < missing.size(); ++i) {
        D3D12_COMPUTE_PIPELINE_STATE_DESC desc = {};
        desc.pRootSignature = m_rootSignature.Get();
        desc.CS = {codes[i].data(), codes[i].size()};
        auto start = std::chrono::steady_clock::now();
        CHECK_HR(m_device->CreateComputePipelineState(&desc, IID_PPV_ARGS(&m_pipelines["cs:" + missing[i].first + ":" + missing[i].second])));
        if (m_compiler.Timing())
            printf("Timing: %s:%s pipeline created in %.2f s\n", missing[i].first.c_str(), missing[i].second.c_str(),
                   std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count());
    }
}

ID3D12PipelineState* PipelineCache::Graphics(const char* module, const char* vsEntry, const char* psEntry, DXGI_FORMAT rtvFormat) {
    std::string key = std::string("gfx:") + module + ":" + vsEntry + ":" + psEntry + ":" + std::to_string(rtvFormat);
    auto& pipeline = m_pipelines[key];
    if (pipeline) return pipeline.Get();

    std::vector<uint8_t> vs, ps;
    try {
        vs = m_compiler.Compile(module, vsEntry);
        ps = m_compiler.Compile(module, psEntry);
    } catch (const ShaderError& error) {
        Fatal("%s", error.what());
    }

    D3D12_GRAPHICS_PIPELINE_STATE_DESC desc = {};
    desc.pRootSignature = m_rootSignature.Get();
    desc.VS = {vs.data(), vs.size()};
    desc.PS = {ps.data(), ps.size()};
    desc.BlendState.RenderTarget[0].RenderTargetWriteMask = D3D12_COLOR_WRITE_ENABLE_ALL;
    desc.SampleMask = UINT_MAX;
    desc.RasterizerState.FillMode = D3D12_FILL_MODE_SOLID;
    desc.RasterizerState.CullMode = D3D12_CULL_MODE_NONE;
    desc.RasterizerState.DepthClipEnable = TRUE;
    desc.PrimitiveTopologyType = D3D12_PRIMITIVE_TOPOLOGY_TYPE_TRIANGLE;
    desc.NumRenderTargets = 1;
    desc.RTVFormats[0] = rtvFormat;
    desc.SampleDesc.Count = 1;
    CHECK_HR(m_device->CreateGraphicsPipelineState(&desc, IID_PPV_ARGS(&pipeline)));
    return pipeline.Get();
}
