// Draws the frame into the back buffer: tonemaps the HDR color (upscaled to the display, when an
// upscaler runs), or shows a debug view of a render-resolution image, scaled to the display.

#include "common/Shared.h"

ConstantBuffer<PresentConstants> g_pass : register(b0);

struct VsOut {
    float4 position : SV_Position;
};

// One triangle covering the screen.
[shader("vertex")]
VsOut vsMain(uint vertexId : SV_VertexID) {
    float2 uv = float2((vertexId << 1) & 2, vertexId & 2);
    VsOut output;
    output.position = float4(uv * float2(2.0, -2.0) + float2(-1.0, 1.0), 0.0, 1.0);
    return output;
}

// Krzysztof Narkowicz's fit of the ACES filmic curve. Placeholder until Phase 8.
float3 tonemapAces(float3 x) {
    return saturate((x * (2.51 * x + 0.03)) / (x * (2.43 * x + 0.59) + 0.14));
}

float3 linearToSrgb(float3 c) {
    return select(c <= 0.0031308, c * 12.92, 1.055 * pow(c, 1.0 / 2.4) - 0.055);
}

// Polynomial fit of the Turbo colormap (Anton Mikhailov, Google). Output is display-referred.
float3 turbo(float x) {
    const float4 kRed4 = float4(0.13572138, 4.61539260, -42.66032258, 132.13108234);
    const float4 kGreen4 = float4(0.09140261, 2.19418839, 4.84296658, -14.18503333);
    const float4 kBlue4 = float4(0.10667330, 12.64194608, -60.58204836, 110.36276771);
    const float2 kRed2 = float2(-152.94239396, 59.28637943);
    const float2 kGreen2 = float2(4.27729857, 2.82956604);
    const float2 kBlue2 = float2(-89.90310912, 27.34824973);
    x = saturate(x);
    float4 v4 = float4(1.0, x, x * x, x * x * x);
    float2 v2 = v4.zw * v4.z;
    return float3(dot(v4, kRed4) + dot(v2, kRed2), dot(v4, kGreen4) + dot(v2, kGreen2), dot(v4, kBlue4) + dot(v2, kBlue2));
}

// John Hable's filmic curve (Uncharted 2), normalized to white at 11.2.
float3 hableCurve(float3 x) {
    const float a = 0.15, b = 0.5, c = 0.1, d = 0.2, e = 0.02, f = 0.3;
    return ((x * (a * x + c * b) + d * e) / (x * (a * x + b) + d * f)) - e / f;
}

float3 tonemapHable(float3 x) {
    return saturate(hableCurve(x * 2.0) / hableCurve(float3(11.2, 11.2, 11.2)));
}

// The lit image at a display pixel, as display color: fog, exposure, tonemapping, then the grade. The image is
// the upscaler's output (display size) or the march's color (render size, read scaled).
float3 litDisplay(int2 p) {
    int2 renderPixel = int2(float2(p) * g_pass.renderScale);

    uint width, height;
    float3 hdr;
    if (g_pass.upscaledIndex != kInvalidIndex) {
        Texture2D<float4> upscaled = ResourceDescriptorHeap[g_pass.upscaledIndex];
        upscaled.GetDimensions(width, height);
        hdr = upscaled.Load(int3(clamp(p, int2(0, 0), int2(width, height) - 1), 0)).rgb;
    } else {
        Texture2D<float4> color = ResourceDescriptorHeap[g_pass.colorIndex];
        color.GetDimensions(width, height);
        hdr = color.Load(int3(clamp(renderPixel, int2(0, 0), int2(width, height) - 1), 0)).rgb;
    }

    // Haze on hit pixels only: the sky has no distance, so it keeps its color. A look, not the scene's fog
    // (Environment::fogDensity), which the march shades.
    Texture2D<float> distance = ResourceDescriptorHeap[g_pass.distanceIndex];
    distance.GetDimensions(width, height);
    float t = distance.Load(int3(clamp(renderPixel, int2(0, 0), int2(width, height) - 1), 0));
    if (g_pass.hazeDensity > 0.0 && !isinf(t)) hdr = lerp(hdr, g_pass.hazeColor, 1.0 - exp(-g_pass.hazeDensity * t));

    hdr *= g_pass.exposure;
    float3 display = g_pass.tonemap == kTonemapHable ? tonemapHable(hdr) : tonemapAces(hdr);
    display = linearToSrgb(display);

    // Grade: lift and gain, then saturation around the luma, then contrast around mid grey.
    display = g_pass.lift + g_pass.gain * display;
    float luma = dot(display, float3(0.2126, 0.7152, 0.0722));
    display = luma + (display - luma) * g_pass.saturation;
    display = (display - 0.5) * g_pass.contrast + 0.5;
    return saturate(display);
}

