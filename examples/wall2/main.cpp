// The curtain wall of the wall example (Wall.cpp, copied from it), with a column of knights standing on its walkway,
// each playing a clip of the walking knight's rig picked at random, and another when that one ends. F1 to F3 choose
// how to move; Escape frees the mouse.

#include "Engine.h"
#include "Wall.h"
#include "objects/Objects.h"

#include <cstdio>
#include <exception>
#include <random>
#include <vector>

namespace {

// The column: kFiles abreast, kRanks deep, its head at kHead.
constexpr int kFiles = 2;
constexpr int kRanks = 16;
constexpr float kFileSpacing = 1.2f;
constexpr float kRankSpacing = 1.6f;
constexpr float kHead = -40;
// The rig's ankles are lower than the knight's: lifted this much, the sabatons stand on the floor.
constexpr float kLift = 0.025f;

}  // namespace

int main(int argc, char** argv) {
    // The walking knight's skeleton and its clips.
    RigAsset asset;
    try {
        asset = Objects::WalkingKnightRig();
    } catch (const std::exception& error) {
        fprintf(stderr, "%s\n", error.what());
        return 1;
    }

    Scene scene = BuildWall();

    // The clips a knight picks from: all but the run, which would run on the spot.
    std::vector<uint32_t> clips;
    for (uint32_t i = 0; i < asset.clips.size(); ++i)
        if (asset.clips[i].name != "move") clips.push_back(i);
    std::mt19937 rng(7);
    auto pick = [&] { return clips[std::uniform_int_distribution<size_t>(0, clips.size() - 1)(rng)]; };

    // The column stands facing east (+X; the knight faces +Z).
    Object knight = Objects::WalkingKnight(scene);
    knight.rig = Rig{&asset, clips[0]};
    struct Performer {
        uint32_t object;
        float start;  // when its clip started, in seconds
    };
    std::vector<Performer> column;
    for (int rank = 0; rank < kRanks; ++rank) {
        for (int file = 0; file < kFiles; ++file) {
            float z = (file - (kFiles - 1) * 0.5f) * kFileSpacing;
            uint32_t object = scene.Add(knight.At({kHead - rank * kRankSpacing, kWalkwayHeight + kLift, z}, 90));
            scene.objects[object].rig->clip = pick();
            column.push_back({object, 0});
        }
    }

    PlayerController player(scene.Add(PlayerAvatar(scene)), Collider::Capsule(0.3f, 1.8f));
    auto update = [&](Frame& frame) {
        player.Update(frame);
        for (Performer& performer : column) {
            Rig& rig = *frame.scene.objects[performer.object].rig;
            if (frame.time - performer.start >= asset.clips[rig.clip].duration) {
                rig.clip = pick();
                performer.start = frame.time;
            }
            rig.time = frame.time - performer.start;
        }
    };
    return RunApp(argc, argv, scene, {.title = "Wall 2"}, update);
}
