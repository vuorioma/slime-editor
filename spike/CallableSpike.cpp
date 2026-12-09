// Spike: does compiling each part of a Slime shape as its own DXR callable shader give 1-5 s edits, and what does it
// cost per frame? Throwaway code, not part of the engine.
//
//   callable_spike <generated.slang> [out.bmp]
//
// The generated module is what `slime file.slime --slang` writes: one struct with evalPart(part, ...) and one
// `if (part == N)` branch per part. The spike splits it into a module per part, then:
//   1. times compiling every part's distance and material callables: on parallel threads (an edit that touches every
//      part), and one part's pair in a session that already has sdf loaded (a typical edit);
//   2. builds a raytracing state object of a ray generation shader and the callables, timed, and times adding one
//      recompiled part to it with AddToStateObject;
//   3. marches the same view with the parts inlined into one compute kernel (as the engine does) and with the ray
//      generation shader calling a part's callable per evaluation, compares the two images and their GPU times.

#include <slang-com-ptr.h>
#include <slang.h>

#include <d3d12.h>
#include <dxgi1_6.h>
#include <windows.h>
#include <wrl/client.h>

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cstdio>
#include <format>
#include <fstream>
#include <mutex>
#include <random>
#include <sstream>
#include <stdexcept>
#include <string>
#include <thread>
#include <vector>

using Microsoft::WRL::ComPtr;

