// A curtain wall in the sun, built in Wall.cpp, with a column of knights running east along its walkway, through the
// towers' passages, into the blind chamber at the east end and out of the one at the west end again. Made to load the
// engine: change the column's size below. The torches crackle, and the knights' steps sound at their feet. F1 to F3
// choose how to move; Escape frees the mouse.

#include "Engine.h"
#include "Wall.h"
#include "objects/Objects.h"

#include <cmath>
#include <cstdio>
#include <exception>
#include <vector>

namespace {

// The column: kFiles abreast, kRanks deep, its head starting at kHead and running at about the clip's pace.
constexpr int kFiles = 2;
constexpr int kRanks = 16;
constexpr float kFileSpacing = 1.2f;
constexpr float kRankSpacing = 1.6f;
constexpr float kHead = -40;
constexpr float kMarchSpeed = 4.5f;  // m/s
// The rig's ankles are lower than the knight's: lifted this much, the sabatons stand on the floor.
constexpr float kLift = 0.025f;

// x moved into the walkway's run, from its east end back to its west end.
float OnWalkway(float x) {
    float span = 2 * kWalkwayEnd;
    float t = std::fmod(x + kWalkwayEnd, span);
    return (t < 0 ? t + span : t) - kWalkwayEnd;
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

    Scene scene = BuildWall();

    // The column marches in step, facing east (+X; the knight faces +Z).
    Object knight = Objects::WalkingKnight(scene);
    uint32_t run = *asset.FindClip("move");
    knight.rig = Rig{&asset, run};
    float duration = asset.clips[run].duration;
    // Where in the run each foot lands, for its step sound.
    std::vector<Footfall> footfalls;
    for (const char* foot : {"mixamorig:LeftFoot", "mixamorig:RightFoot"})
        for (const Footfall& footfall : Footfalls(asset, run, *asset.skeleton.Find(foot))) footfalls.push_back(footfall);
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

    float previousTime = 0;
    uint32_t steps = 0;
    PlayerController player(scene.Add(PlayerAvatar(scene)), Collider::Capsule(0.3f, 1.8f));
    auto update = [&](Frame& frame) {
        player.Update(frame);
        float time = std::fmod(frame.time, duration);
        for (const Marcher& marcher : column) {
            Object& walker = frame.scene.objects[marcher.object];
            walker.rig->time = time;
            walker.local.position.x = OnWalkway(marcher.start + frame.time * kMarchSpeed);
        }
        // A step at each knight's foot as it lands (passed since the last frame, the run looping): each knight's its
        // own recording and pitch, so the column does not sound as one.
        for (const Footfall& footfall : footfalls) {
            bool landed = previousTime <= time ? previousTime < footfall.time && footfall.time <= time
                                               : previousTime < footfall.time || footfall.time <= time;
            if (!landed) continue;
            ++steps;
            for (uint32_t i = 0; i < column.size(); ++i) {
                uint32_t hash = (i + 1) * 2654435761u ^ steps * 40503u;
                Sound step = Objects::WalkingKnightStep(hash >> 8);
                step.offset = footfall.position;
                step.pitch = 0.9f + 0.2f * ((hash >> 16) & 255) / 255.0f;
                frame.audio.Play(step, column[i].object);
            }
        }
        previousTime = time;
    };
    return RunApp(argc, argv, scene, {.title = "Wall"}, update);
}
