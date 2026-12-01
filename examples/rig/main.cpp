// A rigged Object: a mannequin of SDF parts that follows the skeleton and the clip of a glTF file.
// The shape is shapes/mannequin.slang: each of its parts is authored where its bone is in the rest pose and follows
// that bone, and the parts of neighboring bones are joined by a smooth union, which hides the joints. Here its Bone
// fields are bound to the joints of the rig by name. See Rigs in README.md.

#include "Engine.h"

#include <cmath>
#include <cstdio>
#include <exception>
#include <string>

namespace {

// The mannequin, with each Bone of its Params bound to the Mixamo joint it follows. Slot 0 is the suit, slot 1 the skin.
Object Mannequin(std::vector<uint32_t> materials) {
    Object mannequin("Hero", Shape::Load(ContentPath("examples/rig/shapes/mannequin.slang")), std::move(materials));
    auto bind = [&](const std::string& field, const std::string& joint) { mannequin.Bind(field, "mixamorig:" + joint); };
    bind("hips", "Hips");
    bind("spine", "Spine");
    bind("spine1", "Spine1");
    bind("spine2", "Spine2");
    bind("neck", "Neck");
    bind("head", "Head");
    bind("headTop", "HeadTop_End");
    for (const char* side : {"Left", "Right"}) {
        std::string field = side[0] == 'L' ? "left" : "right";
        bind(field + "Shoulder", std::string(side) + "Shoulder");
        bind(field + "Arm", std::string(side) + "Arm");
        bind(field + "ForeArm", std::string(side) + "ForeArm");
        bind(field + "Hand", std::string(side) + "Hand");
        bind(field + "HandMiddle", std::string(side) + "HandMiddle1");
        bind(field + "UpLeg", std::string(side) + "UpLeg");
        bind(field + "Leg", std::string(side) + "Leg");
        bind(field + "Foot", std::string(side) + "Foot");
        bind(field + "ToeBase", std::string(side) + "ToeBase");
        bind(field + "ToeEnd", std::string(side) + "Toe_End");
    }
    return mannequin;
}

}  // namespace

int main(int argc, char** argv) {
    RigAsset asset;
    try {
        asset = LoadRigGltf(ContentPath("examples/rig/Armature.glb"));
    } catch (const std::exception& error) {
        fprintf(stderr, "%s\n", error.what());
        return 1;
    }

    Scene scene;
    uint32_t stone = scene.AddMaterial({.name = "Stone", .baseColor = {0.55f, 0.53f, 0.5f}, .roughness = 0.8f});
    uint32_t suit = scene.AddMaterial({.name = "Suit", .baseColor = {0.12f, 0.25f, 0.6f}, .roughness = 0.55f});
    uint32_t skin = scene.AddMaterial({.name = "Skin", .baseColor = {0.8f, 0.6f, 0.5f}, .roughness = 0.5f});

    Object floor("Floor", Primitives::Box({20, 1, 20}), {stone});
    floor.colliders = {Collider::Box({20, 1, 20})};
    scene.Add(floor.At({0, -0.5f, 0}));

    // Two Objects share the shape and the rig; each has its own place in the clip.
    Object hero = Mannequin({suit, skin});
    hero.dynamic = true;
    hero.rig = Rig{&asset, /*clip*/ 0};
    uint32_t first = scene.Add(hero.At({-0.8f, 0, 0}));
    uint32_t second = scene.Add(hero.At({0.8f, 0, 0}, -30));

    scene.AddCamera({0, 1.6f, 4}, {0, 1.0f, 0});

    // The game loop owns the clock: it advances each rig's time, and the engine samples the clip there.
    float duration = asset.clips[0].duration;
    PlayerController player(scene.Add(PlayerAvatar(scene)), Collider::Capsule(0.3f, 1.8f));
    auto update = [&](Frame& frame) {
        player.Update(frame);
        Rig& a = *frame.scene.objects[first].rig;
        Rig& b = *frame.scene.objects[second].rig;
        a.time = std::fmod(a.time + frame.dt, duration);
        b.time = std::fmod(b.time + 0.5f * frame.dt, duration);  // at half speed
    };

    return RunApp(argc, argv, scene, {.title = "Rig"}, update);
}
