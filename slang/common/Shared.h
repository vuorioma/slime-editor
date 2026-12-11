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

// A volume's blocks (src/Volume.h, slang/sdf/volume.slang): kVolumeBlock texels a side, each with the least and the most
// the field is, and its steepest slope, over the block and the blocks about it: what holds for any point a step of up
// to kVolumeReach texels from the block, the cubic B-spline reading two texels about it besides.
static const uint kVolumeBlock = 8;
static const uint kVolumeReach = 6;

struct GpuVolumeBlock {
    float lo;     // the field's least, 0 to 1
    float hi;     // and most
    float slope;  // its steepest slope, per repeat
    float pad0;
};
SHARED_CHECK_SIZE(GpuVolumeBlock, 16);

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
    uint objectMaterialsIndex;  // StructuredBuffer<uint>: per slot of each Object, its material ID and its Params' block (GpuObject)
    float3 sceneMax;
    uint materialsIndex;  // StructuredBuffer<GpuMaterial>
    uint lightsIndex;     // StructuredBuffer<GpuLight>
    uint bvhNodesIndex;   // StructuredBuffer<GpuBvhNode>, the Object BVH over objectCount leaves
    uint posesIndex;      // StructuredBuffer<GpuBoneMatrix>, the rigged Objects' bones
    uint paramsIndex;     // StructuredBuffer<uint>, the values of the Objects' shapes' Params

    float sunShadowStrength;  // 0 the sun casts no shadows, 1 full shadows
    // The dynamic Objects (the static ones are the BVH's leaves), as StructuredBuffer<uint> of Object indices.
    uint dynamicObjectsIndex;
    uint dynamicObjectCount;
    // What the dynamic Objects cast shadows and occlusion with, as StructuredBuffer<uint> of Object indices: the
    // shadow entry of each one whose shape has a shadow shape, and the parts of each other one.
    uint shadowObjectsIndex;
    uint shadowObjectCount;
    // BVHs over the dynamic lists, rebuilt every frame: StructuredBuffer<GpuBvhNode> over dynamicObjectCount leaves
    // (the dynamic Objects' entries) and over shadowObjectCount leaves (the shadow list's).
    uint dynamicBvhNodesIndex;
    uint shadowBvhNodesIndex;
    uint previousParamsIndex;  // StructuredBuffer<uint>, last frame's values of the Params, for motion vectors

    // Temporal upscaler inputs. viewProjection above includes the jitter; motion vectors use these.
    float4x4 unjitteredViewProjection;
    float4x4 previousViewProjection;  // last frame's, unjittered
    float2 jitter;                    // this frame's projection offset in pixels, (0, 0) when off
    uint previousObjectsIndex;        // StructuredBuffer<GpuObject>, last frame's placements

    // The directional lights, StructuredBuffer<GpuDirectionalLight>; the sun is not one of them.
    uint directionalLightsIndex;
    uint directionalLightCount;
    uint materialTexturesIndex;  // StructuredBuffer<uint>, the textures of the procedural materials (GpuMaterial)
    uint pad1;
    uint pad2;
};
SHARED_CHECK_SIZE(FrameConstants, 6 * 64 + 32 + 20 * 16);

// An Object with a shape. local -> world: position + rotate(rotation, p * scale).
struct GpuObject {
    float3 position;
    float scale;
    float4 rotation;  // quaternion (x, y, z, w)
    float3 boundsCenter;  // world space
    uint callable;  // the slot of the entry's part among the shape callables (slang/march/shapes.slang)
    float3 boundsHalfSize;
    // objectMaterials[2 * (materialsOffset + slot)] is the material ID of a slot, and the next value where the values of
    // its material's Params start, from paramsOffset (kInvalidIndex for a material without them).
    uint materialsOffset;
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
    // rgTransmit.
    uint shadowTint;
    // Nonzero when the shape's distance, an underestimate, can be much less than the true distance near its surface (a
    // displace by a volume: slang/sdf/volume.slang): a distance below a pixel's size is not yet a hit, and the march finds
    // the surface where the distance's sign changes (march in slang/march/march.slang).
    uint refineHits;
    uint pad0;
    uint pad1;
    uint pad2;
};
SHARED_CHECK_SIZE(GpuObject, 112);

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
    float metallic;
    float roughness;
    uint emissiveTexture;  // Texture2D, multiplies emissive; kInvalidIndex for none
    // A procedural material (a material file whose values depend on the point or its Params): its color, roughness,
    // metalness, emission and normal come from its code, its own callable (kCallSurface), and the values above are
    // unused. Nonzero when it is one.
    uint procedural;
    // Transparency (rgTransmit). baseColor above is what the surface scatters back, without what it lets through.
    float3 transmission;  // the share of the light that is not reflected that passes through, per channel: 0 opaque
    uint texturesOffset;  // a procedural material's textures' descriptor indices in the materialTextures buffer start here
    float cavityRadius;   // the radius its code reads (cavity) at, in meters; 0 when it reads none
    float edgeRadius;     // and (edge)
    uint callable;        // a procedural one's slot among the shape callables (src/ShapeCalls.h)
    uint pad0;
};
SHARED_CHECK_SIZE(GpuMaterial, 80);

