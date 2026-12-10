#include "Renderer.h"

#include "common/Shared.h"
#include "core/Paths.h"

#include <imgui.h>

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <filesystem>
#include <format>
#include <fstream>

// Defined by src/entry/TextureDir.cpp, compiled into each program.
extern const char* const kTextureDir;

namespace {

// The march's images between the march and the end of the frame: read by the upscaler and the present pass.
constexpr D3D12_RESOURCE_STATES kImageRead = D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE | D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE;

// What a .slime file's shape declares, from its parameters: no compile needed. The callables call its parts as
// PartShape (ShapeCalls).
ShapeLayout SlimeLayout(const Shape& shape) {
    ShapeLayout layout;
    layout.module = shape.Module();
    layout.type = "PartShape";
    for (const auto& [name, type] : shape.ParamTypes()) {
        ParamField field;
        field.name = name;
        field.type = type == "int" ? ParamField::Type::Int : type == "uint" ? ParamField::Type::Uint : ParamField::Type::Float;
        field.components = type.size() == 6 && type.starts_with("float") ? (uint32_t)(type[5] - '0') : 1;
        field.offset = layout.Size();
        layout.fields.push_back(std::move(field));
    }
    size_t parts = shape.PartSources().size();
    layout.parts = parts > 1 ? (uint32_t)parts : 0;
    return layout;
}

// What each shape of a scene declares: a .slime file's from its parameters, a Slang file's by reflection, in a session
// of its own that holds the Slang files. Any thread. Throws ShaderError when a file holds no shape, or the values an
// Object gives do not fit its shape's Params.
std::vector<ShapeLayout> SceneLayouts(const ShaderCompiler& compiler, const Scene& scene) {
    std::vector<ShapeLayout> layouts(scene.shapes.size());
    std::vector<const Shape*> reflected;
    std::vector<size_t> reflectedAt;
    std::vector<std::string> slime;
    for (size_t i = 0; i < scene.shapes.size(); ++i) {
        const Shape& shape = scene.shapes[i];
        if (!shape.PartSources().empty()) {
            layouts[i] = SlimeLayout(shape);
            slime.push_back(shape.Module());
        } else {
            reflected.push_back(&shape);
            reflectedAt.push_back(i);
        }
    }
    if (!reflected.empty()) {
        ShaderCompiler::Modules files;
        for (ShapeModule& module : scene.ShapeModules())
            if (std::find(slime.begin(), slime.end(), module.name) == slime.end())
                files.push_back({std::move(module.name), std::move(module.source), std::move(module.path)});
        std::vector<ShapeLayout> found = compiler.ReflectShapes(files, reflected);
        for (size_t i = 0; i < found.size(); ++i) layouts[reflectedAt[i]] = std::move(found[i]);
    }
    for (size_t i = 0; i < scene.objects.size(); ++i) {
        const Object& object = scene.objects[i];
        if (!object.shape) continue;
        try {
            PackParams(layouts[object.shapeIndex], object.params, object.bones,
                       object.rig && object.rig->asset ? &object.rig->asset->skeleton : nullptr);
        } catch (const ShapeError& error) {
            throw ShaderError(std::format("{}: object {} ({}): {}", object.shape->Path(), i, object.name, error.what()));
        }
    }
    return layouts;
}

// Every compute pass of the renderer and SceneGpu, for a precompile (LoadScene). The passes that call shapes are
// ShapeCalls'.
const ShaderCompiler::Entries kComputePasses = {
    {"accel/tiles", "csMain"}, {"accel/bvh", "csMortonCodes"}, {"accel/bvh", "csSortStep"},
    {"accel/bvh", "csHierarchy"}, {"accel/bvh", "csRefit"},
};

// Whether a material of the scene is transparent, which rgTransmit draws.
bool HasTransparency(const Scene& scene) {
    for (const Material& material : scene.materials)
        if (material.transmission > 0.0f) return true;
    return false;
}

// Whether a material of the scene is a mirror (kMirrorRoughness), whose reflections rgReflect traces.
bool HasMirrors(const Scene& scene) {
    for (const Material& material : scene.materials)
        if (material.roughness <= kMirrorRoughness) return true;
    return false;
}


bool SameMaterial(const Material& a, const Material& b) {
    return a.name == b.name && a.baseColor == b.baseColor && a.baseColorTexture == b.baseColorTexture && a.ormTexture == b.ormTexture &&
           a.normalTexture == b.normalTexture && a.textureScale == b.textureScale && a.metallic == b.metallic && a.roughness == b.roughness &&
           a.emissive == b.emissive && a.transmission == b.transmission && a.attenuationColor == b.attenuationColor &&
           a.attenuationDistance == b.attenuationDistance && a.code == b.code && a.textures == b.textures &&
           a.cavityRadius == b.cavityRadius && a.edgeRadius == b.edgeRadius;
}

bool SameLight(const Light& a, const Light& b) {
    return a.type == b.type && a.position == b.position && a.direction == b.direction && a.color == b.color && a.range == b.range &&
           a.bulbRadius == b.bulbRadius && a.castsShadows == b.castsShadows;
}

// Whether b lays out on the GPU as a does, so that a reload to it need only take its shapes and values: the same
// Objects, each with its shape or none, materials, place in the hierarchy and kind; the same materials and lights;
// the same sky. Static Objects stay where they were, so a static one must not move either.
bool SameLayout(const Scene& a, const Scene& b) {
    if (a.objects.size() != b.objects.size() || a.materials.size() != b.materials.size() || a.lights.size() != b.lights.size())
        return false;
    for (size_t i = 0; i < a.objects.size(); ++i) {
        const Object& x = a.objects[i];
        const Object& y = b.objects[i];
        if (x.shape.has_value() != y.shape.has_value() || x.materials != y.materials || x.parent != y.parent || x.dynamic != y.dynamic ||
            x.visible != y.visible || x.rig.has_value() != y.rig.has_value())
            return false;
        if (!x.dynamic && !(x.local.position == y.local.position && x.local.rotation == y.local.rotation && x.local.scale == y.local.scale))
            return false;
    }
    for (size_t i = 0; i < a.materials.size(); ++i)
        if (!SameMaterial(a.materials[i], b.materials[i])) return false;
    for (size_t i = 0; i < a.lights.size(); ++i)
        if (!SameLight(a.lights[i], b.lights[i])) return false;
    const Environment& e = a.environment;
    const Environment& f = b.environment;
    return e.sky == f.sky && e.skyIntensity == f.skyIntensity && e.sunThreshold == f.sunThreshold && e.towardSun == f.towardSun &&
           e.sunColor == f.sunColor && e.ambient == f.ambient && e.fogDensity == f.fogDensity && e.background == f.background;
}

// A checkbox that is on while the kSkip* flag is off.
void FeatureCheckbox(const char* label, uint32_t& skip, uint32_t flag) {
    bool on = (skip & flag) == 0;
    if (ImGui::Checkbox(label, &on)) skip = on ? skip & ~flag : skip | flag;
}

}  // namespace

void Renderer::Init(HWND hwnd, uint32_t width, uint32_t height, bool debugLayer) {
    m_outputWidth = m_displayWidth = m_width = width;
    m_outputHeight = m_displayHeight = m_height = height;
    m_debugLayer = debugLayer;

    CreateDevice(debugLayer);
    CreateSwapChain(hwnd);

    m_srvHeap.Init(m_device.Get(), D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV, kSrvHeapCapacity, true);
    m_samplerHeap.Init(m_device.Get(), D3D12_DESCRIPTOR_HEAP_TYPE_SAMPLER, kSamplerCount, true);
    CreateSamplers();

    m_uploadRing.Init(m_device.Get(), kUploadBytesPerFrame, kFramesInFlight);
    m_uploader.Init(m_device.Get(), m_queue.Get());
    m_pipelines.Init(m_device.Get(), ShaderDir().c_str(), CacheDir(),
                     {{"NORMALS_TETRAHEDRAL", settings.normals == kNormalsTetrahedral ? "1" : "0"}});
    try {
        m_pipelines.InitShapeCalls(settings.normals == kNormalsAnalytic);
    } catch (const std::exception& error) {
        Fatal("%s", error.what());
    }
    m_profiler.Init(m_device.Get(), m_queue.Get(), kFramesInFlight);
    m_gui.Init(hwnd, m_device.Get(), m_queue.Get(), &m_srvHeap, kFramesInFlight, kBackBufferFormat);
    m_loadingScreen.Init(m_device.Get(), m_uploader, m_srvHeap, ResourceDir() + "/splash.png", ResourceDir() + "/fonts/ProggyClean.ttf");
    // The upscaler and the render targets are made for the settings the first frame has (ConfigureUpscaler).
}

