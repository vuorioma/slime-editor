#pragma once

// Rigs: a skeleton and its animation clips, loaded from a glTF file, and the component that plays one clip on
// an Object. A rigged Object's shape assigns parts to bones with Sdf::BoneTransform (core/Sdf.h); each frame the
// clip is sampled into a pose, one Transform per joint: the joint's displacement from the rest pose, which is
// what moves its parts. See docs/rigged-objects.md.

#include "core/Aabb.h"
#include "core/Sdf.h"
#include "core/Transform.h"

#include <cstdint>
#include <filesystem>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

struct Joint {
    std::string name;
    int32_t parent = -1;   // index into Skeleton::joints, -1 for a root; always lower than the joint's own index
    Transform rest;        // local rest pose, in meters, scale 1
    float4x4 inverseBind;  // from the skin, as it is in the file; not used by the engine
};

struct Skeleton {
    std::vector<Joint> joints;

    // The index of the joint with this name: the bone index of Sdf::BoneTransform.
    std::optional<uint32_t> Find(std::string_view name) const;
    // Each joint's rest pose in object space, where a rigged shape's parts are authored.
    std::vector<Transform> RestWorld() const;
};

template <class T>
struct Keyframe {
    float time;
    T value;
};

// One joint's keys in a clip. A channel without keys keeps the joint's rest value.
struct JointTrack {
    std::vector<Keyframe<float3>> translations;
    std::vector<Keyframe<quat>> rotations;
    bool stepTranslation = false;  // held until the next key, not interpolated
    bool stepRotation = false;
};

struct Clip {
    std::string name;
    float duration = 0;              // seconds; the first key is at 0
    std::vector<JointTrack> tracks;  // per joint
};

struct RigAsset {
    Skeleton skeleton;
    std::vector<Clip> clips;
};

// Loads the first skin of a glTF file (.gltf or .glb) and every animation as a clip; meshes and materials are
// ignored. Joints are kept in the skin's order when it lists parents first, and are sorted so otherwise. Nodes
// above the joints (Blender's Armature object) are folded into them, so the skeleton is in meters whatever
// their scale. Throws std::runtime_error when the file cannot be read, has no skin, or scales a joint: bone
// parts only follow rigid motion.
RigAsset LoadRigGltf(const std::filesystem::path& path);

// The pose of a clip at time (clamped to the clip): per joint, its displacement from rest in object space,
// worldPose * inverse(worldRest). At rest every joint's is the identity.
std::vector<Transform> SamplePose(const RigAsset& asset, uint32_t clip, float time);

// A box around shape in every pose of the clip, from poses sampled along it, with a small margin.
Aabb ClipBounds(const Shape& shape, const RigAsset& asset, uint32_t clip);

// The rig component of an Object: which clip of an asset its shape follows, and where in it. The game loop owns
// the clock: it advances time each frame (and wraps it by the clip's duration), and the engine samples the
// clip there. asset must outlive the Scene.
struct Rig {
    const RigAsset* asset = nullptr;
    uint32_t clip = 0;
    float time = 0;               // seconds into the clip
    std::vector<Aabb> clipBounds;  // per clip, around the Object's shape; set by Scene::Add
};
