#include "core/Rig.h"
#include "core/Scene.h"

#include <doctest/doctest.h>

#include <cmath>

namespace {

const RigAsset& Armature() {
    static const RigAsset asset = LoadRigGltf(ENGINE_ROOT_DIR "/Armature.glb");
    return asset;
}

bool Near(float3 a, float3 b, float tolerance) { return Length(a - b) <= tolerance; }

// A pose of joints joints at rest, but for one.
std::vector<Transform> PoseWith(size_t joints, size_t joint, Transform displacement) {
    std::vector<Transform> pose(joints);
    pose[joint] = displacement;
    return pose;
}

}  // namespace

TEST_CASE("the reference rig loads its skin and clip") {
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

TEST_CASE("the rest pose is the glTF nodes', in meters with Y up") {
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

TEST_CASE("a sampled pose is each joint's rigid displacement from rest") {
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

TEST_CASE("a bone part's distance and gradient follow a hand-computed rotation") {
    // A box 0.4 long on +X of the origin, on bone 1 of 2.
    Shape part = Sdf::BoneTransform(1, Sdf::Box(0.4f, 0.2f, 0.2f).Move(0.2f, 0, 0));
    // At rest, with or without a pose that reaches the bone.
    CHECK(part.Distance({0.9f, 0, 0}) == doctest::Approx(0.5f));
    CHECK(part.Distance({0.9f, 0, 0}, std::vector<Transform>(1)) == doctest::Approx(0.5f));

    // The bone turns 90 degrees about Z, which takes +X to +Y, and moves up 1: the box now runs from
    // (0, 1, 0) to (0, 1.4, 0), 0.1 thick around that line.
    std::vector<Transform> pose = PoseWith(2, 1, {{0, 1, 0}, AxisAngle({0, 0, 1}, Radians(90)), 1.0f});
    CHECK(part.Distance({0, 1.9f, 0}, pose) == doctest::Approx(0.5f));
    CHECK(part.Distance({0.6f, 1.2f, 0}, pose) == doctest::Approx(0.5f));
    CHECK(part.Distance({0, 1.2f, 0}, pose) == doctest::Approx(-0.1f));
    CHECK(part.Distance({0.9f, 0, 0}, pose) > 0.9f);  // no longer where it was at rest

    SdfGradient above = part.Gradient({0, 1.9f, 0}, pose);
    CHECK(above.distance == doctest::Approx(0.5f));
    CHECK(Near(above.gradient, {0, 1, 0}, 1e-5f));
    CHECK(Near(part.Gradient({0.6f, 1.2f, 0}, pose).gradient, {1, 0, 0}, 1e-5f));
    CHECK(part.Sample({0, 1.9f, 0}, pose).distance == doctest::Approx(0.5f));

    // The posed bounds are the rest bounds moved with the bone.
    Aabb bounds = part.Bounds(pose);
    CHECK(Near(bounds.min, {-0.1f, 1.0f, -0.1f}, 1e-5f));
    CHECK(Near(bounds.max, {0.1f, 1.4f, 0.1f}, 1e-5f));
    CHECK(Near(part.Bounds().max, {0.4f, 0.1f, 0.1f}, 1e-5f));
}

TEST_CASE("parts of two bones join smoothly and each keeps its own bone") {
    Shape a = Sdf::BoneTransform(0, Sdf::Sphere(0.2f));
    Shape b = Sdf::BoneTransform(1, Sdf::Sphere(0.2f).Move(1, 0, 0));
    Shape both = a.SmoothUnion(b, 0.05f);
    CHECK(both.Bones() == std::vector<uint32_t>{0, 1});
    CHECK(Sdf::Sphere(1).Bones().empty());

    std::vector<Transform> pose = PoseWith(2, 1, {{0, 2, 0}, {}, 1.0f});
    CHECK(both.Distance({0.5f, 0, 0}, pose) == doctest::Approx(0.3f));     // the first sphere, still at the origin
    CHECK(both.Distance({1, 2.5f, 0}, pose) == doctest::Approx(0.3f));     // the second, moved up 2
    Aabb bounds = both.Bounds(pose);
    CHECK(bounds.max.y >= 2.2f);
    CHECK(bounds.min.y <= -0.2f);
}

TEST_CASE("a clip's bounds hold the shape in every pose") {
    const RigAsset& asset = Armature();
    uint32_t hand = *asset.skeleton.Find("mixamorig:LeftHand");
    float3 at = asset.skeleton.RestWorld()[hand].position;
    Shape shape = Sdf::BoneTransform(hand, Sdf::Sphere(0.05f).Move(at));
    Aabb bounds = ClipBounds(shape, asset, 0);
    for (int i = 0; i <= 200; ++i) {
        std::vector<Transform> pose = SamplePose(asset, 0, asset.clips[0].duration * (float)i / 200.0f);
        Aabb posed = shape.Bounds(pose);
        CHECK(bounds.Contains(posed.min));
        CHECK(bounds.Contains(posed.max));
    }
}

TEST_CASE("a scene checks its rigged Objects") {
    const RigAsset& asset = Armature();
    Shape shape = Sdf::BoneTransform(3, Sdf::Sphere(0.1f));
    auto problems = [&](auto change) {
        Scene scene;
        Object object("Hero", shape, {scene.AddMaterial({})});
        object.movable = true;
        object.rig = Rig{&asset, 0};
        change(object);
        scene.Add(object);
        return scene.Validate();
    };
    CHECK(problems([](Object&) {}).empty());
    CHECK(problems([](Object& o) { o.movable = false; }).size() == 1);
    CHECK(problems([](Object& o) { o.rig.reset(); }).size() == 1);
    CHECK(problems([](Object& o) { o.rig->clip = 1; }).size() == 1);
    CHECK(problems([](Object& o) { o.rig->asset = nullptr; }).size() == 1);
    CHECK(problems([&](Object& o) { o.shape->shape = Sdf::BoneTransform(65, Sdf::Sphere(0.1f)); }).size() == 1);

    // A rigged Object's bounds are its clip's: they hold the moving shape, wherever the Object is.
    Scene scene;
    Object object("Hero", shape, {scene.AddMaterial({})});
    object.movable = true;
    object.rig = Rig{&asset, 0};
    uint32_t index = scene.Add(object.At({10, 0, 0}));
    const Object& added = scene.objects[index];
    REQUIRE(added.rig->clipBounds.size() == 1);
    Aabb world = scene.WorldBounds(added, added.local);
    Aabb posed = shape.Bounds(SamplePose(asset, 0, 0.4f));
    CHECK(world.Contains(posed.min + float3{10, 0, 0}));
    CHECK(world.Contains(posed.max + float3{10, 0, 0}));
}

TEST_CASE("loading a missing rig fails") { CHECK_THROWS(LoadRigGltf(ENGINE_ROOT_DIR "/no-such-rig.glb")); }
