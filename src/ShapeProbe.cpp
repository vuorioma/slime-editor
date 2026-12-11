#include "ShapeProbe.h"

#include "Common.h"
#include "DescriptorHeap.h"
#include "GpuResources.h"
#include "PipelineCache.h"
#include "Volume.h"
#include "common/Shared.h"
#include "core/Paths.h"
#include "core/SceneModule.h"

#include <d3d12.h>

#include <algorithm>
#include <cstring>
#include <filesystem>
#include <stdexcept>

namespace {

// Runs the scene module's functions for one shape: a distance at each point listed (kModePoints), at each sample of
// each brick listed (kModeBricks), the surface at each point (kModeSurface), or the box around the shape's parts
// (kModeBounds). A point's distance is its nearest part's.
const char* kProbeShader = R"(
import scene;
import sdf;

struct ProbeConstants {
    uint pointsIndex;   // StructuredBuffer<float4>, or StructuredBuffer<uint4> of bricks (xyz) for kModeBricks
    uint outputIndex;   // RWStructuredBuffer<float> of distances, or of ProbeSurface for kModeSurface
    uint paramsIndex;   // StructuredBuffer<uint>
    uint shape;
    uint paramsOffset;
    uint count;         // points, or samples in all
    uint mode;
    uint parts;
    uint cells;         // a brick's cells along each axis
    uint pad0;
    uint pad1;
    uint pad2;
    float3 origin;      // of the brick grid
    float voxel;
};
static const uint kModePoints = 0;
static const uint kModeBricks = 1;
static const uint kModeSurface = 2;
static const uint kModeBounds = 3;
ConstantBuffer<ProbeConstants> g_pass : register(b0);

struct ProbeSurface {
    float4 distanceNormal;
    uint4 slots;
    float4 weights;
    float4 uvWrap;
    uint4 countMapped;
};

Pose probePose() {
    Pose pose = Pose.rest();
    pose.params = g_pass.paramsIndex;
    pose.paramsOffset = g_pass.paramsOffset;
    return pose;
}

// The shape's distance at p, its nearest part's, and that part.
float shapeDistance(float3 p, Pose pose, out uint part) {
    float distance = kSdfFar;
    part = 0;
    for (uint i = 0; i < g_pass.parts; ++i) {
        float d = mapDist(g_pass.shape, i, p, pose);
        if (d < distance) {
            distance = d;
            part = i;
        }
    }
    return distance;
}

[shader("compute")]
[numthreads(64, 1, 1)]
void csMain(uint3 id : SV_DispatchThreadID) {
    if (id.x >= g_pass.count) return;
    Pose pose = probePose();
    if (g_pass.mode == kModeBounds) {
        RWStructuredBuffer<float> box = ResourceDescriptorHeap[g_pass.outputIndex];
        Aabb all = mapBounds(g_pass.shape, 0, pose);
        for (uint i = 1; i < g_pass.parts; ++i) {
            Aabb b = mapBounds(g_pass.shape, i, pose);
            all.lo = min(all.lo, b.lo);
            all.hi = max(all.hi, b.hi);
        }
        box[0] = all.lo.x;
        box[1] = all.lo.y;
        box[2] = all.lo.z;
        box[3] = all.hi.x;
        box[4] = all.hi.y;
        box[5] = all.hi.z;
        return;
    }

    float3 p;
    if (g_pass.mode == kModeBricks) {
        uint side = g_pass.cells + 1;
        uint perBrick = side * side * side;
        StructuredBuffer<uint4> bricks = ResourceDescriptorHeap[g_pass.pointsIndex];
        uint3 brick = bricks[id.x / perBrick].xyz;
        uint i = id.x % perBrick;
        uint3 sample = uint3(i % side, i / side % side, i / (side * side));
        p = g_pass.origin + float3(brick * g_pass.cells + sample) * g_pass.voxel;
    } else {
        StructuredBuffer<float4> points = ResourceDescriptorHeap[g_pass.pointsIndex];
        p = points[id.x].xyz;
    }
    uint part;
    float distance = shapeDistance(p, pose, part);
    if (g_pass.mode != kModeSurface) {
        RWStructuredBuffer<float> distances = ResourceDescriptorHeap[g_pass.outputIndex];
        distances[id.x] = distance;
        return;
    }

    float3 gradient = mapGradient(g_pass.shape, part, p, pose).xyz;
    MaterialSet slots;
    SurfaceUv uv;
    float3 motion;
    float displacement;
    mapMaterial(g_pass.shape, part, p, pose, slots, uv, motion, displacement);
    // The heaviest slot first.
    for (uint a = 0; a < slots.count; ++a)
        for (uint b = a + 1; b < slots.count; ++b)
            if (slots.weights[b] > slots.weights[a]) {
                uint swapped = slots.ids[a];
                slots.ids[a] = slots.ids[b];
                slots.ids[b] = swapped;
                float w = slots.weights[a];
                slots.weights[a] = slots.weights[b];
                slots.weights[b] = w;
            }
    RWStructuredBuffer<ProbeSurface> output = ResourceDescriptorHeap[g_pass.outputIndex];
    ProbeSurface s;
    float length = max(sqrt(dot(gradient, gradient)), 1e-12);
    s.distanceNormal = float4(distance, gradient / length);
    s.slots = slots.ids;
    s.weights = slots.weights;
    s.uvWrap = float4(uv.uv, uv.wrap);
    s.countMapped = uint4(slots.count, uv.mapped, 0, 0);
    output[id.x] = s;
}
)";

