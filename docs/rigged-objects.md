# Rigged objects

Status: built (v1). The example is `examples/rig`; the tests are `tests/RigTests.cpp`.

A rigged object is an Object whose shape moves with a skeleton. The skeleton and its animation clips
come from a glTF file. The geometry is an SDF `Shape` whose parts are assigned to bones with the
`BoneTransform` modifier, which takes a bone index and a Shape and makes the Shape follow that bone's
animated pose. Materials are defined in code, as for any Object.

## Goals and non-goals

Goals (v1):

- Load a glTF file's skin (joints, inverse bind matrices) and animation clips.
- Play one clip at a time on a rigged Object, sampled on the CPU each frame from the game loop.
- Let each bone carry one or more SDF parts, rendered in the bone's current pose.
- Let the shape blend the parts of neighboring bones with `SmoothUnion`, so joints show no seams.
- Several instances of the same rig, each with its own pose.
- Motion vectors that follow the bones, so the upscalers do not ghost on moving limbs.

Non-goals (v1): mesh skinning, blending between clips, state machines, IK, morph targets, collision
of animated shapes.

## The glTF file

The glTF file provides:

- **Skeleton**: the first `skin` with its `joints` and `inverseBindMatrices`.
- **Clips**: each `animation` with its channels (translation and rotation per joint).

It does not define the shape. Any meshes in the file are ignored, since the engine renders only SDFs.
Materials are not in the file; they are added to the Scene in code.

Reference asset: `H:\engine\Armature.glb`. It is a Mixamo rig exported from Blender (glTF 2.0):

- one skin named `Armature` with 65 joints, the root being `mixamorig:Hips` (joint 0);
- an `Armature` node above the hips that is not a joint: it scales by 0.01 and turns 90 degrees about X,
  because the joints are in centimeters with Z up;
- one animation, `mixamo.com`, with 195 channels over the 65 joints (translation, rotation, scale), 62
  keys at 60 per second on the moving channels and 2 keys with STEP interpolation on the others;
- no meshes and no materials, so it exercises the skeleton and clip loader only.

## Skeleton and clips (C++)

```cpp
// src/core/Rig.h
struct Joint {
    std::string name;
    int32_t parent = -1;      // index into Skeleton::joints, -1 for a root; always lower than the joint's own index
    Transform rest;           // local rest pose, in meters, scale 1
    float4x4 inverseBind;     // from the skin, as it is in the file; not used by the engine
};

struct Skeleton {
    std::vector<Joint> joints;
    std::optional<uint32_t> Find(std::string_view name) const;  // for readable bone indices
    std::vector<Transform> RestWorld() const;                   // each joint's rest pose in object space
};

struct JointTrack {  // one joint's keys in a clip; a channel without keys keeps the rest value
    std::vector<Keyframe<float3>> translations;
    std::vector<Keyframe<quat>> rotations;
    bool stepTranslation = false, stepRotation = false;
};
struct Clip {
    std::string name;
    float duration;                  // seconds; the first key is at 0
    std::vector<JointTrack> tracks;  // per joint
};

struct RigAsset {
    Skeleton skeleton;
    std::vector<Clip> clips;
};

RigAsset LoadRigGltf(const std::filesystem::path& path);                         // throws std::runtime_error
std::vector<Transform> SamplePose(const RigAsset&, uint32_t clip, float time);  // M_j per joint, see below
Aabb ClipBounds(const Shape&, const RigAsset&, uint32_t clip);
```

Loader rules:

- Joints must have scale 1 (within 0.001) at rest and in every key, or the load fails. `BoneTransform`
  preserves distance only for rigid motion (see below).
- Nodes that are not joints but sit above them, such as Blender's `Armature` object, are folded into the
  joints below. They may have a uniform scale: it is multiplied into the translations of the joints
  under it, so the skeleton comes out in meters without scales.
- Joints keep the skin's order when it lists parents first (Blender's does), and are sorted parents
  first otherwise. The bone index used by `BoneTransform` is the position in `Skeleton::joints`; use
  `Skeleton::Find` rather than raw indices.
- Translation and rotation keys are kept as separate channels, since their key times differ. LINEAR and
  STEP interpolation are followed; a CUBICSPLINE channel's values are interpolated linearly.
- A clip's keys are shifted so that the first is at time 0, so that wrapping the time by the duration
  loops cleanly.
- The rest pose is the nodes' own transforms, not the inverse bind matrices. `inverseBind` is loaded but
  the engine does not use it.
- cgltf (single header) is fetched with FetchContent.

## The BoneTransform modifier

Authoring:

```cpp
// Sdf::BoneTransform(bone, part): part follows the joint at index bone.
Shape head = Sdf::BoneTransform(headBone, Sdf::Sphere(0.12f).Move(headPosition));
```

