#pragma once

#include "Common.h"
#include "core/IndexAllocator.h"

#include <d3d12.h>

// A descriptor heap with persistent indices. For the shader-visible CBV/SRV/UAV heap, the index is
// what shaders pass to ResourceDescriptorHeap[]. Freed slots are reused only after the frame that
// freed them has finished on the GPU (see BeginFrame).
class DescriptorHeap {
public:
    void Init(ID3D12Device* device, D3D12_DESCRIPTOR_HEAP_TYPE type, uint32_t capacity, bool shaderVisible);

    // Called once per frame: reclaims slots freed by completed frames, and tags slots freed from now
    // on with the fence value the current frame will signal.
    void BeginFrame(uint64_t frameFenceValue, uint64_t completedFenceValue);

    uint32_t Allocate();
    void Free(uint32_t index);

    D3D12_CPU_DESCRIPTOR_HANDLE Cpu(uint32_t index) const { return {m_cpuStart.ptr + (SIZE_T)index * m_stride}; }
    D3D12_GPU_DESCRIPTOR_HANDLE Gpu(uint32_t index) const { return {m_gpuStart.ptr + (UINT64)index * m_stride}; }
    uint32_t IndexOf(D3D12_CPU_DESCRIPTOR_HANDLE handle) const { return (uint32_t)((handle.ptr - m_cpuStart.ptr) / m_stride); }

    ID3D12DescriptorHeap* Get() const { return m_heap.Get(); }
    uint32_t AllocatedCount() const { return m_indices.AllocatedCount(); }
    uint32_t Capacity() const { return m_indices.Capacity(); }

private:
    ComPtr<ID3D12DescriptorHeap> m_heap;
    D3D12_CPU_DESCRIPTOR_HANDLE m_cpuStart = {};
    D3D12_GPU_DESCRIPTOR_HANDLE m_gpuStart = {};
    uint32_t m_stride = 0;
    IndexAllocator m_indices;
    uint64_t m_retireFenceValue = 0;
};
