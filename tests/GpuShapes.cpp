#include "GpuShapes.h"

#include "DescriptorHeap.h"
#include "GpuResources.h"
#include "PipelineCache.h"
#include "Volume.h"
#include "common/Shared.h"
#include "core/SceneModule.h"

#include <d3d12.h>
#include <dxgi1_6.h>

#include <algorithm>
#include <cstring>
#include <filesystem>
#include <stdexcept>

namespace {

// Runs the scene module's functions for one shape at a list of points, or asks for a part's bounds. At each point
// it takes one part, or with kWholeShape the shape's nearest part, which is the shape's value there.
const char* kProbeShader = R"(
import scene;
import sdf;

struct ProbeConstants {
    uint pointsIndex;   // StructuredBuffer<float4>
    uint outputIndex;   // RWStructuredBuffer<ProbeValue>
    uint paramsIndex;   // StructuredBuffer<uint>
    uint posesIndex;    // StructuredBuffer<BoneMatrix>: the pose, last frame's, the rest pose
    uint shape;
    uint paramsOffset;
    uint jointCount;    // 0: no rig
    uint count;
    uint bounds;        // 1: write the part's bounds into the first value instead
    uint part;          // kWholeShape: the nearest of parts
    uint parts;
};
static const uint kWholeShape = 0xFFFFFFFF;
ConstantBuffer<ProbeConstants> g_pass : register(b0);

struct ProbeValue {
    float4 distanceAndGradient;
    float4 slotWeightUv;
    float4 motion;
};

[shader("compute")]
[numthreads(64, 1, 1)]
void csMain(uint3 id : SV_DispatchThreadID) {
    if (id.x >= g_pass.count) return;
    Pose pose = Pose.rest();
    if (g_pass.jointCount > 0) {
        pose.buffer = g_pass.posesIndex;
        pose.offset = 0;
        pose.previousOffset = g_pass.jointCount;
        pose.restOffset = 2 * g_pass.jointCount;
    }
    pose.params = g_pass.paramsIndex;
    pose.paramsOffset = g_pass.paramsOffset;

    RWStructuredBuffer<ProbeValue> output = ResourceDescriptorHeap[g_pass.outputIndex];
    ProbeValue value;
    if (g_pass.bounds != 0) {
        Aabb box = mapBounds(g_pass.shape, g_pass.part, pose);
        value.distanceAndGradient = float4(box.lo, 0);
        value.slotWeightUv = float4(box.hi, 0);
        value.motion = 0;
        output[id.x] = value;
        return;
    }

    StructuredBuffer<float4> points = ResourceDescriptorHeap[g_pass.pointsIndex];
    float3 p = points[id.x].xyz;
    uint part = g_pass.part;
    float distance = kSdfFar;
    if (part == kWholeShape) {
        for (uint i = 0; i < g_pass.parts; ++i) {
            float d = mapDist(g_pass.shape, i, p, pose);
            if (d < distance) {
                distance = d;
                part = i;
            }
        }
    } else {
        distance = mapDist(g_pass.shape, part, p, pose);
    }
    float3 gradient = mapGradient(g_pass.shape, part, p, pose).xyz;
    MaterialSet slots;
    SurfaceUv uv;
    float3 motion;
    float displacement;
    mapMaterial(g_pass.shape, part, p, pose, slots, uv, motion, displacement);
    uint best = 0;
    for (uint i = 1; i < slots.count; ++i)
        if (slots.weights[i] > slots.weights[best]) best = i;
    value.distanceAndGradient = float4(distance, gradient);
    value.slotWeightUv = float4(float(slots.ids[best]), slots.weights[best], 0, float(uv.mapped));
    value.motion = float4(motion, displacement);
    output[id.x] = value;
}
)";

struct ProbeConstants {
    uint32_t pointsIndex, outputIndex, paramsIndex, posesIndex, shape, paramsOffset, jointCount, count, bounds, part, parts;
};

constexpr uint32_t kWholeShape = 0xFFFFFFFF;

struct ProbeValue {
    float4 distanceAndGradient, slotWeightUv, motion;
};

GpuBoneMatrix BoneMatrix(const Transform& transform) {
    float4x4 m = RotationMatrix(transform.rotation);
    auto row = [&](int i, float translation) {
        return float4{m.m[i][0] * transform.scale, m.m[i][1] * transform.scale, m.m[i][2] * transform.scale, translation};
    };
    return {row(0, transform.position.x), row(1, transform.position.y), row(2, transform.position.z)};
}

}  // namespace

