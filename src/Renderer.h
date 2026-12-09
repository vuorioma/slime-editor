#pragma once

#include "Common.h"
#include "DescriptorHeap.h"
#include "GpuProfiler.h"
#include "GpuResources.h"
#include "Gui.h"
#include "LoadingScreen.h"
#include "PipelineCache.h"
#include "SceneGpu.h"
#include "Upscaler.h"
#include "common/Shared.h"

#include <utility>
#include "core/Camera.h"
#include "core/Scene.h"

#include <d3d12.h>
#include <dxgi1_6.h>

#include <functional>
#include <future>
#include <memory>
#include <optional>

// DLSS falls back to FSR 3.1 when it is unavailable; Off renders at the display size.
enum class UpscalerChoice { Off, Dlss, Fsr, Count };

struct RenderSettings {
    uint32_t view = kViewLit;
    int maxSteps = 150;
    float maxDistance = 100.0f;
    float hitEpsilon = 0.001f;  // relative to the distance travelled
    // kNormals*: the analytic gradient, or the tetrahedral finite difference. The shaders are compiled for one, so Init
    // reads it, and a change takes a restart.
    uint32_t normals = kNormalsAnalytic;
    float exposure = 0.35f;  // the HDR sky is bright; 0.3 matches the reference look
    float aoStrength = 2.0f;  // 0 turns ambient occlusion off; 2 darkens twice as much as 1
    float shadowStrength = 1.0f;  // 0 to 1: how dark the sun's shadows are
    // The steps of the shadow rays traced while shading: fewer is faster, and coarser.
    int sunShadowSteps = 32;
    int pointShadowSteps = 32;
    int aoSteps = 16;  // ambient occlusion's distance samples: fewer is faster, and flatter
    uint32_t skip = 0;  // kSkip* flags, for profiling
    // The most Objects a tile lists (kMaxTileObjects at most): one that sees more keeps the nearest, and its rays see
    // only those.
    int tileListSize = (int)kDefaultTileListSize;
    bool jitter = false;  // sub-pixel projection jitter without an upscaler (one always jitters), to look at the inputs
    UpscalerChoice upscaler = UpscalerChoice::Dlss;
    UpscalerQuality quality = UpscalerQuality::Performance;
    // The quality steps with the frame rate the GPU allows (Renderer::AdaptResolution): a tier down after 2 s below 30
    // fps, a tier up after 2 s above 120.
    bool dynamicResolution = true;
    float sharpness = 0.5f;  // 0 to 1, FSR only

    // The look, applied by the present pass to the lit image.
    uint32_t tonemap = kTonemapAces;
    // Haze: the image faded toward hazeColor with distance, a look apart from the scene's fog (Environment).
    float hazeDensity = 0.001f;  // per meter; 0 turns haze off
    float hazeColor[3] = {1, 1, 1};  // linear HDR
    float saturation = 1.1f;
    float contrast = 1.1f;
    float sharpen = 0.75f;  // 0 turns sharpening off
    float lift[3] = {0, 0, 0};
    float gain[3] = {1, 1, 1};
};

struct FrameView {
    const Camera* camera = nullptr;
    float time = 0.0f;  // seconds since startup
    bool cut = false;   // the camera jumped: an upscaler's history no longer applies
};

class Renderer {
public:
    static constexpr uint32_t kBackBufferCount = 3;
    static constexpr uint32_t kFramesInFlight = 2;
    static constexpr DXGI_FORMAT kBackBufferFormat = DXGI_FORMAT_R8G8B8A8_UNORM;
    static constexpr uint32_t kSrvHeapCapacity = 65536;
    static constexpr uint64_t kUploadBytesPerFrame = 4 << 20;

    // width and height are the display (back buffer) size. The shaders are compiled for settings.normals.
    void Init(HWND hwnd, uint32_t width, uint32_t height, bool debugLayer);
    // Called as a scene loads, before each step, with what it is, such as "Compiling shaders... (1/2)".
    using LoadProgress = std::function<void(const std::string& step)>;