void Renderer::LoadScene(const Scene& scene, const LoadProgress& progress, bool precompile) {
    // The scene loaded before, if any: the frames in flight finish with it, and its shapes leave the compiler.
    if (m_scene) {
        WaitForGpu();
        m_reloading.reset();
        m_nextReload.reset();
        m_scene.reset();
        m_resetHistory = true;
    }
    m_scene = std::make_unique<SceneGpu>();

    // What the shapes declare, and their parts' callables, compiled where the cache does not have them.
    std::vector<ShapeLayout> layouts;
    try {
        layouts = SceneLayouts(m_pipelines.Compiler(), scene);
        ShapeCalls& calls = m_pipelines.Calls();
        if (progress) progress("Compiling shapes...");
        calls.Adopt(calls.Prepare(calls.MakePlan(scene, layouts)));
    } catch (const std::exception& error) {
        Fatal("%s", error.what());
    }
    m_transparency = HasTransparency(scene);
    m_mirrors = HasMirrors(scene);
    if (precompile) {
        const ShaderCompiler::Entries& passes = kComputePasses;
        if (progress) progress(std::format("Compiling shaders... ({} at once)", passes.size()));
        m_pipelines.PrecompileCompute(passes);
        m_pipelines.Graphics("post/present", "vsMain", "psMain", kBackBufferFormat);
    }
    m_scene->Init(m_device.Get(), m_srvHeap, m_samplerHeap, m_uploader, m_pipelines, scene, layouts, TextureDir(kTextureDir),
                 m_debugLayer, progress);
    m_loadedScene = scene;
    WaitForGpu();
}

void Renderer::ReloadShapes(const Scene& scene) {
    if (m_reloading) {
        m_nextReload = scene;
        return;
    }
    Reload reload;
    reload.scene = scene;
    // On a thread of its own: what the shapes declare, and the parts the state object lacks, compiled and added to a
    // new one, while the frames draw with the old. An Object's entries are laid out when the scene loads, one per part,
    // so a shape whose parts or shadow shape changed makes the scene again.
    bool sameLayout = SameLayout(m_loadedScene, scene);
    reload.compiled = std::async(std::launch::async, [this, scene, sameLayout, loaded = m_scene->Layouts()] {
        Compiled compiled;
        try {
            auto start = std::chrono::steady_clock::now();
            compiled.layouts = SceneLayouts(m_pipelines.Compiler(), scene);
            compiled.rebuild = !sameLayout || compiled.layouts.size() != loaded.size();
            for (size_t i = 0; i < compiled.layouts.size() && i < loaded.size(); ++i)
                if (compiled.layouts[i].PartCount() != loaded[i].PartCount() || compiled.layouts[i].shadow != loaded[i].shadow)
                    compiled.rebuild = true;
            ShapeCalls& calls = m_pipelines.Calls();
            compiled.prepared = calls.Prepare(calls.MakePlan(scene, compiled.layouts));
            printf("Shapes reloaded in %.2f s\n", std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count());
        } catch (const std::exception& error) {
            compiled.error = error.what();
        }
        return compiled;
    });
    m_reloading = std::move(reload);
}

void Renderer::AdaptResolution(float dt) {
    constexpr float kSlowFps = 30.0f, kFastFps = 120.0f, kHold = 2.0f;
    if (!settings.dynamicResolution || !m_upscaler || settings.quality != m_appliedQuality) return;
    float ms = 0.0f;
    for (const GpuProfiler::Timing& timing : m_profiler.Timings())
        if (timing.depth == 0 && strcmp(timing.name, "Frame") == 0) ms = timing.ms;
    if (ms <= 0.0f) return;
    m_gpuFrameMs = m_gpuFrameMs <= 0.0f ? ms : m_gpuFrameMs + (ms - m_gpuFrameMs) * (1.0f - std::exp(-dt / 0.25f));
    float fps = 1000.0f / m_gpuFrameMs;
    m_slowFor = fps < kSlowFps ? m_slowFor + dt : 0.0f;
    m_fastFor = fps > kFastFps ? m_fastFor + dt : 0.0f;
    int tier = (int)settings.quality;
    if (m_slowFor > kHold && tier + 1 < (int)UpscalerQuality::Count) ++tier;
    else if (m_fastFor > kHold && tier > 0) --tier;
    else return;
    printf("Dynamic resolution: %.0f fps on the GPU, %s\n", fps, QualityName((UpscalerQuality)tier));
    settings.quality = (UpscalerQuality)tier;
    m_slowFor = m_fastFor = m_gpuFrameMs = 0.0f;
    m_profiler.ResetAverages();
}

bool Renderer::UpdateLights(const std::vector<Light>& lights) {
    if (!m_scene || !m_scene->UpdateLights(lights)) return false;
    m_loadedScene.lights = lights;
    return true;
}

std::optional<Scene> Renderer::FinishReload(std::string& error, bool* rebuilt) {
    error.clear();
    if (rebuilt) *rebuilt = false;
    if (!m_reloading || m_reloading->compiled.wait_for(std::chrono::seconds(0)) != std::future_status::ready) return std::nullopt;
    Compiled compiled = m_reloading->compiled.get();
    error = compiled.error;
    std::optional<Scene> done;
    if (error.empty()) {
        // The frames in flight still use the old state object and tables.
        WaitForGpu();
        m_pipelines.Calls().Adopt(std::move(compiled.prepared));
        const Scene& scene = m_reloading->scene;
        if (compiled.rebuild) {
            // Made again: the GPU is done with the old one, and the shaders were compiled for the new one's shapes.
            m_scene = std::make_unique<SceneGpu>();
            m_scene->Init(m_device.Get(), m_srvHeap, m_samplerHeap, m_uploader, m_pipelines, scene, compiled.layouts,
                          TextureDir(kTextureDir), m_debugLayer, {});
            m_transparency = HasTransparency(scene);
            m_mirrors = HasMirrors(scene);
            m_resetHistory = true;
            if (rebuilt) *rebuilt = true;
        } else {
            m_scene->UpdateShapes(scene, compiled.layouts, m_pipelines);
        }
        m_loadedScene = scene;
        done = std::move(m_reloading->scene);
    }
    m_reloading.reset();
    if (m_nextReload) {
        Scene next = std::move(*m_nextReload);
        m_nextReload.reset();
        try {
            ReloadShapes(next);
        } catch (const ShapeError& failed) {
            if (error.empty()) error = failed.what();
        }
    }
    return done;
}

