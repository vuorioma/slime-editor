#include "core/Rig.h"

#include "core/Aabb.h"

#include <algorithm>
#include <cmath>
#include <format>
#include <memory>
#include <stdexcept>
#include <unordered_map>

#pragma warning(push, 0)
#define CGLTF_IMPLEMENTATION
#include <cgltf.h>
#pragma warning(pop)

namespace {

constexpr float kScaleTolerance = 1e-3f;  // exporters leave scales a few ulps off 1

[[noreturn]] void Fail(const std::filesystem::path& path, const std::string& problem) {
    throw std::runtime_error(std::format("{}: {}", path.string(), problem));
}

std::string NameOf(const cgltf_node& node) { return node.name ? node.name : "(unnamed)"; }

bool IsOne(float v) { return std::fabs(v - 1.0f) <= kScaleTolerance; }

// A node's own translation, rotation and scale. The scale must be uniform.
Transform LocalTransform(const cgltf_node& node, const std::filesystem::path& path) {
    if (node.has_matrix) Fail(path, std::format("node {} has a matrix; only translation, rotation and scale are read", NameOf(node)));
    Transform local;
    if (node.has_translation) local.position = {node.translation[0], node.translation[1], node.translation[2]};
    if (node.has_rotation) local.rotation = Normalize(quat{node.rotation[0], node.rotation[1], node.rotation[2], node.rotation[3]});
    if (node.has_scale) {
        if (std::fabs(node.scale[0] - node.scale[1]) > kScaleTolerance * std::fabs(node.scale[0]) ||
            std::fabs(node.scale[0] - node.scale[2]) > kScaleTolerance * std::fabs(node.scale[0]))
            Fail(path, std::format("node {} has a non-uniform scale", NameOf(node)));
        local.scale = node.scale[0];
    }
    return local;
}

// How a joint's translations and rotations in the file become the skeleton's. The nodes between the joint and
// its parent joint (or the scene) are folded in as prefix, and every scale above the joint is multiplied into
// its translation, which leaves the skeleton without scales: a parent at (P, Q, S) places a local position l at
// P + Q (S l), the same as an unscaled parent places S l.
struct JointSpace {
    Transform prefix;
    float parentScale = 1;

    float3 Translation(float3 t) const { return prefix.Apply(t) * parentScale; }
    quat Rotation(quat r) const { return Normalize(prefix.rotation * r); }
};

float3 Lerp(float3 a, float3 b, float t) { return a + (b - a) * t; }

quat Slerp(quat a, quat b, float t) {
    float d = a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w;
    // The short way round: q and -q are the same rotation.
    if (d < 0) {
        b = {-b.x, -b.y, -b.z, -b.w};
        d = -d;
    }
    float wa = 1 - t, wb = t;
    if (d < 0.9995f) {
        float angle = std::acos(d);
        wa = std::sin((1 - t) * angle) / std::sin(angle);
        wb = std::sin(t * angle) / std::sin(angle);
    }
    return Normalize(quat{a.x * wa + b.x * wb, a.y * wa + b.y * wb, a.z * wa + b.z * wb, a.w * wa + b.w * wb});
}

// The channel's value at time, clamped to its first and last keys; rest when it has no keys.
template <class T, class Mix>
T SampleKeys(const std::vector<Keyframe<T>>& keys, float time, bool step, T rest, Mix mix) {
    if (keys.empty()) return rest;
    auto next = std::upper_bound(keys.begin(), keys.end(), time, [](float t, const Keyframe<T>& key) { return t < key.time; });
    if (next == keys.begin()) return keys.front().value;
    if (next == keys.end()) return keys.back().value;
    const Keyframe<T>& a = *(next - 1);
    if (step || next->time <= a.time) return a.value;
    return mix(a.value, next->value, (time - a.time) / (next->time - a.time));
}

// Each joint's pose in object space for its local poses, parents first.
std::vector<Transform> WorldPoses(const Skeleton& skeleton, const std::vector<Transform>& local) {
    std::vector<Transform> world(local.size());
    for (size_t i = 0; i < local.size(); ++i) {
        int32_t parent = skeleton.joints[i].parent;
        world[i] = parent >= 0 ? world[parent] * local[i] : local[i];
    }
    return world;
}

}  // namespace

std::optional<uint32_t> Skeleton::Find(std::string_view name) const {
    for (uint32_t i = 0; i < joints.size(); ++i)
        if (joints[i].name == name) return i;
    return std::nullopt;
}

