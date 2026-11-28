// A rigged Object: a mannequin of SDF parts that follows the skeleton and the clip of a glTF file.
// Each part is authored where its bone is in the rest pose and follows that bone (Sdf::BoneTransform); the parts
// of neighboring bones are joined by a smooth union, which hides the joints. See docs/rigged-objects.md.

#include "Engine.h"

#include <cmath>
#include <cstdio>
#include <exception>

namespace {

// Builds the parts of a rig's bones from where its joints are in the rest pose.
struct PartBuilder {
    const Skeleton& skeleton;
    std::vector<Transform> rest = skeleton.RestWorld();
    std::vector<Shape> parts = {};

    uint32_t Bone(const char* name) const { return *skeleton.Find(std::string("mixamorig:") + name); }
    float3 At(const char* name) const { return rest[Bone(name)].position; }

    // A capsule from one joint to another, following the first.
    void Limb(const char* from, const char* to, float radius, uint32_t slot = 0) {
        float3 a = At(from), b = At(to);
        float length = Length(b - a);
        Shape capsule = Sdf::Capsule(radius, length + 2 * radius).Transformed((a + b) * 0.5f, RotationBetween({0, 1, 0}, (b - a) / length), 1.0f);
        parts.push_back(Sdf::BoneTransform(Bone(from), capsule.Slot(slot)));
    }

    // A ball between two joints, following the first.
    void Ball(const char* from, const char* to, float radius, uint32_t slot = 0) {
        parts.push_back(Sdf::BoneTransform(Bone(from), Sdf::Sphere(radius).Move((At(from) + At(to)) * 0.5f).Slot(slot)));
    }
};

// Slot 0 is the suit, slot 1 the skin.
Shape Mannequin(const Skeleton& skeleton) {
    PartBuilder build{skeleton};
    build.parts.push_back(Sdf::BoneTransform(build.Bone("Hips"), Sdf::Ellipsoid(0.17f, 0.13f, 0.12f).Move(build.At("Hips"))));
    build.Limb("Spine", "Spine1", 0.12f);
    build.Limb("Spine1", "Spine2", 0.13f);
    build.Limb("Spine2", "Neck", 0.14f);
    build.Limb("Neck", "Head", 0.05f, 1);
    build.Ball("Head", "HeadTop_End", 0.11f, 1);
    for (const char* side : {"Left", "Right"}) {
        auto joint = [&](const char* name) { return std::string(side) + name; };
        build.Limb(joint("Shoulder").c_str(), joint("Arm").c_str(), 0.06f);
        build.Limb(joint("Arm").c_str(), joint("ForeArm").c_str(), 0.05f);
        build.Limb(joint("ForeArm").c_str(), joint("Hand").c_str(), 0.04f);
        build.Ball(joint("Hand").c_str(), joint("HandMiddle1").c_str(), 0.05f, 1);
        build.Limb(joint("UpLeg").c_str(), joint("Leg").c_str(), 0.08f);
        build.Limb(joint("Leg").c_str(), joint("Foot").c_str(), 0.06f);
        build.Limb(joint("Foot").c_str(), joint("ToeBase").c_str(), 0.045f);
        build.Limb(joint("ToeBase").c_str(), joint("Toe_End").c_str(), 0.04f);
    }
    // The smoothness is the blend radius at each joint.
    return Sdf::SmoothUnion(0.04f, build.parts);
}

}  // namespace

int main(int argc, char** argv) {
    RigAsset asset;
    try {
        asset = LoadRigGltf(ENGINE_ROOT_DIR "/Armature.glb");
    } catch (const std::exception& error) {
        fprintf(stderr, "%s\n", error.what());
        return 1;
    }

    Scene scene;
    uint32_t stone = scene.AddMaterial({.name = "Stone", .baseColor = {0.55f, 0.53f, 0.5f}, .roughness = 0.8f});
    uint32_t suit = scene.AddMaterial({.name = "Suit", .baseColor = {0.12f, 0.25f, 0.6f}, .roughness = 0.55f});
    uint32_t skin = scene.AddMaterial({.name = "Skin", .baseColor = {0.8f, 0.6f, 0.5f}, .roughness = 0.5f});

    Object floor("Floor", Sdf::Box(20, 1, 20), {stone});
    floor.colliders = {Collider::Box({20, 1, 20})};
    scene.Add(floor.At({0, -0.5f, 0}));

    // Two Objects share the shape and the rig; each has its own place in the clip.
    Object hero("Hero", Mannequin(asset.skeleton), {suit, skin});
    hero.movable = true;
    hero.rig = Rig{&asset, /*clip*/ 0};
    uint32_t first = scene.Add(hero.At({-0.8f, 0, 0}));
    uint32_t second = scene.Add(hero.At({0.8f, 0, 0}, -30));

    scene.AddCamera({0, 1.6f, 4}, {0, 1.0f, 0});

    // The game loop owns the clock: it advances each rig's time, and the engine samples the clip there.
    float duration = asset.clips[0].duration;
    auto update = [&](Frame& frame) {
        Rig& a = *frame.scene.objects[first].rig;
        Rig& b = *frame.scene.objects[second].rig;
        a.time = std::fmod(a.time + frame.dt, duration);
        b.time = std::fmod(b.time + 0.5f * frame.dt, duration);  // at half speed
    };

    return RunApp(argc, argv, scene, {.title = "Rig"}, update);
}