struct GpuLight {
    float3 position;
    float range;  // fades to nothing here
    float3 color;
    float bulbRadius;  // shadow rays stop this short of the light; negative: no shadows
};
SHARED_CHECK_SIZE(GpuLight, 32);

struct GpuDirectionalLight {
    float3 towardLight;
    uint castsShadows;  // nonzero when it does
    float3 color;
    float pad0;
};
SHARED_CHECK_SIZE(GpuDirectionalLight, 32);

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
// rgTileDepth in slang/march/march.slang sets it), then that many Object indices, nearest first.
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

// What the frame shows. The march pass writes display colors for the normal and material views. Rendered (kViewLit)
// is the scene as it looks; Preview is quicker to draw: each surface's base color under the sun and the sky, with no
// shadows, occlusion, reflections or transparency.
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
static const uint kViewUv = 11;              // a checkerboard where textures are read: orange on a primitive's own UV
static const uint kViewPreview = 12;
static const uint kViewCavity = 13;          // (cavity) at kDebugCavityRadius: where dirt collects, white
static const uint kViewEdge = 14;            // (edge) at kDebugEdgeRadius: where paint wears, white
static const uint kViewCount = 15;
static const float kDebugCavityRadius = 0.1f;  // the views' radii: Slime's defaults
static const float kDebugEdgeRadius = 0.02f;

#ifdef __cplusplus
// A view's name, as the stats window and a program's own UI list them.
inline const char* ViewName(uint view) {
    static const char* names[kViewCount] = {"Rendered",      "Step count", "Hit distance",   "Normals",
                                            "Material IDs",  "Tile objects", "Depth",        "Motion vectors",
                                            "Reactive mask", "Object IDs", "Part IDs",      "UV", "Preview",
                                            "Cavity",        "Edge"};
    return view < kViewCount ? names[view] : "?";
}
#endif

// Stages the march pass can skip, for profiling.
static const uint kSkipSunShadow = 1;
static const uint kSkipPointLights = 2;
static const uint kSkipAmbientOcclusion = 4;
static const uint kSkipRayLists = 64;  // shadow rays search the BVH (or the static or dynamic list) every step
static const uint kSkipTileDepth = 256;  // primary rays start at the camera, not at their tile's cone-marched depth
static const uint kSkipTransparency = 1024;  // transparent materials are drawn opaque
static const uint kSkipReflections = 2048;   // mirrors reflect the sky alone, as rougher surfaces do

// A surface this smooth or smoother is a mirror: rgReflect traces its reflection of the scene. Rougher ones reflect
// the sky alone, blurred by roughness.
static const float kMirrorRoughness = 0.0f;

// How far ambient occlusion looks for Objects: it measures up to 0.18 m along the normal, and Objects farther away
// are never evaluated.
static const float kAoReach = 0.2f;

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
    uint reactiveIndex;  // RWTexture2D<float>, reactive mask for upscalers: the emissive share of the color
    float aoStrength;    // scales ambient occlusion: 0 none, 1 the default
    // The steps of the shadow rays traced live while shading: the sun's and the point lights'.
    uint sunShadowSteps;
    uint pointShadowSteps;
    uint aoSteps;  // ambient occlusion's distance samples along the normal
    // rgMain and rgTransmit: nonzero when transparent Objects are seen through (the scene has a transparent material,
    // and neither kSkipTransparency nor a debug view is on): rgMain's rays pass through them, and rgTransmit draws them.
    // Zero: they are drawn as opaque.
    uint seeThrough;
    // rgMain and rgReflect: nonzero when mirrors reflect the scene (the scene has a mirror material, and neither
    // kSkipReflections nor a debug view is on). rgMain leaves a mirror's reflection out and writes, for rgReflect, what
    // the reflection is multiplied by (mirrorWeightIndex) and the mirror's normal (mirrorNormalIndex).
    uint mirrors;
    // RWTexture2D<float4>: rgb what the scene's reflection is multiplied by, a what the sky's is besides.
    uint mirrorWeightIndex;
    // RWTexture2D<float4>: xyz the mirror's shading normal; w is -1 where the pixel is no mirror.
    uint mirrorNormalIndex;
    // rgMain: RWTexture2D<uint>, the Object entry each pixel's ray hits first (GpuObject::object, its Object's first
    // entry), kInvalidIndex on a miss: what picking reads.
    uint objectIdIndex;
    uint pad1;
    uint pad2;
};
SHARED_CHECK_SIZE(MarchConstants, 96);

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
    uint viewX;               // the view's top left in the back buffer, which SV_Position counts from
    uint viewY;
    float3 lift;              // added to the display image
    uint pad2;
    float3 gain;              // multiplies the display image
    uint pad3;
};
SHARED_CHECK_SIZE(PresentConstants, 128);

static const uint kTonemapAces = 0;
static const uint kTonemapHable = 1;

#endif