    // After Init and before the first frame: the scene's shapes become part of the march shader.
    // Also compiles the frame's shaders for them, which the first frame would otherwise wait for. With precompile,
    // every shader the renderer may use is compiled first, all at once, filling the shader cache for later runs.
    // Called again between frames, it puts the scene in place of the loaded one: the GPU lets go of the old one and its
    // shapes leave the shaders, after any reload of them compiling now has finished, unused.
    void LoadScene(const Scene& scene, const LoadProgress& progress = {}, bool precompile = false);
    // Draws and presents the loading screen (LoadingScreen.h), while LoadScene runs.
    void RenderLoadingScreen(const std::string& step);
    void Shutdown();
    // The back buffer's size: the window's client area. The view follows it unless SetView placed it.
    void Resize(uint32_t width, uint32_t height);
    // Where the scene is drawn in the back buffer, in pixels from its top left; the image is rendered at that size, and
    // the camera's aspect is its. A width or height of 0 is the whole back buffer. Around it the back buffer is black,
    // under the UI.
    void SetView(uint32_t x, uint32_t y, uint32_t width, uint32_t height);

    // Waits until this frame's slot is free on the GPU and starts the ImGui frame. UI for the
    // frame can be built between BeginFrame and Render.
    void BeginFrame();
    void Render(const FrameView& view);

    // Moves a dynamic Object of the loaded scene for the next frame (see SceneGpu::PlaceObject).
    void PlaceObject(uint32_t sceneObject, const Transform& world) { m_scene->PlaceObject(sceneObject, world); }
    void HideObject(uint32_t sceneObject) { m_scene->HideObject(sceneObject); }
    // The loaded shapes' layouts, one per shape of the scene.
    const std::vector<ShapeLayout>& ShapeLayouts() const { return m_scene->Layouts(); }
    // The box around an Object of the loaded scene in the world (see SceneGpu::WorldBounds).
    Aabb WorldBounds(uint32_t sceneObject) const { return m_scene->WorldBounds(sceneObject); }
    // Places a rigged Object with its bones in pose, every frame (see SceneGpu::PoseObject).
    void PoseObject(uint32_t sceneObject, const Transform& world, Pose pose) { m_scene->PoseObject(sceneObject, world, pose); }

    // Compiles the shapes of scene on threads of their own; frames go on drawing the scene from before until
    // FinishReload. scene is the loaded one with its files read again (Scene::ReloadFiles), or any other: Objects
    // added, removed or given other shapes or materials, lights and sky changed. A reload asked for while one compiles
    // waits for it. Throws ShapeError when the files cannot be put together (CollectShapeModules).
    void ReloadShapes(const Scene& scene);
    bool Reloading() const { return m_reloading.has_value(); }
    // The loaded scene's lights changed (moved, recolored): the next frame lights with these. False when their number
    // of each kind changed, which takes a reload (ReloadShapes) instead.
    bool UpdateLights(const std::vector<Light>& lights);
    // Call between frames. When a reload's compile is done and it worked, puts it in place and returns the Scene it
    // was for: when only the shapes' code and the Objects' values changed, the loaded scene takes them; otherwise
    // (rebuilt is then set) the scene is made again on the GPU, without the loading screen. When it did not compile,
    // or an Object's values no longer fit its shape's Params, error says why and the scene from before stays.
    // Otherwise returns nothing and leaves error empty.
    std::optional<Scene> FinishReload(std::string& error, bool* rebuilt = nullptr);
    // The update function changed the values of an Object's Params: they reach the next frame (SceneGpu::SetParams).
    void SetParams(uint32_t sceneObject, const Object& object) { m_scene->SetParams(sceneObject, object); }

    const std::vector<GpuProfiler::Timing>& GpuTimings() const { return m_profiler.Timings(); }
    // Dynamic resolution (RenderSettings::dynamicResolution), each frame of an interactive run, dt seconds after the
    // last: the frame rate is the GPU's time for a frame, smoothed, which vsync does not cap as it does the frames shown.
    void AdaptResolution(float dt);
    // The last rendered frame's inputs for a temporal upscaler.
    const UpscalerInputs& LastUpscalerInputs() const { return m_upscalerInputs; }

