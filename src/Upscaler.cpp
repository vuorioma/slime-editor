#include "Upscaler.h"

float UpscaleRatio(UpscalerQuality quality) {
    switch (quality) {
    case UpscalerQuality::NativeAA: return 1.0f;
    case UpscalerQuality::Quality: return 1.5f;
    case UpscalerQuality::Balanced: return 1.7f;
    case UpscalerQuality::Performance: return 2.0f;
    case UpscalerQuality::UltraPerformance: return 3.0f;
    default: return 4.0f;
    }
}

const char* QualityName(UpscalerQuality quality) {
    static const char* names[] = {"Native AA (100%)", "Quality (67%)",          "Balanced (59%)",
                                  "Performance (50%)", "Ultra Performance (33%)", "Lowest (25%)"};
    return names[(int)quality];
}
