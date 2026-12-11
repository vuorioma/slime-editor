#pragma once

// The shapes the tests load: the library's (content/shapes/<name>.slime), whose materials Scene::Add finds by their
// slots' names, and the tests' own (tests/shapes/<name>.slang), hand-written Slang with their materials given here.

#include "core/MaterialBuilders.h"
#include "core/Paths.h"
#include "core/Rig.h"
#include "core/Scene.h"

#include <string>

namespace Library {

inline Shape LibraryShape(const std::string& name) { return Shape::Load(ContentPath("content/shapes/" + name + ".slime")); }
inline Shape TestShape(const std::string& name) { return Shape::Load(ContentPath("tests/shapes/" + name + ".slang")); }

// Where the lamps' bulbs are, as their files say.
constexpr float kLampPostBulbHeight = 2.55f;
constexpr float kHangingLampBulbRadius = 0.1f;

// A red rounded box with a stone ball of the given radius melted into its top by blend, its origin on the floor.
inline Object Blob(Scene& scene, float radius = 0.6f, float blend = 0.2f) {
    uint32_t red = scene.AddMaterial(Plain("Blob red", {0.8f, 0.12f, 0.08f}, 0.35f));
    uint32_t stone = scene.AddMaterial(Plain("Blob stone", {0.55f, 0.53f, 0.5f}, 0.8f));
    return Object("Blob", {TestShape("blob"), {{"radius", radius}, {"blend", blend}}}, {red, stone});
}

// A small table, 1.2 x 0.7 m: a red top on dark metal legs. Origin on the floor under its middle.
inline Object Table(Scene& scene) {
    uint32_t top = scene.AddMaterial(Plain("Table top", {0.8f, 0.12f, 0.08f}, 0.35f));
    uint32_t legs = scene.AddMaterial(Plain("Table legs", {0.1f, 0.1f, 0.11f}, 0.5f, 1.0f));
    return Object("Table", TestShape("table"), {top, legs});
}

// The knight, rigged: its parts follow the bones of a Mixamo rig (WalkingKnightRig), a plain material in each of its
// nine slots.
inline Object WalkingKnight(Scene& scene) {
    std::vector<uint32_t> materials;
    for (int i = 0; i < 9; ++i) materials.push_back(scene.AddMaterial(Plain("Knight", {0.6f, 0.6f, 0.62f}, 0.4f)));
    Object knight("Knight", TestShape("walking_knight"), materials);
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

// The rig's character stands 2.15 m tall to the knight's 1.85: scaled, its joints are about the knight's.
inline RigAsset WalkingKnightRig() {
    RigAsset asset = LoadRigGltf(ContentPath("tests/shapes/Armature.glb"));
    asset.Scale(0.8175f);
    return asset;
}

}  // namespace Library
