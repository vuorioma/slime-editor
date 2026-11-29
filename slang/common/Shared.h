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
    float4x4 inverseViewProjection;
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
    uint objectCount;  // Objects in the BVH: the static ones, first in objectsIndex; movable ones follow them
    uint objectsIndex;  // StructuredBuffer<GpuObject>
    uint skyIndex;      // Texture2D<float4>, equirectangular sky radiance with mips (core/SkyMap.h)
    float4 skyIrradiance[9];  // diffuse sky light as spherical harmonics (SkyIrradiance), rgb

    // The scene: bounds of every Object, and its buffers.
    float3 sceneMin;
    uint objectMaterialsIndex;  // StructuredBuffer<uint>
    float3 sceneMax;
    uint materialsIndex;  // StructuredBuffer<GpuMaterial>
    uint lightsIndex;     // StructuredBuffer<GpuLight>
    uint bvhNodesIndex;   // StructuredBuffer<GpuBvhNode>, the Object BVH over objectCount leaves
    uint posesIndex;      // StructuredBuffer<GpuBoneMatrix>, the rigged Objects' bones
    uint paramsIndex;     // StructuredBuffer<uint>, the values of the Objects' shapes' Params

    // Baked sun visibility and ambient occlusion distance of the static Objects (core/SunVisibility.h):
    // texture coordinates are (p - sunVisibilityOrigin) * sunVisibilityScale.
    float3 sunVisibilityOrigin;
    uint sunVisibilityIndex;  // Texture3D<float2>: sun visibility, AO distance; kInvalidIndex when there is none
    float3 sunVisibilityScale;
    float sunShadowStrength;  // 0 the sun casts no shadows, 1 full shadows
    // Static Objects (in the bake) and movable ones (traced live), as StructuredBuffer<uint> of Object indices.
    uint staticObjectsIndex;
    uint staticObjectCount;
    uint movableObjectsIndex;
    uint movableObjectCount;

    // Temporal upscaler inputs. viewProjection above includes the jitter; motion vectors use these.
    float4x4 unjitteredViewProjection;
    float4x4 previousViewProjection;  // last frame's, unjittered
    float2 jitter;                    // this frame's projection offset in pixels, (0, 0) when off
    uint previousObjectsIndex;        // StructuredBuffer<GpuObject>, last frame's placements
    uint pad3;
};
SHARED_CHECK_SIZE(FrameConstants, 6 * 64 + 32 + 19 * 16);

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
    // colors by.
    uint part;
    uint object;
    uint pad0;
    uint pad1;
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
};
SHARED_CHECK_SIZE(GpuMaterial, 48);

struct GpuLight {
    float3 position;
    float range;  // fades to nothing here
    float3 color;
    float bulbRadius;  // shadow rays stop this short of the light; negative: no shadows
};
SHARED_CHECK_SIZE(GpuLight, 32);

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

// The Object BVH (TLAS): objectCount - 1 internal nodes, then objectCount leaves. Node 0 is the
// root (a leaf when there is one Object). An internal node's left and right are node indices; a
// leaf's left is its Object and its right is kInvalidIndex.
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
};
SHARED_CHECK_SIZE(BvhBuildConstants, 64);

// Per-tile Object lists (slang/accel/tiles.slang). A tile is one 8x8 thread group of the march
// pass. Its list is kTileListStride uints: the count, the depth its rays start at (asuint, 0 until
// csTileDepth in slang/march/march.slang sets it), then that many Object indices, nearest first.
static const uint kTileSize = 8;
static const uint kTileListHeader = 2;
static const uint kMaxTileObjects = 63;
static const uint kTileListStride = kTileListHeader + kMaxTileObjects;
static const uint kTileOverflow = 0xFFFFFFFF;  // the count of a tile with too many Objects: march searches the BVH

struct TileConstants {
    uint listsIndex;  // RWStructuredBuffer<uint>
    uint2 tileCount;
    float maxDistance;  // the far plane of every tile's frustum
};
SHARED_CHECK_SIZE(TileConstants, 16);

// --- Sphere tracing (slang/march/march.slang) ---------------------------

// What the frame shows. The march pass writes display colors for the normal and material views.
static const uint kViewLit = 0;
static const uint kViewSteps = 1;      // step-count heatmap, 0 to maxSteps
static const uint kViewDistance = 2;   // hit distance, 0 to maxDistance
static const uint kViewNormals = 3;
static const uint kViewMaterials = 4;  // a color per material ID, blended like the materials
static const uint kViewTileObjects = 5;  // Objects in each tile's list, 0 to kMaxTileObjects

// How a hit's normal is taken. Analytic: the gradient of the distance, computed with it. Tetrahedral: the gradient
// by four taps of the distance at the corners of a tetrahedron (a finite difference).
static const uint kNormalsAnalytic = 0;
static const uint kNormalsTetrahedral = 1;
static const uint kViewDepth = 6;           // upscaler input: device depth (reversed Z)
static const uint kViewMotionVectors = 7;   // upscaler input: hue is direction, brightness is length
static const uint kViewReactive = 8;        // upscaler input: reactive mask
static const uint kViewObjects = 9;         // a color per Object (its index among the Objects with shapes)
static const uint kViewCount = 10;

// Stages the march pass can skip, for profiling.
static const uint kSkipSunShadow = 1;
static const uint kSkipPointLights = 2;
static const uint kSkipAmbientOcclusion = 4;
static const uint kSkipTileLists = 8;  // primary rays search the BVH instead of their tile's list
static const uint kSkipBakedSun = 32;  // the sun shadow is traced live all the way
static const uint kSkipRayLists = 64;  // shadow rays search the BVH (or the static or movable list) every step
static const uint kSkipBakedAo = 128;  // ambient occlusion measures every Object live
static const uint kSkipTileDepth = 256;  // primary rays start at the camera, not at their tile's cone-marched depth

// The baked AO distance channel holds the static Objects' distance from -kAoBakeBelow to
// kAoBakeAbove meters, as 0 to 1: only the range ambientOcclusion measures (up to 0.18 m), with
// room below zero so the interpolation still reaches inside thin shapes.
static const float kAoBakeBelow = 0.025f;
static const float kAoBakeAbove = 0.2f;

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
    // csBakeSunVisibility only: the RWTexture3D<float> it writes, and the first slice of this dispatch.
    uint sunBakeIndex;
    uint sunBakeFirstSlice;
    uint reactiveIndex;  // RWTexture2D<float>, reactive mask for upscalers: the emissive share of the color
    float aoStrength;    // scales ambient occlusion: 0 none, 1 the default
    uint normalMode;     // kNormals*: how a hit's normal is taken
};
SHARED_CHECK_SIZE(MarchConstants, 68);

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
    float fogDensity;         // per meter, exponential, on hit pixels only
    float3 fogColor;          // linear HDR, before exposure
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
