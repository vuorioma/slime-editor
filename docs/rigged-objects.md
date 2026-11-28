# Rigged objects

Status: built. The example is `examples/rig`; the tests are `tests/RigTests.cpp` and `tests/GpuShapeTests.cpp`.

A rigged object is an Object whose shape moves with a skeleton. The skeleton and its animation clips
come from a glTF file. The geometry is a shape file (see `Slang.md`) whose `Params` have `Bone` fields: the
Object binds each to a joint by name, and the file makes its parts follow them with `bonePoint`.
Materials are defined in code, as for any Object.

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
```

Loader rules:

- Joints must have scale 1 (within 0.001) at rest and in every key, or the load fails. A bone part keeps its
  distance only under rigid motion (see below).
- Nodes that are not joints but sit above them, such as Blender's `Armature` object, are folded into the
  joints below. They may have a uniform scale: it is multiplied into the translations of the joints
  under it, so the skeleton comes out in meters without scales.
- Joints keep the skin's order when it lists parents first (Blender's does), and are sorted parents
  first otherwise. A bone's index is its position in `Skeleton::joints`; shapes never write one, since Bones are
  bound by joint name.
- Translation and rotation keys are kept as separate channels, since their key times differ. LINEAR and
  STEP interpolation are followed; a CUBICSPLINE channel's values are interpolated linearly.
- A clip's keys are shifted so that the first is at time 0, so that wrapping the time by the duration
  loops cleanly.
- The rest pose is the nodes' own transforms, not the inverse bind matrices. `inverseBind` is loaded but
  the engine does not use it.
- cgltf (single header) is fetched with FetchContent.

## Bone parts

Authoring, in the shape file:

```slang
public struct Params {
    public Bone hips;
    public Bone head;
}

public static R eval<R : ISdfValue>(float3 p, Params prm) {
    BonePoint b = bonePoint(prm.head, p);              // p, taken back to where it is in the rest pose
    R skull = b.apply(sdfSphere<R>(b.p - prm.head.rest() - float3(0, 0.1, 0), 0.12, 0));
    ...
}
```

and in C++, on the Object's shape: `hero.shape->Bind("head", "mixamorig:Head");`.

Semantics. A part is authored in object space in the rig's rest pose. `Bone.rest()` is the joint's rest
position there. At render time the bone's displacement from rest is applied:

```
M_j(t) = worldPose_j(t) * inverse(worldRest_j)      // per joint, per frame, rigid
distance(p) = part.distance(inverse(M_j(t)) * p)    // the part evaluated in its rest frame
```

`bonePoint` gives the point in the rest frame, and its `apply` turns the part's gradient back with the bone
and sets the motion (see below). At rest `M_j = I`, so a rigged shape with no pose shows as the rest pose.

Each part is rigid to its bone, so where two bones meet, the parts could leave a gap or a crease. The shape
hides this itself: it joins the parts of neighboring bones with `R.opSmoothUnion` (the smoothness is the
blend radius at that joint). Smooth skinning of one surface across bones is out of scope: the blend joins
separate rigid parts, it does not deform them. A smooth union only changes the distance within its
smoothness of a seam, so parts far from a joint keep their exact shape.

## Pose delivery

Objects of one shape file share its code, so the pose cannot live in the shape. It comes from the Object
at render time.

Per frame, for each rigged Object (`RunApp`, after the update function):

1. `SamplePose` samples each track at the rig's time, composes the local transforms down the hierarchy
   to get `worldPose_j`, and returns `M_j = worldPose_j * inverse(worldRest_j)`.
2. `Renderer::PoseObject` places the Object and writes its span of the poses buffer.

```
poses buffer:  [ object 0: joints 0..N-1 now | last frame | rest pose | object 1: ... ]
               one GpuBoneMatrix (three float4 rows, 48 bytes) per joint
