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

}  // namespace

void Gui::Init(HWND hwnd, ID3D12Device* device, ID3D12CommandQueue* queue, DescriptorHeap* srvHeap,
               uint32_t framesInFlight, DXGI_FORMAT rtvFormat) {
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.IniFilename = nullptr;  // window layout is not persisted
    ImGui::StyleColorsDark();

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