namespace {

constexpr uint32_t kWidth = 1280;
constexpr uint32_t kHeight = 720;

void Check(HRESULT hr, const char* what) {
    if (FAILED(hr)) throw std::runtime_error(std::format("{} failed: 0x{:08x}", what, (unsigned)hr));
}

double Seconds(std::chrono::steady_clock::time_point start) {
    return std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count();
}

std::string ReadFile(const std::string& path) {
    std::ifstream in(path, std::ios::binary);
    if (!in) throw std::runtime_error("cannot read " + path);
    std::stringstream s;
    s << in.rdbuf();
    return s.str();
}

// --- Splitting the generated module into one module per part -------------------------------------------------------

struct Split {
    std::vector<std::string> parts;  // a module per part, named Part<i>, struct Part<i> with eval<R>(p, prm)
};

std::vector<std::string> Lines(const std::string& text) {
    std::vector<std::string> lines;
    std::string line;
    std::istringstream in(text);
    while (std::getline(in, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        lines.push_back(line);
    }
    return lines;
}

Split SplitParts(const std::string& source) {
    std::vector<std::string> lines = Lines(source);
    size_t eval = 0, paramsStart = 0, paramsEnd = 0;
    for (size_t i = 0; i < lines.size(); ++i) {
        if (!paramsStart && lines[i].find("public struct Params") != std::string::npos) paramsStart = i;
        if (paramsStart && !paramsEnd && i > paramsStart && lines[i] == "    }") paramsEnd = i;
        if (lines[i].find("public static R evalPart<R") != std::string::npos) eval = i;
    }
    if (!eval || !paramsStart) throw std::runtime_error("not a module in parts");

    std::string params;
    for (size_t i = paramsStart; i <= paramsEnd; ++i) params += lines[i] + "\n";

    std::vector<std::string> bodies;
    size_t i = eval + 1;
    while (true) {
        if (lines[i].starts_with("        if (part == ")) {
            std::string body;
            for (++i; lines[i] != "        }"; ++i) body += lines[i] + "\n";
            bodies.push_back(body);
            ++i;
        } else {
            // The last part, unconditional, up to the end of evalPart.
            std::string body;
            for (; lines[i] != "    }"; ++i) body += lines[i] + "\n";
            bodies.push_back(body);
            ++i;
            break;
        }
    }
    std::string tail;
    for (; i < lines.size(); ++i) tail += lines[i] + "\n";

    Split split;
    for (size_t k = 0; k < bodies.size(); ++k)
        split.parts.push_back(std::format("import sdf;\n\npublic struct Part{} {{\n{}\n    [Differentiable]\n"
                                          "    public static R eval<R : ISdfValue>(float3 p, Params prm) {{\n{}    }}\n{}",
                                          k, params, bodies[k], tail));
    return split;
}

// --- Slang ---------------------------------------------------------------------------------------------------------

struct Session {
    Slang::ComPtr<slang::IGlobalSession> global;
    Slang::ComPtr<slang::ISession> session;
};

std::string g_shaderDir;

Session CreateSession(const char* profile) {
    Session s;
    if (SLANG_FAILED(slang::createGlobalSession(s.global.writeRef()))) throw std::runtime_error("slang global session");
    slang::TargetDesc target = {};
    target.format = SLANG_DXIL;
    target.profile = s.global->findProfile(profile);
    const char* searchPaths[] = {g_shaderDir.c_str()};
    slang::SessionDesc desc = {};
    desc.targets = &target;
    desc.targetCount = 1;
    desc.searchPaths = searchPaths;
    desc.searchPathCount = 1;
    desc.defaultMatrixLayoutMode = SLANG_MATRIX_LAYOUT_ROW_MAJOR;
    if (SLANG_FAILED(s.global->createSession(desc, s.session.writeRef()))) throw std::runtime_error("slang session");
    return s;
}

std::string Diagnostics(slang::IBlob* blob) { return blob ? std::string((const char*)blob->getBufferPointer(), blob->getBufferSize()) : ""; }

slang::IModule* Load(slang::ISession* session, const std::string& name, const std::string& source) {
    Slang::ComPtr<slang::IBlob> diagnostics;
    slang::IModule* module = session->loadModuleFromSourceString(name.c_str(), (name + ".slang").c_str(), source.c_str(), diagnostics.writeRef());
    if (!module) throw std::runtime_error(name + ": " + Diagnostics(diagnostics));
    return module;
}

std::vector<uint8_t> CompileEntry(slang::ISession* session, slang::IModule* module, const std::string& entryName) {
    Slang::ComPtr<slang::IBlob> diagnostics;
    Slang::ComPtr<slang::IEntryPoint> entry;
    if (SLANG_FAILED(module->findEntryPointByName(entryName.c_str(), entry.writeRef()))) throw std::runtime_error("no entry " + entryName);
    slang::IComponentType* components[] = {module, entry};
    Slang::ComPtr<slang::IComponentType> program, linked;
    if (SLANG_FAILED(session->createCompositeComponentType(components, 2, program.writeRef(), diagnostics.writeRef())))
        throw std::runtime_error(entryName + ": " + Diagnostics(diagnostics));
    if (SLANG_FAILED(program->link(linked.writeRef(), diagnostics.writeRef()))) throw std::runtime_error(entryName + ": " + Diagnostics(diagnostics));
    Slang::ComPtr<slang::IBlob> code;
    if (SLANG_FAILED(linked->getEntryPointCode(0, 0, code.writeRef(), diagnostics.writeRef())))
        throw std::runtime_error(entryName + ": " + Diagnostics(diagnostics));
    const uint8_t* bytes = (const uint8_t*)code->getBufferPointer();
    return {bytes, bytes + code->getBufferSize()};
}

// What the ray generation shader and the callables share. salt makes the code differ from any earlier run, so the
// driver's shader cache does not hide the pipeline creation time.
std::string CommonModule() {
    return "import sdf;\n"
           "public struct DistPayload { public float3 p; public float d; };\n"
           "public struct MatPayload { public float3 p; public float d; public MaterialSet m; public SurfaceUv uv; public float3 motion; };\n";
}

// The callables of part k, named dist<k><suffix> and mat<k><suffix>.
std::string CallableModule(size_t k, const std::string& suffix, float salt) {
    return std::format("import sdf;\nimport common;\nimport Part{0};\n\n"
                       "[shader(\"callable\")]\nvoid dist{0}{1}(inout DistPayload pl) {{\n"
                       "    Part{0}.Params prm = {{}};\n    pl.d = min(Part{0}.eval<float>(pl.p, prm), {2:.6f});\n}}\n\n"
                       "[shader(\"callable\")]\nvoid mat{0}{1}(inout MatPayload pl) {{\n"
                       "    Part{0}.Params prm = {{}};\n    SdfSample s = Part{0}.eval<SdfSample>(pl.p, prm);\n"
                       "    pl.d = min(s.d, {2:.6f}); pl.m = s.m; pl.uv = s.uv; pl.motion = s.motion;\n}}\n",
                       k, suffix, salt);
}

// The march, the same for both: partDistance(i, p) is defined before it. bounds are each part's box, as center and
// half size, so a part is evaluated only where its box may hold something nearer, as the engine does.
std::string MarchCode(const std::vector<float>& bounds, size_t parts) {
    std::string boxes = "static const float3 kBoxes[] = {\n";
    for (size_t k = 0; k < parts; ++k) {
        const float* b = &bounds[k * 6];
        boxes += std::format("    float3({}, {}, {}), float3({}, {}, {}),\n", (b[0] + b[3]) * 0.5f, (b[1] + b[4]) * 0.5f,
                             (b[2] + b[5]) * 0.5f, std::max((b[3] - b[0]) * 0.5f, 0.0f), std::max((b[4] - b[1]) * 0.5f, 0.0f),
                             std::max((b[5] - b[2]) * 0.5f, 0.0f));
    }
    boxes += "};\n";
    return boxes + std::format(R"(
struct Consts {{ float3 eye; uint width; float3 target; uint height; }};
ConstantBuffer<Consts> g : register(b0);
RWStructuredBuffer<uint> g_out : register(u0);
static const uint kParts = {};

float boxDist(float3 p, float3 c, float3 h) {{
    float3 q = abs(p - c) - h;
    return length(max(q, 0.0)) + min(max(q.x, max(q.y, q.z)), 0.0);
}}

float sceneDist(float3 p) {{
    float best = 1e9;
    [loop]
    for (uint i = 0; i < kParts; ++i) {{
        if (boxDist(p, kBoxes[2 * i], kBoxes[2 * i + 1]) >= best) continue;
        best = min(best, partDistance(i, p));
    }}
    return best;
}}

uint marchPixel(uint2 px) {{
    float3 forward = normalize(g.target - g.eye);
    float3 right = normalize(cross(float3(0, 1, 0), forward));
    float3 up = cross(forward, right);
    float2 ndc = (float2(px) + 0.5) / float2(g.width, g.height) * 2.0 - 1.0;
    float aspect = float(g.width) / float(g.height);
    float3 dir = normalize(forward + right * ndc.x * aspect * 0.6 - up * ndc.y * 0.6);
    float t = 0.0;
    bool hit = false;
    [loop]
    for (uint i = 0; i < 256 && t < 150.0; ++i) {{
        float d = sceneDist(g.eye + dir * t);
        if (d < 5e-4 * max(t, 1.0)) {{ hit = true; break; }}
        t += d;
    }}
    float3 color = float3(0.55, 0.7, 0.9);
    if (hit) {{
        float3 p = g.eye + dir * t;
        float h = 1e-3 * max(t, 1.0);
        float3 n = 0;
        [loop]
        for (uint k = 0; k < 4; ++k) {{
            float3 c = float3(k == 0 || k == 3 ? 1.0 : -1.0, k >= 2 ? 1.0 : -1.0, k == 1 || k == 3 ? 1.0 : -1.0);
            n += c * sceneDist(p + c * h);
        }}
        n = normalize(n);
        color = (0.25 + 0.75 * saturate(dot(n, normalize(float3(0.4, 0.8, 0.3))))) * float3(0.9, 0.85, 0.75);
        color = lerp(color, float3(0.55, 0.7, 0.9), 1.0 - exp(-0.0004 * t * t));
    }}
    uint3 c8 = uint3(saturate(color) * 255.0 + 0.5);
    return c8.r | (c8.g << 8) | (c8.b << 16) | 0xFF000000u;
}}
)",
                               parts);
}

std::string InlineModule(const std::vector<float>& bounds, size_t parts) {
    std::string source = "import sdf;\n";
    for (size_t k = 0; k < parts; ++k) source += std::format("import Part{};\n", k);
    source += "\nfloat partDistance(uint i, float3 p) {\n    switch (i) {\n";
    for (size_t k = 0; k < parts; ++k) source += std::format("    case {0}: {{ Part{0}.Params prm = {{}}; return Part{0}.eval<float>(p, prm); }}\n", k);
    source += "    }\n    return 1e9;\n}\n";
    source += MarchCode(bounds, parts);
    source += "\n[shader(\"compute\")]\n[numthreads(8, 8, 1)]\nvoid csInline(uint3 id : SV_DispatchThreadID) {\n"
              "    if (any(id.xy >= uint2(g.width, g.height))) return;\n    g_out[id.y * g.width + id.x] = marchPixel(id.xy);\n}\n";
    return source;
}

std::string RayGenModule(const std::vector<float>& bounds, size_t parts) {
    std::string source = "import sdf;\nimport common;\n\n"
                         "float partDistance(uint i, float3 p) {\n    DistPayload pl;\n    pl.p = p;\n    pl.d = 1e9;\n"
                         "    CallShader(i, pl);\n    return pl.d;\n}\n";
    source += MarchCode(bounds, parts);
    source += "\n[shader(\"raygeneration\")]\nvoid rayGen() {\n    uint2 px = DispatchRaysIndex().xy;\n"
              "    g_out[px.y * g.width + px.x] = marchPixel(px);\n}\n";
    return source;
}

std::string BoundsModule(const std::string& generated) {
    // The struct's name, from the generated module.
    size_t at = generated.find("public struct ") + 14;
    std::string name = generated.substr(at, generated.find_first_of(" :{", at) - at);
    return std::format(R"(import sdf;
import shape;
RWStructuredBuffer<uint> g_out : register(u0);
[shader("compute")]
[numthreads(64, 1, 1)]
void csBounds(uint3 id : SV_DispatchThreadID) {{
    if (id.x >= {0}.kParts) return;
    {0}.Params prm = {{}};
    Aabb b = {0}.partBounds(id.x, prm);
    g_out[id.x * 6 + 0] = asuint(b.lo.x); g_out[id.x * 6 + 1] = asuint(b.lo.y); g_out[id.x * 6 + 2] = asuint(b.lo.z);
    g_out[id.x * 6 + 3] = asuint(b.hi.x); g_out[id.x * 6 + 4] = asuint(b.hi.y); g_out[id.x * 6 + 5] = asuint(b.hi.z);
}}
)",
                       name);
}

