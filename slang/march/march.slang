// Sphere traces the scene, one thread per pixel, and shades the hit.
//
// The scene is every Object in the objects buffer, each a shape from the generated `scene`
// module placed by its transform. A thread group is one tile: its primary rays step by the nearest
// Object in the tile's list (slang/accel/tiles.slang), held in group shared memory. Shadow rays
// leave the tile's frustum: each walks the Object BVH once against its segment for a short list of
// its own (RayList), and occlusion samples search the BVH. Either way, Objects
// whose bounds are no nearer than the best so far are skipped. The sun shadow is traced live for its first stretch and read
// from baked sun visibility after that (sunShadow); ambient occlusion reads the static Objects'
// baked distance (ambientOcclusion). csBakeSunVisibility at the end bakes both.
// Shading follows sdf-demo's shader: sun and point lights with soft shadows, sky light with
// ambient occlusion, fog; plus PBR materials, blended by MaterialSet, textured triplanar. The
// sky is an HDR image: diffuse light from its spherical harmonics, reflections from its mips. Mirrors
// (kMirrorRoughness) reflect the scene instead, traced by csReflect.

#include "common/Shared.h"

import scene;
import sdf.core;
import shade.brdf;

ConstantBuffer<MarchConstants> g_pass : register(b0);
ConstantBuffer<FrameConstants> g_frame : register(b1);

// --- Objects -------------------------------------------------------------------

float3 rotate(float4 q, float3 v) {
    return v + 2.0 * cross(q.xyz, cross(q.xyz, v) + q.w * v);
}

float3 rotateInverse(float4 q, float3 v) {
    return rotate(float4(-q.xyz, q.w), v);
}

GpuObject loadObject(uint index) {
    StructuredBuffer<GpuObject> objects = ResourceDescriptorHeap[g_frame.objectsIndex];
    return objects[index];
}

float3 toLocal(GpuObject o, float3 p) {
    return rotateInverse(o.rotation, p - o.position) / o.scale;
}

// Where a rigged Object's bones are, at rest for every other Object, and where the values of its shape's Params are.
Pose objectPose(GpuObject o) {
    Pose pose = Pose.rest();
    if (o.poseOffset != kInvalidIndex) {
        pose.buffer = g_frame.posesIndex;
        pose.offset = o.poseOffset;
        pose.previousOffset = o.poseOffset + o.jointCount;
        pose.restOffset = o.poseOffset + 2 * o.jointCount;
    }
    if (o.paramsOffset != kInvalidIndex) {
        pose.params = g_frame.paramsIndex;
        pose.paramsOffset = o.paramsOffset;
    }
    return pose;
}

// The Object's pose as it was last frame: last frame's bones and values of its Params.
Pose previousObjectPose(GpuObject o) {
    Pose pose = objectPose(o);
    pose.offset = pose.previousOffset;
    if (o.paramsOffset != kInvalidIndex) pose.params = g_frame.previousParamsIndex;
    return pose;
}

float objectDistance(GpuObject o, float3 p) {
    return mapDist(o.shape, o.part, toLocal(o, p), objectPose(o)) * o.scale;
}

float boxDistance(float3 p, float3 lo, float3 hi) {
    return sdBox(p - (lo + hi) * 0.5, (hi - lo) * 0.5);
}

// --- Tile lists ------------------------------------------------------------------

// The tile's Objects and start depth, loaded by the group at the start of csMain and csTransmit. Its rays see these
// alone. gs_tileTruncated: the tile saw more Objects than it kept. With g_pass.seeThrough, the transparent Objects
// (shadowTint) are listed apart, up to kMaxTileGlass of them (more are listed as opaque): csMain's rays pass straight
// through them, and csTransmit draws them over what csMain drew. gs_glassCount may count past kMaxTileGlass.
static const uint kMaxTileGlass = 16;
groupshared uint gs_tileCount;
groupshared bool gs_tileTruncated;
groupshared float gs_tileStart;
groupshared uint gs_tileIndices[kMaxTileObjects];
groupshared GpuObject gs_tileObjects[kMaxTileObjects];
groupshared uint gs_glassCount;
groupshared uint gs_glassIndices[kMaxTileGlass];
groupshared GpuObject gs_glassObjects[kMaxTileGlass];

void loadTile(uint2 tile, uint thread) {
    StructuredBuffer<uint> lists = ResourceDescriptorHeap[g_pass.tileListsIndex];
    uint base = (tile.y * g_pass.tilesPerRow + tile.x) * kTileListStride;
    uint header = lists[base];
    uint count = header & ~kTileTruncated;
    if (g_pass.seeThrough == 0) {
        if (thread == 0) {
            gs_tileStart = asfloat(lists[base + 1]);
            gs_tileCount = count;
            gs_tileTruncated = (header & kTileTruncated) != 0;
            gs_glassCount = 0;
        }
        for (uint i = thread; i < count; i += kTileSize * kTileSize) {
            uint index = lists[base + kTileListHeader + i];
            gs_tileIndices[i] = index;
            gs_tileObjects[i] = loadObject(index);
        }
        return;
    }
    if (thread == 0) {
        gs_tileStart = asfloat(lists[base + 1]);
        gs_tileCount = 0;
        gs_tileTruncated = (header & kTileTruncated) != 0;
        gs_glassCount = 0;
    }
    GroupMemoryBarrierWithGroupSync();
    for (uint i = thread; i < count; i += kTileSize * kTileSize) {
        uint index = lists[base + kTileListHeader + i];
        GpuObject o = loadObject(index);
        uint at;
        if (o.shadowTint != 0) {
            InterlockedAdd(gs_glassCount, 1, at);
            if (at < kMaxTileGlass) {
                gs_glassIndices[at] = index;
                gs_glassObjects[at] = o;
                continue;
            }
        }
        InterlockedAdd(gs_tileCount, 1, at);
        gs_tileIndices[at] = index;
        gs_tileObjects[at] = o;
    }
}

// Where a distance query looks for Objects (objectsDistance).
static const uint kSourceAll = 0;      // every Object, through the static and the dynamic BVHs
static const uint kSourceStatic = 1;   // the static Objects' list: the sun visibility bake
static const uint kSourceDynamic = 2;  // the dynamic Objects, through their BVH: live, on top of the bake
static const uint kSourceRayList = 3;  // a shadow ray's own list
static const uint kSourceTile = 4;     // the tile's list in group shared memory
static const uint kSourceShadows = 5;     // what the dynamic Objects cast shadows with (shadow entries, or parts), through their BVH
static const uint kSourceAllShadows = 6;  // the static BVH, then kSourceShadows
static const uint kSourceSingle = 7;      // one entry (objectsDistance's single): inside a transparent Object
static const uint kSourceTileGlass = 8;   // the tile's transparent Objects (csTransmit)

// Which Objects a shadow ray sees: every one, the static ones, or the dynamic ones, the dynamic ones as they cast
// shadows (kSourceShadows).
static const uint kShadowAll = kSourceAllShadows;
static const uint kShadowStatic = kSourceStatic;
static const uint kShadowDynamic = kSourceShadows;

// Whether an entry is Object self's shadow entry, which does not shadow the Object itself: its capsules or boxes
// would shadow the surface from inside. self is kInvalidIndex for a point on no Object.
bool ownShadowEntry(GpuObject o, uint self) {
    return o.part == kShadowPart && o.object == self;
}

// --- Shadow ray lists ------------------------------------------------------------

// The Objects one shadow ray can see, gathered when it starts so its steps don't search the BVH
// (or the static or dynamic list) again: those whose bounds come within reach of the ray's
// segment. A count of kRayListOverflow means there were too many, and the steps search as before.
static const uint kRayListMax = 16;
static const uint kRayListOverflow = 0xFFFFFFFF;

struct RayList {
    uint count;
    uint indices[kRayListMax];
};

// Whether the segment from origin along direction to tEnd passes through the box grown by reach.
bool segmentTouchesBox(float3 origin, float3 invDirection, float tEnd, float3 lo, float3 hi, float reach) {
    float3 t0 = (lo - reach - origin) * invDirection;
    float3 t1 = (hi + reach - origin) * invDirection;
    float3 near = min(t0, t1);
    float3 far = max(t0, t1);
    return max(max(max(near.x, near.y), near.z), 0.0) <= min(min(min(far.x, far.y), far.z), tEnd);
}

RayList emptyRayList() {
    RayList list;
    list.count = 0;
    list.indices[0] = 0;  // unread, but Slang only sees conditionally written arrays as initialized after a plain write
    return list;
}

// False when the list overflows.
bool rayListAdd(inout RayList list, uint index) {
    if (list.count == kRayListMax) {
        list.count = kRayListOverflow;
        return false;
    }
    list.indices[list.count++] = index;
    return true;
}

// Adds the leaves of a BVH (nodesIndex, over leafCount leaves) that the segment touches, walking it once: subtrees
// whose boxes it misses are skipped. self's shadow entry is left out.
void addBvhObjects(inout RayList list, float3 origin, float3 invDirection, float tEnd, float reach, uint nodesIndex, uint leafCount,
                   uint self) {
    if (leafCount == 0 || list.count == kRayListOverflow) return;

    StructuredBuffer<GpuBvhNode> nodes = ResourceDescriptorHeap[nodesIndex];
    uint leafStart = leafCount - 1;
    uint stack[kBvhMaxDepth];
    stack[0] = 0;
    uint stackSize = 0;
    uint node = 0;
    while (true) {
        GpuBvhNode n = nodes[node];
        if (segmentTouchesBox(origin, invDirection, tEnd, n.min, n.max, reach)) {
            if (node < leafStart) {
                stack[stackSize++] = n.right;
                node = n.left;
                continue;
            }
            if (self == kInvalidIndex || !ownShadowEntry(loadObject(n.left), self))
                if (!rayListAdd(list, n.left)) return;
        }
        if (stackSize == 0) break;
        node = stack[--stackSize];
    }
}

// Adds the Objects of a flat list (StructuredBuffer<uint> of Object indices) that the segment touches, but for
// self's shadow entry.
void addListObjects(inout RayList list, float3 origin, float3 invDirection, float tEnd, float reach, uint listIndex, uint count, uint self) {
    if (list.count == kRayListOverflow) return;
    StructuredBuffer<uint> objects = ResourceDescriptorHeap[listIndex];
    for (uint i = 0; i < count; ++i) {
        GpuObject o = loadObject(objects[i]);
        if (ownShadowEntry(o, self)) continue;
        if (!segmentTouchesBox(origin, invDirection, tEnd, o.boundsCenter - o.boundsHalfSize, o.boundsCenter + o.boundsHalfSize, reach))
            continue;
        if (!rayListAdd(list, objects[i])) break;
    }
}

// A flat list of Objects filtered against the segment.
RayList gatherList(float3 origin, float3 invDirection, float tEnd, float reach, uint listIndex, uint count, uint self) {
    RayList list = emptyRayList();
    addListObjects(list, origin, invDirection, tEnd, reach, listIndex, count, self);
    return list;
}

RayList gatherShadowObjects(float3 origin, float3 direction, float tEnd, float reach, uint objects, uint self) {
    float3 invDirection = 1.0 / direction;
    if (objects == kShadowStatic)
        return gatherList(origin, invDirection, tEnd, reach, g_frame.staticObjectsIndex, g_frame.staticObjectCount, self);
    // The static Objects' BVH, then the shadow list's.
    RayList list = emptyRayList();
    if (objects != kShadowDynamic) addBvhObjects(list, origin, invDirection, tEnd, reach, g_frame.bvhNodesIndex, g_frame.objectCount, kInvalidIndex);
    addBvhObjects(list, origin, invDirection, tEnd, reach, g_frame.shadowBvhNodesIndex, g_frame.shadowObjectCount, self);
    return list;
}

// --- Distance queries --------------------------------------------------------------

