#pragma once

#include "Common.h"
#include "GpuResources.h"
#include "core/Math.h"

#include <d3d12.h>

#include <memory>

// Temporal upscalers: DLSS Super Resolution (DlssUpscaler.cpp, NVIDIA NGX) and FSR 3.1
// (Fsr3Upscaler.cpp, AMD FidelityFX API). The renderer picks DLSS, falls back to FSR 3.1, and
// renders at the display size without either.

// Render scale presets, as both upscalers name them: the render resolution is the display
// resolution divided by UpscaleRatio on each axis.
// From the most pixels to the fewest. Lowest is below the upscalers' own modes: DLSS takes it as Ultra Performance's
// with fewer pixels in, and when it will not, FSR, which takes any size.
enum class UpscalerQuality { NativeAA, Quality, Balanced, Performance, UltraPerformance, Lowest, Count };

float UpscaleRatio(UpscalerQuality quality);  // 1, 1.5, 1.7, 2, 3, 4
const char* QualityName(UpscalerQuality quality);

// What a temporal upscaler takes from a frame, all at render resolution. The images are readable
// by pixel and compute shaders between the march and the end of the frame.
struct UpscalerInputs {
    ID3D12Resource* color = nullptr;          // linear HDR, before exposure and tonemapping
    ID3D12Resource* depth = nullptr;          // R32_FLOAT device depth, reversed Z, infinite far (0 on a miss)
    ID3D12Resource* motionVectors = nullptr;  // R16G16_FLOAT, previous minus current position in pixels, unjittered
    ID3D12Resource* reactive = nullptr;       // R8_UNORM, the emissive share of each pixel
    float2 jitter;                            // pixels, +x right, +y down
    float exposure = 1.0f;
    bool reset = true;                        // drop the history: first frame, resize, cut, settings changed
    uint32_t width = 0;
    uint32_t height = 0;
    float nearZ = 0.0f;                       // far is infinite
    float fovY = 0.0f;
    float frameTimeMs = 0.0f;
};

class Upscaler {
public:
    virtual ~Upscaler() = default;

    virtual const char* Name() const = 0;
    // Whether sharpness does anything (DLSS has dropped its sharpening).
    virtual bool Sharpens() const = 0;

    // (Re)creates the upscaler for these sizes. The GPU must be idle. False, with the reason
    // printed, when it cannot.
    virtual bool Configure(uint32_t renderWidth, uint32_t renderHeight, uint32_t displayWidth, uint32_t displayHeight,
                           UpscalerQuality quality) = 0;

    // Records the upscale of the inputs into output (display size, RGBA16F, in UNORDERED_ACCESS).
    // Sharpness is 0 to 1. Upscalers bind their own descriptor heaps and pipelines: the caller
    // binds its own again afterwards.
    virtual void Dispatch(ID3D12GraphicsCommandList* cmd, const UpscalerInputs& inputs, ID3D12Resource* output, float sharpness) = 0;
};

// Null, with the reason printed, when the upscaler is unavailable on this machine (no RTX GPU,
// an old driver, a missing DLL).
std::unique_ptr<Upscaler> CreateDlssUpscaler(ID3D12Device* device, Uploader& uploader);
std::unique_ptr<Upscaler> CreateFsr3Upscaler(ID3D12Device* device);
