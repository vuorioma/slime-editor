// A curtain wall in the sun, built in Wall.cpp, with a column of knights marching east along its walkway, through the
// towers' passages, into the blind chamber at the east end and out of the one at the west end again. Made to load the
// engine: change the column's size below. F1 to F3 choose how to move; Escape frees the mouse.

#include "Engine.h"
#include "Wall.h"
#include "objects/Objects.h"

#include <cmath>
#include <cstdio>
#include <exception>
#include <string>
#include <vector>

namespace {

// The column: kFiles abreast, kRanks deep, its head starting at kHead and marching at about the clip's pace.
constexpr int kFiles = 2;
constexpr int kRanks = 16;
constexpr float kFileSpacing = 1.2f;
constexpr float kRankSpacing = 1.6f;
constexpr float kHead = -40;
constexpr float kMarchSpeed = 1.3f;  // m/s
// The rig's ankles are lower than the knight's: lifted this much, the sabatons stand on the floor.
constexpr float kLift = 0.025f;

// The knight of the object library rigged (examples/courtyard/shapes/walking_knight.slang), each Bone of its Params
// bound to the Mixamo joint it follows, with the library knight's materials.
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

// x moved into the walkway's run, from its east end back to its west end.
float OnWalkway(float x) {
    float span = 2 * kWalkwayEnd;
    float t = std::fmod(x + kWalkwayEnd, span);
    return (t < 0 ? t + span : t) - kWalkwayEnd;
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

    Scene scene = BuildWall();

    // The column marches in step, facing east (+X; the knight faces +Z).
    Object knight = WalkingKnight(Objects::Knight(scene).materials);
    knight.movable = true;
    knight.rig = Rig{&asset, /*clip*/ 0};
    float duration = asset.clips[0].duration;
    struct Marcher {
        uint32_t object;
        float start;  // x at time 0
    };
    std::vector<Marcher> column;
    for (int rank = 0; rank < kRanks; ++rank) {
        for (int file = 0; file < kFiles; ++file) {
            float z = (file - (kFiles - 1) * 0.5f) * kFileSpacing;
            float start = kHead - rank * kRankSpacing;
            column.push_back({scene.Add(knight.At({start, kWalkwayHeight + kLift, z}, 90)), start});
        }
    }

    auto update = [&](Frame& frame) {
        float time = std::fmod(frame.time, duration);
        for (const Marcher& marcher : column) {
            Object& walker = frame.scene.objects[marcher.object];
            walker.rig->time = time;
            walker.local.position.x = OnWalkway(marcher.start + frame.time * kMarchSpeed);
        }
    };
    return RunApp(argc, argv, scene, {.title = "Wall"}, update);
}