// The nearest surface to p among a source's Objects, and the Object it belongs to (kInvalidIndex
// when there is none); rays is the list for kSourceRayList. Objects whose boxes are no nearer than
// the best so far are skipped: a box contains its shape, so it is never farther than it. The search
// starts with reach as the best: nothing farther is evaluated, and reach is returned when nothing is nearer.
// self's shadow entry is skipped (ownShadowEntry), and so are the transparent Objects with skipTransparent. nearestTint
// is the nearest's shadowTint (0 when it is opaque).
//
// Every distance query of the scene comes through this one call of objectDistance. DXIL inlines
// everything, so the scene's distance code (mapDist: a branch for every shape) is compiled once
// per call site: keep calls of this few, and call it from loops rather than several times in a row.
float objectsDistance(float3 p, uint source, RayList rays, out uint nearest, out uint nearestTint, float reach, uint self,
                      bool skipTransparent = false, uint single = kInvalidIndex) {
    float best = reach;
    nearest = kInvalidIndex;
    nearestTint = 0;

    // Where the static Objects' BVH is searched, the dynamic Objects' follows: over the dynamic list, or over the
    // shadow list for shadows. The dynamic or shadow sources search that one alone; the others are flat lists.
    bool shadows = source == kSourceShadows || source == kSourceAllShadows;
    bool searchBvh = source == kSourceAll || source == kSourceAllShadows;
    bool dynamicTree = searchBvh || source == kSourceDynamic || source == kSourceShadows;
    uint dynamicLeaves = !dynamicTree ? 0 : shadows ? g_frame.shadowObjectCount : g_frame.dynamicObjectCount;
    uint count = dynamicTree                    ? 0
                 : source == kSourceStatic      ? g_frame.staticObjectCount
                 : source == kSourceRayList     ? rays.count
                 : source == kSourceTile        ? gs_tileCount
                 : source == kSourceSingle      ? 1
                 : source == kSourceTileGlass   ? min(gs_glassCount, kMaxTileGlass)
                                                : 0;
    StructuredBuffer<uint> list = ResourceDescriptorHeap[g_frame.staticObjectsIndex];
    uint next = 0;

    // The trees, the static one first, each the nearer child first. inDynamic says which is walked. Children still
    // to visit, with their box distances: one per level at most. (stack[0] is unread, but Slang only sees
    // conditionally written arrays as initialized after a plain write.)
    StructuredBuffer<GpuBvhNode> staticNodes = ResourceDescriptorHeap[g_frame.bvhNodesIndex];
    StructuredBuffer<GpuBvhNode> dynamicNodes = ResourceDescriptorHeap[shadows ? g_frame.shadowBvhNodesIndex : g_frame.dynamicBvhNodesIndex];
    bool inDynamic = !(searchBvh && g_frame.objectCount > 0);
    bool bvh = !inDynamic || dynamicLeaves > 0;
    uint leafStart = inDynamic ? dynamicLeaves - 1 : g_frame.objectCount - 1;
    uint stack[kBvhMaxDepth];
    float stackDistances[kBvhMaxDepth];
    stack[0] = 0;
    stackDistances[0] = 0.0;
    uint stackSize = 0;
    uint node = 0;
    bool haveNode = true;

    while (true) {
        // The next candidate: from the trees, the next leaf whose box may hold something nearer than
        // the best; otherwise the list's next entry.
        uint candidate = kInvalidIndex;
        GpuObject o = {};
        if (bvh) {
            while (candidate == kInvalidIndex) {
                while (!haveNode && stackSize > 0) {
                    --stackSize;
                    haveNode = stackDistances[stackSize] < best;
                    node = stack[stackSize];
                }
                if (!haveNode) {
                    // The static tree is spent: on to the dynamic one, from its root.
                    if (inDynamic || dynamicLeaves == 0) break;
                    inDynamic = true;
                    leafStart = dynamicLeaves - 1;
                    node = 0;
                    haveNode = true;
                    continue;
                }
                haveNode = false;
                GpuBvhNode n = inDynamic ? dynamicNodes[node] : staticNodes[node];
                if (node >= leafStart) {
                    candidate = n.left;
                } else {
                    GpuBvhNode a = inDynamic ? dynamicNodes[n.left] : staticNodes[n.left];
                    GpuBvhNode b = inDynamic ? dynamicNodes[n.right] : staticNodes[n.right];
                    float da = boxDistance(p, a.min, a.max);
                    float db = boxDistance(p, b.min, b.max);
                    float dFar = max(da, db);
                    if (dFar < best) {
                        stack[stackSize] = da <= db ? n.right : n.left;
                        stackDistances[stackSize] = dFar;
                        ++stackSize;
                    }
                    if (min(da, db) < best) {
                        node = da <= db ? n.left : n.right;
                        haveNode = true;
                    }
                }
            }
            if (candidate != kInvalidIndex) {
                o = loadObject(candidate);
            } else {
                bvh = false;  // the trees are spent; a source that walks them has no list
            }
        }
        if (candidate == kInvalidIndex) {
            if (next >= count) break;
            if (source == kSourceTile) {
                candidate = gs_tileIndices[next];
                o = gs_tileObjects[next];
            } else if (source == kSourceTileGlass) {
                candidate = gs_glassIndices[next];
                o = gs_glassObjects[next];
            } else {
                candidate = source == kSourceRayList ? rays.indices[next] : source == kSourceSingle ? single : list[next];
                o = loadObject(candidate);
            }
            ++next;
        }

        if (sdBox(p - o.boundsCenter, o.boundsHalfSize) >= best || ownShadowEntry(o, self) || (skipTransparent && o.shadowTint != 0))
            continue;
        float d = objectDistance(o, p);
        if (d < best) {
            best = d;
            nearest = candidate;
            nearestTint = o.shadowTint;
        }
    }
    return best;
}

float objectsDistance(float3 p, uint source, float reach = kSdfFar, uint self = kInvalidIndex) {
    uint unused, unusedTint;
    return objectsDistance(p, source, emptyRayList(), unused, unusedTint, reach, self);
}

// Distances along the ray where it enters and leaves the scene bounds (enter > leave: it misses).
float2 sceneRange(float3 origin, float3 direction) {
    float3 inv = 1.0 / direction;
    float3 t0 = (g_frame.sceneMin - origin) * inv;
    float3 t1 = (g_frame.sceneMax - origin) * inv;
    float3 near = min(t0, t1);
    float3 far = max(t0, t1);
    return float2(max(max(near.x, near.y), near.z), min(min(far.x, far.y), far.z));
}

// --- Marching ------------------------------------------------------------------

struct Hit {
    bool hit;
    float t;
    uint steps;
    uint object;  // the Object hit, kInvalidIndex on a miss
};

// From tStart to tEnd through source's Objects (the tile's rays are free of surfaces before gs_tileStart,
// csTileDepth). travelled is how far the ray came before origin, which the hit tolerance grows with. With
// kSourceSingle, the ray is inside entry single and looks for where it leaves it, coarsely: only the length of the way
// through is wanted (for absorption), and each step evaluates the whole shape, so the ray takes at least kInsideStep at
// a time and kInsideSteps steps at most, and the leaving is where it first finds itself outside. A ray still inside
// after them has gone its last step's distance on: as far as the surface was then, at least. With skipTransparent, the
// transparent Objects are not seen.
static const float kInsideStep = 0.02;
static const uint kInsideSteps = 24;
Hit march(float3 origin, float3 direction, float tStart, float tEnd, uint source, uint single, float travelled,
          bool skipTransparent = false) {
    float2 range = sceneRange(origin, direction);
    float t = max(max(range.x, 0.0), tStart);
    tEnd = min(range.y, tEnd);

    Hit result;
    result.hit = false;
    result.steps = 0;
    result.object = kInvalidIndex;
    bool inside = source == kSourceSingle;
    uint maxSteps = inside ? kInsideSteps : g_pass.maxSteps;
    for (uint i = 0; i < maxSteps && t < tEnd; ++i) {
        result.steps = i + 1;
        uint nearest, unusedTint;
        float d = objectsDistance(origin + direction * t, source, emptyRayList(), nearest, unusedTint, kSdfFar, kInvalidIndex, skipTransparent,
                                  single);
        // Inside, the distance to the surface is positive while within and negative once out.
        if (inside) d = -d;
        if (d < max(g_pass.hitEpsilon * (travelled + t), 1e-4)) {
            result.hit = true;
            result.object = nearest;
            break;
        }
        t += inside ? max(d, kInsideStep) : d;
    }
    result.t = t;
    return result;
}

// The ith corner of the tetrahedron that gradients are taken over: (1,-1,-1), (-1,-1,1), (-1,1,-1), (1,1,1).
float3 tetrahedronCorner(uint i) {
    return float3(i == 0 || i == 3 ? 1.0 : -1.0, i >= 2 ? 1.0 : -1.0, i == 1 || i == 3 ? 1.0 : -1.0);
}

// The gradient of one Object's distance at local in its own space (xyz), and the distance there (w), for one of its
// poses: by automatic differentiation (mapGradient), or with NORMALS_TETRAHEDRAL by the tetrahedral finite difference
// over the step h, which compiles in a fraction of the time (kNormals* in common/Shared.h). The tetrahedral one takes one
// tap per pass of a loop, so the shape code is compiled once rather than four times.
float4 shapeGradient(GpuObject o, float3 local, float h, Pose pose) {
#if NORMALS_TETRAHEDRAL
    // The corners sum to zero and their outer products to 4 I, so the taps weighted by the corners sum to 4 h times the
    // gradient, and their mean is the distance at local, both up to h squared.
    float4 sum = 0;
    [loop]
    for (uint i = 0; i < 4; ++i) {
        float3 k = tetrahedronCorner(i);
        float d = mapDist(o.shape, o.part, local + k * h, pose);
        sum += float4(k * d, d);
    }
    return float4(sum.xyz / (4.0 * h), 0.25 * sum.w);
#else
    return mapGradient(o.shape, o.part, local, pose);
#endif
}

// The normal of one Object at local, in world space, with the gradient over the step h (shapeGradient).
//
// With motion, previousLocal is where the surface at local, a point of this frame's shape, was last frame, in the
// Object's space, for an Object whose Params changed for this frame (local otherwise): one Newton step along last
// frame's gradient by how much the distance changed since. (Not by last frame's distance: the march stops short of the
// surface, and that would read as motion.) It sees the surface move along its normal, which is how its outline moves,
// and not slide along itself. A step longer than kMaxShapeMotion (in the shape's meters) is not onto the same surface,
// and gives no motion. A rigged Object's bones give the exact motion of the surface (mapMaterial), which the estimate
// falls far short of on limbs moving across the view. Both frames' gradients come from one call in a loop, as each call
// compiles the scene's shape code again.
static const float kMaxShapeMotion = 0.5;
float3 objectNormal(GpuObject o, float3 local, float h, bool motion, out float3 previousLocal) {
    bool changed = motion && o.paramsOffset != kInvalidIndex && o.paramsChanged != 0;
    float4 now = 0;
    float4 before = 0;
    [loop]
    for (uint frame = 0; frame < (changed ? 2u : 1u); ++frame) {
        float4 g = shapeGradient(o, local, h, frame == 0 ? objectPose(o) : previousObjectPose(o));
        if (frame == 0) now = g;
        else before = g;
    }
    previousLocal = local;
    float change = before.w - now.w;
    float g2 = dot(before.xyz, before.xyz);
    if (changed && change != 0.0 && abs(change) <= kMaxShapeMotion && g2 >= 1e-8) previousLocal = local - before.xyz * (change / g2);
    return normalize(rotate(o.rotation, now.xyz));
}

float3 objectNormal(GpuObject o, float3 local, float h) {
    float3 unused;
    return objectNormal(o, local, h, false, unused);
}

// --- Lighting (ported from sdf-demo/sdf/SdfShader.cs) ----------------------------

