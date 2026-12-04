// Struct layouts and constants shared by C++ and Slang.
// Layouts follow D3D constant buffer packing: a float3 is followed by a scalar, a member never
// straddles a 16-byte boundary, and every struct is a multiple of 16 bytes. C++ checks the sizes.

#ifndef SHARED_H
#define SHARED_H

#ifdef __cplusplus
#include "core/Math.h"
using uint = uint32_t;
struct uint2 {
    uint x = 0, y = 0;
};
struct uint3 {
    uint x = 0, y = 0, z = 0;
};
#define SHARED_CHECK_SIZE(type, bytes) static_assert(sizeof(type) == (bytes), #type " does not match its shader layout")
#else
#define SHARED_CHECK_SIZE(type, bytes)
#endif

static const uint kInvalidIndex = 0xFFFFFFFF;
static const uint kShadowPart = 0xFFFFFFFE;  // GpuObject.part of an Object's shadow entry

// --- Root signature ---------------------------------------------------------
// One root signature for every pass:
//   b0: root constants (up to kRootConstantCount dwords), the pass's own struct
//   b1: FrameConstants, a root CBV
// Every other resource is reached through ResourceDescriptorHeap / SamplerDescriptorHeap.
static const uint kRootConstantCount = 32;

// Fixed slots in the sampler heap.
static const uint kSamplerLinearWrap = 0;
static const uint kSamplerLinearClamp = 1;
static const uint kSamplerPointClamp = 2;
static const uint kSamplerAnisoWrap = 3;
static const uint kSamplerCount = 4;

struct FrameConstants {
    float4x4 view;
    float4x4 projection;
    float4x4 viewProjection;
    // From a point on the screen (NDC) to where it is relative to the camera: the inverse of the projection, jitter
    // included, times the view's rotation alone. Rays are made from it without the camera's position, which far from
    // the origin would cost them their precision, and shake the image as the jitter changes.
    float4x4 inverseCameraProjection;
    float3 cameraPosition;
    float time;
    float2 renderSize;
    float2 invRenderSize;

    // Environment.
    float3 sunDirection;  // towards the sun
    float fogDensity;
    float3 sunColor;      // zero when the scene has no sun
    float pixelSpreadAngle;  // radians covered by one pixel, for texture filtering
    uint lightCount;
    uint objectCount;  // Objects in the BVH: the static ones, first in objectsIndex; dynamic ones follow them
    uint objectsIndex;  // StructuredBuffer<GpuObject>
    uint skyIndex;      // Texture2D<float4>, equirectangular sky radiance with mips (core/SkyMap.h)
    float4 skyIrradiance[9];  // diffuse sky light as spherical harmonics (SkyIrradiance), rgb
    float4 background;  // drawn where no Object is, in place of the sky, when a is 1 (Environment::background)

    // The scene: bounds of every Object, and its buffers.
    float3 sceneMin;
    uint objectMaterialsIndex;  // StructuredBuffer<uint>
    float3 sceneMax;
    uint materialsIndex;  // StructuredBuffer<GpuMaterial>
    uint lightsIndex;     // StructuredBuffer<GpuLight>
    uint bvhNodesIndex;   // StructuredBuffer<GpuBvhNode>, the Object BVH over objectCount leaves
    uint posesIndex;      // StructuredBuffer<GpuBoneMatrix>, the rigged Objects' bones
    uint paramsIndex;     // StructuredBuffer<uint>, the values of the Objects' shapes' Params

