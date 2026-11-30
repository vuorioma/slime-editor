#pragma once

#include "Common.h"
#include "DescriptorHeap.h"
#include "GpuResources.h"

#include <d3d12.h>

#include <string>

struct ImFont;

// What the window shows while a scene loads: the splash image filling the display and, on it, the
// step loading is on, drawn with ImGui.
class LoadingScreen {
public:
    // Loads the splash image (any format WIC reads) into a texture with an SRV in heap; without it,
    // the screen shows only the step. Adds the step's font (a TTF) to ImGui's atlas; without it, the
    // step uses ImGui's default font.
    void Init(ID3D12Device* device, Uploader& uploader, DescriptorHeap& heap, const std::string& splashPath,
              const std::string& stepFontPath);
    // Frees the splash texture. The GPU must be done with it.
    void Release();

    // step is what loading is doing, such as "Compiling shaders... (1/2)". Call between
    // Gui::NewFrame and Gui::Render.
    void Draw(const std::string& step) const;

private:
    DescriptorHeap* m_heap = nullptr;
    ComPtr<ID3D12Resource> m_splash;
    uint32_t m_splashSrv = IndexAllocator::kInvalid;
    float m_splashAspect = 1.0f;         // width / height
    uint32_t m_background = 0xFF130705;  // ImGui ABGR: the splash image's corner pixel, so the image blends in
    ImFont* m_stepFont = nullptr;        // null: ImGui's default font
};
