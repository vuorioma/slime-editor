#pragma once

// The player a program walks around its scenes with: an Object to draw, a capsule to collide as, and a controller
// that the update function runs first thing every frame:
//
//     uint32_t avatar = scene.Add(PlayerAvatar(scene));
//     PlayerController player(avatar, Collider::Capsule(0.3f, 1.8f));
//     return RunApp(argc, argv, scene, settings, [&](Frame& frame) { player.Update(frame); ... });

#include "Engine.h"

enum class PlayerMode { Source, ThirdPerson, FreeFly };

const char* ModeName(PlayerMode mode);

// What the player looks like in third person: an orange capsule radius wide and height tall, centered on its origin,
// dynamic. Its material is added to scene.
Object PlayerAvatar(Scene& scene, float radius = 0.3f, float height = 1.8f);

// The player's body is a capsule of its own (Frame::AddCharacter) that the scene's colliders hold up, with the eyes
// 0.2 m below its top; the avatar Object only shows where it is. F1 is Source movement, first person and the default;
// F2 is third person, walking with the avatar drawn where the body is (it is hidden otherwise); F3 is free fly, where
// the camera flies on its own and the body stays where it was. In each scene the body starts where the camera is,
// and falling below respawnHeight puts it back there. A scripted run (Frame::scripted) flies and takes no input.
// Source movement and the third person walk are ported from Player.cs.
class PlayerController {
public:
    static constexpr uint32_t kNoAvatar = UINT32_MAX;

    // avatarObject is a dynamic Object of the scene, or kNoAvatar; capsule is the body's, upright.
    PlayerController(uint32_t avatarObject, const Collider& capsule, PlayerMode mode = PlayerMode::Source);

    // Every frame, before the update function moves the camera itself, if it does: the mode keys, the look, the
    // body's velocity for the next physics step, then the camera and the avatar where the body is now. On a scene's
    // first frame (Frame::sceneStarted) it makes the body, where the camera is.
    void Update(Frame& frame);

    PlayerMode Mode() const { return m_mode; }

    // The avatar of the running scene: a program whose scenes have it at different indices sets it before Update.
    uint32_t avatarObject;
    // Falling below this height puts the body back where it started: below the scene's lowest floor.
    float respawnHeight = -20.0f;

private:
    void SetMode(Frame& frame, PlayerMode mode);
    bool IsOnFloor(const Frame& frame) const;

    Collider m_capsule;
    PlayerMode m_mode;
    uint32_t m_body = 0;  // in the running scene
    float3 m_spawn;
    float m_bodyYaw = 0;
    FreeFlyController m_flyer;
};