    // Baked sun visibility and ambient occlusion distance of the static Objects (core/SunVisibility.h), in bricks:
    // sample i along an axis is at sunVisibilityOrigin + i / bakeInvVoxelSize, i from 0 to bakeSampleMax, and the
    // brick map (bakeMapIndex) says which atlas brick holds the samples around a point (bakedAt in march.slang).
    float3 sunVisibilityOrigin;
    // Texture3D<float2> atlas: sun visibility, AO distance; Texture3D<float> of the AO distance alone when the scene has
    // no sun (sunColor zero); kInvalidIndex when there is none.
    uint sunVisibilityIndex;
    float3 bakeSampleMax;     // the last sample along each axis
    float sunShadowStrength;  // 0 the sun casts no shadows, 1 full shadows
    // Static Objects (in the bake) and dynamic ones (traced live), as StructuredBuffer<uint> of Object indices.
    uint staticObjectsIndex;
    uint staticObjectCount;
    uint dynamicObjectsIndex;
    uint dynamicObjectCount;

    // Temporal upscaler inputs. viewProjection above includes the jitter; motion vectors use these.
    float4x4 unjitteredViewProjection;
    float4x4 previousViewProjection;  // last frame's, unjittered
    float2 jitter;                    // this frame's projection offset in pixels, (0, 0) when off
    uint previousObjectsIndex;        // StructuredBuffer<GpuObject>, last frame's placements
    uint pointVisibilityIndex;  // Texture3D<float4> atlas: the baked point lights' visibility, a slot each, or kInvalidIndex

    // What the dynamic Objects cast shadows and occlusion with, as StructuredBuffer<uint> of Object indices: the
    // shadow entry of each one whose shape has a shadow shape, and the parts of each other one.
    uint shadowObjectsIndex;
    uint shadowObjectCount;
    // BVHs over the dynamic lists, rebuilt every frame: StructuredBuffer<GpuBvhNode> over dynamicObjectCount leaves
    // (the dynamic Objects' entries) and over shadowObjectCount leaves (the shadow list's).
    uint dynamicBvhNodesIndex;
    uint shadowBvhNodesIndex;
    uint previousParamsIndex;  // StructuredBuffer<uint>, last frame's values of the Params, for motion vectors
    // Texture3D<float4> atlas beside the sun visibility's, baked when static Objects are transparent: the color the
    // sun's light keeps through them (rgb) and the nearest shadowing point light's (a, one value); kInvalidIndex for
    // none. The sun and light channels hold the shadow of the opaque Objects only.
    uint sunTintIndex;
    // Texture3D<uint>, an entry per brick of kBakeBrickCells cells a side: the atlas slot of its samples, or kBakeOutside
    // or kBakeInside for a brick whose samples are all alike and kept in no atlas.
    uint bakeMapIndex;
    float bakeInvVoxelSize;
    float3 bakeAtlasScale;  // one over the atlases' size in texels
    uint directionalVisibilityIndex;  // Texture3D<float> atlas: the baked directional light's visibility, or kInvalidIndex

    // The live directional lights, StructuredBuffer<GpuDirectionalLight>; the sun is not one of them.
    uint directionalLightsIndex;
    uint directionalLightCount;
    // The baked light's atlases beside the sun visibility's (core/SunVisibility.h), kInvalidIndex when the scene bakes
    // none: Texture3D<float3>, the light reaching a sample from the emissive static Objects and the baked point lights
    // with no slot (kBakedSlotInLight), and Texture3D<float4> its main direction, as rgb * 0.5 + 0.5: towards where most of it comes from, as long as
    // most of it comes from there (1 all from one direction, 0 from all around alike).
    uint bakedLightIndex;
    uint bakedDirectionIndex;
    // The baked lights (StructuredBuffer<GpuBakedLight> and <GpuDirectionalLight>, one at most), which shading lights
    // with from their visibility; and for csBakeSunVisibility, the emissive static Objects' surfaces in patches (StructuredBuffer<GpuEmitter>), grouped by Object (<GpuEmitterGroup>).
    uint bakedPointLightsIndex;
    uint bakedPointLightCount;
    uint bakedDirectionalLightsIndex;
    uint bakedDirectionalLightCount;
    uint emittersIndex;
    uint emitterCount;
    uint emitterGroupsIndex;
    uint emitterGroupCount;
};
SHARED_CHECK_SIZE(FrameConstants, 6 * 64 + 32 + 26 * 16);

