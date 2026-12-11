#pragma once

#include "Common.h"

#include <d3d12.h>

#include <cstring>
#include <functional>

// --- Creation ---------------------------------------------------------------

ComPtr<ID3D12Resource> CreateBuffer(ID3D12Device* device, uint64_t size, D3D12_HEAP_TYPE heapType,
                                    D3D12_RESOURCE_FLAGS flags = D3D12_RESOURCE_FLAG_NONE);

ComPtr<ID3D12Resource> CreateTexture2D(ID3D12Device* device, uint32_t width, uint32_t height, DXGI_FORMAT format,
                                       D3D12_RESOURCE_FLAGS flags, D3D12_RESOURCE_STATES initialState, uint16_t mipLevels = 1);

ComPtr<ID3D12Resource> CreateTexture3D(ID3D12Device* device, uint32_t width, uint32_t height, uint32_t depth, DXGI_FORMAT format,
                                       D3D12_RESOURCE_STATES initialState, D3D12_RESOURCE_FLAGS flags = D3D12_RESOURCE_FLAG_NONE,
                                       uint16_t mipLevels = 1);

void CreateStructuredSrv(ID3D12Device* device, ID3D12Resource* buffer, uint32_t elementCount, uint32_t stride,
                         D3D12_CPU_DESCRIPTOR_HANDLE descriptor);
void CreateStructuredUav(ID3D12Device* device, ID3D12Resource* buffer, uint32_t elementCount, uint32_t stride,
                         D3D12_CPU_DESCRIPTOR_HANDLE descriptor);
// A RWByteAddressBuffer view of a whole buffer.
void CreateRawUav(ID3D12Device* device, ID3D12Resource* buffer, D3D12_CPU_DESCRIPTOR_HANDLE descriptor);
void CreateTextureSrv(ID3D12Device* device, ID3D12Resource* texture, D3D12_CPU_DESCRIPTOR_HANDLE descriptor);
void CreateTextureUav(ID3D12Device* device, ID3D12Resource* texture, D3D12_CPU_DESCRIPTOR_HANDLE descriptor, uint32_t mip = 0);
void CreateTexture3DUav(ID3D12Device* device, ID3D12Resource* texture, D3D12_CPU_DESCRIPTOR_HANDLE descriptor);

// --- Barriers ---------------------------------------------------------------

// Collects barriers and submits them in one ResourceBarrier call. Callers track resource states.
class Barriers {
public:
    Barriers& Transition(ID3D12Resource* resource, D3D12_RESOURCE_STATES before, D3D12_RESOURCE_STATES after);
    Barriers& Uav(ID3D12Resource* resource);
    void Flush(ID3D12GraphicsCommandList* cmd);

private:
    std::vector<D3D12_RESOURCE_BARRIER> m_barriers;
};

// --- Per-frame upload memory --------------------------------------------------

// A persistently mapped upload buffer split into one segment per frame in flight. Allocations live
// until the same frame index comes round again, by which point the GPU has finished with them.
class UploadRing {
public:
    struct Allocation {
        void* cpu;
        D3D12_GPU_VIRTUAL_ADDRESS gpu;
        ID3D12Resource* resource;  // the ring's buffer, for copy commands
        uint64_t offset;           // of the allocation within resource
    };

    void Init(ID3D12Device* device, uint64_t bytesPerFrame, uint32_t frameCount);
    void BeginFrame(uint32_t frameIndex);
    Allocation Allocate(uint64_t size, uint64_t alignment = D3D12_CONSTANT_BUFFER_DATA_PLACEMENT_ALIGNMENT);

    template <class T>
    D3D12_GPU_VIRTUAL_ADDRESS Push(const T& value) {
        Allocation allocation = Allocate(sizeof(T));
        memcpy(allocation.cpu, &value, sizeof(T));
        return allocation.gpu;
    }

private:
    ComPtr<ID3D12Resource> m_buffer;
    uint8_t* m_cpu = nullptr;
    D3D12_GPU_VIRTUAL_ADDRESS m_gpu = 0;
    uint64_t m_bytesPerFrame = 0;
    uint64_t m_segmentStart = 0;
    uint64_t m_offset = 0;
};

// --- Static uploads -----------------------------------------------------------

// Copies data into default-heap resources through a temporary staging buffer, on its own command
// list, and waits for the copy. For load-time data; per-frame data goes through UploadRing.
class Uploader {
public:
    void Init(ID3D12Device* device, ID3D12CommandQueue* queue);
    void Shutdown();

    // The destination must be in the COMMON state. Buffers decay back to COMMON after the copy and
    // are promoted implicitly to whatever read state they are used in.
    void UploadBuffer(ID3D12Resource* destination, const void* data, uint64_t size);

    // One mip of a texture: rows of pixels, or of 4x4 blocks for block-compressed formats; for a
    // 3D texture, slices of such rows one after another.
    struct Subresource {
        const uint8_t* data;
        uint32_t rowPitch;
        uint32_t rows;
        uint32_t slices = 1;
    };

    // The destination must be in the COPY_DEST state; it is left in finalState.
    void UploadTexture(ID3D12Resource* destination, const std::vector<Subresource>& subresources, D3D12_RESOURCE_STATES finalState);

    // Records commands with record, runs them and waits for them, for load-time GPU work.
    void Run(const std::function<void(ID3D12GraphicsCommandList*)>& record);

private:
    void BeginCommands();
    void SubmitAndWait();

    ID3D12Device* m_device = nullptr;
    ID3D12CommandQueue* m_queue = nullptr;
    ComPtr<ID3D12CommandAllocator> m_allocator;
    ComPtr<ID3D12GraphicsCommandList> m_cmd;
    ComPtr<ID3D12Fence> m_fence;
    uint64_t m_fenceValue = 0;
    HANDLE m_fenceEvent = nullptr;
};