GpuObject:     poseOffset, jointCount   (poseOffset is kInvalidIndex without a rig)
params buffer: a Bone field is its joint's index, packed with the Object's other values
```

`Pose` (`shaders/sdf/core.slang`) holds the poses buffer's descriptor heap index and the Object's offsets,
and where its values are in the params buffer. The generated scene module binds it (`bindPose`) in the same
case that calls the shape, so no path can reach a bone part with another Object's pose. A `Bone` reads its
matrices and its rest pose through the bound `Pose`.

## Motion vectors

The upscalers need to know where each surface point was last frame. For a bone part that is known
exactly: the point's rest position, moved by last frame's bone matrix.

- The second half of an Object's span holds last frame's matrices. They are expressed in the space the
  Object has this frame, `inverse(world now) * (world last frame) * M_j(last frame)`, so they carry the
  Object's own movement as well and the march needs no previous Object table for it.
- `BonePoint.apply` sets the value's motion: `previous * rest - p`. Only `SdfSample` keeps it, so
  the distance and gradient evaluations cost nothing extra. It comes out of `mapMaterial`, which runs
  once per hit.
- A smooth operation blends the two sides' motions by the same weight as their materials, so the motion
  is continuous across a joint. A `Frame` (rotated, mirrored and so on) applied over a bone part turns the
  motion with it.

`PoseObject` must be called every frame for this to hold; `RunApp` does. Objects without a rig still
have no motion of their own in the vectors, as before.

## Scene integration

- **Movable.** A rigged Object must have `movable = true`. `Scene::Validate` rejects a rigged Object that
  is not movable. Sun visibility already skips movable Objects, so animated shadows are traced live.
- **Collision.** Not supported for rigged Objects. `Validate` already rejects `collision && movable`, and
  a rigged Object is always movable.
- **Validation.** `Validate` also rejects a rig without an asset, a clip the asset does not have, and bones
  bound on an Object without a rig. When the scene loads, a Bone that is not bound, or bound to a joint the
  rig does not have, is an error that names the field.
- **Bounds.** The shape's `bounds` function runs on the GPU every frame with the pose bound, after the bones
  upload, so it gives the box for the pose the frame draws: it moves the parts' rest positions with their
  bones (`Bone.apply`). The mannequin's joins each limb's box. Nothing is fitted to a clip in advance.
- **Identity.** `Object` keeps its name; bones are bound by joint name.

## Example

```cpp
RigAsset asset = LoadRigGltf(ENGINE_ROOT_DIR "/Armature.glb");
uint32_t skin = scene.AddMaterial({.name = "Skin", .baseColor = {0.8f, 0.6f, 0.5f}, .roughness = 0.5f});

ShapeComponent body = Shape::Load(ENGINE_ROOT_DIR "/examples/garden/shapes/body.slang");  // Params: Bone hips, head
body.Bind("hips", "mixamorig:Hips");
body.Bind("head", "mixamorig:Head");

Object hero("Hero", body, {skin});
hero.movable = true;
hero.rig = Rig{&asset, /*clip*/ 0};  // asset must outlive the Scene
uint32_t heroIndex = scene.Add(hero);

RunApp(argc, argv, scene, {}, [&](Frame& frame) {
    Rig& rig = *frame.scene.objects[heroIndex].rig;
    rig.time = std::fmod(rig.time + frame.dt, asset.clips[rig.clip].duration);
});
```

The `Rig` component (asset, clip index and time) sits beside `shape`, `light` and
`camera` in `Object`. The game loop owns the clock: `RunApp` runs a copy of the Scene, which the update
function reaches through `Frame::scene`. Each frame it advances the rig's `time`, and may change the clip
or the Object's transform; after it returns, the engine samples the clip there and places the Object. The
engine does not play clips on its own.

`examples/rig` has a whole mannequin written this way (`shapes/mannequin.slang`), with a capsule per bone
between the joints' rest positions, and plays the clip on two Objects that share the shape.