// An Object with a shape. local -> world: position + rotate(rotation, p * scale).
struct GpuObject {
    float3 position;
    float scale;
    float4 rotation;  // quaternion (x, y, z, w)
    float3 boundsCenter;  // world space
    uint shape;
    float3 boundsHalfSize;
    uint materialsOffset;  // objectMaterials[materialsOffset + slot] is the material ID of a slot
    // A rigged Object's bones in the poses buffer, jointCount GpuBoneMatrix each: this frame's from poseOffset,
    // then last frame's for motion vectors, then the joints' rest poses. kInvalidIndex for an Object without a rig.
    uint poseOffset;
    uint jointCount;
    // The values of the Params of the Object's shape (core/Shape.h) in the params buffer, in the order of the
    // shape's layout. kInvalidIndex for an Object without any.
    uint paramsOffset;
    uint materialCount;  // the slots the Object gives a material: a slot past them shows the last
    // An Object of a shape in parts has an entry per part, one after the other, each with the part's box and the
    // rest of the Object's. object is the Object's first entry, the same for all its parts: what the Object IDs view
    // colors by. A dynamic Object whose shape has a shadow shape has one more entry after its parts, with part
    // kShadowPart: its shadow shape, which only shadows and occlusion see.
    uint part;
    uint object;
    // Nonzero when the values of the Params changed for this frame: only then can the shape have moved since last
    // frame, which the motion vectors look for.
    uint paramsChanged;
    // A transparent Object (Scene::ShadowTint): the light it lets through in shadows, as RGB8 (red lowest). 0 for an
    // opaque Object, and for a shadow entry, which casts its shadow whole. The camera sees a transparent Object in
    // csTransmit.
    uint shadowTint;
};
SHARED_CHECK_SIZE(GpuObject, 96);

// One bone of a rigged Object, as the rows of a 3x4 matrix in the Object's space. This frame's is the joint's
// displacement from the rest pose, which moves the bone's parts (bonePoint in slang/sdf/modifiers.slang).
// Last frame's maps a rest position to where the surface was, in the space the Object has this frame, so it
// carries the Object's own movement too. A rest pose is the joint's own transform in the Object's space, where the
// shape's parts are authored.
struct GpuBoneMatrix {
    float4 row0;
    float4 row1;
    float4 row2;
};
SHARED_CHECK_SIZE(GpuBoneMatrix, 48);

struct GpuMaterial {
    float3 baseColor;
    uint baseColorTexture;  // descriptor heap index of a Texture2D, kInvalidIndex for none
    float3 emissive;
    float textureScale;  // meters per texture repeat
    float metallic;      // a factor: multiplied by the ORM's blue channel
    float roughness;     // a factor: multiplied by the ORM's green channel
    uint ormTexture;     // Texture2D: R occlusion, G roughness, B metalness; kInvalidIndex for none
    uint normalTexture;  // Texture2D: tangent-space normal, OpenGL convention; kInvalidIndex for none
    // Transparency (csTransmit). baseColor above is what the surface scatters back, without what it lets through.
    float3 absorption;   // the light inside the material falls off as exp(-absorption * meters), per channel
    float pad0;
    float3 transmission;  // the share of the light that is not reflected that passes through, per channel: 0 opaque
    float pad1;
};
SHARED_CHECK_SIZE(GpuMaterial, 80);

struct GpuLight {
    float3 position;
    float range;  // fades to nothing here
    float3 color;
    float bulbRadius;  // shadow rays stop this short of the light; negative: no shadows
};
SHARED_CHECK_SIZE(GpuLight, 32);

