#include "core/Rig.h"
#include "core/Scene.h"
#include "core/Primitives.h"
#include "objects/Objects.h"

#include <doctest/doctest.h>

#include <cmath>

namespace {

const RigAsset& Armature() {
    static const RigAsset asset = LoadRigGltf(ENGINE_ROOT_DIR "/examples/rig/Armature.glb");
    return asset;
}

bool Near(float3 a, float3 b, float tolerance) { return Length(a - b) <= tolerance; }

}  // namespace

// Skipped: examples/rig/Armature.glb was removed with the rig example. Fix with the animation update.
TEST_CASE("the reference rig loads its skin and clip" * doctest::skip()) {
    const RigAsset& asset = Armature();
    const Skeleton& skeleton = asset.skeleton;
    REQUIRE(skeleton.joints.size() == 65);
    CHECK(skeleton.joints[0].name == "mixamorig:Hips");
    CHECK(skeleton.joints[0].parent == -1);
    for (size_t i = 1; i < skeleton.joints.size(); ++i) {
        CHECK(skeleton.joints[i].parent >= 0);
        CHECK(skeleton.joints[i].parent < (int32_t)i);
    }
    CHECK(skeleton.Find("mixamorig:Head").has_value());
    CHECK(skeleton.joints[*skeleton.Find("mixamorig:LeftLeg")].parent == (int32_t)*skeleton.Find("mixamorig:LeftUpLeg"));
    CHECK_FALSE(skeleton.Find("no such joint").has_value());

    // One clip of 195 channels: a translation, a rotation and a (unit) scale per joint.
    REQUIRE(asset.clips.size() == 1);
    const Clip& clip = asset.clips[0];
    CHECK(clip.name == "mixamo.com");
    REQUIRE(clip.tracks.size() == 65);
    for (const JointTrack& track : clip.tracks) {
        CHECK(!track.translations.empty());
        CHECK(!track.rotations.empty());
    }
    // 62 keys at 60 per second, starting at 0.
    CHECK(clip.duration == doctest::Approx(61.0f / 60.0f).epsilon(1e-3));
    CHECK(clip.tracks[0].rotations.front().time == doctest::Approx(0.0f));
}

TEST_CASE("the walking knight's rig has its clips and is scaled to the knight") {
    RigAsset asset = Objects::WalkingKnightRig();
    for (const char* name : {"idle", "unarmed_idle", "move", "light_attack", "heavy_attack", "ranged_attack", "catalyst_attack", "unarmed_attack"})
        CHECK(asset.FindClip(name).has_value());
    CHECK_FALSE(asset.FindClip("no such clip").has_value());

    // The file's head is 1.93 m up; scaled, it is about the knight's neck.
    std::vector<Transform> rest = asset.skeleton.RestWorld();
    float3 head = rest[*asset.skeleton.Find("mixamorig:Head")].position;
    CHECK(head.y == doctest::Approx(1.574f).epsilon(0.01));
    // A scaled clip still starts from the scaled rest pose: its hips are near the floor's height above it.
    std::vector<Transform> pose = SamplePose(asset, *asset.FindClip("idle"), 0);
    uint32_t hips = *asset.skeleton.Find("mixamorig:Hips");
    CHECK(Near(pose[hips].Apply(rest[hips].position), rest[hips].position, 0.2f));
}

// Skipped: examples/rig/Armature.glb was removed with the rig example. Fix with the animation update.
TEST_CASE("the rest pose is the glTF nodes', in meters with Y up" * doctest::skip()) {
    const Skeleton& skeleton = Armature().skeleton;
    std::vector<Transform> rest = skeleton.RestWorld();
    // The Armature node above the joints scales centimeters to meters and turns Z up to Y up: the hips' node
    // translation of (0, 0, -99.79) is 0.998 m above the ground.
    CHECK(Near(rest[0].position, {0, 0.99792f, 0}, 1e-3f));
    for (const Transform& joint : rest) CHECK(joint.scale == doctest::Approx(1.0f));
    // The left leg's node is 40.6 cm along its parent's Y, whatever the rotations.
    uint32_t leg = *skeleton.Find("mixamorig:LeftLeg"), upLeg = *skeleton.Find("mixamorig:LeftUpLeg");
    CHECK(Length(rest[leg].position - rest[upLeg].position) == doctest::Approx(0.40599f).epsilon(1e-3));
    // A T pose: the head above the hips, the hands out to the sides at shoulder height, left on +X.
    float3 head = rest[*skeleton.Find("mixamorig:Head")].position;
    float3 left = rest[*skeleton.Find("mixamorig:LeftHand")].position, right = rest[*skeleton.Find("mixamorig:RightHand")].position;
    CHECK(head.y > 1.4f);
    CHECK(std::fabs(head.x) < 0.01f);
    CHECK(left.x > 0.5f);
    CHECK(right.x < -0.5f);
    CHECK(std::fabs(left.y - right.y) < 0.02f);
    // The inverse bind matrix is kept as it is in the file: the hips' scales meters to the rig's centimeters.
    CHECK(skeleton.joints[0].inverseBind.m[0][0] == doctest::Approx(100.0f));
}

