#include "DescriptorHeap.h"

void DescriptorHeap::Init(ID3D12Device* device, D3D12_DESCRIPTOR_HEAP_TYPE type, uint32_t capacity, bool shaderVisible) {
    D3D12_DESCRIPTOR_HEAP_DESC desc = {};
    desc.Type = type;
    desc.NumDescriptors = capacity;
    desc.Flags = shaderVisible ? D3D12_DESCRIPTOR_HEAP_FLAG_SHADER_VISIBLE : D3D12_DESCRIPTOR_HEAP_FLAG_NONE;
    CHECK_HR(device->CreateDescriptorHeap(&desc, IID_PPV_ARGS(&m_heap)));

    m_cpuStart = m_heap->GetCPUDescriptorHandleForHeapStart();
    if (shaderVisible) m_gpuStart = m_heap->GetGPUDescriptorHandleForHeapStart();
    m_stride = device->GetDescriptorHandleIncrementSize(type);
    m_indices.Reset(capacity);
}

void DescriptorHeap::BeginFrame(uint64_t frameFenceValue, uint64_t completedFenceValue) {
    m_indices.Reclaim(completedFenceValue);
    m_retireFenceValue = frameFenceValue;
}

uint32_t DescriptorHeap::Allocate() {
    uint32_t index = m_indices.Allocate();
    if (index == IndexAllocator::kInvalid) Fatal("Descriptor heap is full (%u descriptors)", m_indices.Capacity());
    return index;
}

void DescriptorHeap::Free(uint32_t index) { m_indices.Free(index, m_retireFenceValue); }
