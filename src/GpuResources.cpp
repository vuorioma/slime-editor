#include "GpuResources.h"

ComPtr<ID3D12Resource> CreateBuffer(ID3D12Device* device, uint64_t size, D3D12_HEAP_TYPE heapType, D3D12_RESOURCE_FLAGS flags) {
    D3D12_HEAP_PROPERTIES heap = {heapType};

    D3D12_RESOURCE_DESC desc = {};
    desc.Dimension = D3D12_RESOURCE_DIMENSION_BUFFER;
    desc.Width = size;
    desc.Height = 1;
    desc.DepthOrArraySize = 1;
    desc.MipLevels = 1;
    desc.SampleDesc.Count = 1;
    desc.Layout = D3D12_TEXTURE_LAYOUT_ROW_MAJOR;
    desc.Flags = flags;

    // Upload heaps must start in GENERIC_READ and readback heaps in COPY_DEST; buffers in default heaps start in COMMON.
    D3D12_RESOURCE_STATES state = heapType == D3D12_HEAP_TYPE_UPLOAD     ? D3D12_RESOURCE_STATE_GENERIC_READ
                                  : heapType == D3D12_HEAP_TYPE_READBACK ? D3D12_RESOURCE_STATE_COPY_DEST
                                                                         : D3D12_RESOURCE_STATE_COMMON;
    ComPtr<ID3D12Resource> buffer;
    CHECK_HR(device->CreateCommittedResource(&heap, D3D12_HEAP_FLAG_NONE, &desc, state, nullptr, IID_PPV_ARGS(&buffer)));
    return buffer;
}

ComPtr<ID3D12Resource> CreateTexture2D(ID3D12Device* device, uint32_t width, uint32_t height, DXGI_FORMAT format,
                                       D3D12_RESOURCE_FLAGS flags, D3D12_RESOURCE_STATES initialState, uint16_t mipLevels) {
    D3D12_HEAP_PROPERTIES heap = {D3D12_HEAP_TYPE_DEFAULT};

    D3D12_RESOURCE_DESC desc = {};
    desc.Dimension = D3D12_RESOURCE_DIMENSION_TEXTURE2D;
    desc.Width = width;
    desc.Height = height;
    desc.DepthOrArraySize = 1;
    desc.MipLevels = mipLevels;
    desc.Format = format;
    desc.SampleDesc.Count = 1;
    desc.Flags = flags;

    ComPtr<ID3D12Resource> texture;
    CHECK_HR(device->CreateCommittedResource(&heap, D3D12_HEAP_FLAG_NONE, &desc, initialState, nullptr, IID_PPV_ARGS(&texture)));
    return texture;
}

ComPtr<ID3D12Resource> CreateTexture3D(ID3D12Device* device, uint32_t width, uint32_t height, uint32_t depth, DXGI_FORMAT format,
                                       D3D12_RESOURCE_STATES initialState, D3D12_RESOURCE_FLAGS flags,
                                       uint16_t mipLevels) {
    D3D12_HEAP_PROPERTIES heap = {D3D12_HEAP_TYPE_DEFAULT};

    D3D12_RESOURCE_DESC desc = {};
    desc.Dimension = D3D12_RESOURCE_DIMENSION_TEXTURE3D;
    desc.Width = width;
    desc.Height = height;
    desc.DepthOrArraySize = (UINT16)depth;
    desc.MipLevels = mipLevels;
    desc.Format = format;
    desc.SampleDesc.Count = 1;
    desc.Flags = flags;

    ComPtr<ID3D12Resource> texture;
    CHECK_HR(device->CreateCommittedResource(&heap, D3D12_HEAP_FLAG_NONE, &desc, initialState, nullptr, IID_PPV_ARGS(&texture)));
    return texture;
}

void CreateStructuredSrv(ID3D12Device* device, ID3D12Resource* buffer, uint32_t elementCount, uint32_t stride,
                         D3D12_CPU_DESCRIPTOR_HANDLE descriptor) {
    D3D12_SHADER_RESOURCE_VIEW_DESC desc = {};
    desc.ViewDimension = D3D12_SRV_DIMENSION_BUFFER;
    desc.Shader4ComponentMapping = D3D12_DEFAULT_SHADER_4_COMPONENT_MAPPING;
    desc.Buffer.NumElements = elementCount;
    desc.Buffer.StructureByteStride = stride;
    device->CreateShaderResourceView(buffer, &desc, descriptor);
}

void CreateStructuredUav(ID3D12Device* device, ID3D12Resource* buffer, uint32_t elementCount, uint32_t stride,
                         D3D12_CPU_DESCRIPTOR_HANDLE descriptor) {
    D3D12_UNORDERED_ACCESS_VIEW_DESC desc = {};
    desc.ViewDimension = D3D12_UAV_DIMENSION_BUFFER;
    desc.Buffer.NumElements = elementCount;
    desc.Buffer.StructureByteStride = stride;
    device->CreateUnorderedAccessView(buffer, nullptr, &desc, descriptor);
}

