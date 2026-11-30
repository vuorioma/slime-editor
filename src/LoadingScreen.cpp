#include "LoadingScreen.h"

#include <imgui.h>
#include <wincodec.h>

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <filesystem>

namespace {

// The splash image is scaled down to this many pixels on its longer side: the texture has no mips
// to shrink it with. 2560 keeps splash.png whole.
constexpr uint32_t kSplashMaxSize = 2560;

// The step's size in pixels: ProggyClean is a bitmap-style font, crisp only at 13 px.
constexpr float kStepSize = 13.0f;
// The top of the step on the splash image, as a fraction of its height: y = 1184 of splash.png's 1920.
constexpr float kStepTop = 1184.0f / 1920.0f;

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

void LoadingScreen::Init(ID3D12Device* device, Uploader& uploader, DescriptorHeap& heap, const std::string& splashPath,
                         const std::string& stepFontPath) {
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

    // The default font stays the UI's (the first one added).
    ImFontAtlas* fonts = ImGui::GetIO().Fonts;
    if (fonts->Fonts.empty()) fonts->AddFontDefault();
    if (std::filesystem::exists(stepFontPath))
        m_stepFont = fonts->AddFontFromFileTTF(stepFontPath.c_str(), kStepSize);
    else
        printf("Loading screen: cannot read %s\n", stepFontPath.c_str());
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

    // The image covers the display, centered and cropped to its aspect; the step sits on it at kStepTop.
    float x = display.x / 2;
    float y = std::floor((display.y - kStepSize) / 2);
    if (m_splash) {
        float imageWidth = std::max(display.x, display.y * m_splashAspect);
        float imageHeight = imageWidth / m_splashAspect;
        ImVec2 min = {(display.x - imageWidth) / 2, (display.y - imageHeight) / 2};
        draw->AddImage(m_heap->Gpu(m_splashSrv).ptr, min, {min.x + imageWidth, min.y + imageHeight});
        y = std::floor(min.y + imageHeight * kStepTop);
    }

    ImGui::PushFont(m_stepFont, kStepSize);
    CenteredText(draw, x, y, IM_COL32(170, 170, 180, 150), step.c_str());
    ImGui::PopFont();
}