// --- D3D12 ---------------------------------------------------------------------------------------------------------

struct Gpu {
    ComPtr<ID3D12Device7> device;
    ComPtr<ID3D12CommandQueue> queue;
    ComPtr<ID3D12CommandAllocator> allocator;
    ComPtr<ID3D12GraphicsCommandList4> list;
    ComPtr<ID3D12Fence> fence;
    uint64_t fenceValue = 0;
    ComPtr<ID3D12RootSignature> root;
    ComPtr<ID3D12Resource> output, readback, queries;
    ComPtr<ID3D12QueryHeap> queryHeap;
    uint64_t timestampFrequency = 0;

    void Init() {
        Check(D3D12CreateDevice(nullptr, D3D_FEATURE_LEVEL_12_1, IID_PPV_ARGS(&device)), "D3D12CreateDevice");
        D3D12_FEATURE_DATA_D3D12_OPTIONS5 options5 = {};
        device->CheckFeatureSupport(D3D12_FEATURE_D3D12_OPTIONS5, &options5, sizeof(options5));
        if (options5.RaytracingTier < D3D12_RAYTRACING_TIER_1_1) throw std::runtime_error("no DXR 1.1");
        D3D12_COMMAND_QUEUE_DESC queueDesc = {D3D12_COMMAND_LIST_TYPE_DIRECT};
        Check(device->CreateCommandQueue(&queueDesc, IID_PPV_ARGS(&queue)), "queue");
        Check(device->CreateCommandAllocator(D3D12_COMMAND_LIST_TYPE_DIRECT, IID_PPV_ARGS(&allocator)), "allocator");
        Check(device->CreateCommandList(0, D3D12_COMMAND_LIST_TYPE_DIRECT, allocator.Get(), nullptr, IID_PPV_ARGS(&list)), "list");
        list->Close();
        Check(device->CreateFence(0, D3D12_FENCE_FLAG_NONE, IID_PPV_ARGS(&fence)), "fence");
        queue->GetTimestampFrequency(&timestampFrequency);

        // Root: the march's constants (b0) and the output (u0).
        D3D12_ROOT_PARAMETER params[2] = {};
        params[0].ParameterType = D3D12_ROOT_PARAMETER_TYPE_32BIT_CONSTANTS;
        params[0].Constants = {0, 0, 8};
        params[1].ParameterType = D3D12_ROOT_PARAMETER_TYPE_UAV;
        params[1].Descriptor = {0, 0};
        D3D12_ROOT_SIGNATURE_DESC rootDesc = {2, params};
        ComPtr<ID3DBlob> blob, error;
        Check(D3D12SerializeRootSignature(&rootDesc, D3D_ROOT_SIGNATURE_VERSION_1, &blob, &error), "root signature");
        Check(device->CreateRootSignature(0, blob->GetBufferPointer(), blob->GetBufferSize(), IID_PPV_ARGS(&root)), "root");

        output = Buffer(kWidth * kHeight * 4, D3D12_HEAP_TYPE_DEFAULT, D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS);
        readback = Buffer(kWidth * kHeight * 4, D3D12_HEAP_TYPE_READBACK);
        queries = Buffer(16, D3D12_HEAP_TYPE_READBACK);
        D3D12_QUERY_HEAP_DESC queryDesc = {D3D12_QUERY_HEAP_TYPE_TIMESTAMP, 2};
        Check(device->CreateQueryHeap(&queryDesc, IID_PPV_ARGS(&queryHeap)), "query heap");
    }