// A baked point light (Light::baked): as GpuLight, and its slot in the point visibility channel (core/SunVisibility.h),
// from 0 to kBakedLightSlots - 1, or kBakedSlotUnshadowed or kBakedSlotInLight.
struct GpuBakedLight {
    float3 position;
    float range;
    float3 color;
    float bulbRadius;  // negative: no shadows
    uint slot;
    uint pad0;
    uint pad1;
    uint pad2;
};
SHARED_CHECK_SIZE(GpuBakedLight, 48);
static const uint kBakedLightSlots = 4;
static const uint kBakedSlotUnshadowed = 0xFFFFFFFF;  // casts no shadow: shaded unshadowed
static const uint kBakedSlotInLight = 0xFFFFFFFE;     // no slot was free: baked into the light channel

struct GpuDirectionalLight {
    float3 towardLight;
    uint castsShadows;  // nonzero when it does
    float3 color;
    float pad0;
};
SHARED_CHECK_SIZE(GpuDirectionalLight, 32);

// A patch of an emissive static Object's surface, about a voxel of the bake square (csFindEmitters): it lights the
// bake as a small flat light of area square meters, facing normal.
struct GpuEmitter {
    float3 position;
    float area;
    float3 normal;
    uint group;  // the Object entry it is on, as found; its GpuEmitterGroup once grouped
    float3 radiance;  // the material's emissive
    // Grouped: the share of its group's power (luminance of radiance * area) in it and the patches before it.
    float cumulative;
};
SHARED_CHECK_SIZE(GpuEmitter, 48);

// The patches of one emissive Object, emitters[first] to emitters[first + count - 1]: a ball around them and their
// power together (radiance * area, summed), for choosing which group a sample's rays go to.
struct GpuEmitterGroup {
    float3 center;
    float radius;
    float3 power;
    uint first;
    uint count;
    uint pad0;
    uint pad1;
    uint pad2;
};
SHARED_CHECK_SIZE(GpuEmitterGroup, 48);

// --- Acceleration (slang/accel/) -------------------------------------------

// The box of an Object's shape in the shape's own space, as its bounds function gives it (slang/accel/bounds.slang).
struct GpuLocalBounds {
    float3 lo;
    uint pad0;
    float3 hi;
    uint pad1;
};
SHARED_CHECK_SIZE(GpuLocalBounds, 32);

// The bounds pass: the Objects first to first + count of the object table.
struct BoundsConstants {
    uint objectsIndex;      // RWStructuredBuffer<GpuObject>: the pass writes boundsCenter and boundsHalfSize
    uint localBoundsIndex;  // RWStructuredBuffer<GpuLocalBounds>, one per Object
    uint posesIndex;        // StructuredBuffer<GpuBoneMatrix>, as in FrameConstants
    uint paramsIndex;       // StructuredBuffer<uint>, as in FrameConstants
    uint first;
    uint count;
    uint pad0;
    uint pad1;
};
SHARED_CHECK_SIZE(BoundsConstants, 32);

// An Object BVH (TLAS): count - 1 internal nodes, then count leaves. Node 0 is the root (a leaf when there is one
// Object). An internal node's left and right are node indices; a leaf's left is its Object (its entry in the object
// table) and its right is kInvalidIndex. The static Objects' (bvhNodesIndex, objectCount leaves) is rebuilt when they
// change; the dynamic Objects' two (dynamicBvhNodesIndex, shadowBvhNodesIndex) every frame.
struct GpuBvhNode {
    float3 min;
    uint left;
    float3 max;
    uint right;
};
SHARED_CHECK_SIZE(GpuBvhNode, 32);

// Every key is 30 Morton bits plus the leaf position as a tie-break, and each node's children share
// a longer key prefix than it does, so no path from the root is longer than this.
static const uint kBvhMaxDepth = 64;

