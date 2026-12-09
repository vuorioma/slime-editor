#pragma once

#include "core/Math.h"

// Perspective camera oriented by yaw (around +Y) then pitch (around the camera's +X).
// At yaw = pitch = 0 it looks down -Z with +Y up.
struct Camera {
    float3 position;
    float yaw = 0.0f;    // radians
    float pitch = 0.0f;  // radians, clamped to just under +-90 degrees by the controller
    float fovY = Radians(60.0f);
    float nearZ = 0.05f;
    // Where the view's center lands on the screen, in NDC (x right, y up): 0 is the middle. An editor whose panels
    // cover part of the window centers the view in the rest.
    float2 shift;

    quat Orientation() const;
    float3 Forward() const;
    float3 Right() const;
    float3 Up() const;

    float4x4 View() const;  // world -> view
    float4x4 Projection(float aspect) const;
};

// --- Temporal upscaler inputs ------------------------------------------------

// Sub-pixel jitter for frame frameIndex: the Halton(2, 3) sequence over phaseCount frames,
// centered, in pixels (-0.5 to 0.5 on each axis). DLSS and FSR both expect this sequence.
float2 JitterOffset(uint32_t frameIndex, uint32_t phaseCount);

// A projection moved by a jitter in pixels (+x right, +y down) on a render target of size pixels.
float4x4 JitterProjection(const float4x4& projection, float2 jitterPixels, float2 size);

// Where a world point lands on a render target of size pixels (+y down).
float2 ProjectToPixel(const float4x4& viewProjection, float3 world, float2 size);

// Motion vector of a world point in pixels: where it was last frame minus where it is now, both
// unjittered. previousWorld is the point's position last frame (it differs when its Object moved).
// Mirrors motionVector in slang/march/march.slang.
float2 MotionVector(const float4x4& previousViewProjection, const float4x4& viewProjection, float3 previousWorld, float3 world,
                    float2 size);

// Keyboard and mouse state for one frame. Keys are indexed by scan code (with 0x100 for the
// extended bit), so movement keys sit in the same place on every keyboard layout.
struct InputState {
    static constexpr uint32_t kKeyCount = 512;

    bool keyDown[kKeyCount] = {};
    float2 mouseDelta;  // raw mouse counts since the last frame
    float wheel = 0.0f;  // notches since the last frame
    bool looking = false;  // the mouse turns the camera: it is captured (Escape toggles it)
};

namespace ScanCode {
constexpr uint32_t Q = 0x10, W = 0x11, E = 0x12, A = 0x1E, S = 0x1F, D = 0x20;
constexpr uint32_t R = 0x13, F = 0x21, Space = 0x39;
constexpr uint32_t F1 = 0x3B, F2 = 0x3C, F3 = 0x3D, Tab = 0x0F;
constexpr uint32_t LeftShift = 0x2A, LeftControl = 0x1D;
constexpr uint32_t Up = 0x148, Down = 0x150, Left = 0x14B, Right = 0x14D;  // arrow keys (extended)
}  // namespace ScanCode

// WASD to move, Q/E down/up, Shift faster, Ctrl slower, mouse wheel changes the base speed.
struct FreeFlyController {
    float speed = 4.0f;  // meters per second
    float mouseSensitivity = 0.0025f;  // radians per mouse count

    void Update(Camera& camera, const InputState& input, float dt);
};
