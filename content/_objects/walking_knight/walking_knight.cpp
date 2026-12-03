#include "objects/Objects.h"

#include <string>

namespace Objects {

namespace {

// The rig's character stands 2.15 m tall to the knight's 1.85: scaled by this, its joints are about the knight's
// (fit to its hips, spine, head, shoulders and legs).
constexpr float kRigScale = 0.8175f;

}  // namespace

Object WalkingKnight(Scene& scene) {
    Object knight("Knight", LoadShape("walking_knight"), Knight(scene).materials);
    auto bind = [&](const std::string& field, const std::string& joint) { knight.Bind(field, "mixamorig:" + joint); };
    bind("hips", "Hips");
    bind("spine2", "Spine2");
    bind("head", "Head");
    for (const char* side : {"Left", "Right"}) {
        std::string field = side[0] == 'L' ? "left" : "right";
        for (const char* joint : {"Arm", "ForeArm", "Hand", "UpLeg", "Leg", "Foot"}) bind(field + joint, std::string(side) + joint);
    }
    knight.dynamic = true;
    return knight;
}

RigAsset WalkingKnightRig() {
    RigAsset asset = LoadRigGltf(ContentPath("content/objects/walking_knight/Armature.glb"));
    asset.Scale(kRigScale);
    return asset;
}

Sound WalkingKnightStep(uint32_t variant) {
    return {.file = "walking_knight/step_" + std::to_string(variant % kWalkingKnightSteps + 1) + ".ogg", .volume = 0.5f,
            .reference = 2, .range = 30};
}

}  // namespace Objects
