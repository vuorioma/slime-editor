#include "LoadingScreen.h"

#include <imgui.h>
#include <wincodec.h>

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <filesystem>

namespace {

// The splash image is scaled down to this many pixels on its longer side: it never shows larger,
// and the texture has no mips to shrink it with.
constexpr uint32_t kSplashMaxSize = 1024;

// The image at path as 8-bit RGBA rows, scaled down to at most maxSize pixels on its longer side;
// empty when WIC cannot read it.
std::vector<uint8_t> LoadImageRgba(const std::string& path, uint32_t maxSize, uint32_t& width, uint32_t& height) {
    // COM may already be initialized on this thread, in either mode; WIC works in both.
    CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    ComPtr<IWICImagingFactory> factory;
    ComPtr<IWICBitmapDecoder> decoder;
    ComPtr<IWICBitmapFrameDecode> frame;
    if (FAILED(CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&factory))) ||
        FAILED(factory->CreateDecoderFromFilename(std::filesystem::path(path).wstring().c_str(), nullptr, GENERIC_READ,
                                                  WICDecodeMetadataCacheOnDemand, &decoder)) ||
        FAILED(decoder->GetFrame(0, &frame)) || FAILED(frame->GetSize(&width, &height)))
        return {};

    ComPtr<IWICBitmapSource> source = frame;
    float scale = (float)maxSize / (float)std::max(width, height);
    if (scale < 1.0f) {
        width = std::max(1u, (uint32_t)std::lround(width * scale));
        height = std::max(1u, (uint32_t)std::lround(height * scale));
        ComPtr<IWICBitmapScaler> scaler;
        if (FAILED(factory->CreateBitmapScaler(&scaler)) ||
            FAILED(scaler->Initialize(frame.Get(), width, height, WICBitmapInterpolationModeHighQualityCubic)))
            return {};
        source = scaler;
    }
    ComPtr<IWICFormatConverter> converter;
    std::vector<uint8_t> pixels((size_t)width * height * 4);
    if (FAILED(factory->CreateFormatConverter(&converter)) ||
        FAILED(converter->Initialize(source.Get(), GUID_WICPixelFormat32bppRGBA, WICBitmapDitherTypeNone, nullptr, 0,
                                     WICBitmapPaletteTypeCustom)) ||
        FAILED(converter->CopyPixels(nullptr, width * 4, (UINT)pixels.size(), pixels.data())))
        return {};
    return pixels;
}

// Text centered on x, its top at y.
void CenteredText(ImDrawList* draw, float x, float y, ImU32 color, const char* text) {
    ImVec2 size = ImGui::CalcTextSize(text);
    draw->AddText({std::floor(x - size.x / 2), std::floor(y)}, color, text);
}

}  // namespace

void LoadingScreen::Init(ID3D12Device* device, Uploader& uploader, DescriptorHeap& heap, const std::string& splashPath) {
    m_heap = &heap;

    uint32_t width = 0, height = 0;
    std::vector<uint8_t> pixels = LoadImageRgba(splashPath, kSplashMaxSize, width, height);
    if (pixels.empty()) {
        printf("Loading screen: cannot read %s\n", splashPath.c_str());
    } else {
        // The image's own values, unconverted: the back buffer is not sRGB either.
        m_splash = CreateTexture2D(device, width, height, DXGI_FORMAT_R8G8B8A8_UNORM, D3D12_RESOURCE_FLAG_NONE,
                                   D3D12_RESOURCE_STATE_COPY_DEST);
        uploader.UploadTexture(m_splash.Get(), {{pixels.data(), width * 4, height}}, D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE);
        m_splashSrv = heap.Allocate();
        CreateTextureSrv(device, m_splash.Get(), heap.Cpu(m_splashSrv));
        m_splashAspect = (float)width / (float)height;
        m_background = IM_COL32(pixels[0], pixels[1], pixels[2], 255);
    }

    // The title in Segoe UI, from Windows; the default font stays the UI's (the first one added).
    ImFontAtlas* fonts = ImGui::GetIO().Fonts;
    if (fonts->Fonts.empty()) fonts->AddFontDefault();
    char windowsDir[MAX_PATH];
    GetWindowsDirectoryA(windowsDir, MAX_PATH);
    std::string fontPath = std::string(windowsDir) + "\\Fonts\\segoeuil.ttf";
    if (std::filesystem::exists(fontPath)) m_font = fonts->AddFontFromFileTTF(fontPath.c_str(), 32.0f);
}

void LoadingScreen::Release() {
    if (m_splashSrv != IndexAllocator::kInvalid) m_heap->Free(m_splashSrv);
    m_splashSrv = IndexAllocator::kInvalid;
    m_splash.Reset();
}

void LoadingScreen::Draw(const std::string& step) const {
    ImVec2 display = ImGui::GetIO().DisplaySize;
    ImDrawList* draw = ImGui::GetBackgroundDrawList();
    draw->AddRectFilled({0, 0}, display, m_background);

    // From the top: the image, the title and the step, centered as a block.
    float titleSize = std::clamp(display.y * 0.07f, 24.0f, 84.0f);
    float textSize = std::clamp(display.y * 0.026f, 13.0f, 26.0f);
    float gap = display.y * 0.03f;
    float textBlock = titleSize + gap * 0.6f + textSize;
    float imageHeight = 0, imageWidth = 0;
    if (m_splash) {
        imageHeight = 0.25f * std::max(0.0f, std::min(display.y * 0.92f - textBlock - gap, display.x * 0.9f / m_splashAspect));
        imageWidth = imageHeight * m_splashAspect;
    }
    float x = display.x / 2;
    float y = std::floor((display.y - (imageHeight + (m_splash ? gap : 0) + textBlock)) / 2);

    if (m_splash) {
        ImTextureID texture = m_heap->Gpu(m_splashSrv).ptr;
        draw->AddImage(texture, {std::floor(x - imageWidth / 2), y}, {std::floor(x - imageWidth / 2) + imageWidth, y + imageHeight});
        y += imageHeight + gap;
    }

    ImGui::PushFont(m_font, titleSize);
    CenteredText(draw, x, y, IM_COL32(238, 226, 205, 255), "Mandelbox Engine");
    ImGui::PopFont();
    y += titleSize + gap * 0.6f;

    ImGui::PushFont(m_font, textSize);
    CenteredText(draw, x, y, IM_COL32(170, 170, 180, 255), step.c_str());
    ImGui::PopFont();
}