    void ResetGpuTimings() { m_profiler.ResetAverages(); }
    // The shader-visible descriptors in use, counting the ones freed by frames still on the GPU: for finding leaks.
    uint32_t DescriptorCount() const { return m_srvHeap.AllocatedCount(); }

    // Saves the next frame, before the UI is drawn, as a 24-bit BMP.
    void CaptureNextFrame(std::string path) { m_capturePath = std::move(path); }
    // Picking: the scene Object drawn at a pixel of the window (its client area, in pixels from its top left, not the
    // view's), read
    // back when the next frame is done: Render waits for it. Picked returns the answer once, then nothing until the
    // next Pick: the Object's index, or -1 for none (the sky, or a pixel outside the image).
    void Pick(float x, float y) { m_pickRequest = {x, y}; }
    std::optional<int32_t> Picked() { return std::exchange(m_picked, std::nullopt); }

    bool vsync = false;
    // Whether the app starts frames at most maxFps times a second (App.cpp paces the loop; the stats window toggles it).
    bool capFps = false;
    uint32_t maxFps = 120;
    bool statsWindow = true;  // the ImGui window of GPU times, settings and debug views
    RenderSettings settings;

private:
    struct Frame {
        ComPtr<ID3D12CommandAllocator> allocator;
        uint64_t fenceValue = 0;
    };

    void CreateDevice(bool debugLayer);
    void CreateSwapChain(HWND hwnd);
    void CreateBackBufferViews();
    void CreateSamplers();
    // Picks the upscaler for the settings (DLSS, else FSR 3.1, else none), sets the render size
    // from the display size and quality, and recreates the render targets. Waits for the GPU.
    void ConfigureUpscaler();
    void CreateRenderTargets();
    void BindCommon(D3D12_GPU_VIRTUAL_ADDRESS frameConstants);
    void CreateTileLists();
    void DrawStatsWindow();
    void WriteCapture();
    // Submits the frame's command list, presents, and moves on to the next frame slot.
    void SubmitAndPresent();
    void WaitForFence(uint64_t value);
    void WaitForGpu();

    ComPtr<IDXGIFactory6> m_factory;
    ComPtr<ID3D12Device> m_device;
    ComPtr<ID3D12CommandQueue> m_queue;
    ComPtr<IDXGISwapChain3> m_swapChain;
    ComPtr<ID3D12Resource> m_backBuffers[kBackBufferCount];
    ComPtr<ID3D12DescriptorHeap> m_rtvHeap;
    uint32_t m_rtvStride = 0;
    bool m_tearingSupported = false;

    Frame m_frames[kFramesInFlight];
    uint32_t m_frameIndex = 0;
    ComPtr<ID3D12GraphicsCommandList> m_cmd;
    ComPtr<ID3D12Fence> m_fence;
    uint64_t m_fenceValue = 0;
    HANDLE m_fenceEvent = nullptr;

    DescriptorHeap m_srvHeap;
    DescriptorHeap m_samplerHeap;
    UploadRing m_uploadRing;
    Uploader m_uploader;
    PipelineCache m_pipelines;
    GpuProfiler m_profiler;
    Gui m_gui;
    LoadingScreen m_loadingScreen;
    std::unique_ptr<SceneGpu> m_scene;  // the loaded scene; LoadScene makes it again for another
    Scene m_loadedScene;                // what it was made from, or last reloaded with
    // The Scene whose shapes compile now, on a thread of its own, and the Scene asked for since, which compiles next.
    struct Compiled {
        std::string error;  // empty when the shapes compiled
        std::vector<ShapeLayout> layouts;
        // Whether the scene is made again on the GPU: its Objects, materials, lights or sky differ from the loaded
        // one's, or a shape's parts did.
        bool rebuild = false;
        ShapeCalls::Prepared prepared;
    };
    struct Reload {
        Scene scene;
        std::future<Compiled> compiled;
    };
    std::optional<Reload> m_reloading;
    std::optional<Scene> m_nextReload;