// Soft shadow along direction up to tEnd through the chosen Objects; larger k gives sharper
// shadows. The penumbra estimate uses the previous step's distance as well (Inigo Quilez's improved
// soft shadows). tOffset measures the penumbra as if the ray had started that much earlier. self is the Object the ray
// leaves, whose shadow entry it does not see.
//
// Transparent Objects (shadowTint): with tinted (the bake), they cast no penumbra, and a ray that comes within
// kTintReach of one passes on through it, its light taking on the entry's tint, once per entry. Otherwise (live rays)
// they are not seen at all, and cast no shadow. Returns the tint (rgb) and the opaque Objects' shadow (a).
// With kSkipTransparency, transparent Objects shadow like opaque ones.
static const float kTintReach = 0.02;
float3 unpackTint(uint tint) {
    return float3(tint & 255, (tint >> 8) & 255, tint >> 16) / 255.0;
}
// With a plane (a unit normal, and origin's distance above it: the bake's, for the surface a sample sits on), the ray
// leaves that surface out of its penumbra: where the nearest distance is no nearer than the plane, it is the surface
// itself, which would darken light from near its horizon, in rings as the steps fall differently. Nearer, something
// else is (a wall meeting a floor), and shadows as before.
//
// The penumbra is a cone from origin that widens by 1 / k a meter. With a light's radius (lightRadius at lightDistance
// along the ray: a point light's bulb, an emitter patch), it narrows again towards the light, down to the light's
// size: what is next to a light shadows only as much of it as it covers. Without, a lamp's fitting next to its bulb
// would darken a wide ring of floor, in bands as the steps fall differently near it.
float4 softShadow(float3 origin, float3 direction, float tEnd, float k, uint maxSteps, float maxStep, uint objects,
                  uint self, bool tinted, float tOffset = 0.0, float3 plane = float3(0.0), float planeDistance = 0.0,
                  float lightDistance = 0.0, float lightRadius = -1.0) {
    bool ownSurface = any(plane != 0.0);
    float rise = dot(plane, direction);
    // An Object farther than (tEnd + tOffset) / k from the whole ray never has k * h / travelled
    // below 1, so it cannot darken the penumbra and is left out.
    RayList list = emptyRayList();
    list.count = kRayListOverflow;
    if ((g_pass.skip & kSkipRayLists) == 0) {
        list = gatherShadowObjects(origin, direction, tEnd, (tEnd + tOffset) / k, objects, self);
        if (list.count == 0) return float4(1.0);
    }
    // Without a list of its own, the ray searches all of its Objects at every step.
    uint source = list.count == kRayListOverflow ? objects : kSourceRayList;

    bool seeThrough = (g_pass.skip & kSkipTransparency) == 0;
    float result = 1.0;
    float3 tint = 1.0;
    uint tintedEntry = kInvalidIndex;  // the transparent entry whose tint the light took last
    float t = 0.02;
    float previousH = 1000.0;
    for (uint i = 0; i < maxSteps && t < tEnd; ++i) {
        float travelled = t + tOffset;
        float3 p = origin + direction * t;
        uint nearest, nearestTint;
        float h = objectsDistance(p, source, list, nearest, nearestTint, kSdfFar, self, seeThrough && !tinted);
        if (tinted && seeThrough && nearestTint != 0) {
            if (h < kTintReach && nearest != tintedEntry) {
                tint *= unpackTint(nearestTint);
                tintedEntry = nearest;
            }
            // On through it, inside as well: the distance to its surface measures the step either way.
            t += clamp(abs(h), 0.02, maxStep);
            previousH = 1000.0;
            continue;
        }
        if (ownSurface && h >= 0.9 * (planeDistance + rise * t)) {
            previousH = 1000.0;
            t += clamp(h, 0.02, maxStep);
            continue;
        }
        float y = h * h / (2.0 * previousH);
        float d = sqrt(max(h * h - y * y, 0.0));
        float spread = travelled - y;
        if (lightRadius >= 0.0) spread = min(spread, k * lightRadius + max(lightDistance - t, 0.0));
        result = min(result, k * d / max(spread, 1e-4));
        if (result < 0.001) break;
        previousH = h;
        // Capped so the penumbra of thin shapes (beams, legs) is sampled.
        t += clamp(h, 0.02, maxStep);
    }
    result = saturate(result);
    return float4(tint, result * result * (3.0 - 2.0 * result));
}

// Where the bake's samples around a world point are (core/SunVisibility.h): at uvw in the atlases when its brick keeps
// them (inAtlas), or else all alike, each channel at value (1 in the open, 0 deep inside an Object). Clamped to the
// grid, as its outermost samples are open air.
struct BakedAt {
    bool inAtlas;
    float3 uvw;
    float value;
};

// Atlas slot s's brick, its first texel in the atlases.
uint3 bakeAtlasTexel(uint slot) {
    return uint3(slot % kBakeAtlasBricks, slot / kBakeAtlasBricks % kBakeAtlasBricks, slot / (kBakeAtlasBricks * kBakeAtlasBricks)) *
           kBakeBrickSamples;
}

BakedAt bakedAt(float3 p) {
    float3 sample = clamp((p - g_frame.sunVisibilityOrigin) * g_frame.bakeInvVoxelSize, 0.0, g_frame.bakeSampleMax);
    // The last sample along an axis starts no brick: it ends the one before.
    uint3 brick = uint3(min(floor(sample / float(kBakeBrickCells)), g_frame.bakeSampleMax / float(kBakeBrickCells) - 1.0));
    Texture3D<uint> map = ResourceDescriptorHeap[g_frame.bakeMapIndex];
    uint entry = map.Load(int4(brick, 0));
    BakedAt at;
    at.inAtlas = entry < kBakeInside;
    at.value = entry == kBakeOutside ? 1.0 : 0.0;
    float3 within = sample - float3(brick * kBakeBrickCells);  // 0 to kBakeBrickCells
    at.uvw = (float3(bakeAtlasTexel(entry)) + within + 0.5) * g_frame.bakeAtlasScale;
    return at;
}

// The static Objects' distance baked at a world point, within the AO channel's range. Outside the
// grid, the distance to it is a lower bound as well: the static Objects are inside it.
float bakedAoDistance(float3 p) {
    BakedAt at = bakedAt(p);
    float encoded = at.value;
    if (at.inAtlas) {
        Texture3D<float2> baked = ResourceDescriptorHeap[g_frame.sunVisibilityIndex];
        SamplerState samplerState = SamplerDescriptorHeap[kSamplerLinearClamp];
        // The AO distance alone without a sun (an R8 atlas reads as (d, 0)).
        float2 texel = baked.SampleLevel(samplerState, at.uvw, 0);
        encoded = any(g_frame.sunColor > 0.0) ? texel.y : texel.x;
    }
    float d = encoded * (kAoBakeAbove + kAoBakeBelow) - kAoBakeBelow;
    float3 gridEnd = g_frame.sunVisibilityOrigin + g_frame.bakeSampleMax / g_frame.bakeInvVoxelSize;
    return max(d, boxDistance(p, g_frame.sunVisibilityOrigin, gridEnd));
}

// The static Objects from the bake and the dynamic ones live; without a bake, or with kSkipBakedAo,
// every Object live. The live search reaches as far as the bake does (kAoBakeAbove), so Objects farther
// away are never evaluated: with the bake, they could not change the result. The dynamic Objects occlude as they
// cast shadows, but for self's shadow entry. Transparent Objects do not occlude, as they cast no live shadow, unless
// kSkipTransparency draws them opaque.
float ambientOcclusion(float3 p, float3 n, uint self) {
    bool seeThrough = (g_pass.skip & kSkipTransparency) == 0;
    bool baked = g_frame.sunVisibilityIndex != kInvalidIndex && (g_pass.skip & kSkipBakedAo) == 0;
    float occlusion = 0.0;
    // g_pass.aoSteps samples spread over the same 0.18 m, weighted so that any count darkens about as much as 3 do.
    uint steps = max(g_pass.aoSteps, 1);
    float spacing = 3.0 / float(steps);
    float decay = pow(0.6, spacing);
    float w = spacing;
    // Not unrolled: each pass would get a copy of the scene's distance code.
    [loop]
    for (uint i = 1; i <= steps; ++i) {
        float h = 0.06 * spacing * float(i);  // four times the reach of the first version: stands in for the rays not traced
        float3 q = p + n * h;
        uint unused, unusedTint;
        float d = objectsDistance(q, baked ? kSourceShadows : kSourceAllShadows, emptyRayList(), unused, unusedTint, kAoBakeAbove, self,
                                  seeThrough);
        if (baked) d = min(d, bakedAoDistance(q));
        occlusion += (h - d) * w;
        w *= decay;
    }
    return saturate(1.0 - 2.0 * g_pass.aoStrength * occlusion);
}

// The sky texture's radiance towards direction, blurred more at higher lod. The equirectangular
// mapping matches SkyUv in src/core/SkyMap.cpp. Clamped, so blurred mips don't mix the zenith
// with the ground at the bottom edge.
float3 sky(float3 direction, float lod = 0.0) {
    Texture2D<float4> texture = ResourceDescriptorHeap[g_frame.skyIndex];
    SamplerState samplerState = SamplerDescriptorHeap[kSamplerLinearClamp];
    float2 uv = float2(atan2(direction.x, -direction.z) * 0.15915494 + 0.5, acos(clamp(direction.y, -1.0, 1.0)) * 0.31830989);
    return texture.SampleLevel(samplerState, uv, lod).rgb;
}

// Mirror reflection of the sky for a surface of the given roughness: the mip whose texels are as wide as the
// reflection's GGX lobe. The lobe is about 2.6 alpha radians wide at half its height (alpha = roughness squared), so
// its width goes with the square of the roughness: up to about 0.05 it is sharper than the sky's texels.
float3 skyReflection(float3 direction, float roughness) {
    Texture2D<float4> texture = ResourceDescriptorHeap[g_frame.skyIndex];
    uint width, height, levels;
    texture.GetDimensions(0, width, height, levels);
    float lobe = 2.6 * roughness * roughness;
    float texel = 6.2831853 / float(width);  // radians per texel of the top mip, around the horizon
    return sky(direction, min(log2(max(lobe / texel, 1.0)), float(levels - 3)));
}

// Diffuse light from the whole sky onto a surface facing n (SkyIrradiance in src/core/SkyMap.h).
float3 skyIrradiance(float3 n) {
    float basis[9] = { 1.0, n.x, n.y, n.z, n.x * n.y, n.y * n.z, n.z * n.x, 3.0 * n.y * n.y - 1.0, n.z * n.z - n.x * n.x };
    float3 result = 0;
    for (int i = 0; i < 9; ++i) result += g_frame.skyIrradiance[i].rgb * basis[i];
    return max(result, 0.0);
}

// How many live point lights cast shadows at a point: the nearest ones in range. The others light it unshadowed.
// Live lights may move, so their shadows are traced live through every Object; a light that stays put is better baked
// (Light::baked).
static const uint kShadowedPointLights = 1;
// The steps of a baked point light's shadow ray; a live one's takes g_pass.pointShadowSteps.
static const uint kPointShadowBakeSteps = 48;
// The sharpness of point light shadows (softShadow's k).
static const float kPointShadowSharpness = 8.0;

// The kShadowedPointLights nearest point lights to p that cast shadows and reach it, nearest first; kInvalidIndex
// past the last.
void nearestShadowingLights(float3 p, out uint nearest[kShadowedPointLights]) {
    StructuredBuffer<GpuLight> lights = ResourceDescriptorHeap[g_frame.lightsIndex];
    float distances[kShadowedPointLights];
    for (uint k = 0; k < kShadowedPointLights; ++k) {
        nearest[k] = kInvalidIndex;
        distances[k] = kSdfFar;
    }
    for (uint i = 0; i < g_frame.lightCount; ++i) {
        GpuLight light = lights[i];
        float dist = length(light.position - p);
        if (light.bulbRadius < 0.0 || dist > light.range || dist >= distances[kShadowedPointLights - 1]) continue;
        uint at = kShadowedPointLights - 1;
        for (; at > 0 && distances[at - 1] > dist; --at) {
            nearest[at] = nearest[at - 1];
            distances[at] = distances[at - 1];
        }
        nearest[at] = i;
        distances[at] = dist;
    }
}

// The bake's tint channel at a world point: the color of the sun's light the transparent static Objects let through.
// White without one, and where the samples are all alike: no ray passed a transparent Object there.
float3 bakedTint(BakedAt at) {
    if (g_frame.sunTintIndex == kInvalidIndex || !at.inAtlas) return float3(1.0);
    Texture3D<float4> tint = ResourceDescriptorHeap[g_frame.sunTintIndex];
    SamplerState samplerState = SamplerDescriptorHeap[kSamplerLinearClamp];
    return tint.SampleLevel(samplerState, at.uvw, 0).rgb;
}

// A shadow ray that shading traces live (softShadow's arguments), when trace is set.
struct LiveShadow {
    bool trace;
    float3 origin;
    float3 direction;
    float tEnd;
    float k;
    uint steps;
    uint objects;  // kShadow*
    float lightDistance;  // softShadow's: the light's size along the ray, -1 for a light far away (the sun's)
    float lightRadius;
};

LiveShadow noLiveShadow() {
    LiveShadow ray = {};
    ray.trace = false;
    ray.lightRadius = -1.0;
    return ray;
}

// One live point light: it fades to zero at its range, so out-of-range pixels skip the shadow ray. shadowed: whether it
// casts a shadow here (kShadowedPointLights), through every Object. geometric is the surface's normal before any normal
// map: shadow rays start off it, so the map's bumps don't shadow the surface they sit on. The light is
// lit * lerp(1, shadow, fade), with shadow the live ray's, which shade traces.
LiveShadow pointLight(GpuLight light, bool shadowed, float3 p, float3 geometric, float3 n, float3 v, Surface s, out float3 lit,
                      out float3 shadow, out float fade) {
    lit = 0;
    shadow = 1.0;
    fade = 0.0;
    float3 toLight = light.position - p;
    float dist = length(toLight);
    if (dist > light.range) return noLiveShadow();
    float3 l = toLight / dist;
    float3 reflected = evalBrdf(s, n, v, l);
    if (all(reflected <= 0.0)) return noLiveShadow();

    float window = 1.0 - dist / light.range;
    float3 radiance = light.color * (window * window / (1.0 + 0.5 * dist * dist));
    lit = reflected * radiance;
    // Too faint for a shadow to show: skip the shadow ray. Between 0.02 and 0.06 the shadow fades
    // in, so there is no seam where shadowing starts.
    float strength = max(radiance.r, max(radiance.g, radiance.b)) * saturate(dot(n, l));
    if (!shadowed || strength < 0.02 || light.bulbRadius < 0.0) return noLiveShadow();
    fade = smoothstep(0.02, 0.06, strength);
    // Stop well short of the bulb so its own surface doesn't darken the light.
    LiveShadow ray;
    ray.trace = true;
    ray.origin = p + geometric * 0.002;
    ray.direction = l;
    ray.tEnd = dist - light.bulbRadius - 0.15;
    ray.k = kPointShadowSharpness;
    ray.steps = g_pass.pointShadowSteps;
    ray.objects = kShadowAll;
    ray.lightDistance = dist;
    ray.lightRadius = light.bulbRadius;
    return ray;
}

