// FSR 3.1 upscaling through the AMD FidelityFX API (FidelityFX SDK 1.1.4, headers fetched by
// CMake). amd_fidelityfx_dx12.dll, AMD's signed build, is loaded at run time, so a missing DLL
// only makes FSR unavailable.

#include "Upscaler.h"

#include <ffx_api/dx12/ffx_api_dx12.h>
#include <ffx_api/ffx_api_loader.h>
#include <ffx_api/ffx_upscale.h>

#include <cfloat>
#include <cstdio>

namespace {

void PrintMessage(uint32_t type, const wchar_t* message) {
    printf("FSR: %s %ls\n", type == FFX_API_MESSAGE_TYPE_ERROR ? "error:" : "warning:", message);
}

class Fsr3Upscaler final : public Upscaler {
public:
    Fsr3Upscaler(ID3D12Device* device, HMODULE module) : m_device(device), m_module(module) { ffxLoadFunctions(&m_ffx, module); }

    ~Fsr3Upscaler() override {
        Destroy();
        FreeLibrary(m_module);
    }

    bool Valid() const { return m_ffx.CreateContext && m_ffx.DestroyContext && m_ffx.Dispatch; }

    const char* Name() const override { return "FSR 3.1"; }
    bool Sharpens() const override { return true; }

    bool Configure(uint32_t renderWidth, uint32_t renderHeight, uint32_t displayWidth, uint32_t displayHeight, UpscalerQuality) override {
        Destroy();
        ffxCreateBackendDX12Desc backend = {};
        backend.header.type = FFX_API_CREATE_CONTEXT_DESC_TYPE_BACKEND_DX12;
        backend.device = m_device;

        ffxCreateContextDescUpscale create = {};
        create.header.type = FFX_API_CREATE_CONTEXT_DESC_TYPE_UPSCALE;
        create.header.pNext = &backend.header;
        // Linear HDR color, reversed Z with an infinite far plane; FSR finds its own exposure.
        create.flags = FFX_UPSCALE_ENABLE_HIGH_DYNAMIC_RANGE | FFX_UPSCALE_ENABLE_DEPTH_INVERTED | FFX_UPSCALE_ENABLE_DEPTH_INFINITE |
                       FFX_UPSCALE_ENABLE_AUTO_EXPOSURE;
        create.maxRenderSize = {renderWidth, renderHeight};
        create.maxUpscaleSize = {displayWidth, displayHeight};
        create.fpMessage = PrintMessage;
        ffxReturnCode_t result = m_ffx.CreateContext(&m_context, &create.header, nullptr);
        if (result != FFX_API_RETURN_OK) {
            printf("FSR: creating the upscaler failed (%u)\n", result);
            m_context = nullptr;
            return false;
        }
        m_displayWidth = displayWidth;
        m_displayHeight = displayHeight;
        return true;
    }

    void Dispatch(ID3D12GraphicsCommandList* cmd, const UpscalerInputs& inputs, ID3D12Resource* output, float sharpness) override {
        ffxDispatchDescUpscale dispatch = {};
        dispatch.header.type = FFX_API_DISPATCH_DESC_TYPE_UPSCALE;
        dispatch.commandList = cmd;
        dispatch.color = ffxApiGetResourceDX12(inputs.color, FFX_API_RESOURCE_STATE_PIXEL_COMPUTE_READ);
        dispatch.depth = ffxApiGetResourceDX12(inputs.depth, FFX_API_RESOURCE_STATE_PIXEL_COMPUTE_READ);
        dispatch.motionVectors = ffxApiGetResourceDX12(inputs.motionVectors, FFX_API_RESOURCE_STATE_PIXEL_COMPUTE_READ);
        dispatch.reactive = ffxApiGetResourceDX12(inputs.reactive, FFX_API_RESOURCE_STATE_PIXEL_COMPUTE_READ);
        dispatch.output = ffxApiGetResourceDX12(output, FFX_API_RESOURCE_STATE_UNORDERED_ACCESS);
        // Pixels at render resolution, the same as the jitter applied to the projection.
        dispatch.jitterOffset = {inputs.jitter.x, inputs.jitter.y};
        dispatch.motionVectorScale = {1.0f, 1.0f};  // already in pixels, previous minus current
        dispatch.renderSize = {inputs.width, inputs.height};
        dispatch.upscaleSize = {m_displayWidth, m_displayHeight};
        dispatch.enableSharpening = sharpness > 0.0f;
        dispatch.sharpness = sharpness;
        dispatch.frameTimeDelta = inputs.frameTimeMs;
        dispatch.preExposure = 1.0f;
        dispatch.reset = inputs.reset;
        dispatch.cameraNear = inputs.nearZ;
        dispatch.cameraFar = FLT_MAX;  // infinite
        dispatch.cameraFovAngleVertical = inputs.fovY;
        dispatch.viewSpaceToMetersFactor = 1.0f;
        ffxReturnCode_t result = m_ffx.Dispatch(&m_context, &dispatch.header);
        if (result != FFX_API_RETURN_OK && !m_reportedFailure) {
            printf("FSR: dispatch failed (%u)\n", result);
            m_reportedFailure = true;
        }
    }

private:
    void Destroy() {
        if (m_context) m_ffx.DestroyContext(&m_context, nullptr);
        m_context = nullptr;
    }

    ID3D12Device* m_device;
    HMODULE m_module;
    ffxFunctions m_ffx = {};
    ffxContext m_context = nullptr;
    uint32_t m_displayWidth = 0;
    uint32_t m_displayHeight = 0;
    bool m_reportedFailure = false;
};

}  // namespace

std::unique_ptr<Upscaler> CreateFsr3Upscaler(ID3D12Device* device) {
    HMODULE module = LoadLibraryW(L"amd_fidelityfx_dx12.dll");
    if (!module) {
        printf("FSR: unavailable, amd_fidelityfx_dx12.dll not found\n");
        return nullptr;
    }
    auto upscaler = std::make_unique<Fsr3Upscaler>(device, module);
    if (!upscaler->Valid()) {
        printf("FSR: unavailable, amd_fidelityfx_dx12.dll lacks the FidelityFX API\n");
        return nullptr;
    }
    return upscaler;
}
