# Rigged objects

Status: draft.

A rigged object is an Object whose shape moves with a skeleton. The skeleton and its animation clips
come from a glTF file. The geometry is an SDF `Shape` whose parts are assigned to bones with the new
`BoneTransform` modifier, which takes a bone index and a Shape and makes the Shape follow that bone's
animated pose. Materials are defined in code, as for any Object.

## Goals and non-goals

Goals (v1):

- Load a glTF file's skin (joints, inverse bind matrices) and animation clips.
- Play one clip at a time on a rigged Object, sampled on the CPU each frame from the game loop.
- Let each bone carry one or more SDF parts, rendered in the bone's current pose.
- Let the shape blend the parts of neighboring bones with `SmoothUnion`, so joints show no seams.
- Several instances of the same rig, each with its own pose.

Non-goals (v1): mesh skinning, blending between clips, state machines, IK, morph targets, collision
of animated shapes.

## The glTF file

The glTF file provides:

- **Skeleton**: the `skin` with its `joints` and `inverseBindMatrices`. The bone index used by
  `BoneTransform` is the position in `skin.joints`, not the glTF node index.
- **Clips**: each `animation` with its channels (translation, rotation, scale per joint).

It does not define the shape. Any meshes in the file are ignored, since the engine renders only SDFs.
Materials are not in the file; they are added to the Scene in code.

Reference asset: `H:\engine\Armature.glb`. It is a Mixamo rig exported from Blender (glTF 2.0):

- one skin named `Armature` with 65 joints, the root being the `Armature` node (joint 0);
- one animation, `mixamo.com`, with 195 channels over the 65 joints (translation, rotation, scale);
- no meshes and no materials, so it exercises the skeleton and clip loader only.

## Skeleton and clips (C++)

```cpp
// src/core/Rig.h
struct Joint {
    std::string name;
    int32_t parent = -1;      // index into Skeleton::joints, -1 for a root; always lower than the joint's own index
    Transform rest;           // local rest pose, glTF TRS
    float4x4 inverseBind;     // from the skin
};

struct Skeleton {
    std::vector<Joint> joints;
    std::optional<uint32_t> Find(std::string_view name) const;  // for readable bone indices
};

struct Keyframe { float time; Transform value; };  // one track per joint and channel kind
struct Clip {
    std::string name;
    float duration;
    std::vector<std::vector<Keyframe>> tracks;  // per joint: translation/rotation/scale, merged
    Aabb bounds;                                // pose-independent bounds, see "Bounds" below
};

struct RigAsset {
    Skeleton skeleton;
    std::vector<Clip> clips;
};

RigAsset LoadRigGltf(const std::filesystem::path& path);
```

Loader rules:

- Scale must be uniform and equal to 1 on every joint and key, or the load fails. `BoneTransform`
  preserves distance only for rigid motion (see below).
- Joint parents come from the skin's node hierarchy. Joints must be listed parents-first or be
  re-sorted at load.
- A library such as cgltf (single header, no dependencies) fits the existing FetchContent setup.

## The BoneTransform modifier

Authoring:

```cpp
// Sdf::BoneTransform(bone, part): part follows the joint at index bone.
Shape head = Sdf::BoneTransform(headBone, Sdf::Sphere(0.12f).Move(0, 0.1f, 0));
```

Semantics. The part is authored in object space in the rig's rest pose, as any Shape is. At render
time the bone's displacement from rest is applied:

```
M_j(t) = worldPose_j(t) * inverse(worldRest_j)      // per joint, per frame, rigid + uniform scale 1
distance(p) = child.distance(inverse(M_j(t)) * p)   // the child evaluated in its rest frame
```

At rest `M_j = I`, so a rigged Shape with no pose shows as the rest pose.

Node definition, following the existing pattern in `src/core/Sdf.h` and `shaders/sdf/modifiers.slang`:

- C++: `struct BoneTransform { uint32_t bone; };` in `SdfNodes`, one child. Add it to `SdfNodeData`.
- Slang: `public struct BoneTransform<T : ISdf> : ISdf { uint bone; T shape; ... }`. `eval` fetches the
  matrix for `bone` from the pose (see "Pose delivery") and returns the child's result remapped by
  the transpose of the rotation, exactly as `Transform` does. The distance factor is 1 because the
  transform is rigid.
- Codegen (`src/core/SdfCodegen.cpp`): emit the type with the bone index; the pose is not part of the
  type or the constant.
- Gradient: the same remap as `Transform`, with the rotation of `M_j` in place of the fixed one.

Consequence: each part is rigid to its bone, so where two bones meet, the parts could leave a gap or a
crease. The shape hides this itself: where parts of neighboring bones meet, the author joins them with
`SmoothUnion` (the smoothness is the blend radius at that joint). The engine does no rewriting. Smooth
skinning of one surface across bones is still out of scope: the blend joins separate rigid parts, it does
not deform them.

A smooth union only changes the distance within its smoothness of a seam, so parts far from a joint keep
their exact shape. A blend also thickens the joint, so parts should not be sized to fit exactly.

## Pose delivery

Shapes are shared: `Scene::Add` deduplicates identical Shapes, so two rigged Objects built from the
same Shape share one compiled node tree. The pose therefore cannot live in the shape. It must come
from the Object instance at render time.