// The static Objects' sun visibility baked at a world point (core/SunVisibility.h), tinted by the transparent ones.
float3 bakedSunVisibility(float3 p) {
    BakedAt at = bakedAt(p);
    if (!at.inAtlas) return at.value;
    Texture3D<float2> visibility = ResourceDescriptorHeap[g_frame.sunVisibilityIndex];
    SamplerState samplerState = SamplerDescriptorHeap[kSamplerLinearClamp];
    float sun = visibility.SampleLevel(samplerState, at.uvw, 0).x;
    return sun > 0.0 ? sun * bakedTint(at) : float3(0.0);
}

// The sun's shadow at a surface point: the baked visibility of the static Objects there, and the dynamic Objects
// traced live; the darker of the two, so where both cast a shadow it is not darkened twice. Without a bake, or with
// kSkipBakedSun, every Object live. The dynamic Objects cast it as kShadowDynamic says, as far as
// kDynamicSunShadowLength from the point: a shadow ray reaches a tenth of its length to the side for the penumbra, so a
// longer one would march near far more of them. The shadow is the darker of visibility, the baked one, and the live
// ray returned, which shade traces.
static const float kDynamicSunShadowLength = 4.0;
LiveShadow sunShadow(float3 p, float3 n, out float3 visibility) {
    float3 l = g_frame.sunDirection;
    float3 origin = p + n * 0.002;
    float tEnd = min(sceneRange(p, l).y, 20.0);
    bool baked = g_frame.sunVisibilityIndex != kInvalidIndex && (g_pass.skip & kSkipBakedSun) == 0;
    visibility = 1.0;
    if (baked) {
        visibility = bakedSunVisibility(origin);
        if (all(visibility <= 0.0) || g_frame.shadowObjectCount == 0) return noLiveShadow();
        tEnd = min(tEnd, kDynamicSunShadowLength);
    }
    LiveShadow ray;
    ray.trace = true;
    ray.origin = origin;
    ray.direction = l;
    ray.tEnd = tEnd;
    ray.k = 10.0;
    ray.steps = g_pass.sunShadowSteps;
    ray.objects = baked ? kShadowDynamic : kShadowAll;
    ray.lightRadius = -1.0;
    return ray;
}

// One live directional light: its shadow ray, when it casts shadows, goes through every Object as far as the sun's
// does without the bake. The light is lit * shadow, with shadow the live ray's, which shade traces.
LiveShadow directionalLight(GpuDirectionalLight light, float3 p, float3 geometric, float3 n, float3 v, Surface s, out float3 lit) {
    float3 l = light.towardLight;
    lit = dot(geometric, l) > 0.0 ? evalBrdf(s, n, v, l) * light.color : float3(0.0);
    if (all(lit <= 0.0) || light.castsShadows == 0) return noLiveShadow();
    LiveShadow ray;
    ray.trace = true;
    ray.origin = p + geometric * 0.002;
    ray.direction = l;
    ray.tEnd = min(sceneRange(p, l).y, 20.0);
    ray.k = 10.0;
    ray.steps = g_pass.sunShadowSteps;
    ray.objects = kShadowAll;
    ray.lightRadius = -1.0;
    return ray;
}

// A baked point light's visibility through the static Objects at at, from its slot (1 for a light with no slot, and
// before the bake is done).
float bakedPointVisibility(BakedAt at, uint slot) {
    if (g_frame.pointVisibilityIndex == kInvalidIndex || slot >= kBakedLightSlots) return 1.0;
    if (!at.inAtlas) return at.value;
    Texture3D<float4> visibility = ResourceDescriptorHeap[g_frame.pointVisibilityIndex];
    SamplerState samplerState = SamplerDescriptorHeap[kSamplerLinearClamp];
    return visibility.SampleLevel(samplerState, at.uvw, 0)[slot];
}

// The baked directional light's visibility through the static Objects at at (1 before the bake is done).
float bakedDirectionalVisibility(BakedAt at) {
    if (g_frame.directionalVisibilityIndex == kInvalidIndex) return 1.0;
    if (!at.inAtlas) return at.value;
    Texture3D<float> visibility = ResourceDescriptorHeap[g_frame.directionalVisibilityIndex];
    SamplerState samplerState = SamplerDescriptorHeap[kSamplerLinearClamp];
    return visibility.SampleLevel(samplerState, at.uvw, 0);
}

// One baked point light: lit as a live one is (pointLight), with its shadow through the static Objects from its slot.
// With dynamic, the dynamic Objects' shadow besides, by a live ray, which shade traces; the shadow is then the darker
// of the two. A light with no slot (kBakedSlotInLight) is in the light channel instead, and lights nothing here.
LiveShadow bakedPointLight(GpuBakedLight baked, bool dynamic, BakedAt at, float3 p, float3 geometric, float3 n, float3 v, Surface s,
                           out float3 lit, out float3 shadow, out float fade) {
    lit = 0;
    shadow = 1.0;
    fade = 0.0;
    if (baked.slot == kBakedSlotInLight) return noLiveShadow();
    GpuLight light;
    light.position = baked.position;
    light.range = baked.range;
    light.color = baked.color;
    light.bulbRadius = baked.bulbRadius;
    LiveShadow ray = pointLight(light, dynamic && g_frame.shadowObjectCount > 0, p, geometric, n, v, s, lit, shadow, fade);
    if (all(lit <= 0.0) || baked.slot >= kBakedLightSlots) return ray;
    shadow = bakedPointVisibility(at, baked.slot);
    fade = 1.0;
    if (all(shadow <= 0.0)) return noLiveShadow();
    ray.objects = kShadowDynamic;
    return ray;
}

// How strongly a baked point light lights a surface point unshadowed, to choose the one the dynamic Objects shadow.
float bakedPointStrength(GpuBakedLight baked, float3 p, float3 n) {
    float3 toLight = baked.position - p;
    float dist = length(toLight);
    if (baked.slot >= kBakedLightSlots || dist > baked.range) return 0.0;
    float window = 1.0 - dist / baked.range;
    float3 radiance = baked.color * (window * window / (1.0 + 0.5 * dist * dist));
    return max(radiance.r, max(radiance.g, radiance.b)) * saturate(dot(n, toLight / dist));
}

// The light channel at a surface point (core/SunVisibility.h): the emissive static Objects' light, and the baked point
// lights' that found no slot. The share that
// comes from its main direction lights the surface as a light from there would, highlights and all; the rest comes from
// all around, more of it from the main direction's side: a surface facing it gets half, one facing away none, and the
// average over every way a surface can face is a quarter, as for light from all around alike.
float3 bakedLight(float3 p, float3 n, float3 v, Surface s) {
    if (g_frame.bakedLightIndex == kInvalidIndex) return 0.0;
    BakedAt at = bakedAt(p);
    if (!at.inAtlas) return 0.0;
    Texture3D<float3> light = ResourceDescriptorHeap[g_frame.bakedLightIndex];
    Texture3D<float4> direction = ResourceDescriptorHeap[g_frame.bakedDirectionIndex];
    SamplerState samplerState = SamplerDescriptorHeap[kSamplerLinearClamp];
    float3 color = light.SampleLevel(samplerState, at.uvw, 0);
    float3 main = direction.SampleLevel(samplerState, at.uvw, 0).xyz * 2.0 - 1.0;
    float share = min(length(main), 1.0);
    float3 l = share > 1e-3 ? main / share : n;
    return evalBrdf(s, n, v, l) * color * share + s.diffuseColor() * color * ((1.0 - share) * 0.25 * (1.0 + dot(n, l)));
}

// n is the shading normal (after any normal map), for the BRDF and the sky. geometric is the normal before
// the map: shadows and occlusion use it, since they sample along it and the map's bumps would read as
// occluding the surface itself. self is the Object p is on (its first entry).
//
// With mirror, the surface's reflection is left out, for csReflect to trace: reflection is what csReflect multiplies the
// scene's reflection by (rgb), and the sky's by besides (a: ambient occlusion and the sun's shadow on its glow).
float3 shade(float3 p, float3 geometric, float3 n, float3 v, Surface s, uint self, bool mirror, out float4 reflection) {
    float3 color = s.emissive;

    float3 l = g_frame.sunDirection;
    // How much of the sun reaches the point, per channel: none on faces turned away from it.
    float3 sunVisibility = dot(geometric, l) > 0.0 ? 1.0 : 0.0;
    bool sunShadowed = any(sunVisibility > 0.0) && any(g_frame.sunColor > 0.0) && (g_pass.skip & kSkipSunShadow) == 0 &&
                       g_frame.sunShadowStrength > 0.0;

    StructuredBuffer<GpuLight> lights = ResourceDescriptorHeap[g_frame.lightsIndex];
    uint lightCount = (g_pass.skip & kSkipPointLights) == 0 ? g_frame.lightCount : 0;
    uint shadowing[kShadowedPointLights];
    nearestShadowingLights(p, shadowing);
    StructuredBuffer<GpuDirectionalLight> directionalLights = ResourceDescriptorHeap[g_frame.directionalLightsIndex];
    // The baked lights, from their visibility where the surface is; the dynamic Objects shadow the baked directional
    // light, and the baked point light that lights the surface most.
    StructuredBuffer<GpuBakedLight> bakedLights = ResourceDescriptorHeap[g_frame.bakedPointLightsIndex];
    StructuredBuffer<GpuDirectionalLight> bakedDirectionals = ResourceDescriptorHeap[g_frame.bakedDirectionalLightsIndex];
    uint bakedCount = (g_pass.skip & kSkipPointLights) == 0 ? g_frame.bakedPointLightCount : 0;
    uint bakedDirectionalCount = g_frame.bakedDirectionalLightCount;
    BakedAt at = (BakedAt)0;
    if (g_frame.bakeMapIndex != kInvalidIndex && bakedCount + bakedDirectionalCount > 0) at = bakedAt(p + geometric * 0.002);
    uint strongest = kInvalidIndex;
    float strongestStrength = 0.02;  // as pointLight leaves fainter light unshadowed
    for (uint b = 0; b < bakedCount; ++b) {
        float strength = bakedPointStrength(bakedLights[b], p, n);
        if (strength <= strongestStrength) continue;
        strongest = b;
        strongestStrength = strength;
    }
    uint liveEnd = lightCount + g_frame.directionalLightCount;
    // The sun's shadow (light 0), then the point lights (light i + 1 is lights[i]), then the directional lights, then
    // the baked point lights and the baked directional light, in one loop: softShadow is compiled once per call.
    [loop]
    for (uint light = 0; light <= liveEnd + bakedCount + bakedDirectionalCount; ++light) {
        LiveShadow ray = noLiveShadow();
        float3 lit = 0;
        float3 shadow = 1.0;
        float fade = 0.0;
        if (light == 0) {
            if (sunShadowed) ray = sunShadow(p, geometric, shadow);
        } else if (light > liveEnd + bakedCount) {
            ray = directionalLight(bakedDirectionals[0], p, geometric, n, v, s, lit);
            if (bakedDirectionals[0].castsShadows != 0) {
                shadow = bakedDirectionalVisibility(at);
                ray.objects = kShadowDynamic;
                if (all(shadow <= 0.0) || g_frame.shadowObjectCount == 0) ray = noLiveShadow();
            }
            fade = 1.0;
        } else if (light > liveEnd) {
            uint b = light - liveEnd - 1;
            ray = bakedPointLight(bakedLights[b], b == strongest, at, p, geometric, n, v, s, lit, shadow, fade);
        } else if (light > lightCount) {
            ray = directionalLight(directionalLights[light - lightCount - 1], p, geometric, n, v, s, lit);
            fade = 1.0;
        } else {
            uint i = light - 1;
            bool shadowed = false;
            for (uint k = 0; k < kShadowedPointLights; ++k) shadowed = shadowed || shadowing[k] == i;
            ray = pointLight(lights[i], shadowed, p, geometric, n, v, s, lit, shadow, fade);
        }
        if (ray.trace)
            shadow = min(shadow, softShadow(ray.origin, ray.direction, ray.tEnd, ray.k, ray.steps, 0.4, ray.objects, self, false, 0.0,
                                            float3(0.0), 0.0, ray.lightDistance, ray.lightRadius).a);
        if (light != 0) color += lit * lerp(1.0, shadow, fade);
        else if (sunShadowed) sunVisibility = shadow;
    }
    sunVisibility = lerp(1.0, sunVisibility, g_frame.sunShadowStrength);
    color += evalBrdf(s, n, v, l) * g_frame.sunColor * sunVisibility;
    color += bakedLight(p + geometric * 0.002, n, v, s);

    float ao = (g_pass.skip & kSkipAmbientOcclusion) == 0 ? ambientOcclusion(p, geometric, self) : 1.0;
    ao *= s.occlusion;
    float ndv = saturate(dot(n, v));
    color += s.diffuseColor() * skyIrradiance(n) * ao;
    // The sky keeps a bright glow around the sun (ExtractSun only takes the sun itself out of it),
    // which ambient occlusion alone lets through walls: reflections towards the sun are shadowed like
    // the sun, over a wider cone the rougher the surface (its blurrier mip spreads the glow wider).
    float3 r = reflect(-v, n);
    float towardSun = pow(saturate(dot(r, l)), lerp(32.0, 2.0, s.roughness));
    float3 reflectionVisibility = lerp(1.0, sunVisibility, towardSun);
    float3 weight = envBrdf(s, ndv);
    reflection = float4(weight, ao * dot(reflectionVisibility, 1.0 / 3.0));
    if (!mirror) color += skyReflection(r, s.roughness) * weight * ao * reflectionVisibility;
    return color;
}