    ComPtr<ID3D12Resource> Buffer(uint64_t size, D3D12_HEAP_TYPE type, D3D12_RESOURCE_FLAGS flags = D3D12_RESOURCE_FLAG_NONE) {
        D3D12_HEAP_PROPERTIES heap = {type};
        D3D12_RESOURCE_DESC desc = {};
        desc.Dimension = D3D12_RESOURCE_DIMENSION_BUFFER;
        desc.Width = size;
        desc.Height = desc.DepthOrArraySize = desc.MipLevels = 1;
        desc.SampleDesc.Count = 1;
        desc.Layout = D3D12_TEXTURE_LAYOUT_ROW_MAJOR;
        desc.Flags = flags;
        D3D12_RESOURCE_STATES state = type == D3D12_HEAP_TYPE_UPLOAD ? D3D12_RESOURCE_STATE_GENERIC_READ
                                      : type == D3D12_HEAP_TYPE_READBACK ? D3D12_RESOURCE_STATE_COPY_DEST
                                                                         : D3D12_RESOURCE_STATE_UNORDERED_ACCESS;
        ComPtr<ID3D12Resource> buffer;
        Check(device->CreateCommittedResource(&heap, D3D12_HEAP_FLAG_NONE, &desc, state, nullptr, IID_PPV_ARGS(&buffer)), "buffer");
        return buffer;
    }