constexpr uint32_t kModePoints = 0, kModeBricks = 1, kModeSurface = 2, kModeBounds = 3;

struct ProbeConstants {
    uint32_t pointsIndex, outputIndex, paramsIndex, shape, paramsOffset, count, mode, parts, cells, pad0, pad1, pad2;
    float3 origin;
    float voxel;
};
static_assert(sizeof(ProbeConstants) == 64);

struct ProbeSurface {
    float4 distanceNormal;
    uint32_t slots[4];
    float4 weights;
    float4 uvWrap;
    uint32_t countMapped[4];
};

// Points, bricks or surfaces a dispatch takes at most, so that its buffers stay a few tens of megabytes.
constexpr uint32_t kBatch = 1u << 20;

}  // namespace

struct ShapeProbe::Impl {
    ComPtr<ID3D12Device> device;
    ComPtr<ID3D12CommandQueue> queue;
    DescriptorHeap heap, samplers;
    Uploader uploader;
    PipelineCache pipelines;
    Volumes volumes;  // what the shapes' Volume fields read

    Scene scene;  // an Object per shape asked about
    std::vector<ShapeLayout> layouts;
    std::vector<uint32_t> params;
    std::vector<uint32_t> paramsOffset;

    ~Impl() { uploader.Shutdown(); }

    struct Buffer {
        ComPtr<ID3D12Resource> resource;
        uint32_t view = 0;
    };
    Buffer Upload(const void* data, uint32_t count, uint32_t stride) {
        Buffer buffer;
        buffer.resource = CreateBuffer(device.Get(), (uint64_t)count * stride, D3D12_HEAP_TYPE_DEFAULT);
        uploader.UploadBuffer(buffer.resource.Get(), data, (uint64_t)count * stride);
        buffer.view = heap.Allocate();
        CreateStructuredSrv(device.Get(), buffer.resource.Get(), count, stride, heap.Cpu(buffer.view));
        return buffer;
    }