// --- Materials -----------------------------------------------------------------------

// The hit's MaterialSet with slots mapped to the Object's material IDs, its UV, and its motion: where a bone
// had the surface last frame, relative to local (zero off a rig).
MaterialSet surfaceMaterials(GpuObject o, float3 local, out SurfaceUv uv, out float3 motion) {
    MaterialSet slots;
    mapMaterial(o.shape, o.part, local, objectPose(o), slots, uv, motion);
    StructuredBuffer<uint> table = ResourceDescriptorHeap[g_frame.objectMaterialsIndex];
    MaterialSet ids = MaterialSet.empty();
    // A slot the Object gives no material shows its last one.
    for (uint i = 0; i < slots.count; ++i) ids.add(table[o.materialsOffset + min(slots.ids[i], o.materialCount - 1)], slots.weights[i]);
    ids.normalize();
    return ids;
}

// Triplanar: the texture projected along each local axis, blended by how much the normal faces it.
// footprint is the pixel's size on the surface in meters, which picks the mip level.
float3 triplanar(uint textureIndex, float3 p, float3 n, float textureScale, float footprint) {
    Texture2D<float4> texture = ResourceDescriptorHeap[NonUniformResourceIndex(textureIndex)];
    SamplerState samplerState = SamplerDescriptorHeap[kSamplerLinearWrap];
    uint width, height;
    texture.GetDimensions(width, height);
    float lod = log2(max(footprint / textureScale * float(width), 1e-6));

    float3 w = pow(abs(n), 4.0);
    w /= w.x + w.y + w.z;
    float3 q = p / textureScale;
    float3 x = texture.SampleLevel(samplerState, q.zy, lod).rgb;
    float3 y = texture.SampleLevel(samplerState, q.xz, lod).rgb;
    float3 z = texture.SampleLevel(samplerState, q.xy, lod).rgb;
    return x * w.x + y * w.y + z * w.z;
}

// A tangent-space normal from a normal map's color. Green is flipped: image rows run down while the
// texture's v runs up the world, so a bump's slope along v is the negative of the stored green.
float3 tangentNormal(float3 color) {
    return float3(color.x * 2.0 - 1.0, 1.0 - color.y * 2.0, color.z * 2.0 - 1.0);
}

// Triplanar normal map: each projection's tangent-space normal is turned into the world frame of its
// axis, then the three are blended (whiteout blend, Ben Golus). Gives the flat geometric normal back
// where the map is flat. Returns a normal in the same space as localNormal.
float3 triplanarNormal(uint textureIndex, float3 p, float3 n, float textureScale, float footprint) {
    Texture2D<float4> texture = ResourceDescriptorHeap[NonUniformResourceIndex(textureIndex)];
    SamplerState samplerState = SamplerDescriptorHeap[kSamplerLinearWrap];
    uint width, height;
    texture.GetDimensions(width, height);
    float lod = log2(max(footprint / textureScale * float(width), 1e-6));

    float3 w = pow(abs(n), 4.0);
    w /= w.x + w.y + w.z;
    float3 q = p / textureScale;
    float3 tx = tangentNormal(texture.SampleLevel(samplerState, q.zy, lod).rgb);
    float3 ty = tangentNormal(texture.SampleLevel(samplerState, q.xz, lod).rgb);
    float3 tz = tangentNormal(texture.SampleLevel(samplerState, q.xy, lod).rgb);
    tx = float3(tx.xy + n.zy, abs(tx.z) * n.x);
    ty = float3(ty.xy + n.xz, abs(ty.z) * n.y);
    tz = float3(tz.xy + n.xy, abs(tz.z) * n.z);
    return normalize(tx.zyx * w.x + ty.xzy * w.y + tz.xyz * w.z);
}

// A color texture at a hit: through the primitive's UV where it has one, else projected triplanar.
// footprint picks the mip level either way.
float3 sampleTexture(uint textureIndex, float3 localMeters, float3 localNormal, float textureScale, float footprint, SurfaceUv uv) {
    if (uv.mapped == 0) return triplanar(textureIndex, localMeters, localNormal, textureScale, footprint);
    Texture2D<float4> texture = ResourceDescriptorHeap[NonUniformResourceIndex(textureIndex)];
    SamplerState samplerState = SamplerDescriptorHeap[kSamplerLinearWrap];
    uint width, height;
    texture.GetDimensions(width, height);
    float lod = log2(max(footprint / textureScale * float(width), 1e-6));
    // A wrapping axis takes a whole number of repeats around its circle, so its seam lines up with itself.
    float2 scale = float2(textureScale, textureScale);
    if (uv.wrap.x > 0.0) scale.x = uv.wrap.x / max(round(uv.wrap.x / textureScale), 1.0);
    if (uv.wrap.y > 0.0) scale.y = uv.wrap.y / max(round(uv.wrap.y / textureScale), 1.0);
    return texture.SampleLevel(samplerState, uv.uv / scale, lod).rgb;
}

Surface materialSurface(uint id, float3 localMeters, float3 localNormal, float footprint, SurfaceUv uv) {
    StructuredBuffer<GpuMaterial> materials = ResourceDescriptorHeap[g_frame.materialsIndex];
    GpuMaterial m = materials[id];
    Surface s;
    s.baseColor = m.baseColor;
    s.metallic = m.metallic;
    s.roughness = m.roughness;
    s.occlusion = 1.0;
    s.normal = localNormal;
    s.emissive = m.emissive;
    s.transmission = m.transmission;
    s.absorption = m.absorption;
    // Drawn opaque (kSkipTransparency), a transparent material is a surface of its base color: what it lets through is
    // scattered back instead.
    if ((g_pass.skip & kSkipTransparency) != 0) {
        s.baseColor += s.transmission;
        s.transmission = 0;
    }
    if (m.baseColorTexture != kInvalidIndex)
        s.baseColor *= sampleTexture(m.baseColorTexture, localMeters, localNormal, m.textureScale, footprint, uv);
    if (m.ormTexture != kInvalidIndex) {
        float3 orm = sampleTexture(m.ormTexture, localMeters, localNormal, m.textureScale, footprint, uv);
        s.occlusion = orm.r;
        s.roughness *= orm.g;
        s.metallic *= orm.b;
    }
    // Normal maps are still projected triplanar, even on a surface with a UV: they do not follow the UV yet.
    if (m.normalTexture != kInvalidIndex)
        s.normal = triplanarNormal(m.normalTexture, localMeters, localNormal, m.textureScale, footprint);
    return s;
}

// The MaterialSet's surfaces blended by weight: each material is sampled (textures included)
// and the sampled values blended, so textured materials blend correctly. A single material
// takes the fast path.
Surface blendedSurface(MaterialSet set, float3 localMeters, float3 localNormal, float footprint, SurfaceUv uv) {
    if (set.count == 1) return materialSurface(set.ids.x, localMeters, localNormal, footprint, uv);
    Surface s = Surface.zero();
    float total = 0.0;
    for (uint i = 0; i < set.count; ++i) {
        if (set.weights[i] <= 1.0 / 256.0) continue;
        s.addWeighted(materialSurface(set.ids[i], localMeters, localNormal, footprint, uv), set.weights[i]);
        total += set.weights[i];
    }
    s.baseColor /= total;
    s.metallic /= total;
    s.roughness /= total;
    s.occlusion /= total;
    s.normal = normalize(s.normal);
    s.emissive /= total;
    s.transmission /= total;
    s.absorption /= total;
    return s;
}

// A color for an ID, scattered so neighbouring IDs differ.
float3 idColor(uint id) {
    uint h = (id + 1) * 2654435761u;  // + 1 so ID 0 isn't black
    return float3((h >> 8) & 255, (h >> 16) & 255, (h >> 24) & 255) / 255.0;
}

float3 materialColor(MaterialSet set) {
    float3 color = 0;
    for (uint i = 0; i < set.count; ++i) color += set.weights[i] * idColor(set.ids[i]);
    return color;
}

// --- Upscaler inputs -----------------------------------------------------------------------

// Where a world point (w = 1) or direction (w = 0) lands on the render target, in pixels (+y down).
float2 projectToPixel(float4x4 viewProjection, float4 world) {
    float4 clip = mul(viewProjection, world);
    float2 ndc = clip.xy / clip.w;
    return float2(ndc.x * 0.5 + 0.5, 0.5 - ndc.y * 0.5) * g_frame.renderSize;
}

// Where the point was last frame minus where it is now, unjittered, in pixels (MotionVector in
// src/core/Camera.cpp). Directions (the sky) move with the camera's rotation only.
float2 motionVector(float4 previousWorld, float4 world) {
    return projectToPixel(g_frame.previousViewProjection, previousWorld) - projectToPixel(g_frame.unjitteredViewProjection, world);
}

// A local point of an Object placed as it was last frame.
float3 previousWorldPosition(uint object, float3 local) {
    StructuredBuffer<GpuObject> objects = ResourceDescriptorHeap[g_frame.previousObjectsIndex];
    GpuObject o = objects[object];
    return o.position + rotate(o.rotation, local * o.scale);
}

float luminance(float3 c) {
    return dot(c, float3(0.2126, 0.7152, 0.0722));
}

// --- Entry points ------------------------------------------------------------------------

// The ray from the camera through a point on the render target in pixels, through its point on the
// near plane (depth 1 with reversed Z). viewProjection carries this frame's jitter, so the rays do too.
float3 pixelRay(float2 pixel) {
    float2 uv = pixel * g_frame.invRenderSize;
    float2 ndc = float2(uv.x * 2.0 - 1.0, 1.0 - uv.y * 2.0);
    float4 nearPoint = mul(g_frame.inverseCameraProjection, float4(ndc, 1.0, 1.0));
    return normalize(nearPoint.xyz / nearPoint.w);
}

// Tile depth: one thread per tile sphere traces a cone around the tile's pixel rays until it comes
// near a surface. Every pixel ray of the tile is free of the listed Objects up to that depth, so
// csMain starts them there, and listed Objects whose boxes lie wholly nearer than it are dropped:
// no ray reaches them from there on. The step: at depth t along the cone's axis a, a pixel ray u
// of the tile is at most t * |u - a| from the axis point, so its next s stays inside the axis
// point's free sphere of radius d while s <= d - t * |u - a|; |u - a| is largest at a corner pixel.
// The cone stops once that leaves less than half of d. With kSkipTileDepth the pass is not run.
static const uint kTileDepthMaxSteps = 16;

// The tile's Objects' distance from the list in the buffer, for csTileDepth.
float bufferTileDistance(RWStructuredBuffer<uint> lists, uint base, uint count, float3 p) {
    float best = kSdfFar;
    for (uint i = 0; i < count; ++i) {
        GpuObject o = loadObject(lists[base + kTileListHeader + i]);
        if (sdBox(p - o.boundsCenter, o.boundsHalfSize) >= best) continue;
        best = min(best, objectDistance(o, p));
    }
    return best;
}