void CreateRawUav(ID3D12Device* device, ID3D12Resource* buffer, D3D12_CPU_DESCRIPTOR_HANDLE descriptor) {
    D3D12_UNORDERED_ACCESS_VIEW_DESC desc = {};
    desc.Format = DXGI_FORMAT_R32_TYPELESS;
    desc.ViewDimension = D3D12_UAV_DIMENSION_BUFFER;
    desc.Buffer.NumElements = (UINT)(buffer->GetDesc().Width / 4);
    desc.Buffer.Flags = D3D12_BUFFER_UAV_FLAG_RAW;
    device->CreateUnorderedAccessView(buffer, nullptr, &desc, descriptor);
}

void CreateTextureSrv(ID3D12Device* device, ID3D12Resource* texture, D3D12_CPU_DESCRIPTOR_HANDLE descriptor) {
    device->CreateShaderResourceView(texture, nullptr, descriptor);
}

void CreateTextureUav(ID3D12Device* device, ID3D12Resource* texture, D3D12_CPU_DESCRIPTOR_HANDLE descriptor, uint32_t mip) {
    D3D12_UNORDERED_ACCESS_VIEW_DESC desc = {};
    desc.Format = texture->GetDesc().Format;
    desc.ViewDimension = D3D12_UAV_DIMENSION_TEXTURE2D;
    desc.Texture2D.MipSlice = mip;
    device->CreateUnorderedAccessView(texture, nullptr, &desc, descriptor);
}

void CreateTexture3DUav(ID3D12Device* device, ID3D12Resource* texture, D3D12_CPU_DESCRIPTOR_HANDLE descriptor) {
    D3D12_UNORDERED_ACCESS_VIEW_DESC desc = {};
    desc.Format = texture->GetDesc().Format;
    desc.ViewDimension = D3D12_UAV_DIMENSION_TEXTURE3D;
    desc.Texture3D.WSize = UINT_MAX;  // every slice
    device->CreateUnorderedAccessView(texture, nullptr, &desc, descriptor);
}

// --- Barriers ---------------------------------------------------------------

Barriers& Barriers::Transition(ID3D12Resource* resource, D3D12_RESOURCE_STATES before, D3D12_RESOURCE_STATES after) {
    D3D12_RESOURCE_BARRIER barrier = {};
    barrier.Type = D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;
    barrier.Transition.pResource = resource;
    barrier.Transition.Subresource = D3D12_RESOURCE_BARRIER_ALL_SUBRESOURCES;
    barrier.Transition.StateBefore = before;
    barrier.Transition.StateAfter = after;
    m_barriers.push_back(barrier);
    return *this;
}

Barriers& Barriers::Uav(ID3D12Resource* resource) {
    D3D12_RESOURCE_BARRIER barrier = {};
    barrier.Type = D3D12_RESOURCE_BARRIER_TYPE_UAV;
    barrier.UAV.pResource = resource;
    m_barriers.push_back(barrier);
    return *this;
}

void Barriers::Flush(ID3D12GraphicsCommandList* cmd) {
    if (m_barriers.empty()) return;
    cmd->ResourceBarrier((UINT)m_barriers.size(), m_barriers.data());
    m_barriers.clear();
}

// --- UploadRing -----------------------------------------------------------------

void UploadRing::Init(ID3D12Device* device, uint64_t bytesPerFrame, uint32_t frameCount) {
    m_bytesPerFrame = bytesPerFrame;
    m_buffer = CreateBuffer(device, bytesPerFrame * frameCount, D3D12_HEAP_TYPE_UPLOAD);
    D3D12_RANGE noRead = {};
    CHECK_HR(m_buffer->Map(0, &noRead, (void**)&m_cpu));
    m_gpu = m_buffer->GetGPUVirtualAddress();
}

void UploadRing::BeginFrame(uint32_t frameIndex) {
    m_segmentStart = frameIndex * m_bytesPerFrame;
    m_offset = 0;
}

UploadRing::Allocation UploadRing::Allocate(uint64_t size, uint64_t alignment) {
    uint64_t offset = (m_offset + alignment - 1) & ~(alignment - 1);
    if (offset + size > m_bytesPerFrame) Fatal("Upload ring is full (%llu bytes per frame)", m_bytesPerFrame);
    m_offset = offset + size;
    return {m_cpu + m_segmentStart + offset, m_gpu + m_segmentStart + offset, m_buffer.Get(), m_segmentStart + offset};
}

// --- Uploader ---------------------------------------------------------------------

