#include "GpuProfiler.h"

#include "GpuResources.h"

namespace {

// Each scope uses two timestamps: begin at 2 * scope, end at 2 * scope + 1.
constexpr uint32_t kQueriesPerFrame = GpuProfiler::kMaxScopes * 2;

}  // namespace

void GpuProfiler::Init(ID3D12Device* device, ID3D12CommandQueue* queue, uint32_t frameCount) {
    D3D12_QUERY_HEAP_DESC desc = {};
    desc.Type = D3D12_QUERY_HEAP_TYPE_TIMESTAMP;
    desc.Count = kQueriesPerFrame * frameCount;
    CHECK_HR(device->CreateQueryHeap(&desc, IID_PPV_ARGS(&m_queryHeap)));

    m_readback = CreateBuffer(device, desc.Count * sizeof(uint64_t), D3D12_HEAP_TYPE_READBACK);
    m_frames.resize(frameCount);

    UINT64 frequency = 0;
    CHECK_HR(queue->GetTimestampFrequency(&frequency));
    m_ticksPerMs = (double)frequency / 1000.0;
}

void GpuProfiler::BeginFrame(uint32_t frameIndex) {
    m_frameIndex = frameIndex;
    Frame& frame = m_frames[frameIndex];
    if (!frame.scopes.empty()) {
        uint64_t first = (uint64_t)frameIndex * kQueriesPerFrame;
        D3D12_RANGE range = {first * sizeof(uint64_t), (first + frame.scopes.size() * 2) * sizeof(uint64_t)};
        uint64_t* data = nullptr;
        CHECK_HR(m_readback->Map(0, &range, (void**)&data));
        const uint64_t* timestamps = data + first;

        m_timings.clear();
        for (size_t i = 0; i < frame.scopes.size(); ++i) {
            uint64_t begin = timestamps[2 * i], end = timestamps[2 * i + 1];
            float ms = end > begin ? (float)((end - begin) / m_ticksPerMs) : 0.0f;

            auto [it, inserted] = m_averages.try_emplace(frame.scopes[i].name, ms);
            if (!inserted) it->second += (ms - it->second) * 0.05f;
            m_timings.push_back({frame.scopes[i].name, frame.scopes[i].depth, it->second});
        }

        D3D12_RANGE noWrite = {};
        m_readback->Unmap(0, &noWrite);
    }
    frame.scopes.clear();
    m_depth = 0;
}

void GpuProfiler::EndFrame(ID3D12GraphicsCommandList* cmd) {
    Frame& frame = m_frames[m_frameIndex];
    if (frame.scopes.empty()) return;
    UINT first = m_frameIndex * kQueriesPerFrame;
    UINT count = (UINT)frame.scopes.size() * 2;
    cmd->ResolveQueryData(m_queryHeap.Get(), D3D12_QUERY_TYPE_TIMESTAMP, first, count, m_readback.Get(),
                          first * sizeof(uint64_t));
}

uint32_t GpuProfiler::Begin(ID3D12GraphicsCommandList* cmd, const char* name) {
    Frame& frame = m_frames[m_frameIndex];
    if (frame.scopes.size() >= kMaxScopes) Fatal("Too many GPU profiler scopes (max %u)", kMaxScopes);
    uint32_t scope = (uint32_t)frame.scopes.size();
    frame.scopes.push_back({name, m_depth++});
    cmd->EndQuery(m_queryHeap.Get(), D3D12_QUERY_TYPE_TIMESTAMP, m_frameIndex * kQueriesPerFrame + 2 * scope);
    return scope;
}

void GpuProfiler::End(ID3D12GraphicsCommandList* cmd, uint32_t scope) {
    --m_depth;
    cmd->EndQuery(m_queryHeap.Get(), D3D12_QUERY_TYPE_TIMESTAMP, m_frameIndex * kQueriesPerFrame + 2 * scope + 1);
}