    void Begin() {
        allocator->Reset();
        list->Reset(allocator.Get(), nullptr);
        list->SetComputeRootSignature(root.Get());
        MarchConsts consts;
        list->SetComputeRoot32BitConstants(0, 8, &consts, 0);
        list->SetComputeRootUnorderedAccessView(1, output->GetGPUVirtualAddress());
    }
    struct MarchConsts {
        float eye[3] = {16.0f, 5.5f, 13.0f};
        uint32_t width = kWidth;
        float target[3] = {-2.0f, 6.0f, -3.0f};
        uint32_t height = kHeight;
    };

    // Ends the list, runs it and waits; returns the GPU time between the two timestamps, in ms.
    double Finish() {
        D3D12_RESOURCE_BARRIER barrier = {};
        barrier.Type = D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;
        barrier.Transition = {output.Get(), 0, D3D12_RESOURCE_STATE_UNORDERED_ACCESS, D3D12_RESOURCE_STATE_COPY_SOURCE};
        list->ResourceBarrier(1, &barrier);
        list->CopyResource(readback.Get(), output.Get());
        std::swap(barrier.Transition.StateBefore, barrier.Transition.StateAfter);
        list->ResourceBarrier(1, &barrier);
        list->ResolveQueryData(queryHeap.Get(), D3D12_QUERY_TYPE_TIMESTAMP, 0, 2, queries.Get(), 0);
        Check(list->Close(), "close");
        ID3D12CommandList* lists[] = {list.Get()};
        queue->ExecuteCommandLists(1, lists);
        Wait();
        uint64_t* t = nullptr;
        queries->Map(0, nullptr, (void**)&t);
        double ms = double(t[1] - t[0]) * 1000.0 / double(timestampFrequency);
        queries->Unmap(0, nullptr);
        return ms;
    }

    void Wait() {
        queue->Signal(fence.Get(), ++fenceValue);
        HANDLE event = CreateEvent(nullptr, FALSE, FALSE, nullptr);
        fence->SetEventOnCompletion(fenceValue, event);
        WaitForSingleObject(event, INFINITE);
        CloseHandle(event);
        Check(device->GetDeviceRemovedReason(), "device removed");
    }

    std::vector<uint32_t> Pixels() {
        std::vector<uint32_t> pixels(kWidth * kHeight);
        void* data = nullptr;
        readback->Map(0, nullptr, &data);
        memcpy(pixels.data(), data, pixels.size() * 4);
        readback->Unmap(0, nullptr);
        return pixels;
    }

    ComPtr<ID3D12PipelineState> Compute(const std::vector<uint8_t>& code) {
        D3D12_COMPUTE_PIPELINE_STATE_DESC desc = {};
        desc.pRootSignature = root.Get();
        desc.CS = {code.data(), code.size()};
        ComPtr<ID3D12PipelineState> pso;
        Check(device->CreateComputePipelineState(&desc, IID_PPV_ARGS(&pso)), "compute pipeline");
        return pso;
    }
};

void WriteBmp(const std::string& path, const std::vector<uint32_t>& pixels) {
    std::ofstream out(path, std::ios::binary);
    uint32_t rowBytes = kWidth * 3, padded = (rowBytes + 3) & ~3u, size = 54 + padded * kHeight;
    uint8_t header[54] = {'B', 'M'};
    memcpy(header + 2, &size, 4);
    header[10] = 54;
    header[14] = 40;
    int32_t w = kWidth, h = -(int32_t)kHeight;
    memcpy(header + 18, &w, 4);
    memcpy(header + 22, &h, 4);
    header[26] = 1;
    header[28] = 24;
    out.write((const char*)header, 54);
    std::vector<uint8_t> row(padded);
    for (uint32_t y = 0; y < kHeight; ++y) {
        for (uint32_t x = 0; x < kWidth; ++x) {
            uint32_t c = pixels[y * kWidth + x];
            row[x * 3 + 0] = (c >> 16) & 255;
            row[x * 3 + 1] = (c >> 8) & 255;
            row[x * 3 + 2] = c & 255;
        }
        out.write((const char*)row.data(), padded);
    }
}