// The build's passes (slang/accel/bvh.slang). The sort steps change only sortBlock and sortStride.
struct BvhBuildConstants {
    float3 centerMin;   // Morton codes quantize Object box centers within this box
    uint count;         // Objects, the leaves
    float3 centerScale; // 1 / the box's size per axis, 0 on a flat axis
    uint paddedCount;   // count rounded up to a power of two: the sort's size
    uint keysIndex;     // RWStructuredBuffer<uint>, paddedCount Morton codes
    uint valuesIndex;   // RWStructuredBuffer<uint>, paddedCount Object indices sorted with the codes
    uint nodesIndex;    // RWStructuredBuffer<GpuBvhNode>, 2 * count - 1
    uint parentsIndex;  // RWStructuredBuffer<uint>, a parent per node, kInvalidIndex for the root
    uint countersIndex; // RWStructuredBuffer<uint>, children refitted per internal node
    uint sortBlock;     // bitonic sort step: the size of the blocks sorted in alternating directions
    uint sortStride;    // and the distance between the elements compared
    uint nodesRawIndex; // RWByteAddressBuffer over the nodes, for the refit's atomic box reads and writes
    // StructuredBuffer<uint> of the count Objects that are the leaves; kInvalidIndex for the first count Objects of
    // the object table (the static ones).
    uint leavesIndex;
    uint pad0;
    uint pad1;
    uint pad2;
};
SHARED_CHECK_SIZE(BvhBuildConstants, 80);

// Per-tile Object lists (slang/accel/tiles.slang). A tile is one 8x8 thread group of the march
// pass. Its list is kTileListStride uints: the count, the depth its rays start at (asuint, 0 until
// csTileDepth in slang/march/march.slang sets it), then that many Object indices, nearest first.
// A list holds at most TileConstants::listSize Objects (up to kMaxTileObjects): a tile that sees more keeps the
// nearest boxes and drops the rest, and its count has kTileTruncated set. Its rays march the list alone, so an Object
// that was dropped does not show in that tile.
static const uint kTileSize = 8;
static const uint kTileListHeader = 2;
static const uint kMaxTileObjects = 64;
static const uint kTileListStride = kTileListHeader + kMaxTileObjects;
static const uint kTileTruncated = 0x80000000;  // in a list's count: the tile saw more Objects than it kept
static const uint kDefaultTileListSize = 64;

struct TileConstants {
    uint listsIndex;  // RWStructuredBuffer<uint>
    uint2 tileCount;
    float maxDistance;  // the far plane of every tile's frustum
    uint listSize;      // the most Objects a tile keeps, 1 to kMaxTileObjects
    uint pad0;
    uint pad1;
    uint pad2;
};
SHARED_CHECK_SIZE(TileConstants, 32);

// --- Sphere tracing (slang/march/march.slang) ---------------------------

// What the frame shows. The march pass writes display colors for the normal and material views.
static const uint kViewLit = 0;
static const uint kViewSteps = 1;      // step-count heatmap, 0 to maxSteps
static const uint kViewDistance = 2;   // hit distance, 0 to maxDistance
static const uint kViewNormals = 3;
static const uint kViewMaterials = 4;  // a color per material ID, blended like the materials
static const uint kViewTileObjects = 5;  // Objects in each tile's list, 0 to kMaxTileObjects; magenta where truncated

// How a hit's normal is taken. Analytic: the gradient of the distance, computed with it. Tetrahedral: the gradient
// by four taps of the distance at the corners of a tetrahedron (a finite difference), which compiles in a fraction of
// the time. The march shaders are compiled for one: NORMALS_TETRAHEDRAL is 1 for tetrahedral.
static const uint kNormalsAnalytic = 0;
static const uint kNormalsTetrahedral = 1;
static const uint kViewDepth = 6;           // upscaler input: device depth (reversed Z)
static const uint kViewMotionVectors = 7;   // upscaler input: hue is direction, brightness is length
static const uint kViewReactive = 8;        // upscaler input: reactive mask
static const uint kViewObjects = 9;         // a color per Object (its index among the Objects with shapes)
static const uint kViewParts = 10;           // a color per part of the shape (the part's number, 0 for a whole shape)
static const uint kViewCount = 11;