void Renderer::RenderLoadingScreen(const std::string& step) {
    WaitForFence(m_frames[m_frameIndex].fenceValue);
    m_srvHeap.BeginFrame(m_fenceValue + 1, m_fence->GetCompletedValue());
    m_gui.NewFrame();
    m_loadingScreen.Draw(step);

    Frame& frame = m_frames[m_frameIndex];
    CHECK_HR(frame.allocator->Reset());
    CHECK_HR(m_cmd->Reset(frame.allocator.Get(), nullptr));
    BindCommon(0);
    uint32_t backBufferIndex = m_swapChain->GetCurrentBackBufferIndex();
    ID3D12Resource* backBuffer = m_backBuffers[backBufferIndex].Get();
    D3D12_CPU_DESCRIPTOR_HANDLE rtv = m_rtvHeap->GetCPUDescriptorHandleForHeapStart();
    rtv.ptr += backBufferIndex * m_rtvStride;
    Barriers().Transition(backBuffer, D3D12_RESOURCE_STATE_PRESENT, D3D12_RESOURCE_STATE_RENDER_TARGET).Flush(m_cmd.Get());
    m_cmd->OMSetRenderTargets(1, &rtv, FALSE, nullptr);
    D3D12_VIEWPORT viewport = {0.0f, 0.0f, (float)m_outputWidth, (float)m_outputHeight, 0.0f, 1.0f};
    D3D12_RECT scissor = {0, 0, (LONG)m_outputWidth, (LONG)m_outputHeight};
    m_cmd->RSSetViewports(1, &viewport);
    m_cmd->RSSetScissorRects(1, &scissor);
    m_gui.Render(m_cmd.Get());
    Barriers().Transition(backBuffer, D3D12_RESOURCE_STATE_RENDER_TARGET, D3D12_RESOURCE_STATE_PRESENT).Flush(m_cmd.Get());
    CHECK_HR(m_cmd->Close());
    SubmitAndPresent();
}

void Renderer::Shutdown() {
    if (!m_device) return;
    WaitForGpu();
    m_upscaler = nullptr;
    m_dlss.reset();
    m_fsr.reset();
    m_gui.Shutdown();
    m_uploader.Shutdown();
    CloseHandle(m_fenceEvent);
}

void Renderer::CreateDevice(bool debugLayer) {
    UINT factoryFlags = 0;
    if (debugLayer) {
        ComPtr<ID3D12Debug> debug;
        if (SUCCEEDED(D3D12GetDebugInterface(IID_PPV_ARGS(&debug)))) {
            debug->EnableDebugLayer();
            factoryFlags |= DXGI_CREATE_FACTORY_DEBUG;
        }
    }
    CHECK_HR(CreateDXGIFactory2(factoryFlags, IID_PPV_ARGS(&m_factory)));

    ComPtr<IDXGIAdapter1> adapter;
    for (UINT i = 0; m_factory->EnumAdapterByGpuPreference(i, DXGI_GPU_PREFERENCE_HIGH_PERFORMANCE, IID_PPV_ARGS(&adapter)) !=
                     DXGI_ERROR_NOT_FOUND;
         ++i) {
        DXGI_ADAPTER_DESC1 desc;
        adapter->GetDesc1(&desc);
        if (desc.Flags & DXGI_ADAPTER_FLAG_SOFTWARE) continue;
        if (SUCCEEDED(D3D12CreateDevice(adapter.Get(), D3D_FEATURE_LEVEL_12_1, IID_PPV_ARGS(&m_device)))) {
            printf("Adapter: %ls\n", desc.Description);
            break;
        }
    }
    if (!m_device) Fatal("No D3D12 adapter with feature level 12_1");

    // Debug layer messages go to the console as well as the debugger output.
    ComPtr<ID3D12InfoQueue1> infoQueue;
    if (debugLayer && SUCCEEDED(m_device.As(&infoQueue))) {
        auto print = [](D3D12_MESSAGE_CATEGORY, D3D12_MESSAGE_SEVERITY severity, D3D12_MESSAGE_ID, LPCSTR description, void*) {
            if (severity <= D3D12_MESSAGE_SEVERITY_WARNING) fprintf(stderr, "D3D12: %s\n", description);
        };
        DWORD cookie = 0;
        infoQueue->RegisterMessageCallback(print, D3D12_MESSAGE_CALLBACK_FLAG_NONE, nullptr, &cookie);
    }

    D3D12_FEATURE_DATA_SHADER_MODEL shaderModel = {D3D_SHADER_MODEL_6_6};
    if (FAILED(m_device->CheckFeatureSupport(D3D12_FEATURE_SHADER_MODEL, &shaderModel, sizeof(shaderModel))) ||
        shaderModel.HighestShaderModel < D3D_SHADER_MODEL_6_6)
        Fatal("Shader Model 6.6 is not supported");

    // ResourceDescriptorHeap[] needs resource binding tier 3.
    D3D12_FEATURE_DATA_D3D12_OPTIONS options = {};
    CHECK_HR(m_device->CheckFeatureSupport(D3D12_FEATURE_D3D12_OPTIONS, &options, sizeof(options)));
    if (options.ResourceBindingTier < D3D12_RESOURCE_BINDING_TIER_3) Fatal("Resource binding tier 3 is not supported");

    D3D12_COMMAND_QUEUE_DESC queueDesc = {};
    queueDesc.Type = D3D12_COMMAND_LIST_TYPE_DIRECT;
    CHECK_HR(m_device->CreateCommandQueue(&queueDesc, IID_PPV_ARGS(&m_queue)));

    for (Frame& frame : m_frames)
        CHECK_HR(m_device->CreateCommandAllocator(D3D12_COMMAND_LIST_TYPE_DIRECT, IID_PPV_ARGS(&frame.allocator)));
    CHECK_HR(m_device->CreateCommandList(0, D3D12_COMMAND_LIST_TYPE_DIRECT, m_frames[0].allocator.Get(), nullptr,
                                         IID_PPV_ARGS(&m_cmd)));
    CHECK_HR(m_cmd->Close());

    CHECK_HR(m_device->CreateFence(0, D3D12_FENCE_FLAG_NONE, IID_PPV_ARGS(&m_fence)));
    m_fenceEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
}

void Renderer::CreateSwapChain(HWND hwnd) {
    BOOL tearing = FALSE;
    m_tearingSupported = SUCCEEDED(m_factory->CheckFeatureSupport(DXGI_FEATURE_PRESENT_ALLOW_TEARING, &tearing, sizeof(tearing))) && tearing;

    DXGI_SWAP_CHAIN_DESC1 desc = {};
    desc.Width = m_outputWidth;
    desc.Height = m_outputHeight;
    desc.Format = kBackBufferFormat;
    desc.SampleDesc.Count = 1;
    desc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    desc.BufferCount = kBackBufferCount;
    desc.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD;
    desc.Flags = m_tearingSupported ? DXGI_SWAP_CHAIN_FLAG_ALLOW_TEARING : 0;

    ComPtr<IDXGISwapChain1> swapChain;
    CHECK_HR(m_factory->CreateSwapChainForHwnd(m_queue.Get(), hwnd, &desc, nullptr, nullptr, &swapChain));
    CHECK_HR(swapChain.As(&m_swapChain));
    CHECK_HR(m_factory->MakeWindowAssociation(hwnd, DXGI_MWA_NO_ALT_ENTER));

    D3D12_DESCRIPTOR_HEAP_DESC heapDesc = {};
    heapDesc.Type = D3D12_DESCRIPTOR_HEAP_TYPE_RTV;
    heapDesc.NumDescriptors = kBackBufferCount;
    CHECK_HR(m_device->CreateDescriptorHeap(&heapDesc, IID_PPV_ARGS(&m_rtvHeap)));
    m_rtvStride = m_device->GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_RTV);

    CreateBackBufferViews();
}

void Renderer::CreateBackBufferViews() {
    D3D12_CPU_DESCRIPTOR_HANDLE rtv = m_rtvHeap->GetCPUDescriptorHandleForHeapStart();
    for (uint32_t i = 0; i < kBackBufferCount; ++i) {
        CHECK_HR(m_swapChain->GetBuffer(i, IID_PPV_ARGS(&m_backBuffers[i])));
        m_device->CreateRenderTargetView(m_backBuffers[i].Get(), nullptr, rtv);
        rtv.ptr += m_rtvStride;
    }
}