// A state object's DXIL libraries, each exporting all of its entries.
struct StateObjectBuilder {
    std::vector<D3D12_STATE_SUBOBJECT> subobjects;
    std::vector<D3D12_DXIL_LIBRARY_DESC> libraries;
    D3D12_GLOBAL_ROOT_SIGNATURE rootSignature = {};
    D3D12_RAYTRACING_SHADER_CONFIG shaderConfig = {256, 8};
    D3D12_RAYTRACING_PIPELINE_CONFIG pipelineConfig = {1};
    D3D12_STATE_OBJECT_CONFIG config = {D3D12_STATE_OBJECT_FLAG_ALLOW_STATE_OBJECT_ADDITIONS};

    D3D12_STATE_OBJECT_DESC Build(const std::vector<const std::vector<uint8_t>*>& codes, ID3D12RootSignature* root, bool full) {
        libraries.clear();
        subobjects.clear();
        libraries.reserve(codes.size());
        for (const std::vector<uint8_t>* code : codes) libraries.push_back({{code->data(), code->size()}, 0, nullptr});
        for (D3D12_DXIL_LIBRARY_DESC& library : libraries) subobjects.push_back({D3D12_STATE_SUBOBJECT_TYPE_DXIL_LIBRARY, &library});
        if (full) {
            rootSignature.pGlobalRootSignature = root;
            subobjects.push_back({D3D12_STATE_SUBOBJECT_TYPE_GLOBAL_ROOT_SIGNATURE, &rootSignature});
            subobjects.push_back({D3D12_STATE_SUBOBJECT_TYPE_RAYTRACING_SHADER_CONFIG, &shaderConfig});
            subobjects.push_back({D3D12_STATE_SUBOBJECT_TYPE_RAYTRACING_PIPELINE_CONFIG, &pipelineConfig});
        }
        subobjects.push_back({D3D12_STATE_SUBOBJECT_TYPE_STATE_OBJECT_CONFIG, &config});
        return {D3D12_STATE_OBJECT_TYPE_RAYTRACING_PIPELINE, (UINT)subobjects.size(), subobjects.data()};
    }
};

std::wstring Wide(const std::string& s) { return std::wstring(s.begin(), s.end()); }

}  // namespace