void Uploader::Init(ID3D12Device* device, ID3D12CommandQueue* queue) {
    m_device = device;
    m_queue = queue;
    CHECK_HR(device->CreateCommandAllocator(D3D12_COMMAND_LIST_TYPE_DIRECT, IID_PPV_ARGS(&m_allocator)));
    CHECK_HR(device->CreateCommandList(0, D3D12_COMMAND_LIST_TYPE_DIRECT, m_allocator.Get(), nullptr, IID_PPV_ARGS(&m_cmd)));
    CHECK_HR(m_cmd->Close());
    CHECK_HR(device->CreateFence(0, D3D12_FENCE_FLAG_NONE, IID_PPV_ARGS(&m_fence)));
    m_fenceEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
}

void Uploader::Shutdown() {
    if (m_fenceEvent) CloseHandle(m_fenceEvent);
    m_fenceEvent = nullptr;
}

void Uploader::BeginCommands() {
    CHECK_HR(m_allocator->Reset());
    CHECK_HR(m_cmd->Reset(m_allocator.Get(), nullptr));
}

void Uploader::SubmitAndWait() {
    CHECK_HR(m_cmd->Close());
    ID3D12CommandList* lists[] = {m_cmd.Get()};
    m_queue->ExecuteCommandLists(1, lists);
    CHECK_HR(m_queue->Signal(m_fence.Get(), ++m_fenceValue));
    CHECK_HR(m_fence->SetEventOnCompletion(m_fenceValue, m_fenceEvent));
    WaitForSingleObject(m_fenceEvent, INFINITE);
}

void Uploader::Run(const std::function<void(ID3D12GraphicsCommandList*)>& record) {
    BeginCommands();
    record(m_cmd.Get());
    SubmitAndWait();
}

void Uploader::UploadBuffer(ID3D12Resource* destination, const void* data, uint64_t size) {
    ComPtr<ID3D12Resource> staging = CreateBuffer(m_device, size, D3D12_HEAP_TYPE_UPLOAD);
    void* mapped = nullptr;
    D3D12_RANGE noRead = {};
    CHECK_HR(staging->Map(0, &noRead, &mapped));
    memcpy(mapped, data, size);
    staging->Unmap(0, nullptr);

    BeginCommands();
    m_cmd->CopyBufferRegion(destination, 0, staging.Get(), 0, size);
    SubmitAndWait();
}

void Uploader::UploadTexture(ID3D12Resource* destination, const std::vector<Subresource>& subresources, D3D12_RESOURCE_STATES finalState) {
    D3D12_RESOURCE_DESC desc = destination->GetDesc();
    UINT count = (UINT)subresources.size();
    std::vector<D3D12_PLACED_SUBRESOURCE_FOOTPRINT> footprints(count);
    std::vector<UINT> rows(count);
    std::vector<UINT64> rowSizes(count);
    UINT64 total = 0;
    m_device->GetCopyableFootprints(&desc, 0, count, 0, footprints.data(), rows.data(), rowSizes.data(), &total);

    // The staging buffer uses the footprints' row pitch (256-byte aligned), so rows are copied one by one.
    ComPtr<ID3D12Resource> staging = CreateBuffer(m_device, total, D3D12_HEAP_TYPE_UPLOAD);
    uint8_t* mapped = nullptr;
    D3D12_RANGE noRead = {};
    CHECK_HR(staging->Map(0, &noRead, (void**)&mapped));
    for (UINT i = 0; i < count; ++i) {
        const Subresource& source = subresources[i];
        if (source.rows != rows[i] || source.rowPitch != rowSizes[i] || source.slices != footprints[i].Footprint.Depth)
            Fatal("Texture upload: mip %u has an unexpected size", i);
        for (UINT slice = 0; slice < source.slices; ++slice) {
            uint8_t* destinationSlice = mapped + footprints[i].Offset + (UINT64)slice * footprints[i].Footprint.RowPitch * rows[i];
            const uint8_t* sourceSlice = source.data + (UINT64)slice * source.rowPitch * source.rows;
            for (UINT row = 0; row < rows[i]; ++row)
                memcpy(destinationSlice + (UINT64)row * footprints[i].Footprint.RowPitch, sourceSlice + (UINT64)row * source.rowPitch,
                       source.rowPitch);
        }
    }
    staging->Unmap(0, nullptr);

    BeginCommands();
    for (UINT i = 0; i < count; ++i) {
        D3D12_TEXTURE_COPY_LOCATION dst = {destination, D3D12_TEXTURE_COPY_TYPE_SUBRESOURCE_INDEX};
        dst.SubresourceIndex = i;
        D3D12_TEXTURE_COPY_LOCATION src = {staging.Get(), D3D12_TEXTURE_COPY_TYPE_PLACED_FOOTPRINT};
        src.PlacedFootprint = footprints[i];
        m_cmd->CopyTextureRegion(&dst, 0, 0, 0, &src, nullptr);
    }
    Barriers().Transition(destination, D3D12_RESOURCE_STATE_COPY_DEST, finalState).Flush(m_cmd.Get());
    SubmitAndWait();
}