// Stages the march pass can skip, for profiling.
static const uint kSkipSunShadow = 1;
static const uint kSkipPointLights = 2;
static const uint kSkipAmbientOcclusion = 4;
static const uint kSkipBakedSun = 32;  // the sun shadow is traced live all the way
static const uint kSkipRayLists = 64;  // shadow rays search the BVH (or the static or dynamic list) every step
static const uint kSkipBakedAo = 128;  // ambient occlusion measures every Object live
static const uint kSkipTileDepth = 256;  // primary rays start at the camera, not at their tile's cone-marched depth
static const uint kSkipTransparency = 1024;  // transparent materials are drawn opaque
static const uint kSkipReflections = 2048;   // mirrors reflect the sky alone, as rougher surfaces do

// A surface this smooth or smoother is a mirror: csReflect traces its reflection of the scene. Rougher ones reflect
// the sky alone, blurred by roughness.
static const float kMirrorRoughness = 0.0f;

// The baked AO distance channel holds the static Objects' distance from -kAoBakeBelow to
// kAoBakeAbove meters, as 0 to 1: only the range ambientOcclusion measures (up to 0.18 m), with
// room below zero so the interpolation still reaches inside thin shapes.
static const float kAoBakeBelow = 0.025f;
static const float kAoBakeAbove = 0.2f;

// The bake is kept in bricks of kBakeBrickCells cells a side, kBakeBrickSamples samples: neighbors share the samples
// on their common face, so filtering within a brick is the same as over the whole grid. Only the bricks near the static
// Objects' surfaces keep their samples, in atlases of kBakeAtlasBricks bricks a row and a slice at most.
static const uint kBakeBrickCells = 7;
static const uint kBakeBrickSamples = 8;
static const uint kBakeAtlasBricks = 256;
// Brick map entries for bricks kept in no atlas: every sample in the open (sun 1, AO distance beyond kAoBakeAbove) or
// deep inside the static Objects (sun 0, AO distance below -kAoBakeBelow).
static const uint kBakeOutside = 0xFFFFFFFF;
static const uint kBakeInside = 0xFFFFFFFE;