// Skipped: examples/rig/Armature.glb was removed with the rig example. Fix with the animation update.
TEST_CASE("a sampled pose is each joint's rigid displacement from rest" * doctest::skip()) {
    const RigAsset& asset = Armature();
    const Clip& clip = asset.clips[0];
    std::vector<Transform> rest = asset.skeleton.RestWorld();
    bool moved = false;
    for (float time : {0.0f, 0.3f, clip.duration}) {
        std::vector<Transform> pose = SamplePose(asset, 0, time);
        REQUIRE(pose.size() == 65);
        for (size_t i = 0; i < pose.size(); ++i) {
            CHECK(pose[i].scale == doctest::Approx(1.0f));
            // Bones keep their length: a joint and its parent stay as far apart as at rest.
            int32_t parent = asset.skeleton.joints[i].parent;
            if (parent < 0) continue;
            float3 joint = pose[i].Apply(rest[i].position), above = pose[parent].Apply(rest[parent].position);
            CHECK(Length(joint - above) == doctest::Approx(Length(rest[i].position - rest[parent].position)).epsilon(1e-3));
            moved = moved || Length(joint - rest[i].position) > 0.05f;
        }
    }
    CHECK(moved);
    // Sampling clamps to the clip, and interpolates between its keys.
    CHECK(Near(SamplePose(asset, 0, -1)[5].position, SamplePose(asset, 0, 0)[5].position, 1e-6f));
    CHECK(Near(SamplePose(asset, 0, 99)[5].position, SamplePose(asset, 0, clip.duration)[5].position, 1e-6f));
    uint32_t hand = *asset.skeleton.Find("mixamorig:LeftHand");
    float3 a = SamplePose(asset, 0, 0.5f).at(hand).position, b = SamplePose(asset, 0, 0.5f + 1.0f / 60.0f).at(hand).position;
    float3 between = SamplePose(asset, 0, 0.5f + 0.5f / 60.0f).at(hand).position;
    CHECK(Near(between, (a + b) * 0.5f, 1e-3f));
}

// Skipped: examples/rig/Armature.glb was removed with the rig example. Fix with the animation update.
TEST_CASE("a scene checks its rigged Objects" * doctest::skip()) {
    const RigAsset& asset = Armature();
    auto problems = [&](auto change) {
        Scene scene;
        Object object("Hero", Primitives::Sphere(0.1f), {scene.AddMaterial({})});
        object.Bind("hips", "mixamorig:Hips");
        object.dynamic = true;
        object.rig = Rig{&asset, 0};
        change(object);
        scene.Add(object);
        return scene.Validate();
    };
    CHECK(problems([](Object&) {}).empty());
    CHECK(problems([](Object& o) { o.dynamic = false; }).size() == 1);
    CHECK(problems([](Object& o) { o.rig.reset(); }).size() == 1);  // it binds a bone
    CHECK(problems([](Object& o) { o.rig->clip = 1; }).size() == 1);
    CHECK(problems([](Object& o) { o.rig->asset = nullptr; }).size() == 1);
}

TEST_CASE("the walking knight's run lands each foot once a stride, the feet in turn, on the floor") {
    RigAsset asset = Objects::WalkingKnightRig();
    uint32_t run = *asset.FindClip("move");
    std::vector<Footfall> left = Footfalls(asset, run, *asset.skeleton.Find("mixamorig:LeftFoot"));
    std::vector<Footfall> right = Footfalls(asset, run, *asset.skeleton.Find("mixamorig:RightFoot"));
    REQUIRE(left.size() == 1);
    REQUIRE(right.size() == 1);
    // Half a stride apart, give or take.
    float duration = asset.clips[run].duration;
    float apart = std::fabs(left[0].time - right[0].time) / duration;
    CHECK(apart == doctest::Approx(0.5f).epsilon(0.15));
    // The ankles are low, and on their own sides of the body (the knight faces +Z, so its left is +X).
    CHECK(left[0].position.y < 0.3f);
    CHECK(right[0].position.y < 0.3f);
    CHECK(left[0].position.x > right[0].position.x);
}