struct GpuShapes::Impl {
    ComPtr<ID3D12Device> device;
    ComPtr<ID3D12CommandQueue> queue;
    DescriptorHeap heap, samplers;
    Uploader uploader;
    PipelineCache pipelines;
    Volumes volumes;
    std::vector<VolumeBindings> shapeVolumes;  // per shape

    Scene scene;  // an Object per shape asked about
    const Skeleton* skeleton = nullptr;
    std::vector<ShapeLayout> layouts;
    std::vector<uint32_t> params;
    std::vector<uint32_t> paramsOffset;
    uint64_t runs = 0;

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

    void Pack() {
        params.clear();
        paramsOffset.clear();
        for (const Object& object : scene.objects) {
            std::vector<uint32_t> packed = PackParams(layouts[object.shapeIndex], object.params, object.bones, skeleton, &shapeVolumes[object.shapeIndex]);
            paramsOffset.push_back((uint32_t)params.size());
            params.insert(params.end(), packed.begin(), packed.end());
        }
        if (params.empty()) params.push_back(0);
    }

    std::vector<ProbeValue> Run(uint32_t index, uint32_t part, const std::vector<float3>& points, bool bounds, Pose pose, Pose previous) {
        // Each run waits for the GPU, so the views the run before freed can be used again.
        heap.BeginFrame(runs + 1, runs);
        ++runs;
        std::vector<float4> padded;
        for (float3 p : points) padded.push_back({p.x, p.y, p.z, 0});
        if (padded.empty()) padded.push_back({});
        uint32_t count = (uint32_t)padded.size();

        // The bones as the renderer lays them out: this frame's, last frame's, the rest pose.
        uint32_t joints = skeleton ? (uint32_t)skeleton->joints.size() : 0;
        std::vector<GpuBoneMatrix> matrices(std::max(3 * joints, 1u), BoneMatrix(Transform{}));
        for (uint32_t j = 0; j < joints; ++j) {
            if (j < pose.size()) matrices[j] = BoneMatrix(pose[j]);
            matrices[joints + j] = j < previous.size() ? BoneMatrix(previous[j]) : matrices[j];
            matrices[2 * joints + j] = BoneMatrix(skeleton->RestWorld()[j]);
        }

        Buffer pointsBuffer = Upload(padded.data(), count, sizeof(float4));
        Buffer paramsBuffer = Upload(params.data(), (uint32_t)params.size(), sizeof(uint32_t));
        Buffer posesBuffer = Upload(matrices.data(), (uint32_t)matrices.size(), sizeof(GpuBoneMatrix));
        Buffer output;
        output.resource = CreateBuffer(device.Get(), (uint64_t)count * sizeof(ProbeValue), D3D12_HEAP_TYPE_DEFAULT, D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS);
        output.view = heap.Allocate();
        CreateStructuredUav(device.Get(), output.resource.Get(), count, sizeof(ProbeValue), heap.Cpu(output.view));
        ComPtr<ID3D12Resource> readback = CreateBuffer(device.Get(), (uint64_t)count * sizeof(ProbeValue), D3D12_HEAP_TYPE_READBACK);

        uint32_t shape = scene.objects[index].shapeIndex;
        ProbeConstants pass = {pointsBuffer.view,   output.view, paramsBuffer.view, posesBuffer.view, shape, paramsOffset[index], joints,
                               count,               bounds ? 1u : 0u, part, layouts[shape].PartCount()};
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

        std::vector<ProbeValue> values(count);
        void* data = nullptr;
        D3D12_RANGE range = {0, values.size() * sizeof(ProbeValue)};
        CHECK_HR(readback->Map(0, &range, &data));
        memcpy(values.data(), data, range.End);
        D3D12_RANGE noWrite = {};
        readback->Unmap(0, &noWrite);
        for (uint32_t view : {pointsBuffer.view, paramsBuffer.view, posesBuffer.view, output.view}) heap.Free(view);
        return values;
    }
};