[shader("compute")]
[numthreads(64, 1, 1)]
void csTileDepth(uint3 id : SV_DispatchThreadID) {
    uint tilesPerColumn = (uint(g_frame.renderSize.y) + kTileSize - 1) / kTileSize;
    if (id.x >= g_pass.tilesPerRow * tilesPerColumn) return;
    uint2 tile = uint2(id.x % g_pass.tilesPerRow, id.x / g_pass.tilesPerRow);
    RWStructuredBuffer<uint> lists = ResourceDescriptorHeap[g_pass.tileListsIndex];
    uint base = id.x * kTileListStride;
    uint truncated = lists[base] & kTileTruncated;
    uint count = lists[base] & ~kTileTruncated;

    // The tile's first and last pixel centers.
    float2 first = float2(tile * kTileSize) + 0.5;
    float2 last = min(first + float(kTileSize - 1), g_frame.renderSize - 0.5);
    float3 origin = g_frame.cameraPosition;
    float3 axis = pixelRay((first + last) * 0.5);
    float spread = max(max(length(pixelRay(first) - axis), length(pixelRay(last) - axis)),
                       max(length(pixelRay(float2(first.x, last.y)) - axis), length(pixelRay(float2(last.x, first.y)) - axis)));

    float t = 0.0;
    for (uint i = 0; i < kTileDepthMaxSteps && t < g_pass.maxDistance; ++i) {
        float d = bufferTileDistance(lists, base, count, origin + axis * t);
        float s = d - t * spread;
        if (s < 0.5 * d) break;
        t += s;
    }
    t = min(t, g_pass.maxDistance);
    lists[base + 1] = asuint(t);

    uint kept = 0;
    for (uint i = 0; i < count; ++i) {
        uint index = lists[base + kTileListHeader + i];
        GpuObject o = loadObject(index);
        // The box's farthest point from the camera; a ray is at least t from it once past t.
        if (length(abs(o.boundsCenter - origin) + o.boundsHalfSize) >= t) lists[base + kTileListHeader + kept++] = index;
    }
    lists[base] = kept | truncated;
}

// The color of a pixel's hit (nearest is kInvalidIndex on a miss: the sky) and its upscaler inputs.
void shadePixel(uint2 pixel, float3 direction, float t, uint nearest) {
    RWTexture2D<float4> colorOut = ResourceDescriptorHeap[g_pass.colorIndex];
    RWTexture2D<float> depthOut = ResourceDescriptorHeap[g_pass.depthIndex];
    RWTexture2D<float2> motionOut = ResourceDescriptorHeap[g_pass.motionVectorsIndex];
    RWTexture2D<float> reactiveOut = ResourceDescriptorHeap[g_pass.reactiveIndex];
    float3 origin = g_frame.cameraPosition;

    float3 color = g_frame.background.a > 0.0 ? g_frame.background.rgb : sky(direction);
    float4 mirrorWeight = 0.0;
    float4 mirrorNormal = float4(0.0, 0.0, 0.0, -1.0);
    float depth = 0.0;
    float2 motion = motionVector(float4(direction, 0.0), float4(direction, 0.0));
    float reactive = 0.0;
    if (nearest != kInvalidIndex) {
        float3 p = origin + direction * t;
        GpuObject o = loadObject(nearest);
        float3 local = toLocal(o, p);
        float3 previousLocal;
        float3 n = objectNormal(o, local, max(g_pass.hitEpsilon * t, 1e-4) / o.scale, o.poseOffset == kInvalidIndex, previousLocal);
        float3 localNormal = rotateInverse(o.rotation, n);
        SurfaceUv uv;
        float3 localMotion;
        MaterialSet materials = surfaceMaterials(o, local, uv, localMotion);
        // The UV is in the shape's meters; the Object's scale makes them world meters, as triplanar uses.
        uv.uv *= o.scale;
        uv.wrap *= o.scale;
        float4 clip = mul(g_frame.viewProjection, float4(p, 1.0));
        depth = clip.z / clip.w;
        if (o.poseOffset != kInvalidIndex) previousLocal = local + localMotion;
        motion = motionVector(float4(previousWorldPosition(nearest, previousLocal), 1.0), float4(p, 1.0));

        float3 v = -direction;
        // The pixel's footprint grows with distance and with how obliquely the ray meets the surface.
        float footprint = t * g_frame.pixelSpreadAngle / sqrt(max(abs(dot(n, v)), 0.05));
        Surface s = blendedSurface(materials, local * o.scale, localNormal, footprint, uv);
        // The shading normal, after any normal map: what the normals view shows.
        float3 shadingNormal = normalize(rotate(o.rotation, s.normal));

        if (g_pass.view == kViewNormals) {
            color = shadingNormal * 0.5 + 0.5;
        } else if (g_pass.view == kViewMaterials) {
            color = materialColor(materials);
        } else if (g_pass.view == kViewObjects) {
            color = idColor(o.object);
        } else if (g_pass.view == kViewParts) {
            color = idColor(o.part);
        } else {
            bool mirror = g_pass.mirrors != 0 && s.roughness <= kMirrorRoughness;
            float4 reflection;
            color = shade(p, n, shadingNormal, v, s, o.object, mirror, reflection);
            // Fog takes on the sky's average light around the view direction, not the sky right
            // behind the surface: that would wash the sun's glow over everything seen near the sun.
            float fog = 1.0 - exp(-g_frame.fogDensity * t * t);
            color = lerp(color, skyIrradiance(direction) * 0.31830989, fog);
            if (mirror) {
                // csReflect adds the reflection, which the fog before the mirror fades as it does the rest.
                mirrorWeight = float4(reflection.rgb * (1.0 - fog), reflection.a);
                mirrorNormal = float4(shadingNormal, 0.0);
            }
            // Emissive light has no stable shading to accumulate (the bulbs): tell the upscaler.
            reactive = saturate(luminance(s.emissive) * (1.0 - fog) / max(luminance(color), 1e-4));
        }
    }

    colorOut[pixel] = float4(color, 1.0);
    depthOut[pixel] = depth;
    motionOut[pixel] = motion;
    reactiveOut[pixel] = reactive;
    if (g_pass.mirrors != 0) {
        RWTexture2D<float4> mirrorWeightOut = ResourceDescriptorHeap[g_pass.mirrorWeightIndex];
        RWTexture2D<float4> mirrorNormalOut = ResourceDescriptorHeap[g_pass.mirrorNormalIndex];
        mirrorWeightOut[pixel] = mirrorWeight;
        mirrorNormalOut[pixel] = mirrorNormal;
    }
}

// With g_pass.seeThrough, the tile's transparent Objects are left out of its list (loadTile): the rays pass straight
// through them, and csTransmit draws them afterwards.
[shader("compute")]
[numthreads(8, 8, 1)]
void csMain(uint3 id : SV_DispatchThreadID, uint3 group : SV_GroupID, uint thread : SV_GroupIndex) {
    loadTile(group.xy, thread);
    GroupMemoryBarrierWithGroupSync();
    if (any(id.xy >= uint2(g_frame.renderSize))) return;

    RWTexture2D<float> distanceOut = ResourceDescriptorHeap[g_pass.distanceIndex];
    RWTexture2D<uint> stepsOut = ResourceDescriptorHeap[g_pass.stepsIndex];

    float3 origin = g_frame.cameraPosition;
    float3 direction = pixelRay(float2(id.xy) + 0.5);
    Hit hit = march(origin, direction, gs_tileStart, g_pass.maxDistance, kSourceTile, kInvalidIndex, 0.0);
    uint nearest = hit.object;

    distanceOut[id.xy] = nearest != kInvalidIndex ? hit.t : asfloat(0x7F800000u);
    stepsOut[id.xy] = g_pass.view == kViewTileObjects ? (gs_tileTruncated ? kMaxTileObjects + 1 : gs_tileCount) : hit.steps;
    shadePixel(id.xy, direction, hit.t, nearest);
}

// --- Reflections --------------------------------------------------------------------------

// After csMain, and before csTransmit: the mirrors' reflections (kMirrorRoughness). csMain left them out and wrote what
// they are multiplied by; here a pixel on a mirror marches the reflected ray through every Object (the BVHs: it leaves
// the tile's frustum), shades what it meets as csMain would, that surface's reflection of the sky included, and adds it.
// A ray that meets nothing, or runs out of steps, reflects the sky, as csMain would have. One bounce: a mirror seen in a
// mirror reflects only the sky. The transparent Objects that csTransmit draws are not seen in a mirror (light goes
// straight through them).
[shader("compute")]
[numthreads(8, 8, 1)]
void csReflect(uint3 id : SV_DispatchThreadID) {
    if (any(id.xy >= uint2(g_frame.renderSize))) return;
    RWTexture2D<float4> mirrorNormals = ResourceDescriptorHeap[g_pass.mirrorNormalIndex];
    float4 mirror = mirrorNormals[id.xy];
    if (mirror.w < 0.0) return;

    RWTexture2D<float4> mirrorWeights = ResourceDescriptorHeap[g_pass.mirrorWeightIndex];
    RWTexture2D<float> distances = ResourceDescriptorHeap[g_pass.distanceIndex];
    float4 weight = mirrorWeights[id.xy];
    float3 direction = pixelRay(float2(id.xy) + 0.5);
    float travelled = distances[id.xy];
    float3 n = normalize(mirror.xyz);
    float3 r = reflect(direction, n);
    // Off the surface by a few times the hit tolerance, so the ray does not meet the mirror it leaves.
    float3 from = g_frame.cameraPosition + direction * travelled + n * (4.0 * max(g_pass.hitEpsilon * travelled, 1e-4));
    Hit hit = march(from, r, 0.0, g_pass.maxDistance, kSourceAll, kInvalidIndex, travelled, g_pass.seeThrough != 0);

    float3 light = skyReflection(r, 0.0) * weight.a;
    if (hit.hit) {
        float3 p = from + r * hit.t;
        GpuObject o = loadObject(hit.object);
        float3 local = toLocal(o, p);
        float3 hitNormal = objectNormal(o, local, max(g_pass.hitEpsilon * (travelled + hit.t), 1e-4) / o.scale);
        float3 localNormal = rotateInverse(o.rotation, hitNormal);
        SurfaceUv uv;
        float3 localMotion;
        MaterialSet materials = surfaceMaterials(o, local, uv, localMotion);
        uv.uv *= o.scale;
        uv.wrap *= o.scale;
        float3 v = -r;
        // The pixel's footprint spreads over the whole way, as if the mirror were flat.
        float footprint = (travelled + hit.t) * g_frame.pixelSpreadAngle / sqrt(max(abs(dot(hitNormal, v)), 0.05));
        Surface s = blendedSurface(materials, local * o.scale, localNormal, footprint, uv);
        float3 shadingNormal = normalize(rotate(o.rotation, s.normal));
        float4 unusedReflection;
        light = shade(p, hitNormal, shadingNormal, v, s, o.object, false, unusedReflection);
        // The fog between the mirror and what it shows.
        float fog = 1.0 - exp(-g_frame.fogDensity * hit.t * hit.t);
        light = lerp(light, skyIrradiance(r) * 0.31830989, fog);
    }

    RWTexture2D<float4> colorOut = ResourceDescriptorHeap[g_pass.colorIndex];
    RWTexture2D<float> reactiveOut = ResourceDescriptorHeap[g_pass.reactiveIndex];
    float3 reflected = weight.rgb * light;
    float3 color = colorOut[id.xy].rgb + reflected;
    colorOut[id.xy] = float4(color, 1.0);
    // What a mirror shows moves unlike the mirror, whose motion the upscaler is given.
    reactiveOut[id.xy] = max(reactiveOut[id.xy], saturate(luminance(reflected) / max(luminance(color), 1e-4)));
}

// --- Transparency -------------------------------------------------------------------------