void Renderer::CreateSamplers() {
    auto create = [&](uint32_t slot, D3D12_FILTER filter, D3D12_TEXTURE_ADDRESS_MODE address) {
        if (m_samplerHeap.Allocate() != slot) Fatal("Sampler slot %u allocated out of order", slot);
        D3D12_SAMPLER_DESC desc = {};
        desc.Filter = filter;
        desc.AddressU = desc.AddressV = desc.AddressW = address;
        desc.MaxAnisotropy = filter == D3D12_FILTER_ANISOTROPIC ? 16 : 1;
        desc.MaxLOD = D3D12_FLOAT32_MAX;
        m_device->CreateSampler(&desc, m_samplerHeap.Cpu(slot));
    };
    create(kSamplerLinearWrap, D3D12_FILTER_MIN_MAG_MIP_LINEAR, D3D12_TEXTURE_ADDRESS_MODE_WRAP);
    create(kSamplerLinearClamp, D3D12_FILTER_MIN_MAG_MIP_LINEAR, D3D12_TEXTURE_ADDRESS_MODE_CLAMP);
    create(kSamplerPointClamp, D3D12_FILTER_MIN_MAG_MIP_POINT, D3D12_TEXTURE_ADDRESS_MODE_CLAMP);
    create(kSamplerAnisoWrap, D3D12_FILTER_ANISOTROPIC, D3D12_TEXTURE_ADDRESS_MODE_WRAP);
}

void Renderer::CreateRenderTarget(RenderTarget& target, DXGI_FORMAT format, uint32_t width, uint32_t height) {
    // On resize the GPU is idle, so the views are rewritten in place at the same heap indices.
    if (target.srv == IndexAllocator::kInvalid) {
        target.srv = m_srvHeap.Allocate();
        target.uav = m_srvHeap.Allocate();
    }
    target.resource = CreateTexture2D(m_device.Get(), width, height, format, D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS,
                                      D3D12_RESOURCE_STATE_UNORDERED_ACCESS);
    CreateTextureSrv(m_device.Get(), target.resource.Get(), m_srvHeap.Cpu(target.srv));
    CreateTextureUav(m_device.Get(), target.resource.Get(), m_srvHeap.Cpu(target.uav));
}

void Renderer::CreateRenderTargets() {
    CreateRenderTarget(m_sceneColor, DXGI_FORMAT_R16G16B16A16_FLOAT, m_width, m_height);
    CreateRenderTarget(m_hitDistance, DXGI_FORMAT_R32_FLOAT, m_width, m_height);
    CreateRenderTarget(m_stepCount, DXGI_FORMAT_R16_UINT, m_width, m_height);
    CreateRenderTarget(m_depth, DXGI_FORMAT_R32_FLOAT, m_width, m_height);
    CreateRenderTarget(m_motionVectors, DXGI_FORMAT_R16G16_FLOAT, m_width, m_height);
    CreateRenderTarget(m_reactive, DXGI_FORMAT_R8_UNORM, m_width, m_height);
    CreateRenderTarget(m_objectId, DXGI_FORMAT_R32_UINT, m_width, m_height);
    CreateRenderTarget(m_mirrorWeight, DXGI_FORMAT_R16G16B16A16_FLOAT, m_width, m_height);
    CreateRenderTarget(m_mirrorNormal, DXGI_FORMAT_R16G16B16A16_FLOAT, m_width, m_height);
    if (m_upscaler) CreateRenderTarget(m_upscaled, DXGI_FORMAT_R16G16B16A16_FLOAT, m_displayWidth, m_displayHeight);
    else m_upscaled.resource.Reset();
    m_resetHistory = true;
    CreateTileLists();
}

void Renderer::CreateTileLists() {
    m_tilesX = (m_width + kTileSize - 1) / kTileSize;
    m_tilesY = (m_height + kTileSize - 1) / kTileSize;
    uint32_t elements = m_tilesX * m_tilesY * kTileListStride;
    if (m_tileListsSrv == IndexAllocator::kInvalid) {
        m_tileListsSrv = m_srvHeap.Allocate();
        m_tileListsUav = m_srvHeap.Allocate();
    }
    m_tileLists = CreateBuffer(m_device.Get(), (uint64_t)elements * 4, D3D12_HEAP_TYPE_DEFAULT, D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS);
    CreateStructuredSrv(m_device.Get(), m_tileLists.Get(), elements, 4, m_srvHeap.Cpu(m_tileListsSrv));
    CreateStructuredUav(m_device.Get(), m_tileLists.Get(), elements, 4, m_srvHeap.Cpu(m_tileListsUav));
}

void Renderer::Resize(uint32_t width, uint32_t height) {
    if (width == 0 || height == 0 || (width == m_outputWidth && height == m_outputHeight)) return;
    WaitForGpu();
    for (auto& buffer : m_backBuffers) buffer.Reset();
    CHECK_HR(m_swapChain->ResizeBuffers(kBackBufferCount, width, height, kBackBufferFormat,
                                        m_tearingSupported ? DXGI_SWAP_CHAIN_FLAG_ALLOW_TEARING : 0));
    m_outputWidth = width;
    m_outputHeight = height;
    CreateBackBufferViews();
    // A placed view keeps its place, inside the new size; the program places it again for the new window.
    if (m_viewPlaced) SetView(m_viewX, m_viewY, m_displayWidth, m_displayHeight);
    else SetView(0, 0, 0, 0);
}

void Renderer::SetView(uint32_t x, uint32_t y, uint32_t width, uint32_t height) {
    m_viewPlaced = width > 0 && height > 0;
    if (!m_viewPlaced) x = y = 0, width = m_outputWidth, height = m_outputHeight;
    // Inside the back buffer, a pixel at least.
    x = std::min(x, m_outputWidth - 1);
    y = std::min(y, m_outputHeight - 1);
    width = std::clamp(width, 1u, m_outputWidth - x);
    height = std::clamp(height, 1u, m_outputHeight - y);
    m_viewX = x;
    m_viewY = y;
    if (width == m_displayWidth && height == m_displayHeight) return;
    m_displayWidth = width;
    m_displayHeight = height;
    ConfigureUpscaler();
}

void Renderer::ConfigureUpscaler() {
    WaitForGpu();
    m_appliedUpscaler = settings.upscaler;
    m_appliedQuality = settings.quality;

    // Each upscaler is made the first time it is chosen, or is DLSS's fallback: making DLSS takes over a second, which
    // a run without upscaling does not wait for.
    if (settings.upscaler == UpscalerChoice::Dlss && !m_dlssMade) {
        m_dlssMade = true;
        // NGX writes its logs to the cache folder, so it must exist.
        std::error_code ignored;
        std::filesystem::create_directories(CacheDir(), ignored);
        m_dlss = CreateDlssUpscaler(m_device.Get(), m_uploader);
    }
    if (settings.upscaler != UpscalerChoice::Off && !m_fsrMade) {
        m_fsrMade = true;
        m_fsr = CreateFsr3Upscaler(m_device.Get());
    }

    // The chosen upscaler, then the fallbacks.
    std::vector<Upscaler*> candidates;
    if (settings.upscaler == UpscalerChoice::Dlss) candidates = {m_dlss.get(), m_fsr.get()};
    if (settings.upscaler == UpscalerChoice::Fsr) candidates = {m_fsr.get()};
    float ratio = UpscaleRatio(settings.quality);
    uint32_t width = std::max(1u, (uint32_t)std::lround(m_displayWidth / ratio));
    uint32_t height = std::max(1u, (uint32_t)std::lround(m_displayHeight / ratio));
    m_upscaler = nullptr;
    for (Upscaler* candidate : candidates) {
        if (candidate && candidate->Configure(width, height, m_displayWidth, m_displayHeight, settings.quality)) {
            m_upscaler = candidate;
            break;
        }
    }
    m_width = m_upscaler ? width : m_displayWidth;
    m_height = m_upscaler ? height : m_displayHeight;
    m_jitterPhases = m_upscaler ? std::max(8u, (uint32_t)std::ceil(8.0f * ratio * ratio)) : 8u;
    CreateRenderTargets();
    printf("Rendering %ux%u for %ux%u, %s\n", m_width, m_height, m_displayWidth, m_displayHeight,
           m_upscaler ? m_upscaler->Name() : "no upscaler");
}

