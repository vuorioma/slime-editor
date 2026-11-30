// DLSS Super Resolution through NVIDIA NGX (DLSS SDK, headers and nvsdk_ngx_d.lib fetched by
// CMake). NGX loads nvngx_dlss.dll from the executable's folder.

#include "Upscaler.h"
#include "core/Paths.h"

#include <nvsdk_ngx_helpers_d3d.h>

#include <cstdio>
#include <filesystem>
#include <string>

namespace {

NVSDK_NGX_PerfQuality_Value PerfQuality(UpscalerQuality quality) {
    switch (quality) {
    case UpscalerQuality::NativeAA: return NVSDK_NGX_PerfQuality_Value_DLAA;
    case UpscalerQuality::Quality: return NVSDK_NGX_PerfQuality_Value_MaxQuality;
    case UpscalerQuality::Balanced: return NVSDK_NGX_PerfQuality_Value_Balanced;
    case UpscalerQuality::Performance: return NVSDK_NGX_PerfQuality_Value_MaxPerf;
    default: return NVSDK_NGX_PerfQuality_Value_UltraPerformance;
    }
}

class DlssUpscaler final : public Upscaler {
public:
    DlssUpscaler(ID3D12Device* device, Uploader& uploader, NVSDK_NGX_Parameter* parameters)
        : m_device(device), m_uploader(uploader), m_parameters(parameters) {}

    ~DlssUpscaler() override {
        if (m_feature) NVSDK_NGX_D3D12_ReleaseFeature(m_feature);
        NVSDK_NGX_D3D12_DestroyParameters(m_parameters);
        NVSDK_NGX_D3D12_Shutdown1(m_device);
    }

    const char* Name() const override { return "DLSS"; }
    bool Sharpens() const override { return false; }

    bool Configure(uint32_t renderWidth, uint32_t renderHeight, uint32_t displayWidth, uint32_t displayHeight,
                   UpscalerQuality quality) override {
        if (m_feature) NVSDK_NGX_D3D12_ReleaseFeature(m_feature);
        m_feature = nullptr;

        NVSDK_NGX_DLSS_Create_Params create = {};
        create.Feature.InWidth = renderWidth;
        create.Feature.InHeight = renderHeight;
        create.Feature.InTargetWidth = displayWidth;
        create.Feature.InTargetHeight = displayHeight;
        create.Feature.InPerfQualityValue = PerfQuality(quality);
        // Linear HDR color, motion vectors at render resolution and without jitter, reversed Z.
        create.InFeatureCreateFlags = NVSDK_NGX_DLSS_Feature_Flags_IsHDR | NVSDK_NGX_DLSS_Feature_Flags_MVLowRes |
                                      NVSDK_NGX_DLSS_Feature_Flags_DepthInverted | NVSDK_NGX_DLSS_Feature_Flags_AutoExposure;
        NVSDK_NGX_Result result = NVSDK_NGX_Result_Fail;
        m_uploader.Run([&](ID3D12GraphicsCommandList* cmd) { result = NGX_D3D12_CREATE_DLSS_EXT(cmd, 1, 1, &m_feature, m_parameters, &create); });
        if (NVSDK_NGX_FAILED(result)) {
            printf("DLSS: creating the feature failed (0x%08X)\n", (unsigned)result);
            m_feature = nullptr;
            return false;
        }
        return true;
    }

    void Dispatch(ID3D12GraphicsCommandList* cmd, const UpscalerInputs& inputs, ID3D12Resource* output, float) override {
        NVSDK_NGX_D3D12_DLSS_Eval_Params eval = {};
        eval.Feature.pInColor = inputs.color;
        eval.Feature.pInOutput = output;
        eval.pInDepth = inputs.depth;
        eval.pInMotionVectors = inputs.motionVectors;
        eval.pInBiasCurrentColorMask = inputs.reactive;
        // Pixels at render resolution, the same as the jitter applied to the projection.
        eval.InJitterOffsetX = inputs.jitter.x;
        eval.InJitterOffsetY = inputs.jitter.y;
        eval.InRenderSubrectDimensions = {inputs.width, inputs.height};
        eval.InReset = inputs.reset ? 1 : 0;
        eval.InMVScaleX = 1.0f;  // already in pixels
        eval.InMVScaleY = 1.0f;
        eval.InFrameTimeDeltaInMsec = inputs.frameTimeMs;
        NVSDK_NGX_Result result = NGX_D3D12_EVALUATE_DLSS_EXT(cmd, m_feature, m_parameters, &eval);
        if (NVSDK_NGX_FAILED(result) && !m_reportedFailure) {
            printf("DLSS: evaluation failed (0x%08X)\n", (unsigned)result);
            m_reportedFailure = true;
        }
    }

private:
    ID3D12Device* m_device;
    Uploader& m_uploader;
    NVSDK_NGX_Parameter* m_parameters;
    NVSDK_NGX_Handle* m_feature = nullptr;
    bool m_reportedFailure = false;
};

}  // namespace

std::unique_ptr<Upscaler> CreateDlssUpscaler(ID3D12Device* device, Uploader& uploader) {
    // Without an application ID from NVIDIA (NGX rejects 0), a custom engine identifies itself by a
    // project GUID of its own. NGX writes its logs to the cache folder.
    const char* kProjectId = "6f0d3c1e-8b52-4c4e-9a3d-2e7b5f1c9a48";
    std::wstring logDir = std::filesystem::path(CacheDir()).wstring();
    NVSDK_NGX_Result result =
        NVSDK_NGX_D3D12_Init_with_ProjectID(kProjectId, NVSDK_NGX_ENGINE_TYPE_CUSTOM, "1.0", logDir.c_str(), device);
    if (NVSDK_NGX_FAILED(result)) {
        printf("DLSS: unavailable, NGX did not initialize (0x%08X)\n", (unsigned)result);
        return nullptr;
    }
    NVSDK_NGX_Parameter* parameters = nullptr;
    int available = 0, needsDriver = 0;
    if (NVSDK_NGX_FAILED(NVSDK_NGX_D3D12_GetCapabilityParameters(&parameters)) ||
        NVSDK_NGX_FAILED(parameters->Get(NVSDK_NGX_Parameter_SuperSampling_Available, &available)) || !available) {
        int initResult = 0;
        if (parameters) {
            parameters->Get(NVSDK_NGX_Parameter_SuperSampling_NeedsUpdatedDriver, &needsDriver);
            parameters->Get(NVSDK_NGX_Parameter_SuperSampling_FeatureInitResult, &initResult);
        }
        printf("DLSS: unavailable%s (feature init result 0x%08X)\n", needsDriver ? ", needs a newer driver" : "", (unsigned)initResult);
        if (parameters) NVSDK_NGX_D3D12_DestroyParameters(parameters);
        NVSDK_NGX_D3D12_Shutdown1(device);
        return nullptr;
    }
    return std::make_unique<DlssUpscaler>(device, uploader, parameters);
}