Per frame, for each rigged Object:

1. Sample each clip track at the object's time and compose local transforms.
2. Walk the hierarchy to get `worldPose_j`, then `M_j = worldPose_j * inverse(worldRest_j)`.
3. Write `M_j` for all joints into a per-object span of a GPU structured buffer (`float3x4` per joint;
   65 joints is 4.7 KB per object).

The CPU computes the poses and uploads them as one flat buffer. The GPU never sees names: each
rigged Object's span is an offset into the buffer, and the CPU resolves names to offsets.

```
poses buffer:  [ object 0: joints 0..N-1 | object 1: joints 0..M-1 | ... ]   float3x4 each
CPU only:      rig entries { name, offset, jointCount }, used by game code and Scene
```

Evaluation needs to know which span belongs to the Object being evaluated. That is passed through
`eval`:

- `eval<R>(float3 p)` becomes `eval<R>(float3 p, Pose pose)`, where `Pose` holds the poses buffer and
  the Object's offset. Every node forwards it.
- `BoneTransform::eval` reads the matrix for its bone at `pose.offset + bone`.
- Codegen: `mapDist` and `mapMaterial` take the `Pose` (or the offset) as a parameter. The march passes
  the offset from each Object's GPU entry.

This is a mechanical change to all node types in `core.slang` and `modifiers.slang`, and to the codegen
signatures. It is the cost of an explicit data flow. The march, normals and shading all call the same
`eval`, so they all get the pose the same way.

The alternative, a shader-side global that the march sets per Object, was rejected: it depends on
evaluation order, and a missed path gives a wrong pose with no error.

The movable-object path already writes per-frame data per Object (`SceneGpu` `WriteMovedObjects`), so the
span rides along the same frame data.

The CPU side (`Shape::Distance`, `Sample`, `Gradient`, used by collision baking and the CPU/GPU tests)
takes the same pose. Without one it evaluates at rest.

## Scene integration

- **Movable.** A rigged Object must have `movable = true`. `Scene::Validate` rejects a rigged Object that
  is not movable. Sun visibility already skips movable Objects, so animated shadows are traced live.
- **Collision.** Not supported for rigged Objects. `Validate` already rejects `collision && movable`, and
  a rigged Object is always movable.
- **Pose storage.** A rigged Object carries an index to its clip, the current time, and its span in the pose
  buffer. The span is allocated once per Object in `SceneGpu`.
- **Bounds.** The BVH is built over static bounds, and movable Objects are placed per frame with bounds
  from `Scene::WorldBounds`. For a rigged Object the bounds must cover every pose the clip reaches. Compute
  them per clip at load by sampling the clip (for example at 30 Hz), union the child bounds under each
  `M_j`, and pad by a small margin. Store the result in `Clip::bounds`, so the frame's bounds need no
  per-frame work.
- **Identity.** `Object` keeps its name; bone names are resolved through `Skeleton::Find`, so content code can
  write `Sdf::BoneTransform(rig.Find("mixamorig:Head"), ...)` instead of raw indices.

## Example

```cpp
RigAsset asset = LoadRigGltf("content/rigs/Armature.glb");
const Skeleton& skeleton = asset.skeleton;

uint32_t skin = scene.AddMaterial({.name = "Skin", .baseColor = {0.8f, 0.6f, 0.5f}, .roughness = 0.5f});

// The shape joins the bones' parts with SmoothUnion where they meet.
Shape hips = Sdf::BoneTransform(*skeleton.Find("mixamorig:Hips"), Sdf::Box(0.35f, 0.25f, 0.2f));
Shape spine = Sdf::BoneTransform(*skeleton.Find("mixamorig:Spine2"), Sdf::Capsule(0.15f, 0.45f));
Shape head = Sdf::BoneTransform(*skeleton.Find("mixamorig:Head"), Sdf::Sphere(0.12f).Move(0, 0.1f, 0));
Shape body = hips.SmoothUnion(spine, 0.05f).SmoothUnion(head, 0.05f);

Object hero("Hero", body, {skin});
hero.movable = true;
hero.rig = Rig{&asset, /*clip*/ 0};  // the game loop advances the clip time, see below
scene.Add(hero);
```

The `Rig` component (clip index, time, pose span) is new and sits beside `shape`, `light` and
`camera` in `Object`. The game loop owns the clock: each frame in the `RunApp` callback it advances the
rig's `time` (for example `hero.rig->time += frame.dt`, wrapped by the clip duration), and the engine samples
the clip from there. The engine does not play clips on its own.

## Open questions

None outstanding.

## Milestones

1. glTF loader for skin and clips; unit tests against `Armature.glb` (joint count 65, one clip of 195
   channels, rest pose matches the glTF node transforms).
2. `SdfNodes::BoneTransform` in C++, CPU evaluation with an explicit pose, and CPU tests of distance and
   gradient against a hand-computed rotation.
3. Slang `BoneTransform<T>` and codegen, with the `Pose` argument on `eval`.
4. `Rig` component, pose buffer in `SceneGpu`, per-clip bounds, `Scene::Validate` rules.
5. A `rig` example under `examples/` that plays one clip on `Armature.glb` with a few SDF parts per bone.