    // Runs the probe in mode over inputCount elements of input (points or bricks; none for the bounds), for count
    // outputs of stride bytes each, and returns their bytes.
    std::vector<uint8_t> Run(uint32_t object, uint32_t mode, const void* input, uint32_t inputCount, uint32_t inputStride, uint32_t count,
                             uint32_t stride, const BrickGrid& grid = {}) {
        // An empty buffer has no view: one element stands in for none.
        float4 none = {};
        Buffer inputBuffer = inputCount ? Upload(input, inputCount, inputStride) : Upload(&none, 1, sizeof(float4));
        Buffer paramsBuffer = Upload(params.data(), (uint32_t)params.size(), sizeof(uint32_t));
        Buffer output;
        uint32_t outputCount = std::max(count, 1u);
        output.resource = CreateBuffer(device.Get(), (uint64_t)outputCount * stride, D3D12_HEAP_TYPE_DEFAULT, D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS);
        output.view = heap.Allocate();
        CreateStructuredUav(device.Get(), output.resource.Get(), outputCount, stride, heap.Cpu(output.view));
        ComPtr<ID3D12Resource> readback = CreateBuffer(device.Get(), (uint64_t)outputCount * stride, D3D12_HEAP_TYPE_READBACK);

        uint32_t shape = scene.objects[object].shapeIndex;
        ProbeConstants pass = {};
        pass.pointsIndex = inputBuffer.view;
        pass.outputIndex = output.view;
        pass.paramsIndex = paramsBuffer.view;
        pass.shape = shape;
        pass.paramsOffset = paramsOffset[object];
        pass.count = count;
        pass.mode = mode;
        pass.parts = layouts[shape].PartCount();
        pass.cells = grid.cells;
        pass.origin = grid.origin;
        pass.voxel = grid.voxel;
        ID3D12PipelineState* pipeline = pipelines.Compute("probe", "csMain");
        uploader.Run([&](ID3D12GraphicsCommandList* cmd) {
            ID3D12DescriptorHeap* heaps[] = {heap.Get(), samplers.Get()};
            cmd->SetDescriptorHeaps(2, heaps);
            cmd->SetComputeRootSignature(pipelines.RootSignature());
            cmd->SetComputeRoot32BitConstants(PipelineCache::kRootConstants, sizeof(pass) / 4, &pass, 0);
            cmd->SetPipelineState(pipeline);
            Barriers().Transition(output.resource.Get(), D3D12_RESOURCE_STATE_COMMON, D3D12_RESOURCE_STATE_UNORDERED_ACCESS).Flush(cmd);
            cmd->Dispatch((count + 63) / 64, 1, 1);
            Barriers().Transition(output.resource.Get(), D3D12_RESOURCE_STATE_UNORDERED_ACCESS, D3D12_RESOURCE_STATE_COPY_SOURCE).Flush(cmd);
            cmd->CopyResource(readback.Get(), output.resource.Get());
        });

        std::vector<uint8_t> bytes((size_t)count * stride);
        void* data = nullptr;
        D3D12_RANGE range = {0, bytes.size()};
        CHECK_HR(readback->Map(0, &range, &data));
        if (!bytes.empty()) memcpy(bytes.data(), data, bytes.size());
        D3D12_RANGE noWrite = {};
        readback->Unmap(0, &noWrite);
        for (uint32_t view : {inputBuffer.view, paramsBuffer.view, output.view}) heap.Free(view);
        return bytes;
    }
};

ShapeProbe::ShapeProbe(std::vector<Object> objects) : m_impl(std::make_unique<Impl>()) {
    Impl& impl = *m_impl;
    if (FAILED(D3D12CreateDevice(nullptr, D3D_FEATURE_LEVEL_12_1, IID_PPV_ARGS(&impl.device))))
        throw std::runtime_error("no D3D12 device to evaluate the shapes on");
    D3D12_COMMAND_QUEUE_DESC queueDesc = {};
    queueDesc.Type = D3D12_COMMAND_LIST_TYPE_DIRECT;
    CHECK_HR(impl.device->CreateCommandQueue(&queueDesc, IID_PPV_ARGS(&impl.queue)));
    impl.heap.Init(impl.device.Get(), D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV, 1024, true);
    impl.samplers.Init(impl.device.Get(), D3D12_DESCRIPTOR_HEAP_TYPE_SAMPLER, kSamplerCount, true);
    impl.uploader.Init(impl.device.Get(), impl.queue.Get());
    impl.pipelines.Init(impl.device.Get(), ShaderDir().c_str(), CacheDir());
    impl.volumes.Init(impl.device.Get(), impl.heap, impl.uploader);

    for (Object& object : objects) {
        // The probe reads slots, not materials: any material IDs will do, and a Slime shape's slots find theirs by name.
        object.materialNames = {};
        object.slotParams = {};
        bool named = object.shape && !object.shape->MaterialSlots().empty();
        if (named) object.materials.clear();
        else if (object.shape) object.materials.assign(1, 0);
        impl.scene.Add(std::move(object));
    }
    ShaderCompiler& compiler = impl.pipelines.Compiler();
    for (const ShapeModule& module : impl.scene.ShapeModules()) compiler.AddSourceModule(module.name, module.source, module.path);
    for (const Shape& shape : impl.scene.shapes) impl.layouts.push_back(compiler.ReflectShape(shape.Module(), shape.Type()));
    compiler.AddSourceModule("scene", GenerateSceneModule(impl.layouts));
    compiler.AddSourceModule("probe", kProbeShader);
    for (const Object& object : impl.scene.objects) {
        VolumeBindings volumes =
            impl.volumes.Bind(impl.layouts[object.shapeIndex], std::filesystem::path(object.shape->Path()).parent_path().string(), "");
        std::vector<uint32_t> packed = PackParams(impl.layouts[object.shapeIndex], object.params, object.bones, nullptr, &volumes);
        impl.paramsOffset.push_back((uint32_t)impl.params.size());
        impl.params.insert(impl.params.end(), packed.begin(), packed.end());
    }
    if (impl.params.empty()) impl.params.push_back(0);
}