void Renderer::BindCommon(D3D12_GPU_VIRTUAL_ADDRESS frameConstants) {
    ID3D12DescriptorHeap* heaps[] = {m_srvHeap.Get(), m_samplerHeap.Get()};
    m_cmd->SetDescriptorHeaps(2, heaps);
    m_cmd->SetComputeRootSignature(m_pipelines.RootSignature());
    m_cmd->SetGraphicsRootSignature(m_pipelines.RootSignature());
    if (frameConstants) {
        m_cmd->SetComputeRootConstantBufferView(PipelineCache::kFrameConstants, frameConstants);
        m_cmd->SetGraphicsRootConstantBufferView(PipelineCache::kFrameConstants, frameConstants);
    }
}

void Renderer::BeginFrame() {
    WaitForFence(m_frames[m_frameIndex].fenceValue);

    // This frame signals m_fenceValue + 1 when it is submitted.
    m_srvHeap.BeginFrame(m_fenceValue + 1, m_fence->GetCompletedValue());
    m_scene->ReadDynamicBounds(m_frameIndex);
    m_uploadRing.BeginFrame(m_frameIndex);
    m_profiler.BeginFrame(m_frameIndex);
    m_gui.NewFrame();
}

void Renderer::Render(const FrameView& view) {
    // The upscaler settings changed in the UI last frame.
    if (settings.upscaler != m_appliedUpscaler || settings.quality != m_appliedQuality) ConfigureUpscaler();

    // The values of a static Object's Params changed: its box and the BVH follow before the frame.
    if (m_scene->BoundsStale()) {
        WaitForGpu();
        m_scene->ComputeBounds(m_pipelines);
    }

    Frame& frame = m_frames[m_frameIndex];
    CHECK_HR(frame.allocator->Reset());
    CHECK_HR(m_cmd->Reset(frame.allocator.Get(), nullptr));
    BindCommon(0);

    float aspect = (float)m_displayWidth / (float)m_displayHeight;
    float2 size = {(float)m_width, (float)m_height};
    bool jitterOn = m_upscaler || settings.jitter;
    float2 jitter = jitterOn ? JitterOffset((uint32_t)(m_frameNumber % m_jitterPhases), m_jitterPhases) : float2{};
    if (view.cut || jitterOn != m_previousJitter) m_resetHistory = true;
    m_previousJitter = jitterOn;

    FrameConstants constants;
    constants.view = view.camera->View();
    float4x4 projection = view.camera->Projection(aspect);
    constants.projection = JitterProjection(projection, jitter, size);
    constants.viewProjection = constants.projection * constants.view;
    constants.inverseCameraProjection = Inverse(constants.projection * RotationMatrix(Conjugate(view.camera->Orientation())));
    constants.unjitteredViewProjection = projection * constants.view;
    constants.previousViewProjection = m_resetHistory ? constants.unjitteredViewProjection : m_previousViewProjection;
    constants.jitter = jitter;
    constants.cameraPosition = view.camera->position;
    constants.time = view.time;
    constants.renderSize = {(float)m_width, (float)m_height};
    constants.invRenderSize = {1.0f / m_width, 1.0f / m_height};
    constants.pixelSpreadAngle = 2.0f * std::tan(view.camera->fovY * 0.5f) / (float)m_height;
    m_scene->FillFrameConstants(constants);
    constants.sunShadowStrength = settings.shadowStrength;
    D3D12_GPU_VIRTUAL_ADDRESS frameConstants = m_uploadRing.Push(constants);
    m_cmd->SetComputeRootConstantBufferView(PipelineCache::kFrameConstants, frameConstants);
    m_cmd->SetGraphicsRootConstantBufferView(PipelineCache::kFrameConstants, frameConstants);

    uint32_t backBufferIndex = m_swapChain->GetCurrentBackBufferIndex();
    ID3D12Resource* backBuffer = m_backBuffers[backBufferIndex].Get();
    D3D12_CPU_DESCRIPTOR_HANDLE rtv = m_rtvHeap->GetCPUDescriptorHandleForHeapStart();
    rtv.ptr += backBufferIndex * m_rtvStride;

    {
        GpuScope frameScope(m_profiler, m_cmd.Get(), "Frame");

        m_scene->WriteMovedObjects(m_cmd.Get(), m_uploadRing);
        m_scene->RecordDynamicBounds(m_cmd.Get(), m_pipelines, m_profiler, m_frameIndex);
        m_scene->BuildBvh(m_cmd.Get(), m_pipelines, m_profiler);

        // The tile lists buffer, like every buffer, starts each command list in COMMON.
        Barriers().Transition(m_tileLists.Get(), D3D12_RESOURCE_STATE_COMMON, D3D12_RESOURCE_STATE_UNORDERED_ACCESS).Flush(m_cmd.Get());
        {
            GpuScope scope(m_profiler, m_cmd.Get(), "Tiles");
            TileConstants pass = {};
            pass.listsIndex = m_tileListsUav;
            pass.tileCount = {m_tilesX, m_tilesY};
            pass.maxDistance = settings.maxDistance;
            pass.listSize = (uint32_t)std::clamp(settings.tileListSize, 1, (int)kMaxTileObjects);
            m_cmd->SetPipelineState(m_pipelines.Compute("accel/tiles", "csMain"));
            m_cmd->SetComputeRoot32BitConstants(PipelineCache::kRootConstants, sizeof(pass) / 4, &pass, 0);
            m_cmd->Dispatch((m_tilesX + 7) / 8, (m_tilesY + 7) / 8, 1);
        }
        if ((settings.skip & kSkipTileDepth) == 0) {
            Barriers().Uav(m_tileLists.Get()).Flush(m_cmd.Get());
            GpuScope scope(m_profiler, m_cmd.Get(), "Tile depth");
            MarchConstants pass = {};
            pass.maxDistance = settings.maxDistance;
            pass.tileListsIndex = m_tileListsUav;
            pass.tilesPerRow = m_tilesX;
            m_cmd->SetComputeRoot32BitConstants(PipelineCache::kRootConstants, sizeof(pass) / 4, &pass, 0);
            m_pipelines.Calls().Dispatch(m_cmd.Get(), ShapeCalls::Pass::TileDepth, m_tilesX * m_tilesY);
        }
        Barriers()
            .Transition(m_tileLists.Get(), D3D12_RESOURCE_STATE_UNORDERED_ACCESS, D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE)
            .Flush(m_cmd.Get());

        {
            GpuScope scope(m_profiler, m_cmd.Get(), "March");
            MarchConstants pass = {};
            pass.colorIndex = m_sceneColor.uav;
            pass.distanceIndex = m_hitDistance.uav;
            pass.stepsIndex = m_stepCount.uav;
            pass.maxSteps = (uint32_t)settings.maxSteps;
            pass.maxDistance = settings.maxDistance;
            pass.hitEpsilon = settings.hitEpsilon;
            pass.depthIndex = m_depth.uav;
            pass.motionVectorsIndex = m_motionVectors.uav;
            pass.reactiveIndex = m_reactive.uav;
            pass.view = settings.view;
            pass.skip = settings.skip;
            pass.aoStrength = settings.aoStrength;
            pass.sunShadowSteps = (uint32_t)std::max(settings.sunShadowSteps, 1);
            pass.pointShadowSteps = (uint32_t)std::max(settings.pointShadowSteps, 1);
            pass.aoSteps = (uint32_t)std::max(settings.aoSteps, 1);
            pass.tileListsIndex = m_tileListsSrv;
            pass.tilesPerRow = m_tilesX;
            // Debug views show the surfaces themselves.
            bool seeThrough = m_transparency && settings.view == kViewLit && (settings.skip & kSkipTransparency) == 0;
            pass.seeThrough = seeThrough ? 1 : 0;
            bool mirrors = m_mirrors && settings.view == kViewLit && (settings.skip & kSkipReflections) == 0;
            pass.mirrors = mirrors ? 1 : 0;
            pass.mirrorWeightIndex = m_mirrorWeight.uav;
            pass.mirrorNormalIndex = m_mirrorNormal.uav;
            pass.objectIdIndex = m_objectId.uav;
            // One ray per pixel.
            m_cmd->SetComputeRoot32BitConstants(PipelineCache::kRootConstants, sizeof(pass) / 4, &pass, 0);
            m_pipelines.Calls().Dispatch(m_cmd.Get(), ShapeCalls::Pass::March, m_width, m_height);

            // The mirrors' reflections, added to what csMain drew, before the transparent Objects go over it.
            if (mirrors) {
                Barriers()
                    .Uav(m_sceneColor.resource.Get())
                    .Uav(m_hitDistance.resource.Get())
                    .Uav(m_reactive.resource.Get())
                    .Uav(m_mirrorWeight.resource.Get())
                    .Uav(m_mirrorNormal.resource.Get())
                    .Flush(m_cmd.Get());
                GpuScope reflectScope(m_profiler, m_cmd.Get(), "Reflections");
                m_pipelines.Calls().Dispatch(m_cmd.Get(), ShapeCalls::Pass::Reflect, m_width, m_height);
            }

            // The transparent Objects, over what rgMain drew behind them.
            if (seeThrough) {
                Barriers()
                    .Uav(m_sceneColor.resource.Get())
                    .Uav(m_hitDistance.resource.Get())
                    .Uav(m_depth.resource.Get())
                    .Uav(m_motionVectors.resource.Get())
                    .Uav(m_reactive.resource.Get())
                    .Flush(m_cmd.Get());
                GpuScope transmitScope(m_profiler, m_cmd.Get(), "Transparency");
                m_pipelines.Calls().Dispatch(m_cmd.Get(), ShapeCalls::Pass::Transmit, m_width, m_height);
            }
        }

        // The march's images are read by the upscaler (compute) and the present pass (pixel).
        Barriers()
            .Transition(m_sceneColor.resource.Get(), D3D12_RESOURCE_STATE_UNORDERED_ACCESS, kImageRead)
            .Transition(m_hitDistance.resource.Get(), D3D12_RESOURCE_STATE_UNORDERED_ACCESS, kImageRead)
            .Transition(m_stepCount.resource.Get(), D3D12_RESOURCE_STATE_UNORDERED_ACCESS, kImageRead)
            .Transition(m_depth.resource.Get(), D3D12_RESOURCE_STATE_UNORDERED_ACCESS, kImageRead)
            .Transition(m_motionVectors.resource.Get(), D3D12_RESOURCE_STATE_UNORDERED_ACCESS, kImageRead)
            .Transition(m_reactive.resource.Get(), D3D12_RESOURCE_STATE_UNORDERED_ACCESS, kImageRead)
            .Transition(backBuffer, D3D12_RESOURCE_STATE_PRESENT, D3D12_RESOURCE_STATE_RENDER_TARGET)
            .Flush(m_cmd.Get());

        m_upscalerInputs.color = m_sceneColor.resource.Get();
        m_upscalerInputs.depth = m_depth.resource.Get();
        m_upscalerInputs.motionVectors = m_motionVectors.resource.Get();
        m_upscalerInputs.reactive = m_reactive.resource.Get();
        m_upscalerInputs.jitter = jitter;
        m_upscalerInputs.exposure = settings.exposure;
        m_upscalerInputs.reset = m_resetHistory;
        m_upscalerInputs.width = m_width;
        m_upscalerInputs.height = m_height;
        m_upscalerInputs.nearZ = view.camera->nearZ;
        m_upscalerInputs.fovY = view.camera->fovY;
        m_upscalerInputs.frameTimeMs = m_frameNumber > 0 ? (view.time - m_previousTime) * 1000.0f : 0.0f;

        if (m_upscaler) {
            {
                GpuScope scope(m_profiler, m_cmd.Get(), "Upscale");
                m_upscaler->Dispatch(m_cmd.Get(), m_upscalerInputs, m_upscaled.resource.Get(), settings.sharpness);
            }
            // The upscaler bound its own descriptor heaps and pipeline.
            BindCommon(frameConstants);
            Barriers()
                .Transition(m_upscaled.resource.Get(), D3D12_RESOURCE_STATE_UNORDERED_ACCESS, D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE)
                .Flush(m_cmd.Get());
        }

        m_cmd->OMSetRenderTargets(1, &rtv, FALSE, nullptr);
        // Black around a view smaller than the back buffer, which a flip swap chain leaves undefined.
        if (m_displayWidth != m_outputWidth || m_displayHeight != m_outputHeight) {
            const float black[4] = {0, 0, 0, 1};
            m_cmd->ClearRenderTargetView(rtv, black, 0, nullptr);
        }
        D3D12_VIEWPORT viewport = {(float)m_viewX, (float)m_viewY, (float)m_displayWidth, (float)m_displayHeight, 0.0f, 1.0f};
        D3D12_RECT scissor = {(LONG)m_viewX, (LONG)m_viewY, (LONG)(m_viewX + m_displayWidth), (LONG)(m_viewY + m_displayHeight)};
        m_cmd->RSSetViewports(1, &viewport);
        m_cmd->RSSetScissorRects(1, &scissor);

        {
            GpuScope scope(m_profiler, m_cmd.Get(), "Present");
            PresentConstants pass = {};
            pass.colorIndex = m_sceneColor.srv;
            pass.distanceIndex = m_hitDistance.srv;
            pass.stepsIndex = m_stepCount.srv;
            pass.view = settings.view;
            pass.exposure = settings.exposure;
            pass.maxSteps = (uint32_t)settings.maxSteps;
            pass.maxDistance = settings.maxDistance;
            pass.nearZ = view.camera->nearZ;
            pass.depthIndex = m_depth.srv;
            pass.motionVectorsIndex = m_motionVectors.srv;
            pass.reactiveIndex = m_reactive.srv;
            pass.upscaledIndex = m_upscaler ? m_upscaled.srv : kInvalidIndex;
            pass.renderScale = {(float)m_width / m_displayWidth, (float)m_height / m_displayHeight};
            pass.tonemap = settings.tonemap;
            pass.hazeDensity = settings.hazeDensity;
            pass.hazeColor = {settings.hazeColor[0], settings.hazeColor[1], settings.hazeColor[2]};
            pass.saturation = settings.saturation;
            pass.contrast = settings.contrast;
            pass.sharpen = settings.sharpen;
            pass.lift = {settings.lift[0], settings.lift[1], settings.lift[2]};
            pass.viewX = m_viewX;
            pass.viewY = m_viewY;
            pass.gain = {settings.gain[0], settings.gain[1], settings.gain[2]};
            m_cmd->SetPipelineState(m_pipelines.Graphics("post/present", "vsMain", "psMain", kBackBufferFormat));
            m_cmd->SetGraphicsRoot32BitConstants(PipelineCache::kRootConstants, sizeof(pass) / 4, &pass, 0);
            m_cmd->IASetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
            m_cmd->DrawInstanced(3, 1, 0, 0);
        }

        // A pick: the texel under the pixel asked for, from the image at render size.
        // A pixel outside the view has nothing under it.
        if (m_pickRequest) {
            float px = m_pickRequest->x - (float)m_viewX, py = m_pickRequest->y - (float)m_viewY;
            if (px < 0.0f || py < 0.0f || px >= (float)m_displayWidth || py >= (float)m_displayHeight) {
                m_pickRequest.reset();
                m_picked = -1;
            }
        }
        if (m_pickRequest) {
            float px = m_pickRequest->x - (float)m_viewX, py = m_pickRequest->y - (float)m_viewY;
            uint32_t x = (uint32_t)std::clamp(px * m_width / std::max(m_displayWidth, 1u), 0.0f, (float)m_width - 1);
            uint32_t y = (uint32_t)std::clamp(py * m_height / std::max(m_displayHeight, 1u), 0.0f, (float)m_height - 1);
            m_pickRequest.reset();
            if (!m_pickReadback) m_pickReadback = CreateBuffer(m_device.Get(), D3D12_TEXTURE_DATA_PITCH_ALIGNMENT, D3D12_HEAP_TYPE_READBACK);
            Barriers().Transition(m_objectId.resource.Get(), D3D12_RESOURCE_STATE_UNORDERED_ACCESS, D3D12_RESOURCE_STATE_COPY_SOURCE).Flush(m_cmd.Get());
            D3D12_TEXTURE_COPY_LOCATION dst = {m_pickReadback.Get(), D3D12_TEXTURE_COPY_TYPE_PLACED_FOOTPRINT};
            dst.PlacedFootprint.Footprint = {DXGI_FORMAT_R32_UINT, 1, 1, 1, D3D12_TEXTURE_DATA_PITCH_ALIGNMENT};
            D3D12_TEXTURE_COPY_LOCATION src = {m_objectId.resource.Get(), D3D12_TEXTURE_COPY_TYPE_SUBRESOURCE_INDEX};
            D3D12_BOX texel = {x, y, 0, x + 1, y + 1, 1};
            m_cmd->CopyTextureRegion(&dst, 0, 0, 0, &src, &texel);
            Barriers().Transition(m_objectId.resource.Get(), D3D12_RESOURCE_STATE_COPY_SOURCE, D3D12_RESOURCE_STATE_UNORDERED_ACCESS).Flush(m_cmd.Get());
            m_pickPending = true;
        }

        if (!m_capturePath.empty()) {
            D3D12_RESOURCE_DESC desc = backBuffer->GetDesc();
            UINT64 total = 0;
            m_device->GetCopyableFootprints(&desc, 0, 1, 0, &m_captureFootprint, nullptr, nullptr, &total);
            m_captureReadback = CreateBuffer(m_device.Get(), total, D3D12_HEAP_TYPE_READBACK);
            Barriers().Transition(backBuffer, D3D12_RESOURCE_STATE_RENDER_TARGET, D3D12_RESOURCE_STATE_COPY_SOURCE).Flush(m_cmd.Get());
            D3D12_TEXTURE_COPY_LOCATION dst = {m_captureReadback.Get(), D3D12_TEXTURE_COPY_TYPE_PLACED_FOOTPRINT};
            dst.PlacedFootprint = m_captureFootprint;
            D3D12_TEXTURE_COPY_LOCATION src = {backBuffer, D3D12_TEXTURE_COPY_TYPE_SUBRESOURCE_INDEX};
            m_cmd->CopyTextureRegion(&dst, 0, 0, 0, &src, nullptr);
            Barriers().Transition(backBuffer, D3D12_RESOURCE_STATE_COPY_SOURCE, D3D12_RESOURCE_STATE_RENDER_TARGET).Flush(m_cmd.Get());
        }

        {
            GpuScope scope(m_profiler, m_cmd.Get(), "ImGui");
            if (statsWindow) DrawStatsWindow();
            m_gui.Render(m_cmd.Get());
        }
    }

    Barriers end;
    end.Transition(backBuffer, D3D12_RESOURCE_STATE_RENDER_TARGET, D3D12_RESOURCE_STATE_PRESENT)
        .Transition(m_sceneColor.resource.Get(), kImageRead, D3D12_RESOURCE_STATE_UNORDERED_ACCESS)
        .Transition(m_hitDistance.resource.Get(), kImageRead, D3D12_RESOURCE_STATE_UNORDERED_ACCESS)
        .Transition(m_stepCount.resource.Get(), kImageRead, D3D12_RESOURCE_STATE_UNORDERED_ACCESS)
        .Transition(m_depth.resource.Get(), kImageRead, D3D12_RESOURCE_STATE_UNORDERED_ACCESS)
        .Transition(m_motionVectors.resource.Get(), kImageRead, D3D12_RESOURCE_STATE_UNORDERED_ACCESS)
        .Transition(m_reactive.resource.Get(), kImageRead, D3D12_RESOURCE_STATE_UNORDERED_ACCESS);
    if (m_upscaler)
        end.Transition(m_upscaled.resource.Get(), D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE, D3D12_RESOURCE_STATE_UNORDERED_ACCESS);
    end.Flush(m_cmd.Get());
    m_profiler.EndFrame(m_cmd.Get());
    CHECK_HR(m_cmd->Close());
    SubmitAndPresent();

    m_previousViewProjection = constants.unjitteredViewProjection;
    m_previousTime = view.time;
    m_resetHistory = false;
    ++m_frameNumber;

    if (m_scene->BvhCheckPending()) {
        WaitForGpu();
        m_scene->CheckBvh();
    }
    if (m_pickPending) {
        WaitForGpu();
        m_pickPending = false;
        uint32_t* entry = nullptr;
        D3D12_RANGE range = {0, 4};
        CHECK_HR(m_pickReadback->Map(0, &range, (void**)&entry));
        m_picked = *entry == kInvalidIndex ? -1 : m_scene->SceneObjectOf(*entry);
        D3D12_RANGE noWrite = {};
        m_pickReadback->Unmap(0, &noWrite);
    }
    if (!m_capturePath.empty()) {
        WaitForGpu();
        WriteCapture();
    }
}

