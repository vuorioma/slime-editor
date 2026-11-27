#pragma once

#include "Common.h"

#include <d3d12.h>

class DescriptorHeap;

// Dear ImGui on the Win32 and DX12 backends. Its texture descriptors come from the engine's
// shader-visible heap, so it draws with the same heap bound as every other pass.
class Gui {
public:
    void Init(HWND hwnd, ID3D12Device* device, ID3D12CommandQueue* queue, DescriptorHeap* srvHeap,
              uint32_t framesInFlight, DXGI_FORMAT rtvFormat);
    void Shutdown();

    void NewFrame();
    void Render(ID3D12GraphicsCommandList* cmd);

    // Forwarded from the window procedure; true when ImGui consumed the message.
    static bool HandleMessage(HWND hwnd, UINT msg, WPARAM wparam, LPARAM lparam);

private:
    bool m_initialized = false;
};
