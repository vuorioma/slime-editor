// A castle courtyard in the sun, built in Courtyard.cpp, with ten knights running round the fountain.
// F1 to F3 choose how to move; Escape frees the mouse.

#include "Courtyard.h"
#include "Engine.h"
#include "objects/Objects.h"

#include <cmath>
#include <cstdio>
#include <exception>

namespace {

// The run round the fountain: on the plaza, between the basin and the hedges, at about the clip's pace.
constexpr float kWalkRadius = 4.3f;
constexpr float kWalkSpeed = 4.5f;  // m/s
// The rig's ankles are lower than the knight's: lifted this much, the sabatons stand on the floor.
constexpr float kLift = 0.025f;

// A knight angle radians round the fountain, facing along the walk (counter-clockwise from above).
void PlaceOnWalk(Object& knight, float angle) {
    knight.local.position = {kWalkRadius * std::cos(angle), kLift, kWalkRadius * std::sin(angle)};
    knight.local.rotation = AxisAngle({0, 1, 0}, -angle);
}

}  // namespace

int main(int argc, char** argv) {
    // The walking knight's skeleton and its run.
    RigAsset asset;
    try {
        asset = Objects::WalkingKnightRig();
    } catch (const std::exception& error) {
        fprintf(stderr, "%s\n", error.what());
        return 1;
    }

    Scene scene = BuildCourtyard();
    // An invisible floor under the whole courtyard: an Object with a collider and no shape.
    Object ground;
    ground.name = "Ground";
    ground.colliders = {Collider::Box({200, 1, 200}, {0, -0.5f, 0})};
    scene.Add(ground);

    // Knights spaced evenly round the walk, out of step with each other.
    constexpr int kKnights = 10;
    Object knight = Objects::WalkingKnight(scene);
    uint32_t run = *asset.FindClip("move");
    knight.rig = Rig{&asset, run};
    constexpr float kPi = 3.14159265f;
    float duration = asset.clips[run].duration;
    float starts[kKnights];
    float offsets[kKnights];  // seconds into the clip
    uint32_t knights[kKnights];
    for (int i = 0; i < kKnights; ++i) {
        starts[i] = 2 * kPi * i / kKnights;
        offsets[i] = std::fmod(0.4f * i, duration);
        knights[i] = scene.Add(knight);
        PlaceOnWalk(scene.objects[knights[i]], starts[i]);
    }

    PlayerController player(scene.Add(PlayerAvatar(scene)), Collider::Capsule(0.3f, 1.8f));
    auto update = [&](Frame& frame) {
        player.Update(frame);
        for (int i = 0; i < kKnights; ++i) {
            Object& walker = frame.scene.objects[knights[i]];
            walker.rig->time = std::fmod(frame.time + offsets[i], duration);
            PlaceOnWalk(walker, starts[i] + frame.time * kWalkSpeed / kWalkRadius);
        }
    };
    return RunApp(argc, argv, scene, {.title = "Courtyard"}, update);
}