void Renderer::DrawStatsWindow() {
    ImGuiIO& io = ImGui::GetIO();
    ImGui::SetNextWindowPos({10, 10}, ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowBgAlpha(0.7f);
    ImGui::Begin("Stats", nullptr, ImGuiWindowFlags_AlwaysAutoResize);
    ImGui::Text("%.1f FPS  %.2f ms", io.Framerate, 1000.0f / io.Framerate);
    ImGui::Text("Render %u x %u, display %u x %u at %u, %u", m_width, m_height, m_displayWidth, m_displayHeight, m_viewX, m_viewY);
    ImGui::Checkbox("V-Sync", &vsync);
    ImGui::SameLine();
    char cap[32];
    snprintf(cap, sizeof(cap), "Cap %u FPS", maxFps);
    ImGui::Checkbox(cap, &capFps);

    ImGui::SeparatorText("GPU (ms)");
    for (const GpuProfiler::Timing& timing : m_profiler.Timings())
        ImGui::Text("%*s%-12s %6.3f", (int)timing.depth * 2, "", timing.name, timing.ms);

    ImGui::SeparatorText("Render");
    const char* views[kViewCount];
    for (uint32_t i = 0; i < kViewCount; ++i) views[i] = ViewName(i);
    int view = (int)settings.view;
    if (ImGui::Combo("View", &view, views, kViewCount)) settings.view = (uint32_t)view;
    ImGui::Text("Normals: %s", settings.normals == kNormalsTetrahedral ? "tetrahedral (--normals analytic for the release look)" : "analytic");
    ImGui::SliderInt("Max steps", &settings.maxSteps, 16, 256);
    ImGui::SliderFloat("Max distance", &settings.maxDistance, 10.0f, 1000.0f, "%.0f m", ImGuiSliderFlags_Logarithmic);
    ImGui::SliderFloat("Hit epsilon", &settings.hitEpsilon, 0.0001f, 0.01f, "%.4f", ImGuiSliderFlags_Logarithmic);
    ImGui::SliderFloat("Exposure", &settings.exposure, 0.1f, 8.0f, "%.2f", ImGuiSliderFlags_Logarithmic);

    // The running scene's own fog, in its air: thick by the square of the distance, toward the sky's light. Loading a
    // scene sets it again from its Environment.
    ImGui::SeparatorText("Scene");
    if (m_scene) ImGui::SliderFloat("Fog density", &m_scene->FogDensity(), 0.0f, 0.01f, "%.5f per m2", ImGuiSliderFlags_Logarithmic);

    ImGui::SeparatorText("Look");
    const char* tonemaps[] = {"ACES", "Hable"};
    int tonemap = (int)settings.tonemap;
    if (ImGui::Combo("Tone mapping", &tonemap, tonemaps, 2)) settings.tonemap = (uint32_t)tonemap;
    ImGui::SliderFloat("Haze density", &settings.hazeDensity, 0.0f, 0.05f, "%.4f per m", ImGuiSliderFlags_Logarithmic);
    ImGui::ColorEdit3("Haze color", settings.hazeColor, ImGuiColorEditFlags_Float);
    ImGui::SliderFloat("Saturation", &settings.saturation, 0.0f, 2.0f, "%.2f");
    ImGui::SliderFloat("Contrast", &settings.contrast, 0.5f, 1.5f, "%.2f");
    ImGui::SliderFloat("Sharpen", &settings.sharpen, 0.0f, 1.0f, "%.2f");
    ImGui::ColorEdit3("Lift", settings.lift, ImGuiColorEditFlags_Float);
    ImGui::ColorEdit3("Gain", settings.gain, ImGuiColorEditFlags_Float);
    if (ImGui::Button("Reset look")) {
        RenderSettings defaults;
        settings.tonemap = defaults.tonemap;
        settings.hazeDensity = defaults.hazeDensity;
        std::copy_n(defaults.hazeColor, 3, settings.hazeColor);
        settings.saturation = defaults.saturation;
        settings.contrast = defaults.contrast;
        settings.sharpen = defaults.sharpen;
        std::copy_n(defaults.lift, 3, settings.lift);
        std::copy_n(defaults.gain, 3, settings.gain);
    }
    FeatureCheckbox("Sun shadows", settings.skip, kSkipSunShadow);
    ImGui::SliderInt("Sun shadow steps", &settings.sunShadowSteps, 1, 64);
    FeatureCheckbox("Point lights", settings.skip, kSkipPointLights);
    ImGui::SliderInt("Point shadow steps", &settings.pointShadowSteps, 1, 64);
    FeatureCheckbox("Ambient occlusion", settings.skip, kSkipAmbientOcclusion);
    ImGui::SliderInt("AO steps", &settings.aoSteps, 1, 32);
    FeatureCheckbox("Transparency", settings.skip, kSkipTransparency);
    FeatureCheckbox("Mirror reflections", settings.skip, kSkipReflections);
    FeatureCheckbox("Cone marching", settings.skip, kSkipTileDepth);
    // A tile keeps this many of the nearest Objects it sees, and its rays see no others.
    ImGui::SliderInt("Cone list size", &settings.tileListSize, 1, (int)kMaxTileObjects);

    ImGui::SeparatorText("Upscaling");
    const char* upscalers[] = {"Off", m_dlss || !m_dlssMade ? "DLSS" : "DLSS (unavailable: FSR 3.1)",
                               m_fsr || !m_fsrMade ? "FSR 3.1" : "FSR 3.1 (unavailable)"};
    int upscaler = (int)settings.upscaler;
    if (ImGui::Combo("Upscaler", &upscaler, upscalers, (int)UpscalerChoice::Count)) settings.upscaler = (UpscalerChoice)upscaler;
    ImGui::Text("In use: %s", m_upscaler ? m_upscaler->Name() : "none");
    ImGui::BeginDisabled(!m_upscaler);
    int quality = (int)settings.quality;
    ImGui::Checkbox("Dynamic resolution", &settings.dynamicResolution);
    if (ImGui::BeginCombo("Quality", QualityName(settings.quality))) {
        for (int i = 0; i < (int)UpscalerQuality::Count; ++i)
            if (ImGui::Selectable(QualityName((UpscalerQuality)i), i == quality)) settings.quality = (UpscalerQuality)i;
        ImGui::EndCombo();
    }
    ImGui::EndDisabled();
    ImGui::Text("Jitter %+.3f %+.3f px%s", m_upscalerInputs.jitter.x, m_upscalerInputs.jitter.y, m_upscalerInputs.reset ? "  (reset)" : "");
    ImGui::TextDisabled("Views: Depth, Motion vectors, Reactive mask");

    ImGui::SeparatorText("Scene");
    ImGui::Text("%u objects in %u entries, %u shapes, %u textures", m_scene->ObjectCount(), m_scene->EntryCount(), m_scene->ShapeCount(),
                m_scene->TextureCount());

    ImGui::SeparatorText("Descriptors");
    ImGui::Text("%u / %u", m_srvHeap.AllocatedCount(), m_srvHeap.Capacity());
    ImGui::End();
}

void Renderer::WriteCapture() {
    const D3D12_SUBRESOURCE_FOOTPRINT& footprint = m_captureFootprint.Footprint;
    uint8_t* data = nullptr;
    // The last row is not padded to the row pitch.
    D3D12_RANGE range = {0, (SIZE_T)footprint.RowPitch * (footprint.Height - 1) + (SIZE_T)footprint.Width * 4};
    CHECK_HR(m_captureReadback->Map(0, &range, (void**)&data));

    // Bottom-up BGR rows, each padded to 4 bytes.
    uint32_t width = footprint.Width, height = footprint.Height;
    uint32_t rowBytes = (width * 3 + 3) & ~3u;
    std::vector<uint8_t> pixels((size_t)rowBytes * height, 0);
    for (uint32_t y = 0; y < height; ++y) {
        const uint8_t* source = data + (size_t)(height - 1 - y) * footprint.RowPitch;
        uint8_t* row = &pixels[(size_t)y * rowBytes];
        for (uint32_t x = 0; x < width; ++x) {
            row[x * 3 + 0] = source[x * 4 + 2];
            row[x * 3 + 1] = source[x * 4 + 1];
            row[x * 3 + 2] = source[x * 4 + 0];
        }
    }
    D3D12_RANGE noWrite = {};
    m_captureReadback->Unmap(0, &noWrite);

    uint32_t fileSize = 54 + (uint32_t)pixels.size();
    uint8_t header[54] = {'B', 'M'};
    auto put32 = [&](int offset, uint32_t value) { memcpy(header + offset, &value, 4); };
    put32(2, fileSize);
    put32(10, 54);
    put32(14, 40);
    put32(18, width);
    put32(22, height);
    header[26] = 1;   // planes
    header[28] = 24;  // bits per pixel
    put32(34, (uint32_t)pixels.size());
    std::ofstream out(m_capturePath, std::ios::binary);
    out.write((const char*)header, sizeof(header));
    out.write((const char*)pixels.data(), (std::streamsize)pixels.size());
    printf("Captured %s\n", m_capturePath.c_str());
    m_capturePath.clear();
    m_captureReadback.Reset();
}

void Renderer::SubmitAndPresent() {
    ID3D12CommandList* lists[] = {m_cmd.Get()};
    m_queue->ExecuteCommandLists(1, lists);

    bool tearing = !vsync && m_tearingSupported;
    CHECK_HR(m_swapChain->Present(vsync ? 1 : 0, tearing ? DXGI_PRESENT_ALLOW_TEARING : 0));

    m_frames[m_frameIndex].fenceValue = ++m_fenceValue;
    CHECK_HR(m_queue->Signal(m_fence.Get(), m_fenceValue));
    m_frameIndex = (m_frameIndex + 1) % kFramesInFlight;
}

void Renderer::WaitForFence(uint64_t value) {
    if (m_fence->GetCompletedValue() >= value) return;
    CHECK_HR(m_fence->SetEventOnCompletion(value, m_fenceEvent));
    WaitForSingleObject(m_fenceEvent, INFINITE);
}

void Renderer::WaitForGpu() {
    CHECK_HR(m_queue->Signal(m_fence.Get(), ++m_fenceValue));
    WaitForFence(m_fenceValue);
}