// After csMain, which drew what is behind them: the tile's transparent Objects (loadTile), seen straight through. A
// pixel's ray marches them up to csMain's hit; at the nearest one's surface, the color behind keeps what the surface
// does not reflect (envBrdf), tinted by the material's transmission and darkened by its absorption over the length of
// the ray inside the Object, which marches it alone from there; and the surface's own light (its reflections, and what
// it scatters back) is added. One layer: a transparent Object behind another is not drawn. A part of the surface with
// an opaque material is drawn over what is behind, as csMain would draw it. Light does not bend.
[shader("compute")]
[numthreads(8, 8, 1)]
void csTransmit(uint3 id : SV_DispatchThreadID, uint3 group : SV_GroupID, uint thread : SV_GroupIndex) {
    loadTile(group.xy, thread);
    GroupMemoryBarrierWithGroupSync();
    if (gs_glassCount == 0 || any(id.xy >= uint2(g_frame.renderSize))) return;

    RWTexture2D<float> distanceOut = ResourceDescriptorHeap[g_pass.distanceIndex];
    float3 origin = g_frame.cameraPosition;
    float3 direction = pixelRay(float2(id.xy) + 0.5);
    float behind = min(distanceOut[id.xy], g_pass.maxDistance);
    // Two marches through one call, as each call compiles the scene's distance code again: to the nearest transparent
    // surface through the tile's transparent Objects, then on through its Object alone to where the ray leaves it, from
    // a little way in along the ray (a grazing ray that is out again there is taken as having crossed nothing).
    float3 from = origin;
    float tStart = gs_tileStart;
    float tEnd = behind;
    uint source = kSourceTileGlass;
    uint glass = kInvalidIndex;
    float t = 0.0;
    float into = 0.0;
    float thickness = 0.0;
    [loop]
    for (uint pass = 0; pass < 2; ++pass) {
        Hit hit = march(from, direction, tStart, tEnd, source, glass, t);
        if (pass == 1) {
            thickness = min(hit.t + into, behind - t);
        } else {
            if (!hit.hit) return;
            t = hit.t;
            glass = hit.object;
            into = 4.0 * max(g_pass.hitEpsilon * t, 1e-4);
            from = origin + direction * (t + into);
            tStart = 0.0;
            tEnd = behind - t - into;
            source = kSourceSingle;
        }
    }
    float tolerance = max(g_pass.hitEpsilon * t, 1e-4);

    float3 p = origin + direction * t;
    GpuObject o = loadObject(glass);
    float3 local = toLocal(o, p);
    float3 previousLocal;
    float3 n = objectNormal(o, local, tolerance / o.scale, o.poseOffset == kInvalidIndex, previousLocal);
    float3 localNormal = rotateInverse(o.rotation, n);
    SurfaceUv uv;
    float3 localMotion;
    MaterialSet materials = surfaceMaterials(o, local, uv, localMotion);
    uv.uv *= o.scale;
    uv.wrap *= o.scale;
    float3 v = -direction;
    float footprint = t * g_frame.pixelSpreadAngle / sqrt(max(abs(dot(n, v)), 0.05));
    Surface s = blendedSurface(materials, local * o.scale, localNormal, footprint, uv);
    float3 shadingNormal = normalize(rotate(o.rotation, s.normal));

    float4 unusedReflection;
    float3 light = shade(p, n, shadingNormal, v, s, o.object, false, unusedReflection);
    float fog = 1.0 - exp(-g_frame.fogDensity * t * t);

    RWTexture2D<float4> colorOut = ResourceDescriptorHeap[g_pass.colorIndex];
    RWTexture2D<float> reactiveOut = ResourceDescriptorHeap[g_pass.reactiveIndex];
    float3 color;
    if (any(s.transmission > 0.0)) {
        // The fog before the surface is in csMain's color already: the surface's own light fades into it.
        light *= 1.0 - fog;
        color = light;
        // Through the Object to where the ray leaves it, or to what csMain met inside it.

        float3 kept = s.transmission * exp(-s.absorption * thickness) * (1.0 - envBrdf(s, saturate(dot(shadingNormal, v))));
        color += kept * colorOut[id.xy].rgb;
        // What is seen through moves unlike the surface, whose motion the upscaler is not given.
        reactiveOut[id.xy] = max(reactiveOut[id.xy], saturate(luminance(light) / max(luminance(color), 1e-4)));
    } else {
        // Opaque paint on a transparent Object: drawn as csMain draws, over what is behind.
        color = lerp(light, skyIrradiance(direction) * 0.31830989, fog);
        RWTexture2D<float> depthOut = ResourceDescriptorHeap[g_pass.depthIndex];
        RWTexture2D<float2> motionOut = ResourceDescriptorHeap[g_pass.motionVectorsIndex];
        float4 clip = mul(g_frame.viewProjection, float4(p, 1.0));
        if (o.poseOffset != kInvalidIndex) previousLocal = local + localMotion;
        depthOut[id.xy] = clip.z / clip.w;
        motionOut[id.xy] = motionVector(float4(previousWorldPosition(glass, previousLocal), 1.0), float4(p, 1.0));
        reactiveOut[id.xy] = saturate(luminance(s.emissive) * (1.0 - fog) / max(luminance(color), 1e-4));
    }
    colorOut[id.xy] = float4(color, 1.0);
}

// --- Sun visibility bake (core/SunVisibility.h) ---------------------------------------

// Shading reads the sun channel only at surfaces, so only from voxels whose centers are within this
// many voxels of one: the corners of the cell around a surface point are at most sqrt(3) away.
static const float kSunBakeBand = 2.0;

// One thread per brick of the map, from slice bakeFirst on: whether any of its samples could hold anything but the
// open air's values or those deep inside an Object, from the static Objects' distance at the centers of its octants.
// Such a brick gets the next atlas slot, and is listed by it for csBakeSunVisibility; any other is kBakeOutside or
// kBakeInside. A sample holds more within kSunBakeBand voxels of a surface (its shadow rays) or within the AO channel's
// range of one (-kAoBakeBelow to kAoBakeAbove), and is at most half an octant's diagonal from its center; a voxel more,
// for distances a little off.
[shader("compute")]
[numthreads(8, 8, 1)]
void csClassifyBakeBricks(uint3 id : SV_DispatchThreadID) {
    RWTexture3D<uint> map = ResourceDescriptorHeap[g_pass.bakeMapUavIndex];
    uint3 size;
    map.GetDimensions(size.x, size.y, size.z);
    uint3 brick = uint3(id.xy, id.z + g_pass.bakeFirst);
    if (any(brick >= size)) return;

    // The distance at the centers of the brick's eight octants, which are half as far from its samples as its center:
    // fewer bricks with nothing in them are kept. Through one call, as each call compiles the scene's distance code.
    float voxelSize = 1.0 / g_frame.bakeInvVoxelSize;
    float octant = 0.5 * float(kBakeBrickCells) * voxelSize;
    float3 corner = g_frame.sunVisibilityOrigin + float3(brick) * (2.0 * octant);
    // Outside, as far as the band or the AO channel's range reaches; inside, the band or the range below zero.
    float spare = 0.5 * sqrt(3.0) * octant + voxelSize;
    float2 reach = float2(max(kSunBakeBand * voxelSize, kAoBakeAbove), max(kSunBakeBand * voxelSize, kAoBakeBelow)) + spare;
    bool keep = false;
    float d = 0.0;
    [loop]
    for (uint i = 0; i < 8 && !keep; ++i) {
        float3 center = corner + (float3(i & 1, (i >> 1) & 1, i >> 2) + 0.5) * octant;
        uint unused, unusedTint;
        d = objectsDistance(center, kSourceStatic, emptyRayList(), unused, unusedTint, kSdfFar, kInvalidIndex, true);
        keep = d >= 0.0 ? d <= reach.x : -d <= reach.y;
    }
    // Kept by none: no surface in the brick, so every octant's distance has the same sign.
    if (!keep) {
        map[brick] = d > 0.0 ? kBakeOutside : kBakeInside;
        return;
    }
    RWStructuredBuffer<uint> count = ResourceDescriptorHeap[g_pass.bakeCountIndex];
    RWStructuredBuffer<uint4> bricks = ResourceDescriptorHeap[g_pass.bakeBricksIndex];
    uint slot;
    InterlockedAdd(count[0], 1, slot);
    uint capacity, stride;
    bricks.GetDimensions(capacity, stride);
    if (slot < capacity) bricks[slot] = uint4(brick, 0);
    map[brick] = slot;
}

// The rays a sample sends to the emitter patches, when any group of them could light it, and how sharp their shadows
// are: the penumbra comes from the many patches, not from each ray.
static const uint kEmitterRays = 64;
static const float kEmitterShadowSharpness = 32.0;
// An emitter group lights a sample with less than this (its power over pi times the squared distance) is passed by,
// as a point light is beyond its range.
static const float kEmitterCutoff = 0.002;

// Three random numbers from 0 to 1 for three seeds (PCG3D, Jarzynski and Olano).
float3 random3(uint3 v) {
    v = v * 1664525u + 1013904223u;
    v.x += v.y * v.z;
    v.y += v.z * v.x;
    v.z += v.x * v.y;
    v ^= v >> 16u;
    v.x += v.y * v.z;
    v.y += v.z * v.x;
    v.z += v.x * v.y;
    return float3(v >> 8u) * (1.0 / 16777216.0);
}

// Candidate patches a ray weighs before it is sent to one (csBakeSunVisibility).
static const uint kEmitterCandidates = 32;

// How much an emitter group could light a world point, to choose groups by: none below kEmitterCutoff.
float emitterGroupWeight(GpuEmitterGroup group, float3 p) {
    float3 offset = group.center - p;
    float w = luminance(group.power) / (3.14159265 * max(dot(offset, offset), group.radius * group.radius));
    return w >= kEmitterCutoff ? w : 0.0;
}

// An emitter patch for a random number u from 0 to 1: a group by its weight at p (out of total, the weights of all of
// them), then a patch in it by its share of the group's power, from where u fell within the group's share. chance is
// how likely that patch was.
uint pickEmitter(float u, float total, float3 p, out float chance) {
    StructuredBuffer<GpuEmitter> emitters = ResourceDescriptorHeap[g_frame.emittersIndex];
    StructuredBuffer<GpuEmitterGroup> groups = ResourceDescriptorHeap[g_frame.emitterGroupsIndex];
    float pick = u * total;
    uint g = 0;
    float w = 0.0;
    for (; g < g_frame.emitterGroupCount; ++g) {
        w = emitterGroupWeight(groups[g], p);
        if (pick < w || g + 1 == g_frame.emitterGroupCount) break;
        pick -= w;
    }
    GpuEmitterGroup group = groups[g];
    float within = saturate(pick / max(w, 1e-12));
    uint lo = group.first, hi = group.first + group.count - 1;
    while (lo < hi) {
        uint mid = (lo + hi) / 2;
        if (emitters[mid].cumulative < within) lo = mid + 1;
        else hi = mid;
    }
    float previous = lo > group.first ? emitters[lo - 1].cumulative : 0.0;
    chance = (w / total) * (emitters[lo].cumulative - previous);
    return lo;
}

// A group per listed brick, from atlas slot bakeFirst on, and a thread per sample it owns (every sample but those on its
// far faces, which are the next brick's): a patch where the static Objects' surface passes within half a voxel of the
// sample and its material is emissive. Samples within half a voxel of a surface lie on it about one per voxel face of
// it, so a patch stands for a voxel's square of the surface, at the sample moved onto the surface. The transparent
// Objects are left out, as the bake's shadow rays see them.
[shader("compute")]
[numthreads(8, 8, 8)]  // kBakeBrickSamples a side
void csFindEmitters(uint3 group : SV_GroupID, uint3 thread : SV_GroupThreadID) {
    if (any(thread == kBakeBrickSamples - 1)) return;
    RWStructuredBuffer<uint4> bricks = ResourceDescriptorHeap[g_pass.bakeBricksIndex];
    uint3 brick = bricks[g_pass.bakeFirst + group.x].xyz;
    float voxelSize = 1.0 / g_frame.bakeInvVoxelSize;
    float3 p = g_frame.sunVisibilityOrigin + float3(brick * kBakeBrickCells + thread) * voxelSize;

    // The distance and the Object nearest (tap 0), then the tetrahedral gradient (taps 1 to 4), through one call.
    float d = 0.0;
    uint nearest = kInvalidIndex;
    float3 gradient = 0;
    [loop]
    for (uint tap = 0; tap < 5; ++tap) {
        float3 k = tap == 0 ? float3(0.0) : tetrahedronCorner(tap - 1);
        uint object, unusedTint;
        float h = objectsDistance(p + k * (0.25 * voxelSize), kSourceStatic, emptyRayList(), object, unusedTint, kSdfFar, kInvalidIndex, true);
        if (tap == 0) {
            d = h;
            nearest = object;
            if (abs(h) > 0.5 * voxelSize || object == kInvalidIndex) break;
        } else {
            gradient += k * h;
        }
    }
    if (abs(d) > 0.5 * voxelSize || nearest == kInvalidIndex) return;
    float3 n = normalize(gradient);
    float3 surface = p - n * d;

    GpuObject o = loadObject(nearest);
    SurfaceUv uv;
    float3 motion;
    MaterialSet set = surfaceMaterials(o, toLocal(o, surface), uv, motion);
    StructuredBuffer<GpuMaterial> materials = ResourceDescriptorHeap[g_frame.materialsIndex];
    float3 radiance = 0;
    for (uint i = 0; i < set.count; ++i) radiance += materials[set.ids[i]].emissive * set.weights[i];
    if (luminance(radiance) <= 0.0) return;

    RWStructuredBuffer<uint> count = ResourceDescriptorHeap[g_pass.bakeCountIndex];
    RWStructuredBuffer<GpuEmitter> emitters = ResourceDescriptorHeap[g_pass.emittersUavIndex];
    uint index;
    InterlockedAdd(count[0], 1, index);
    uint capacity, stride;
    emitters.GetDimensions(capacity, stride);
    if (index >= capacity) return;
    GpuEmitter e;
    e.position = surface;
    e.area = voxelSize * voxelSize;
    e.normal = n;
    e.group = o.object;
    e.radiance = radiance;
    e.cumulative = 0.0;
    emitters[index] = e;
}

