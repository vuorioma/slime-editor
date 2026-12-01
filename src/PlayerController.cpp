#include "PlayerController.h"

#include <algorithm>
#include <cmath>

namespace {

constexpr float kEyesBelowTop = 0.2f;
constexpr float kFloorMargin = 0.05f;  // a floor this far below the capsule's bottom is underfoot
constexpr float kMouseSensitivity = 0.002f;  // radians per mouse count
constexpr float kMaxPitch = 1.5f;

// Source movement, with the values of Player.cs.
constexpr float kSourceJumpSpeed = 6.0f;
constexpr float kSourceWalkSpeed = 7.0f;
constexpr float kSourceSprintSpeed = 8.5f;
constexpr float kSourceGroundAccel = 14.0f;
constexpr float kSourceGroundDecel = 10.0f;
constexpr float kSourceGroundFriction = 6.0f;
constexpr float kSourceAirCap = 0.85f;
constexpr float kSourceAirAccel = 800.0f;
constexpr float kSourceAirMoveSpeed = 2222500.0f;

// Third person walking, with the values of Player.cs.
constexpr float kWalkSpeed = 5.0f;
constexpr float kWalkAccel = 50.0f;
constexpr float kWalkDecel = 60.0f;
constexpr float kAirControl = 0.3f;
constexpr float kWalkJumpSpeed = 4.5f;
constexpr float kThirdPersonDistance = 3.5f;
constexpr float kAvatarTurnRate = 12.0f;  // the avatar turns toward its walking direction at this rate

// +1 while the positive key is held, -1 for the negative one, 0 for neither or both.
float Axis(const Frame& frame, uint32_t positive, uint32_t negative) {
    return (frame.KeyDown(positive) ? 1.0f : 0.0f) - (frame.KeyDown(negative) ? 1.0f : 0.0f);
}

// The ground plane part of a vector: x and z.
float Dot2(float3 a, float3 b) { return a.x * b.x + a.z * b.z; }
float Length2(float3 v) { return std::sqrt(Dot2(v, v)); }

// Moves the ground part of from toward to by at most step, without passing it.
float3 MoveToward(float3 from, float3 to, float step) {
    float3 delta = {to.x - from.x, 0, to.z - from.z};
    float distance = Length2(delta);
    if (distance <= step) return {to.x, 0, to.z};
    return {from.x + delta.x / distance * step, 0, from.z + delta.z / distance * step};
}

// Turns from one yaw toward another the short way, by the fraction t.
float LerpAngle(float from, float to, float t) { return from + std::remainder(to - from, 2 * kPi) * t; }

void SourceGround(float3& velocity, float3 wish, float speed, float dt) {
    float addSpeed = speed - Dot2(velocity, wish);
    if (addSpeed > 0) {
        float accel = std::min(kSourceGroundAccel * dt * speed, addSpeed);
        velocity.x += accel * wish.x;
        velocity.z += accel * wish.z;
    }
    float length = Length2(velocity);
    float drop = std::max(length, kSourceGroundDecel) * kSourceGroundFriction * dt;
    float scale = length > 0 ? std::max(length - drop, 0.0f) / length : 0.0f;
    velocity.x *= scale;
    velocity.z *= scale;
}

// The speed along the wish direction is capped, not the total, so turning while strafing keeps adding speed.
void SourceAir(float3& velocity, float3 wish, float dt) {
    float wishSpeed = std::min(kSourceAirMoveSpeed * Length2(wish), kSourceAirCap);
    float addSpeed = wishSpeed - Dot2(velocity, wish);
    if (addSpeed > 0) {
        float accel = std::min(kSourceAirAccel * kSourceAirMoveSpeed * dt, addSpeed);
        velocity.x += accel * wish.x;
        velocity.z += accel * wish.z;
    }
}

// Source movement: friction and acceleration on the floor, strafing in the air. Holding Space hops again on every
// landing, and sprinting is faster on the ground.
void SourceMove(float3& velocity, float3 wish, bool onFloor, bool jump, bool sprint, float dt) {
    if (!onFloor) {
        SourceAir(velocity, wish, dt);
        return;
    }
    if (jump) velocity.y = kSourceJumpSpeed;
    SourceGround(velocity, wish, sprint ? kSourceSprintSpeed : kSourceWalkSpeed, dt);
}

void WalkMove(float3& velocity, float3 wish, bool onFloor, bool jump, float dt) {
    if (onFloor && jump) velocity.y = kWalkJumpSpeed;
    float3 target = wish * kWalkSpeed;
    bool speedingUp = Length2(wish) > 0 && Dot2(velocity, target) >= 0;
    float rate = (speedingUp ? kWalkAccel : kWalkDecel) * (onFloor ? 1.0f : kAirControl);
    float3 ground = MoveToward(velocity, target, rate * dt);
    velocity.x = ground.x;
    velocity.z = ground.z;
}

}  // namespace

const char* ModeName(PlayerMode mode) {
    switch (mode) {
        case PlayerMode::Source: return "Source";
        case PlayerMode::ThirdPerson: return "Third person";
        case PlayerMode::FreeFly: return "Free fly";
    }
    return "";
}