    // Written by the march pass and read by the present pass, at render size; the upscaled image at display size.
    struct RenderTarget {
        ComPtr<ID3D12Resource> resource;
        uint32_t srv = IndexAllocator::kInvalid;
        uint32_t uav = IndexAllocator::kInvalid;
    };
    void CreateRenderTarget(RenderTarget& target, DXGI_FORMAT format, uint32_t width, uint32_t height);

    RenderTarget m_sceneColor;  // linear HDR
    RenderTarget m_hitDistance;
    RenderTarget m_stepCount;
    RenderTarget m_depth;
    RenderTarget m_motionVectors;
    RenderTarget m_reactive;
    RenderTarget m_objectId;  // Object entries, for picking (MarchConstants::objectIdIndex)
    RenderTarget m_upscaled;  // display size, only with an upscaler
    bool m_transparency = false;  // the scene has a transparent material: rgTransmit runs after rgMain
    // Written by rgMain for rgReflect (MarchConstants), always in UNORDERED_ACCESS.
    RenderTarget m_mirrorWeight;
    RenderTarget m_mirrorNormal;
    bool m_mirrors = false;  // the scene has a mirror material: rgReflect runs after rgMain

    // Upscalers, each null when unavailable, and the one in use.
    std::unique_ptr<Upscaler> m_dlss;
    std::unique_ptr<Upscaler> m_fsr;
    float m_gpuFrameMs = 0.0f;  // smoothed, for AdaptResolution; 0 after a change, until a frame at the new size
    float m_slowFor = 0.0f;     // how long the frame rate has been below the step down's, in seconds
    float m_fastFor = 0.0f;     // above the step up's
    bool m_dlssMade = false;  // whether m_dlss was tried: null after that when the GPU or driver has no DLSS
    bool m_fsrMade = false;
    Upscaler* m_upscaler = nullptr;
    UpscalerChoice m_appliedUpscaler = UpscalerChoice::Count;
    UpscalerQuality m_appliedQuality = UpscalerQuality::Count;
    uint32_t m_jitterPhases = 8;  // DLSS and FSR want 8 * (display / render size)^2

    // Temporal state for the upscaler inputs.
    uint64_t m_frameNumber = 0;
    float4x4 m_previousViewProjection;  // unjittered
    float m_previousTime = 0.0f;
    bool m_resetHistory = true;
    bool m_previousJitter = false;
    UpscalerInputs m_upscalerInputs;

    // Per-tile Object lists: written by the tile pass, read by the march pass. Sized for the render
    // targets, kTileListStride uints per tile.
    ComPtr<ID3D12Resource> m_tileLists;
    uint32_t m_tileListsSrv = IndexAllocator::kInvalid;
    uint32_t m_tileListsUav = IndexAllocator::kInvalid;
    uint32_t m_tilesX = 0;
    uint32_t m_tilesY = 0;
    bool m_debugLayer = false;

    std::string m_capturePath;
    // Picking (Pick): the pixel asked for, the texel copied back, and the answer.
    std::optional<float2> m_pickRequest;
    bool m_pickPending = false;
    ComPtr<ID3D12Resource> m_pickReadback;
    std::optional<int32_t> m_picked;
    ComPtr<ID3D12Resource> m_captureReadback;
    D3D12_PLACED_SUBRESOURCE_FOOTPRINT m_captureFootprint = {};

    uint32_t m_width = 0;  // render size
    uint32_t m_height = 0;
    uint32_t m_displayWidth = 0;  // view size, which the image is made for
    uint32_t m_displayHeight = 0;
    uint32_t m_viewX = 0, m_viewY = 0;  // the view's top left in the back buffer
    bool m_viewPlaced = false;  // SetView gave the view, else it is the whole back buffer
    uint32_t m_outputWidth = 0;  // back buffer size
    uint32_t m_outputHeight = 0;
};