std::optional<uint32_t> RigAsset::FindClip(std::string_view name) const {
    for (uint32_t i = 0; i < clips.size(); ++i)
        if (clips[i].name == name) return i;
    return std::nullopt;
}

void RigAsset::Scale(float k) {
    // Joints have scale 1, so scaling every translation scales the whole skeleton in every pose.
    for (Joint& joint : skeleton.joints) joint.rest.position = joint.rest.position * k;
    for (Clip& clip : clips)
        for (JointTrack& track : clip.tracks)
            for (Keyframe<float3>& key : track.translations) key.value = key.value * k;
}

std::vector<Transform> Skeleton::RestWorld() const {
    std::vector<Transform> local;
    for (const Joint& joint : joints) local.push_back(joint.rest);
    return WorldPoses(*this, local);
}

RigAsset LoadRigGltf(const std::filesystem::path& path) {
    cgltf_options options = {};
    cgltf_data* parsed = nullptr;
    std::string file = path.string();
    if (cgltf_parse_file(&options, file.c_str(), &parsed) != cgltf_result_success) Fail(path, "cannot read the glTF file");
    std::unique_ptr<cgltf_data, void (*)(cgltf_data*)> data(parsed, cgltf_free);
    if (cgltf_load_buffers(&options, data.get(), file.c_str()) != cgltf_result_success) Fail(path, "cannot read the glTF buffers");
    if (data->skins_count == 0) Fail(path, "no skin");
    const cgltf_skin& skin = data->skins[0];

    // Parents first: the skin's order where it already is, else each joint after its parent.
    std::unordered_map<const cgltf_node*, uint32_t> skinIndex;
    for (uint32_t i = 0; i < skin.joints_count; ++i) skinIndex[skin.joints[i]] = i;
    auto parentJoint = [&](const cgltf_node* node) -> const cgltf_node* {
        for (const cgltf_node* up = node->parent; up; up = up->parent)
            if (skinIndex.contains(up)) return up;
        return nullptr;
    };
    std::vector<const cgltf_node*> nodes;
    std::unordered_map<const cgltf_node*, uint32_t> jointIndex;
    while (nodes.size() < skin.joints_count) {
        size_t before = nodes.size();
        for (uint32_t i = 0; i < skin.joints_count; ++i) {
            const cgltf_node* node = skin.joints[i];
            const cgltf_node* parent = parentJoint(node);
            if (jointIndex.contains(node) || (parent && !jointIndex.contains(parent))) continue;
            jointIndex[node] = (uint32_t)nodes.size();
            nodes.push_back(node);
        }
        if (nodes.size() == before) Fail(path, "the skin's joints form a cycle");
    }

    RigAsset asset;
    std::vector<JointSpace> spaces(nodes.size());
    std::vector<float> worldScale(nodes.size());  // of each joint's children
    for (uint32_t i = 0; i < nodes.size(); ++i) {
        const cgltf_node& node = *nodes[i];
        const cgltf_node* parent = parentJoint(&node);
        Transform local = LocalTransform(node, path);
        if (!IsOne(local.scale)) Fail(path, std::format("joint {} has scale {}; joints must have scale 1", NameOf(node), local.scale));
        JointSpace& space = spaces[i];
        for (const cgltf_node* up = node.parent; up != parent; up = up->parent) space.prefix = LocalTransform(*up, path) * space.prefix;
        space.parentScale = parent ? worldScale[jointIndex[parent]] : 1.0f;
        worldScale[i] = space.parentScale * space.prefix.scale;

        Joint joint;
        joint.name = NameOf(node);
        joint.parent = parent ? (int32_t)jointIndex[parent] : -1;
        joint.rest = {space.Translation(local.position), space.Rotation(local.rotation), 1.0f};
        joint.inverseBind = Identity();
        if (skin.inverse_bind_matrices) {
            // glTF stores matrices by columns.
            float m[16];
            cgltf_accessor_read_float(skin.inverse_bind_matrices, skinIndex[&node], m, 16);
            for (int row = 0; row < 4; ++row)
                for (int column = 0; column < 4; ++column) joint.inverseBind.m[row][column] = m[column * 4 + row];
        }
        asset.skeleton.joints.push_back(std::move(joint));
    }

    for (size_t a = 0; a < data->animations_count; ++a) {
        const cgltf_animation& animation = data->animations[a];
        Clip clip;
        clip.name = animation.name ? animation.name : "";
        clip.tracks.resize(nodes.size());
        float start = Aabb::kHuge, end = -Aabb::kHuge;
        for (size_t c = 0; c < animation.channels_count; ++c) {
            const cgltf_animation_channel& channel = animation.channels[c];
            auto joint = jointIndex.find(channel.target_node);
            if (joint == jointIndex.end()) continue;  // not part of the skeleton
            const cgltf_animation_sampler& sampler = *channel.sampler;
            const JointSpace& space = spaces[joint->second];
            JointTrack& track = clip.tracks[joint->second];
            bool step = sampler.interpolation == cgltf_interpolation_type_step;
            // A cubic spline's keys are (in tangent, value, out tangent): its values are read and interpolated linearly.
            size_t stride = sampler.interpolation == cgltf_interpolation_type_cubic_spline ? 3 : 1;
            size_t first = stride == 3 ? 1 : 0;
            for (size_t k = 0; k < sampler.input->count; ++k) {
                float time = 0, v[4] = {};
                cgltf_accessor_read_float(sampler.input, k, &time, 1);
                cgltf_accessor_read_float(sampler.output, k * stride + first, v, 4);
                if (channel.target_path == cgltf_animation_path_type_translation) {
                    track.translations.push_back({time, space.Translation({v[0], v[1], v[2]})});
                    track.stepTranslation = step;
                } else if (channel.target_path == cgltf_animation_path_type_rotation) {
                    track.rotations.push_back({time, space.Rotation(Normalize(quat{v[0], v[1], v[2], v[3]}))});
                    track.stepRotation = step;
                } else if (channel.target_path == cgltf_animation_path_type_scale) {
                    if (!IsOne(v[0]) || !IsOne(v[1]) || !IsOne(v[2]))
                        Fail(path, std::format("clip {} scales joint {}; joints must keep scale 1", clip.name, NameOf(*channel.target_node)));
                } else {
                    continue;
                }
                start = std::min(start, time);
                end = std::max(end, time);
            }
        }
        // The clip starts at its first key.
        if (end >= start) {
            clip.duration = end - start;
            for (JointTrack& track : clip.tracks) {
                for (Keyframe<float3>& key : track.translations) key.time -= start;
                for (Keyframe<quat>& key : track.rotations) key.time -= start;
            }
        }
        asset.clips.push_back(std::move(clip));
    }
    return asset;
}

