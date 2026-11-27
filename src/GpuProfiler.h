#pragma once

#include "Common.h"

#include <d3d12.h>

#include <string>
#include <unordered_map>

// Per-pass GPU timestamps. Results are read back when a frame's slot comes round again (its fence
// has completed by then) and smoothed with an exponential moving average.
class GpuProfiler {
public:
    static constexpr uint32_t kMaxScopes = 64;

    struct Timing {
        const char* name;
        uint32_t depth;
        float ms;
    };

    void Init(ID3D12Device* device, ID3D12CommandQueue* queue, uint32_t frameCount);

    // Reads the results recorded the last time this frame index was used.
    void BeginFrame(uint32_t frameIndex);
    void EndFrame(ID3D12GraphicsCommandList* cmd);

    // name must outlive the profiler (a string literal).
    uint32_t Begin(ID3D12GraphicsCommandList* cmd, const char* name);
    void End(ID3D12GraphicsCommandList* cmd, uint32_t scope);

    const std::vector<Timing>& Timings() const { return m_timings; }
    // Starts the smoothed averages afresh, e.g. after a settings change.
    void ResetAverages() { m_averages.clear(); }

private:
    struct Scope {
        const char* name;
        uint32_t depth;
    };

    struct Frame {
        std::vector<Scope> scopes;
    };

    ComPtr<ID3D12QueryHeap> m_queryHeap;
    ComPtr<ID3D12Resource> m_readback;
    std::vector<Frame> m_frames;
    uint32_t m_frameIndex = 0;
    uint32_t m_depth = 0;
    double m_ticksPerMs = 1.0;

    std::vector<Timing> m_timings;
    std::unordered_map<std::string, float> m_averages;
};

class GpuScope {
public:
    GpuScope(GpuProfiler& profiler, ID3D12GraphicsCommandList* cmd, const char* name)
        : m_profiler(profiler), m_cmd(cmd), m_scope(profiler.Begin(cmd, name)) {}
    ~GpuScope() { m_profiler.End(m_cmd, m_scope); }

    GpuScope(const GpuScope&) = delete;
    GpuScope& operator=(const GpuScope&) = delete;

private:
    GpuProfiler& m_profiler;
    ID3D12GraphicsCommandList* m_cmd;
    uint32_t m_scope;
};