Semantics. The part is authored in object space in the rig's rest pose, as any Shape is. To put a part
on a bone, take the joint's rest position from `Skeleton::RestWorld()`. At render time the bone's
displacement from rest is applied:

```
M_j(t) = worldPose_j(t) * inverse(worldRest_j)      // per joint, per frame, rigid
distance(p) = child.distance(inverse(M_j(t)) * p)   // the child evaluated in its rest frame
```

At rest `M_j = I`, so a rigged Shape with no pose shows as the rest pose.

Node definition, following the pattern in `src/core/Sdf.h` and `shaders/sdf/modifiers.slang`:

- C++: `struct BoneTransform { uint32_t bone; };` in `SdfNodes`, one child.
- Slang: `public struct BoneTransform<T : ISdf> : ISdf { uint bone; T shape; ... }`. `eval` fetches the
  matrix for `bone` from the pose (see "Pose delivery") and returns the child's result remapped by the
  rotation, as `Transform` does. The distance factor is 1 because the transform is rigid.
- Codegen (`src/core/SdfCodegen.cpp`): emits the type with the bone index; the pose is not part of the
  type or the constant.

Consequence: each part is rigid to its bone, so where two bones meet, the parts could leave a gap or a
crease. The shape hides this itself: where parts of neighboring bones meet, the author joins them with
`SmoothUnion` (the smoothness is the blend radius at that joint). The engine does no rewriting. Smooth
skinning of one surface across bones is still out of scope: the blend joins separate rigid parts, it does
not deform them.

A smooth union only changes the distance within its smoothness of a seam, so parts far from a joint keep
their exact shape. A blend also thickens the joint, so parts should not be sized to fit exactly.

Limits that come from bounds being fixed in the rest pose:

- A hard union of more than four children normally becomes a bounding hierarchy (`CulledUnion`) whose
  boxes are constants in the shader. Codegen leaves the hierarchy out for a union with bone parts below
  it, since the boxes would not follow the pose.
- `Twist` and `Bend` above a `BoneTransform` are not supported: their distance factor is computed from
  the child's rest bounds.

## Pose delivery

Shapes are shared: `Scene::Add` deduplicates identical Shapes, so two rigged Objects built from the
same Shape share one compiled node tree. The pose therefore cannot live in the shape. It comes from the
Object instance at render time.

Per frame, for each rigged Object (`RunApp`, after the update function):

1. `SamplePose` samples each track at the rig's time, composes the local transforms down the hierarchy
   to get `worldPose_j`, and returns `M_j = worldPose_j * inverse(worldRest_j)`.
2. `Renderer::PoseObject` places the Object and writes its span of the poses buffer.

```
poses buffer:  [ object 0: joints 0..N-1 now | joints 0..N-1 last frame | object 1: ... ]
               one GpuBoneMatrix (three float4 rows, 48 bytes) per joint: 65 joints are 6.1 KB per Object
GpuObject:     poseOffset, previousPoseOffset   (kInvalidIndex without a rig; the struct is now 80 bytes)
```

Evaluation needs to know which span belongs to the Object being evaluated. That is bound for the shader
invocation, so `eval<R>(float3 p)` keeps its signature and the other nodes know nothing of poses:

- `Pose` (`shaders/sdf/core.slang`) holds the poses buffer's descriptor heap index and the Object's two
  offsets. `bindPose(pose)` stores it in a static of the module; `Pose.bound()` reads it.
- `BoneTransform::eval` reads the matrix for its bone at `pose.offset + bone` of the bound pose. With
  `Pose.rest()` it leaves the child at rest.
- Codegen: `mapDist`, `mapMaterial` and `mapGradient` take the `Pose`, and the cases of the shapes that
  have bone parts bind it right before they evaluate (`case 3: bindPose(pose); return kShape3.eval<float>(p);`).
  The march builds it from each Object's GPU entry (`objectPose` in `march.slang`).

The generated functions are the only way into a shape, and the bind sits in the same case as the
evaluation, so no path can reach a bone part with another Object's pose. Shapes without bone parts
neither bind nor read it. An earlier version passed the `Pose` down through every node's `eval`
instead, which put rigging into the signature of every primitive, modifier and operation.

The spans ride along with the moved Objects: `SceneGpu::WriteMovedObjects` copies both through the
upload ring.

The CPU side (`Shape::Distance`, `Sample`, `Gradient`, `Bounds`) takes the same pose as a
`std::span<const Transform>`. Without one it evaluates at rest.

## Motion vectors

The upscalers need to know where each surface point was last frame. For a bone part that is known
exactly: the point's rest position, moved by last frame's bone matrix.