struct MarchConstants {
    uint colorIndex;     // RWTexture2D<float4>, linear HDR
    uint distanceIndex;  // RWTexture2D<float>, hit distance along the ray, +inf on a miss
    uint stepsIndex;     // RWTexture2D<uint>, march steps taken
    uint maxSteps;
    float maxDistance;
    float hitEpsilon;  // a hit is a distance below hitEpsilon * t (about one pixel's footprint)
    uint depthIndex;          // RWTexture2D<float>, device depth for upscalers, 0 on a miss
    uint motionVectorsIndex;  // RWTexture2D<float2>, previous minus current pixel position, unjittered
    uint view;
    uint skip;  // kSkip* flags
    uint tileListsIndex;  // StructuredBuffer<uint>, written by the tile pass
    uint tilesPerRow;
    // csBakeSunVisibility only: the RWTexture3D<float2> atlas it writes (RWTexture3D<float>, the AO distance alone,
    // without a sun). bakeFirst: the first brick slice of a
    // csClassifyBakeBricks dispatch, the first atlas slot of a csBakeSunVisibility one.
    uint sunBakeIndex;
    uint bakeFirst;
    uint reactiveIndex;  // RWTexture2D<float>, reactive mask for upscalers: the emissive share of the color
    float aoStrength;    // scales ambient occlusion: 0 none, 1 the default
    // csBakeSunVisibility only: the RWTexture3D<float4> of the point visibility channel, kInvalidIndex when not baked.
    uint pointVisibilityBakeIndex;
    // The steps of the shadow rays traced live while shading: the sun's and the point lights'.
    uint sunShadowSteps;
    uint pointShadowSteps;
    uint aoSteps;  // ambient occlusion's distance samples along the normal
    // csBakeSunVisibility only: the RWTexture3D<float4> of the tint channel (sunTintIndex), kInvalidIndex when not baked.
    uint tintBakeIndex;
    // csMain and csTransmit: nonzero when transparent Objects are seen through (the scene has a transparent material,
    // and neither kSkipTransparency nor a debug view is on): csMain's rays pass through them, and csTransmit draws them.
    // Zero: they are drawn as opaque.
    uint seeThrough;
    // csMain and csReflect: nonzero when mirrors reflect the scene (the scene has a mirror material, and neither
    // kSkipReflections nor a debug view is on). csMain leaves a mirror's reflection out and writes, for csReflect, what
    // the reflection is multiplied by (mirrorWeightIndex) and the mirror's normal (mirrorNormalIndex).
    uint mirrors;
    // RWTexture2D<float4>: rgb what the scene's reflection is multiplied by, a what the sky's is besides.
    uint mirrorWeightIndex;
    // RWTexture2D<float4>: xyz the mirror's shading normal; w is -1 where the pixel is no mirror.
    uint mirrorNormalIndex;
    // The bake's bricks: csClassifyBakeBricks writes the brick map (RWTexture3D<uint>), counts the bricks that keep
    // their samples (RWStructuredBuffer<uint>, one) and lists them by atlas slot (RWStructuredBuffer<uint4>, each
    // brick's coordinates in the map) as far as the list reaches; csBakeSunVisibility bakes the listed ones.
    uint bakeMapUavIndex;
    uint bakeCountIndex;
    uint bakeBricksIndex;
    // csBakeSunVisibility only: the RWTexture3D<float3> and <float4> of the light channel (bakedLightIndex and
    // bakedDirectionIndex), kInvalidIndex when not baked.
    uint bakedLightBakeIndex;
    uint bakedDirectionBakeIndex;
    // csFindEmitters only: the RWStructuredBuffer<GpuEmitter> it lists patches in, as far as it reaches, counting them
    // all in bakeCountIndex; it goes over the listed bricks from atlas slot bakeFirst on.
    uint emittersUavIndex;
    // csBakeSunVisibility only: the RWTexture3D<float> of the directional visibility channel, kInvalidIndex when not baked.
    uint directionalVisibilityBakeIndex;
};
SHARED_CHECK_SIZE(MarchConstants, 128);

// --- Present (slang/post/present.slang) -----------------------------------

struct PresentConstants {
    uint colorIndex;  // Texture2D<float4>
    uint distanceIndex;  // Texture2D<float>
    uint stepsIndex;  // Texture2D<uint>
    uint view;
    float exposure;
    uint maxSteps;
    float maxDistance;
    float nearZ;
    uint depthIndex;          // Texture2D<float>
    uint motionVectorsIndex;  // Texture2D<float2>
    uint reactiveIndex;       // Texture2D<float>
    uint upscaledIndex;       // Texture2D<float4> at display size, the lit image; kInvalidIndex without an upscaler
    float2 renderScale;       // render size / display size: the render-resolution images are read scaled

    // The look. float3s start on 16-byte boundaries, as in the constant buffer's packing, so the padding
    // keeps the C++ and HLSL layouts the same.
    uint tonemap;             // kTonemapAces or kTonemapHable
    float hazeDensity;        // per meter, exponential, on hit pixels only
    float3 hazeColor;         // linear HDR, before exposure
    float saturation;         // 1 is unchanged
    float contrast;           // 1 is unchanged, around mid grey
    float sharpen;            // 0 is off; unsharp mask on the tonemapped image
    uint pad0;
    uint pad1;
    float3 lift;              // added to the display image
    uint pad2;
    float3 gain;              // multiplies the display image
    uint pad3;
};
SHARED_CHECK_SIZE(PresentConstants, 128);

static const uint kTonemapAces = 0;
static const uint kTonemapHable = 1;

#endif