ShapeProbe::~ShapeProbe() = default;

Aabb ShapeProbe::Bounds(uint32_t object) {
    std::vector<uint8_t> bytes = m_impl->Run(object, kModeBounds, nullptr, 0, 0, 1, 6 * sizeof(float));
    float box[6];
    memcpy(box, bytes.data(), sizeof(box));
    return {{box[0], box[1], box[2]}, {box[3], box[4], box[5]}};
}

std::vector<float> ShapeProbe::Distances(uint32_t object, const std::vector<float3>& points) {
    std::vector<float> distances;
    distances.reserve(points.size());
    for (size_t first = 0; first < points.size(); first += kBatch) {
        size_t count = std::min<size_t>(kBatch, points.size() - first);
        std::vector<float4> padded(count);
        for (size_t i = 0; i < count; ++i) padded[i] = {points[first + i].x, points[first + i].y, points[first + i].z, 0};
        std::vector<uint8_t> bytes = m_impl->Run(object, kModePoints, padded.data(), (uint32_t)count, sizeof(float4), (uint32_t)count, sizeof(float));
        const float* values = (const float*)bytes.data();
        distances.insert(distances.end(), values, values + count);
    }
    return distances;
}

std::vector<float> ShapeProbe::BrickDistances(uint32_t object, const BrickGrid& grid, const std::vector<uint32_t>& bricks) {
    // bricks holds x, y, z per brick.
    size_t brickCount = bricks.size() / 3;
    uint32_t side = grid.cells + 1;
    uint32_t perBrick = side * side * side;
    uint32_t bricksPerBatch = std::max(kBatch / perBrick, 1u);
    std::vector<float> distances;
    distances.reserve(brickCount * perBrick);
    for (size_t first = 0; first < brickCount; first += bricksPerBatch) {
        size_t count = std::min<size_t>(bricksPerBatch, brickCount - first);
        std::vector<uint32_t> padded(count * 4, 0);
        for (size_t i = 0; i < count; ++i)
            for (int a = 0; a < 3; ++a) padded[i * 4 + a] = bricks[(first + i) * 3 + a];
        uint32_t samples = (uint32_t)count * perBrick;
        std::vector<uint8_t> bytes =
            m_impl->Run(object, kModeBricks, padded.data(), (uint32_t)count, 4 * sizeof(uint32_t), samples, sizeof(float), grid);
        const float* values = (const float*)bytes.data();
        distances.insert(distances.end(), values, values + samples);
    }
    return distances;
}

std::vector<SurfaceSample> ShapeProbe::Surface(uint32_t object, const std::vector<float3>& points) {
    std::vector<SurfaceSample> samples;
    samples.reserve(points.size());
    for (size_t first = 0; first < points.size(); first += kBatch) {
        size_t count = std::min<size_t>(kBatch, points.size() - first);
        std::vector<float4> padded(count);
        for (size_t i = 0; i < count; ++i) padded[i] = {points[first + i].x, points[first + i].y, points[first + i].z, 0};
        std::vector<uint8_t> bytes =
            m_impl->Run(object, kModeSurface, padded.data(), (uint32_t)count, sizeof(float4), (uint32_t)count, sizeof(ProbeSurface));
        const ProbeSurface* values = (const ProbeSurface*)bytes.data();
        for (size_t i = 0; i < count; ++i) {
            const ProbeSurface& v = values[i];
            SurfaceSample s;
            s.distance = v.distanceNormal.x;
            s.normal = {v.distanceNormal.y, v.distanceNormal.z, v.distanceNormal.w};
            s.slotCount = std::min(v.countMapped[0], 4u);
            for (uint32_t k = 0; k < 4; ++k) {
                s.slots[k] = v.slots[k];
                s.weights[k] = k < s.slotCount ? (&v.weights.x)[k] : 0.0f;
            }
            s.uv = {v.uvWrap.x, v.uvWrap.y};
            s.wrap = {v.uvWrap.z, v.uvWrap.w};
            s.mapped = v.countMapped[1] != 0;
            samples.push_back(s);
        }
    }
    return samples;
}