std::vector<Transform> SamplePose(const RigAsset& asset, uint32_t clipIndex, float time) {
    const Skeleton& skeleton = asset.skeleton;
    const Clip& clip = asset.clips[clipIndex];
    std::vector<Transform> local(skeleton.joints.size());
    for (size_t i = 0; i < local.size(); ++i) {
        const Transform& rest = skeleton.joints[i].rest;
        const JointTrack& track = clip.tracks[i];
        local[i] = {SampleKeys(track.translations, time, track.stepTranslation, rest.position, Lerp),
                    SampleKeys(track.rotations, time, track.stepRotation, rest.rotation, Slerp), 1.0f};
    }
    std::vector<Transform> pose = WorldPoses(skeleton, local);
    std::vector<Transform> rest = skeleton.RestWorld();
    for (size_t i = 0; i < pose.size(); ++i) pose[i] = pose[i] * rest[i].Inverse();
    return pose;
}

std::vector<Footfall> Footfalls(const RigAsset& asset, uint32_t clip, uint32_t joint) {
    constexpr uint32_t kSamples = 240;
    float duration = asset.clips[clip].duration;
    float3 rest = asset.skeleton.RestWorld()[joint].position;
    std::vector<float3> positions(kSamples);
    float low = INFINITY, high = -INFINITY;
    for (uint32_t i = 0; i < kSamples; ++i) {
        positions[i] = SamplePose(asset, clip, duration * i / kSamples)[joint].Apply(rest);
        low = std::min(low, positions[i].y);
        high = std::max(high, positions[i].y);
    }
    float ground = low + 0.25f * (high - low);
    std::vector<Footfall> footfalls;
    for (uint32_t i = 0; i < kSamples; ++i) {
        float before = positions[(i + kSamples - 1) % kSamples].y;
        if (positions[i].y < ground && before >= ground) footfalls.push_back({duration * i / kSamples, positions[i]});
    }
    return footfalls;
}