[shader("fragment")]
float4 psMain(VsOut input) : SV_Target {
    // The display pixel, from the view's top left, and the render-resolution pixel under it.
    float2 position = input.position.xy - float2(g_pass.viewX, g_pass.viewY);
    int3 pixel = int3(int2(position * g_pass.renderScale), 0);

    if (g_pass.view == kViewSteps) {
        Texture2D<uint> steps = ResourceDescriptorHeap[g_pass.stepsIndex];
        return float4(turbo(float(steps.Load(pixel)) / float(g_pass.maxSteps)), 1.0);
    }
    if (g_pass.view == kViewTileObjects) {
        // The march pass wrote each tile's Object count; magenta for tiles that saw more than they kept.
        Texture2D<uint> counts = ResourceDescriptorHeap[g_pass.stepsIndex];
        uint count = counts.Load(pixel);
        if (count > kMaxTileObjects) return float4(1.0, 0.0, 1.0, 1.0);
        return float4(turbo(float(count) / float(kMaxTileObjects)), 1.0);
    }
    if (g_pass.view == kViewDistance) {
        Texture2D<float> distance = ResourceDescriptorHeap[g_pass.distanceIndex];
        float t = distance.Load(pixel);
        if (isinf(t)) return float4(0.05, 0.05, 0.15, 1.0);
        return float4(float3(1.0 - sqrt(saturate(t / g_pass.maxDistance))), 1.0);
    }

    if (g_pass.view == kViewDepth) {
        // Reversed Z with an infinite far plane: view depth is nearZ / depth.
        Texture2D<float> depthTexture = ResourceDescriptorHeap[g_pass.depthIndex];
        float depth = depthTexture.Load(pixel);
        if (depth <= 0.0) return float4(0.05, 0.05, 0.15, 1.0);
        return float4(float3(1.0 - sqrt(saturate(g_pass.nearZ / depth / g_pass.maxDistance))), 1.0);
    }
    if (g_pass.view == kViewMotionVectors) {
        // Hue is the direction, brightness the length (full at 16 pixels).
        Texture2D<float2> motion = ResourceDescriptorHeap[g_pass.motionVectorsIndex];
        float2 m = motion.Load(pixel);
        float hue = atan2(m.y, m.x) * 0.15915494 + 0.5;
        float3 rgb = saturate(abs(frac(hue + float3(0.0, 2.0 / 3.0, 1.0 / 3.0)) * 6.0 - 3.0) - 1.0);
        return float4(rgb * saturate(length(m) / 16.0), 1.0);
    }
    if (g_pass.view == kViewReactive) {
        Texture2D<float> reactive = ResourceDescriptorHeap[g_pass.reactiveIndex];
        return float4(float3(reactive.Load(pixel)), 1.0);
    }

    Texture2D<float4> color = ResourceDescriptorHeap[g_pass.colorIndex];
    // The march pass wrote these views as display colors.
    if (g_pass.view == kViewNormals || g_pass.view == kViewMaterials || g_pass.view == kViewObjects ||
        g_pass.view == kViewParts || g_pass.view == kViewUv)
        return float4(color.Load(pixel).rgb, 1.0);

    int2 p = int2(position);
    float3 display = litDisplay(p);

    // Unsharp mask against the four neighbours, on the graded image: the sharpening the upscaler lacks.
    if (g_pass.sharpen > 0.0) {
        float3 around = litDisplay(p + int2(1, 0)) + litDisplay(p - int2(1, 0)) + litDisplay(p + int2(0, 1)) + litDisplay(p - int2(0, 1));
        display += g_pass.sharpen * (display - around * 0.25);
    }
    return float4(saturate(display), 1.0);
}