// A group per listed brick, from atlas slot bakeFirst on, and a thread per sample of it: the soft sun shadow through the
// static Objects from the sample, longer and finer than the live one. A sample inside or touching an
// Object first moves out of it along the surface normal, so it sees what the nearest surface sees:
// shading reads the voxels at its surfaces. Moving out along the sun instead would carry a voxel
// at an Object's shaded side through to its sunlit side, lighting the floor next to the Object.
// Voxels farther than kSunBakeBand from every surface, which shading never reads, skip the shadow
// ray: most of the grid is open air or deep inside an Object.
//
// The first atlas holds the AO distance alone when the scene has no sun.
// With tintBakeIndex, the tint channel: what the transparent static Objects let through of the sun's light (the sun
// visibility then holds the opaque Objects' shadow).
// With pointVisibilityBakeIndex and directionalVisibilityBakeIndex, the baked lights' soft shadows through the static
// Objects: each point light's in its slot (GpuBakedLight::slot), where it reaches, and the directional light's.
// With bakedLightBakeIndex, the light channel: the light reaching the sample from each baked point light with no slot
// (kBakedSlotInLight), through a soft shadow ray to it, and from the emitter patches, kEmitterRays rays to patches
// chosen by how much they could light it (pickEmitter, resampled by the light each would bring); its color, and its
// main direction.
// The random numbers go by the sample's place in the grid, so the samples two bricks share come out the same.
[shader("compute")]
[numthreads(8, 8, 8)]  // kBakeBrickSamples a side
void csBakeSunVisibility(uint3 group : SV_GroupID, uint3 thread : SV_GroupThreadID) {
    RWStructuredBuffer<uint4> bricks = ResourceDescriptorHeap[g_pass.bakeBricksIndex];
    uint slot = g_pass.bakeFirst + group.x;
    uint3 brick = bricks[slot].xyz;
    // Written where shading reads the sample: at its brick's atlas slot.
    uint3 voxel = bakeAtlasTexel(slot) + thread;

    float voxelSize = 1.0 / g_frame.bakeInvVoxelSize;
    float3 p = g_frame.sunVisibilityOrigin + float3(brick * kBakeBrickCells + thread) * voxelSize;
    float3 l = g_frame.sunDirection;
    // The distance at the voxel's center, for ambient occlusion and where moving out starts; then, while the voxel is in
    // the band and within a voxel of the static Objects, up to 32 moves out along their tetrahedral gradient. Every
    // distance through one call, a tap per pass of the loop (tap 0 the distance at origin, 1 to 4 the gradient's
    // corners around it), as each call compiles the scene's distance code again. The transparent Objects are left out:
    // a voxel inside one is in the open, as live shadow rays see it, and their shadows come through the tint channel.
    float3 origin = p;
    float aoDistance = 0.0;
    float d = 0.0;
    float3 gradient = 0;
    uint moves = 0;
    uint tap = 0;
    bool settled = false;  // out of the Objects: the gradient taps that follow give the surface's normal there
    [loop]
    while (true) {
        float3 k = tap == 0 ? float3(0.0) : tetrahedronCorner(tap - 1);
        uint unused, unusedTint;
        float h = objectsDistance(origin + k * (0.25 * voxelSize), kSourceStatic, emptyRayList(), unused, unusedTint, kSdfFar, kInvalidIndex,
                                  true);
        if (tap == 0) {
            d = h;
            if (moves == 0) aoDistance = h;
            if (moves == 0 && abs(h) > kSunBakeBand * voxelSize) break;
            settled = h >= voxelSize || moves == 32;
            gradient = 0;
        } else {
            gradient += k * h;
        }
        if (tap == 4) {
            if (settled) break;
            origin += normalize(gradient) * max(voxelSize - d, 0.5 * voxelSize);
            ++moves;
        }
        tap = (tap + 1) % 5;
    }
    // The plane of the surface the sample sees, which its shadow rays leave out of their penumbra (softShadow).
    float3 plane = settled && d < kSunBakeBand * voxelSize ? normalize(gradient) : float3(0.0);
    // Every visibility, as the brick map has it for samples away from the surfaces: 1 in the open, 0 inside.
    float sun = aoDistance > 0.0 ? 1.0 : 0.0;
    float4 pointVisibility = sun;
    float directionalVisibility = sun;
    float3 tint = 1.0;
    float3 bakedColor = 0;
    float3 bakedMain = 0;  // the light's directions, weighed by its luminance
    float bakedTotal = 0.0;
    bool bakeBaked = g_pass.bakedLightBakeIndex != kInvalidIndex;
    if (abs(aoDistance) <= kSunBakeBand * voxelSize) {
        pointVisibility = 1.0;
        directionalVisibility = 1.0;
        StructuredBuffer<GpuBakedLight> bakedLights = ResourceDescriptorHeap[g_frame.bakedPointLightsIndex];
        StructuredBuffer<GpuDirectionalLight> bakedDirectionals = ResourceDescriptorHeap[g_frame.bakedDirectionalLightsIndex];
        StructuredBuffer<GpuEmitter> emitters = ResourceDescriptorHeap[g_frame.emittersIndex];
        StructuredBuffer<GpuEmitterGroup> groups = ResourceDescriptorHeap[g_frame.emitterGroupsIndex];
        // The emitter groups' weights together: the emitter rays are sent when any could light the sample.
        float groupsTotal = 0.0;
        if (bakeBaked)
            for (uint g = 0; g < g_frame.emitterGroupCount; ++g) groupsTotal += emitterGroupWeight(groups[g], origin);
        uint pointRays = g_frame.bakedPointLightCount;
        uint directionalRays = g_frame.bakedDirectionalLightCount;
        uint emitterRays = groupsTotal > 0.0 ? kEmitterRays : 0;
        uint3 seed = uint3(brick * kBakeBrickCells + thread);
        // The sun's ray, each baked light's and the emitter rays, in one loop: softShadow is compiled once.
        [loop]
        for (uint ray = 0; ray < 1 + pointRays + directionalRays + emitterRays; ++ray) {
            float3 direction = l;
            float tEnd = min(sceneRange(origin, l).y, 20.0);
            float k = 10.0;
            uint steps = 96;
            bool trace = true;
            float3 radiance = 0;  // a baked ray's light, before its shadow
            float lightDistance = 0.0, lightRadius = -1.0;  // a light's size along the ray (softShadow)
            if (ray == 0) {
                trace = any(g_frame.sunColor > 0.0);
            } else if (ray < 1 + pointRays) {
                // Its shadow into its slot, or, with no slot, its light into the light channel, as shading's
                // pointLight lights a surface facing it. A light with no shadow is shaded from nothing baked.
                GpuBakedLight baked = bakedLights[ray - 1];
                float3 toLight = baked.position - origin;
                float dist = length(toLight);
                direction = toLight / max(dist, 1e-4);
                float window = saturate(1.0 - dist / baked.range);
                if (baked.slot == kBakedSlotInLight) radiance = baked.color * (window * window / (1.0 + 0.5 * dist * dist));
                tEnd = dist - baked.bulbRadius - 0.15;
                k = kPointShadowSharpness;
                steps = kPointShadowBakeSteps;
                lightDistance = dist;
                lightRadius = baked.bulbRadius;
                trace = baked.slot != kBakedSlotUnshadowed && dist < baked.range && (bakeBaked || baked.slot != kBakedSlotInLight);
            } else if (ray < 1 + pointRays + directionalRays) {
                GpuDirectionalLight baked = bakedDirectionals[ray - 1 - pointRays];
                direction = baked.towardLight;
                tEnd = min(sceneRange(origin, direction).y, 20.0);
                trace = baked.castsShadows != 0;
            } else {
                // Resampled: kEmitterCandidates patches, each chosen as pickEmitter does, are weighed by the light each
                // would bring unshadowed over the chance of choosing it, and the ray goes to one of them by its weight.
                // Its light, over that light, times the weights' mean, is the estimate (RIS, Talbot et al.): next to a
                // large emitter, the ray goes to the patches that light the sample most, rather than to any. The first
                // numbers are stratified over the rays and the candidates, so they spread over the patches evenly.
                uint emitterRay = ray - 1 - pointRays - directionalRays;
                float weightSum = 0.0;
                float chosenLight = 0.0;
                GpuEmitter e = (GpuEmitter)0;
                for (uint c = 0; c < kEmitterCandidates; ++c) {
                    float3 u = random3(uint3(seed.x ^ (c * 0x85EBCA6Bu), seed.y ^ (ray * 0x9E3779B9u), seed.z));
                    float stratum = (float(emitterRay * kEmitterCandidates + c) + u.x) / float(kEmitterRays * kEmitterCandidates);
                    float chance;
                    GpuEmitter candidate = emitters[pickEmitter(stratum, groupsTotal, origin, chance)];
                    float3 toCandidate = candidate.position - origin;
                    float candidateDist2 = max(dot(toCandidate, toCandidate), candidate.area);
                    float candidateFacing = dot(candidate.normal, -toCandidate * rsqrt(candidateDist2));
                    float brings = luminance(candidate.radiance) * candidate.area * max(candidateFacing, 0.0) / (3.14159265 * candidateDist2);
                    float weight = chance > 0.0 ? brings / chance : 0.0;
                    weightSum += weight;
                    if (weight > 0.0 && u.y * weightSum < weight) {
                        e = candidate;
                        chosenLight = brings;
                    }
                }
                float3 toPatch = e.position - origin;
                float dist2 = max(dot(toPatch, toPatch), e.area);
                float dist = sqrt(dist2);
                direction = toPatch / dist;
                float facing = dot(e.normal, -direction);
                radiance = chosenLight > 0.0 ? e.radiance * (e.area * max(facing, 0.0) / (3.14159265 * dist2)) *
                                                   (weightSum / (float(kEmitterCandidates) * chosenLight * float(kEmitterRays)))
                                             : float3(0.0);
                // Short of the patch, so the emitter's own surface does not shadow it.
                tEnd = dist - 1.5 * voxelSize;
                lightDistance = dist;
                lightRadius = 0.5 * sqrt(e.area);
                k = kEmitterShadowSharpness;
                steps = kPointShadowBakeSteps;
                trace = any(radiance > 0.0);
            }
            if (!trace) continue;
            float4 shadow =
                tEnd > 0.0 ? softShadow(origin, direction, tEnd, k, steps, 0.3, kShadowStatic, kInvalidIndex, true, 0.0, plane, d, lightDistance,
                                        lightRadius)
                           : float4(1.0);
            if (ray == 0) {
                sun = shadow.a;
                tint = shadow.rgb;
            } else if (ray < 1 + pointRays && bakedLights[ray - 1].slot < kBakedLightSlots) {
                pointVisibility[bakedLights[ray - 1].slot] = shadow.a;
            } else if (ray >= 1 + pointRays && ray < 1 + pointRays + directionalRays) {
                directionalVisibility = shadow.a;
            } else {
                float3 arriving = radiance * shadow.rgb * shadow.a;
                bakedColor += arriving;
                bakedMain += direction * luminance(arriving);
                bakedTotal += luminance(arriving);
            }
        }
    }
    float ao = saturate((aoDistance + kAoBakeBelow) / (kAoBakeAbove + kAoBakeBelow));
    if (any(g_frame.sunColor > 0.0)) {
        RWTexture3D<float2> output = ResourceDescriptorHeap[g_pass.sunBakeIndex];
        output[voxel] = float2(sun, ao);
    } else {
        RWTexture3D<float> output = ResourceDescriptorHeap[g_pass.sunBakeIndex];
        output[voxel] = ao;
    }
    if (g_pass.tintBakeIndex != kInvalidIndex) {
        RWTexture3D<float4> tintOutput = ResourceDescriptorHeap[g_pass.tintBakeIndex];
        tintOutput[voxel] = float4(tint, 1.0);
    }
    if (g_pass.pointVisibilityBakeIndex != kInvalidIndex) {
        RWTexture3D<float4> pointOutput = ResourceDescriptorHeap[g_pass.pointVisibilityBakeIndex];
        pointOutput[voxel] = pointVisibility;
    }
    if (g_pass.directionalVisibilityBakeIndex != kInvalidIndex) {
        RWTexture3D<float> directionalOutput = ResourceDescriptorHeap[g_pass.directionalVisibilityBakeIndex];
        directionalOutput[voxel] = directionalVisibility;
    }
    if (bakeBaked) {
        RWTexture3D<float3> colorOutput = ResourceDescriptorHeap[g_pass.bakedLightBakeIndex];
        RWTexture3D<float4> directionOutput = ResourceDescriptorHeap[g_pass.bakedDirectionBakeIndex];
        colorOutput[voxel] = bakedColor;
        directionOutput[voxel] = float4((bakedTotal > 0.0 ? bakedMain / bakedTotal : float3(0.0)) * 0.5 + 0.5, 1.0);
    }
}