Object PlayerAvatar(Scene& scene, float radius, float height) {
    uint32_t material = scene.AddMaterial({.name = "Avatar", .baseColor = {0.9f, 0.45f, 0.15f}, .roughness = 0.5f});
    Object avatar("Avatar", Primitives::Capsule(radius, height), {material});
    avatar.dynamic = true;
    return avatar;
}

PlayerController::PlayerController(uint32_t avatarObject, const Collider& capsule, PlayerMode mode)
    : avatarObject(avatarObject), m_capsule(capsule), m_mode(mode) {}

void PlayerController::Update(Frame& frame) {
    Camera& camera = frame.camera;
    float eyes = m_capsule.size.y * 0.5f - kEyesBelowTop;  // above the body's center
    if (frame.sceneStarted) {
        // A scripted run's camera is the command line's.
        if (frame.scripted) m_mode = PlayerMode::FreeFly;
        m_spawn = camera.position - float3{0, eyes, 0};
        m_body = frame.AddCharacter(m_capsule, m_spawn);
        m_bodyYaw = camera.yaw;
    }

    // The mode keys and the look, and the body's velocity for the next physics step.
    if (frame.KeyPressed(ScanCode::F1)) SetMode(frame, PlayerMode::Source);
    if (frame.KeyPressed(ScanCode::F2)) SetMode(frame, PlayerMode::ThirdPerson);
    if (frame.KeyPressed(ScanCode::F3)) SetMode(frame, PlayerMode::FreeFly);
    if (m_mode == PlayerMode::FreeFly) {
        m_flyer.Update(camera, frame.input, frame.dt);
    } else {
        // The mouse always looks around here, as the mouse is captured in Player.cs.
        camera.yaw -= frame.input.mouseDelta.x * kMouseSensitivity;
        camera.pitch = std::clamp(camera.pitch - frame.input.mouseDelta.y * kMouseSensitivity, -kMaxPitch, kMaxPitch);
        if (frame.BodyPosition(m_body).y < respawnHeight) frame.TeleportBody(m_body, m_spawn);

        // Walk along the flat directions the camera faces, so looking up does not make the player fly.
        float3 forward = {-std::sin(camera.yaw), 0, -std::cos(camera.yaw)};
        float3 right = {std::cos(camera.yaw), 0, -std::sin(camera.yaw)};
        float3 wish = forward * Axis(frame, ScanCode::W, ScanCode::S) + right * Axis(frame, ScanCode::D, ScanCode::A);
        wish.y = 0;
        if (Length2(wish) > 0) wish = wish * (1.0f / Length2(wish));

        bool onFloor = IsOnFloor(frame);
        bool jump = frame.KeyDown(ScanCode::Space);
        float3 velocity = frame.BodyVelocity(m_body);
        if (m_mode == PlayerMode::Source) {
            SourceMove(velocity, wish, onFloor, jump, frame.KeyDown(ScanCode::LeftShift), frame.dt);
        } else {
            WalkMove(velocity, wish, onFloor, jump, frame.dt);
            if (Length2(velocity) > 0.5f)
                m_bodyYaw = LerpAngle(m_bodyYaw, std::atan2(-velocity.x, -velocity.z), 1 - std::exp(-kAvatarTurnRate * frame.dt));
        }
        frame.SetBodyVelocity(m_body, velocity);
    }

    // The camera and the avatar where the physics step before update left the body.
    float3 body = frame.BodyPosition(m_body);
    float3 eyePosition = body + float3{0, eyes, 0};
    if (m_mode == PlayerMode::ThirdPerson) {
        // Behind the eyes, pulled in to just short of anything solid in between.
        float3 back = -camera.Forward();
        std::optional<float> hit = frame.Raycast(eyePosition, back, kThirdPersonDistance, m_body);
        camera.position = eyePosition + back * (hit ? std::max(*hit - 0.2f, 0.0f) : kThirdPersonDistance);
    } else if (m_mode == PlayerMode::Source) {
        camera.position = eyePosition;
    }
    if (avatarObject != kNoAvatar) {
        Object& avatar = frame.scene.objects[avatarObject];
        avatar.local = Transform{body, AxisAngle({0, 1, 0}, m_bodyYaw), 1.0f};
        avatar.visible = m_mode == PlayerMode::ThirdPerson;
    }
}

void PlayerController::SetMode(Frame& frame, PlayerMode mode) {
    if (mode != PlayerMode::FreeFly && m_mode == PlayerMode::FreeFly) {
        // Back to the body: it starts where the camera is, and the camera keeps its look.
        frame.TeleportBody(m_body, frame.camera.position - float3{0, m_capsule.size.y * 0.5f - kEyesBelowTop, 0});
        m_bodyYaw = frame.camera.yaw;
    }
    m_mode = mode;
}

bool PlayerController::IsOnFloor(const Frame& frame) const {
    float reach = m_capsule.size.y * 0.5f + kFloorMargin;
    return frame.Raycast(frame.BodyPosition(m_body), {0, -1, 0}, reach, m_body).has_value();
}
