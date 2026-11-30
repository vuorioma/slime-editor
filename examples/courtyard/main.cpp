// A castle courtyard in the sun, built in Courtyard.cpp, with ten knights walking round the fountain.
// F1 to F3 choose how to move; Escape frees the mouse.

#include "Courtyard.h"
#include "Engine.h"
#include "objects/Objects.h"

#include <cmath>
#include <cstdio>
#include <exception>
#include <string>

namespace {

// The walk round the fountain: on the plaza, between the basin and the hedges, at about the clip's pace.
constexpr float kWalkRadius = 4.3f;
constexpr float kWalkSpeed = 1.3f;  // m/s
// The rig's ankles are lower than the knight's: lifted this much, the sabatons stand on the floor.
constexpr float kLift = 0.025f;

// The knight of the object library rigged (shapes/walking_knight.slang), each Bone of its Params bound to the Mixamo
// joint it follows, with the library knight's materials.
Object WalkingKnight(std::vector<uint32_t> materials) {
    Object knight("Knight", Shape::Load(ENGINE_ROOT_DIR "/examples/courtyard/shapes/walking_knight.slang"), std::move(materials));
    auto bind = [&](const std::string& field, const std::string& joint) { knight.Bind(field, "mixamorig:" + joint); };
    bind("hips", "Hips");
    bind("spine2", "Spine2");
    bind("head", "Head");
    for (const char* side : {"Left", "Right"}) {
        std::string field = side[0] == 'L' ? "left" : "right";
        for (const char* joint : {"Arm", "ForeArm", "Hand", "UpLeg", "Leg", "Foot"}) bind(field + joint, std::string(side) + joint);
    }
    return knight;
}

// A knight angle radians round the fountain, facing along the walk (counter-clockwise from above).
void PlaceOnWalk(Object& knight, float angle) {
    knight.local.position = {kWalkRadius * std::cos(angle), kLift, kWalkRadius * std::sin(angle)};
    knight.local.rotation = AxisAngle({0, 1, 0}, -angle);
}

}  // namespace

int main(int argc, char** argv) {
    // The walk clip and its skeleton, from the rig example.
    RigAsset asset;
    try {
        asset = LoadRigGltf(ENGINE_ROOT_DIR "/examples/rig/Armature.glb");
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
    Object knight = WalkingKnight(Objects::Knight(scene).materials);
    knight.movable = true;
    knight.rig = Rig{&asset, /*clip*/ 0};
    constexpr float kPi = 3.14159265f;
    float duration = asset.clips[0].duration;
    float starts[kKnights];
    float offsets[kKnights];  // seconds into the clip
    uint32_t knights[kKnights];
    for (int i = 0; i < kKnights; ++i) {
        starts[i] = 2 * kPi * i / kKnights;
        offsets[i] = std::fmod(0.4f * i, duration);
        knights[i] = scene.Add(knight);
        PlaceOnWalk(scene.objects[knights[i]], starts[i]);
    }

    auto update = [&](Frame& frame) {
        for (int i = 0; i < kKnights; ++i) {
            Object& walker = frame.scene.objects[knights[i]];
            walker.rig->time = std::fmod(frame.time + offsets[i], duration);
            PlaceOnWalk(walker, starts[i] + frame.time * kWalkSpeed / kWalkRadius);
        }
    };
    return RunApp(argc, argv, scene, {.title = "Courtyard"}, update);
}