int main(int argc, char** argv) {
    try {
        if (argc < 2) {
            printf("callable_spike <generated.slang> [out.bmp]\n");
            return 1;
        }
        g_shaderDir = ENGINE_SHADER_DIR;
        std::string generated = ReadFile(argv[1]);
        std::string bmp = argc > 2 ? argv[2] : "";
        Split split = SplitParts(generated);
        size_t parts = split.parts.size();
        printf("%zu parts\n", parts);
        std::mt19937 random((unsigned)std::chrono::steady_clock::now().time_since_epoch().count());
        auto salt = [&] { return 1e6f + float(random() % 100000); };

        Gpu gpu;
        gpu.Init();

        // Each part's box, from the generated module as it is (bounds only; not timed).
        std::vector<float> bounds(parts * 6);
        {
            Session s = CreateSession("sm_6_6");
            Load(s.session, "shape", generated);
            slang::IModule* module = Load(s.session, "boundsKernel", BoundsModule(generated));
            ComPtr<ID3D12PipelineState> pso = gpu.Compute(CompileEntry(s.session, module, "csBounds"));
            gpu.Begin();
            gpu.list->SetPipelineState(pso.Get());
            gpu.list->Dispatch(1, 1, 1);
            gpu.list->EndQuery(gpu.queryHeap.Get(), D3D12_QUERY_TYPE_TIMESTAMP, 0);
            gpu.list->EndQuery(gpu.queryHeap.Get(), D3D12_QUERY_TYPE_TIMESTAMP, 1);
            gpu.Finish();
            std::vector<uint32_t> raw = gpu.Pixels();
            memcpy(bounds.data(), raw.data(), bounds.size() * 4);
        }

        // 1. Every part's callables, on parallel threads, each thread with its own session.
        std::vector<std::vector<uint8_t>> dist(parts), mat(parts);
        std::vector<double> partSeconds(parts);
        {
            auto start = std::chrono::steady_clock::now();
            std::atomic<size_t> next = 0;
            std::vector<std::thread> threads;
            std::mutex errorLock;
            std::string error;
            unsigned count = std::max(1u, std::thread::hardware_concurrency());
            for (unsigned t = 0; t < count; ++t)
                threads.emplace_back([&] {
                    try {
                        Session s = CreateSession("lib_6_6");
                        Load(s.session, "common", CommonModule());
                        for (size_t k; (k = next++) < parts;) {
                            auto partStart = std::chrono::steady_clock::now();
                            Load(s.session, std::format("Part{}", k), split.parts[k]);
                            slang::IModule* module = Load(s.session, std::format("callables{}", k), CallableModule(k, "", salt()));
                            dist[k] = CompileEntry(s.session, module, std::format("dist{}", k));
                            mat[k] = CompileEntry(s.session, module, std::format("mat{}", k));
                            partSeconds[k] = Seconds(partStart);
                        }
                    } catch (const std::exception& e) {
                        std::lock_guard lock(errorLock);
                        error = e.what();
                    }
                });
            for (std::thread& thread : threads) thread.join();
            if (!error.empty()) throw std::runtime_error(error);
            printf("All %zu parts' callables on %u threads: %.2f s (one part: %.2f s at most, %.2f s at least)\n", parts, count,
                   Seconds(start), *std::max_element(partSeconds.begin(), partSeconds.end()),
                   *std::min_element(partSeconds.begin(), partSeconds.end()));
        }

        // One part again, as an edit would: a session that already has sdf and common loaded.
        size_t edited = parts / 2;
        std::vector<uint8_t> editedDist;
        {
            Session s = CreateSession("lib_6_6");
            Load(s.session, "common", CommonModule());
            auto start = std::chrono::steady_clock::now();
            Load(s.session, std::format("Part{}", edited), split.parts[edited]);
            double loaded = Seconds(start);
            slang::IModule* module = Load(s.session, "callablesEdit", CallableModule(edited, "b", salt()));
            editedDist = CompileEntry(s.session, module, std::format("dist{}b", edited));
            double distDone = Seconds(start);
            CompileEntry(s.session, module, std::format("mat{}b", edited));
            printf("One part (%zu), warm session: module %.2f s, distance callable %.2f s, both callables %.2f s\n", edited, loaded,
                   distDone, Seconds(start));
        }

        // The ray generation shader, and the inline kernel (the engine's way) for comparison.
        std::vector<uint8_t> rayGen, inlineCode;
        {
            Session s = CreateSession("lib_6_6");
            Load(s.session, "common", CommonModule());
            auto start = std::chrono::steady_clock::now();
            slang::IModule* module = Load(s.session, "raygen", RayGenModule(bounds, parts));
            rayGen = CompileEntry(s.session, module, "rayGen");
            printf("Ray generation shader: %.2f s\n", Seconds(start));
        }
        {
            Session s = CreateSession("sm_6_6");
            auto start = std::chrono::steady_clock::now();
            for (size_t k = 0; k < parts; ++k) Load(s.session, std::format("Part{}", k), split.parts[k]);
            slang::IModule* module = Load(s.session, "inline", InlineModule(bounds, parts));
            inlineCode = CompileEntry(s.session, module, "csInline");
            printf("Inline compute kernel (every part, two call sites): %.2f s\n", Seconds(start));
        }

        // 2. The state object: ray generation and every callable.
        ComPtr<ID3D12StateObject> stateObject;
        {
            std::vector<const std::vector<uint8_t>*> codes = {&rayGen};
            for (size_t k = 0; k < parts; ++k) codes.push_back(&dist[k]);
            for (size_t k = 0; k < parts; ++k) codes.push_back(&mat[k]);
            StateObjectBuilder builder;
            D3D12_STATE_OBJECT_DESC desc = builder.Build(codes, gpu.root.Get(), true);
            auto start = std::chrono::steady_clock::now();
            Check(gpu.device->CreateStateObject(&desc, IID_PPV_ARGS(&stateObject)), "CreateStateObject");
            printf("State object (%zu libraries): %.2f s\n", codes.size(), Seconds(start));
        }
        ComPtr<ID3D12PipelineState> inlinePso;
        {
            auto start = std::chrono::steady_clock::now();
            inlinePso = gpu.Compute(inlineCode);
            printf("Inline compute pipeline: %.2f s\n", Seconds(start));
        }

        // Shader tables: the ray generation record, then the callables, dist<k> at index k.
        constexpr uint32_t kRecord = D3D12_SHADER_IDENTIFIER_SIZE_IN_BYTES;  // 32, no local arguments
        ComPtr<ID3D12Resource> table = gpu.Buffer(D3D12_RAYTRACING_SHADER_TABLE_BYTE_ALIGNMENT + parts * kRecord, D3D12_HEAP_TYPE_UPLOAD);
        auto writeTable = [&](ID3D12StateObject* so, const std::string& editedName) {
            ComPtr<ID3D12StateObjectProperties> props;
            so->QueryInterface(IID_PPV_ARGS(&props));
            uint8_t* data = nullptr;
            table->Map(0, nullptr, (void**)&data);
            memcpy(data, props->GetShaderIdentifier(L"rayGen"), kRecord);
            for (size_t k = 0; k < parts; ++k) {
                std::string name = k == edited && !editedName.empty() ? editedName : std::format("dist{}", k);
                void* id = props->GetShaderIdentifier(Wide(name).c_str());
                if (!id) throw std::runtime_error("no identifier for " + name);
                memcpy(data + D3D12_RAYTRACING_SHADER_TABLE_BYTE_ALIGNMENT + k * kRecord, id, kRecord);
            }
            table->Unmap(0, nullptr);
        };
        auto dispatchRays = [&](ID3D12StateObject* so) {
            gpu.Begin();
            gpu.list->SetPipelineState1(so);
            D3D12_DISPATCH_RAYS_DESC rays = {};
            rays.RayGenerationShaderRecord = {table->GetGPUVirtualAddress(), kRecord};
            rays.CallableShaderTable = {table->GetGPUVirtualAddress() + D3D12_RAYTRACING_SHADER_TABLE_BYTE_ALIGNMENT, parts * kRecord, kRecord};
            rays.Width = kWidth;
            rays.Height = kHeight;
            rays.Depth = 1;
            gpu.list->EndQuery(gpu.queryHeap.Get(), D3D12_QUERY_TYPE_TIMESTAMP, 0);
            gpu.list->DispatchRays(&rays);
            gpu.list->EndQuery(gpu.queryHeap.Get(), D3D12_QUERY_TYPE_TIMESTAMP, 1);
            return gpu.Finish();
        };
        auto dispatchInline = [&] {
            gpu.Begin();
            gpu.list->SetPipelineState(inlinePso.Get());
            gpu.list->EndQuery(gpu.queryHeap.Get(), D3D12_QUERY_TYPE_TIMESTAMP, 0);
            gpu.list->Dispatch((kWidth + 7) / 8, (kHeight + 7) / 8, 1);
            gpu.list->EndQuery(gpu.queryHeap.Get(), D3D12_QUERY_TYPE_TIMESTAMP, 1);
            return gpu.Finish();
        };

        // 3. Both ways, five times each; the fastest of each.
        writeTable(stateObject.Get(), "");
        double inlineMs = 1e9, callableMs = 1e9;
        for (int i = 0; i < 5; ++i) inlineMs = std::min(inlineMs, dispatchInline());
        std::vector<uint32_t> inlinePixels = gpu.Pixels();
        for (int i = 0; i < 5; ++i) callableMs = std::min(callableMs, dispatchRays(stateObject.Get()));
        std::vector<uint32_t> callablePixels = gpu.Pixels();
        size_t differing = 0;
        int largest = 0;
        for (size_t i = 0; i < inlinePixels.size(); ++i) {
            if (inlinePixels[i] == callablePixels[i]) continue;
            ++differing;
            for (int c = 0; c < 3; ++c)
                largest = std::max(largest, std::abs(int((inlinePixels[i] >> (8 * c)) & 255) - int((callablePixels[i] >> (8 * c)) & 255)));
        }
        printf("GPU at %ux%u: inline %.2f ms, callables %.2f ms (%.1fx); %zu pixels differ, by %d at most\n", kWidth, kHeight, inlineMs,
               callableMs, callableMs / inlineMs, differing, largest);
        if (!bmp.empty()) {
            WriteBmp(bmp, callablePixels);
            WriteBmp(bmp.substr(0, bmp.size() - 4) + "_inline.bmp", inlinePixels);
        }

        // The edit: the recompiled part added to the state object, its record pointed at it.
        {
            std::vector<const std::vector<uint8_t>*> codes = {&editedDist};
            StateObjectBuilder builder;
            D3D12_STATE_OBJECT_DESC desc = builder.Build(codes, gpu.root.Get(), true);
            ComPtr<ID3D12StateObject> grown;
            auto start = std::chrono::steady_clock::now();
            Check(gpu.device->AddToStateObject(&desc, stateObject.Get(), IID_PPV_ARGS(&grown)), "AddToStateObject");
            double added = Seconds(start);
            writeTable(grown.Get(), std::format("dist{}b", edited));
            double ms = dispatchRays(grown.Get());
            bool same = gpu.Pixels() == callablePixels;
            printf("AddToStateObject with part %zu recompiled: %.3f s; then %.2f ms on the GPU, image %s\n", edited, added, ms,
                   same ? "unchanged" : "CHANGED");
        }
        return 0;
    } catch (const std::exception& e) {
        fprintf(stderr, "error: %s\n", e.what());
        return 1;
    }
}
