#include "core/Camera.h"

#include <algorithm>

quat Camera::Orientation() const { return AxisAngle({0, 1, 0}, yaw) * AxisAngle({1, 0, 0}, pitch); }

float3 Camera::Forward() const { return Rotate(Orientation(), {0, 0, -1}); }
float3 Camera::Right() const { return Rotate(Orientation(), {1, 0, 0}); }
float3 Camera::Up() const { return Rotate(Orientation(), {0, 1, 0}); }

float4x4 Camera::View() const { return RotationMatrix(Conjugate(Orientation())) * Translation(-position); }

float4x4 Camera::Projection(float aspect) const {
    // A clip-space shift proportional to w moves the image by a constant amount in NDC, as the jitter does.
    return Translation({shift.x, shift.y, 0.0f}) * PerspectiveReverseZ(fovY, aspect, nearZ);
}

namespace {

float Halton(uint32_t index, uint32_t base) {
    float result = 0.0f, fraction = 1.0f;
    for (; index > 0; index /= base) {
        fraction /= (float)base;
        result += fraction * (float)(index % base);
    }
    return result;
}

}  // namespace

float2 JitterOffset(uint32_t frameIndex, uint32_t phaseCount) {
    uint32_t index = frameIndex % phaseCount + 1;  // Halton index 0 is (0, 0) for every base
    return {Halton(index, 2) - 0.5f, Halton(index, 3) - 0.5f};
}

float4x4 JitterProjection(const float4x4& projection, float2 jitterPixels, float2 size) {
    // A clip-space shift proportional to w moves the image by a constant amount in NDC.
    return Translation({2.0f * jitterPixels.x / size.x, -2.0f * jitterPixels.y / size.y, 0.0f}) * projection;
}

float2 ProjectToPixel(const float4x4& viewProjection, float3 world, float2 size) {
    float4 clip = viewProjection * float4{world.x, world.y, world.z, 1.0f};
    return {(clip.x / clip.w * 0.5f + 0.5f) * size.x, (0.5f - clip.y / clip.w * 0.5f) * size.y};
}

float2 MotionVector(const float4x4& previousViewProjection, const float4x4& viewProjection, float3 previousWorld, float3 world,
                    float2 size) {
    return ProjectToPixel(previousViewProjection, previousWorld, size) - ProjectToPixel(viewProjection, world, size);
}

void FreeFlyController::Update(Camera& camera, const InputState& input, float dt) {
    if (input.looking) {
        constexpr float kMaxPitch = Radians(89.0f);
        camera.yaw -= input.mouseDelta.x * mouseSensitivity;
        camera.pitch = std::clamp(camera.pitch - input.mouseDelta.y * mouseSensitivity, -kMaxPitch, kMaxPitch);
    }
    if (input.wheel != 0.0f) speed = std::clamp(speed * std::pow(1.2f, input.wheel), 0.1f, 500.0f);

    auto axis = [&](uint32_t positive, uint32_t negative) {
        return (input.keyDown[positive] ? 1.0f : 0.0f) - (input.keyDown[negative] ? 1.0f : 0.0f);
    };
    float3 move = camera.Forward() * axis(ScanCode::W, ScanCode::S) + camera.Right() * axis(ScanCode::D, ScanCode::A) +
                  float3{0, 1, 0} * axis(ScanCode::E, ScanCode::Q);
    if (Dot(move, move) == 0.0f) return;

    float scale = speed;
    if (input.keyDown[ScanCode::LeftShift]) scale *= 4.0f;
    if (input.keyDown[ScanCode::LeftControl]) scale *= 0.25f;
    camera.position += Normalize(move) * (scale * dt);
}