- The second half of an Object's span holds last frame's matrices. They are expressed in the space the
  Object has this frame, `inverse(world now) * (world last frame) * M_j(last frame)`, so they carry the
  Object's own movement as well and the march needs no previous Object table for it.
- `BoneTransform::eval` sets the value's motion: `previous * rest - p`. Only `SdfSample` keeps it, so
  the distance and gradient evaluations cost nothing extra. It comes out of `mapMaterial`, which runs
  once per hit.
- A smooth operation blends the two sides' motions by the same weight as their materials, so the motion
  is continuous across a joint. `Transform`, `RepeatPolar` and `Mirror` above a bone part turn the motion
  with them.

`PoseObject` must be called every frame for this to hold; `RunApp` does. Objects without a rig still
have no motion of their own in the vectors, as before.

## Scene integration

- **Movable.** A rigged Object must have `movable = true`. `Scene::Validate` rejects a rigged Object that
  is not movable. Sun visibility already skips movable Objects, so animated shadows are traced live.
- **Collision.** Not supported for rigged Objects. `Validate` already rejects `collision && movable`, and
  a rigged Object is always movable.
- **Validation.** `Validate` also rejects a rig without an asset, a clip or bone index the asset does not
  have, bone parts on an Object without a rig, and a rig set after `Scene::Add`.
- **Bounds.** The BVH is built over static bounds, and movable Objects are placed per frame with bounds
  from `Scene::WorldBounds`. For a rigged Object the bounds must cover every pose the clip reaches. They
  depend on the shape as well as the clip, so they are computed when the Object is added, not when the
  file is loaded: `Scene::Add` calls `ClipBounds` for each clip, which samples the clip at 30 Hz, takes
  the shape's bounds in each pose (`Shape::Bounds(pose)`) and pads their union by 2 cm. The result is
  stored in `Rig::clipBounds`, so the frame's bounds need no per-frame work.
- **Identity.** `Object` keeps its name; bone names are resolved through `Skeleton::Find`.

## Example

```cpp
RigAsset asset = LoadRigGltf(ENGINE_ROOT_DIR "/Armature.glb");
const Skeleton& skeleton = asset.skeleton;
std::vector<Transform> rest = skeleton.RestWorld();
uint32_t hips = *skeleton.Find("mixamorig:Hips"), head = *skeleton.Find("mixamorig:Head");

uint32_t skin = scene.AddMaterial({.name = "Skin", .baseColor = {0.8f, 0.6f, 0.5f}, .roughness = 0.5f});

// Each part sits where its joint is at rest. The shape joins the bones' parts with SmoothUnion.
Shape pelvis = Sdf::BoneTransform(hips, Sdf::Box(0.35f, 0.25f, 0.2f).Move(rest[hips].position));
Shape skull = Sdf::BoneTransform(head, Sdf::Sphere(0.12f).Move(rest[head].position + float3{0, 0.1f, 0}));
Shape body = pelvis.SmoothUnion(skull, 0.05f);

Object hero("Hero", body, {skin});
hero.movable = true;
hero.rig = Rig{&asset, /*clip*/ 0};  // before Scene::Add; asset must outlive the Scene
uint32_t heroIndex = scene.Add(hero);

RunApp(argc, argv, scene, {}, [&](Frame& frame) {
    Rig& rig = *frame.scene.objects[heroIndex].rig;
    rig.time = std::fmod(rig.time + frame.dt, asset.clips[rig.clip].duration);
});
```

The `Rig` component (asset, clip index, time, and the per-clip bounds) sits beside `shape`, `light` and
`camera` in `Object`. The game loop owns the clock: `RunApp` runs a copy of the Scene, which the update
function reaches through `Frame::scene`. Each frame it advances the rig's `time`, and may change the clip
or the Object's transform; after it returns, the engine samples the clip there and places the Object. The
engine does not play clips on its own.

`examples/rig` builds a whole mannequin this way, with a capsule per bone between the joints' rest
positions, and plays the clip on two Objects that share the shape.

## Open questions

None outstanding.

## Milestones

All done.

1. glTF loader for skin and clips; unit tests against `Armature.glb` (joint count 65, one clip, rest pose
   matches the glTF node transforms).
2. `SdfNodes::BoneTransform` in C++, CPU evaluation with an explicit pose, and CPU tests of distance and
   gradient against a hand-computed rotation.
3. Slang `BoneTransform<T>` and codegen, with the `Pose` bound by the generated scene module.
4. `Rig` component, pose buffer in `SceneGpu`, per-clip bounds, `Scene::Validate` rules, motion vectors.
5. The `rig` example under `examples/`, which plays the clip on `Armature.glb` with a part per bone.
