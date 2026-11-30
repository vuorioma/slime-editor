#include "Gui.h"

#include "DescriptorHeap.h"

#include <imgui.h>
#include <imgui_impl_dx12.h>
#include <imgui_impl_win32.h>

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND hwnd, UINT msg, WPARAM wparam, LPARAM lparam);

namespace {

void AllocSrv(ImGui_ImplDX12_InitInfo* info, D3D12_CPU_DESCRIPTOR_HANDLE* cpu, D3D12_GPU_DESCRIPTOR_HANDLE* gpu) {
    auto heap = (DescriptorHeap*)info->UserData;
    uint32_t index = heap->Allocate();
    *cpu = heap->Cpu(index);
    *gpu = heap->Gpu(index);
}

void FreeSrv(ImGui_ImplDX12_InitInfo* info, D3D12_CPU_DESCRIPTOR_HANDLE cpu, D3D12_GPU_DESCRIPTOR_HANDLE) {
    auto heap = (DescriptorHeap*)info->UserData;
    heap->Free(heap->IndexOf(cpu));
}

// The dark style with its blue accents in the engine's green (0x4ab72c). Each blue keeps its alpha
// and its brightness relative to the style's main accent (0.26, 0.59, 0.98), so hovered, active and
// title colors stay distinct.
void StyleColorsSlime() {
    ImGui::StyleColorsDark();
    const ImVec4 accent = {0x4a / 255.0f, 0xb7 / 255.0f, 0x2c / 255.0f, 1.0f};
    for (ImVec4& color : ImGui::GetStyle().Colors) {
        if (color.z - color.x < 0.2f) continue;  // greys, and the yellow plot and drag-drop colors
        float brightness = color.z / 0.98f;
        color = {accent.x * brightness, accent.y * brightness, accent.z * brightness, color.w};
    }
}

}  // namespace

void Gui::Init(HWND hwnd, ID3D12Device* device, ID3D12CommandQueue* queue, DescriptorHeap* srvHeap,
               uint32_t framesInFlight, DXGI_FORMAT rtvFormat) {
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.IniFilename = nullptr;  // window layout is not persisted
    StyleColorsSlime();

    ImGui_ImplWin32_Init(hwnd);

    ImGui_ImplDX12_InitInfo info;
    info.Device = device;
    info.CommandQueue = queue;
    info.NumFramesInFlight = (int)framesInFlight;
    info.RTVFormat = rtvFormat;
    info.DSVFormat = DXGI_FORMAT_UNKNOWN;
    info.UserData = srvHeap;
    info.SrvDescriptorHeap = srvHeap->Get();
    info.SrvDescriptorAllocFn = AllocSrv;
    info.SrvDescriptorFreeFn = FreeSrv;
    if (!ImGui_ImplDX12_Init(&info)) Fatal("ImGui DX12 backend failed to initialize");
    m_initialized = true;
}

void Gui::Shutdown() {
    if (!m_initialized) return;
    ImGui_ImplDX12_Shutdown();
    ImGui_ImplWin32_Shutdown();
    ImGui::DestroyContext();
    m_initialized = false;
}

void Gui::NewFrame() {
    ImGui_ImplDX12_NewFrame();
    ImGui_ImplWin32_NewFrame();
    ImGui::NewFrame();
}

void Gui::Render(ID3D12GraphicsCommandList* cmd) {
    ImGui::Render();
    ImGui_ImplDX12_RenderDrawData(ImGui::GetDrawData(), cmd);
}

bool Gui::HandleMessage(HWND hwnd, UINT msg, WPARAM wparam, LPARAM lparam) {
    return ImGui_ImplWin32_WndProcHandler(hwnd, msg, wparam, lparam) != 0;
}