GpuShapes::GpuShapes(std::vector<Object> objects, const Skeleton* skeleton) : m_impl(std::make_unique<Impl>()) {
    Impl& impl = *m_impl;
    impl.skeleton = skeleton;
    if (FAILED(D3D12CreateDevice(nullptr, D3D_FEATURE_LEVEL_12_1, IID_PPV_ARGS(&impl.device)))) throw std::runtime_error("no D3D12 device for the GPU tests");
    D3D12_COMMAND_QUEUE_DESC queueDesc = {};
    queueDesc.Type = D3D12_COMMAND_LIST_TYPE_DIRECT;
    CHECK_HR(impl.device->CreateCommandQueue(&queueDesc, IID_PPV_ARGS(&impl.queue)));
    impl.heap.Init(impl.device.Get(), D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV, 1024, true);
    impl.samplers.Init(impl.device.Get(), D3D12_DESCRIPTOR_HEAP_TYPE_SAMPLER, kSamplerCount, true);
    impl.uploader.Init(impl.device.Get(), impl.queue.Get());
    impl.pipelines.Init(impl.device.Get(), ENGINE_SHADER_DIR, {});
    impl.volumes.Init(impl.device.Get(), impl.heap, impl.uploader);

    // What a shape is needs no materials: a Slime shape's slots find theirs by name, a Slang shape's take material 0.
    for (Object& object : objects) {
        bool named = object.shape && !object.shape->MaterialSlots().empty();
        if (named) object.materials.clear();
        else if (object.materials.empty()) object.materials = {0};
        impl.scene.Add(std::move(object));
    }
    ShaderCompiler& compiler = impl.pipelines.Compiler();
    for (const ShapeModule& module : impl.scene.ShapeModules()) compiler.AddSourceModule(module.name, module.source, module.path);
    for (const Shape& shape : impl.scene.shapes) impl.layouts.push_back(compiler.ReflectShape(shape.Module(), shape.Type()));
    compiler.AddSourceModule("scene", GenerateSceneModule(impl.layouts));
    compiler.AddSourceModule("probe", kProbeShader);
    for (size_t i = 0; i < impl.layouts.size(); ++i)
        impl.shapeVolumes.push_back(impl.volumes.Bind(impl.layouts[i], std::filesystem::path(impl.scene.shapes[i].Path()).parent_path().string(), ""));
    impl.Pack();
}

GpuShapes::~GpuShapes() = default;

std::vector<ShapeValue> GpuShapes::Eval(uint32_t index, const std::vector<float3>& points, Pose pose, Pose previous) {
    return EvalPart(index, kWholeShape, points, pose, previous);
}

std::vector<ShapeValue> GpuShapes::EvalPart(uint32_t index, uint32_t part, const std::vector<float3>& points, Pose pose, Pose previous) {
    std::vector<ShapeValue> values;
    if (points.empty()) return values;
    for (const ProbeValue& v : m_impl->Run(index, part, points, false, pose, previous)) {
        ShapeValue value;
        value.distance = v.distanceAndGradient.x;
        value.gradient = {v.distanceAndGradient.y, v.distanceAndGradient.z, v.distanceAndGradient.w};
        value.slot = (uint32_t)v.slotWeightUv.x;
        value.slotWeight = v.slotWeightUv.y;
        value.hasUv = v.slotWeightUv.w != 0;
        value.motion = {v.motion.x, v.motion.y, v.motion.z};
        value.displacement = v.motion.w;
        values.push_back(value);
    }
    return values;
}

Aabb GpuShapes::Bounds(uint32_t index, Pose pose) {
    Aabb box = PartBounds(index, 0, pose);
    for (uint32_t part = 1; part < PartCount(index); ++part) box = box.Union(PartBounds(index, part, pose));
    return box;
}

Aabb GpuShapes::PartBounds(uint32_t index, uint32_t part, Pose pose) {
    ProbeValue v = m_impl->Run(index, part, {}, true, pose, pose)[0];
    return {{v.distanceAndGradient.x, v.distanceAndGradient.y, v.distanceAndGradient.z}, {v.slotWeightUv.x, v.slotWeightUv.y, v.slotWeightUv.z}};
}

uint32_t GpuShapes::PartCount(uint32_t index) const {
    return m_impl->layouts[m_impl->scene.objects[index].shapeIndex].PartCount();
}

void GpuShapes::SetParams(uint32_t index, ShapeParams params) {
    m_impl->scene.objects[index].params = std::move(params);
    m_impl->Pack();
}
