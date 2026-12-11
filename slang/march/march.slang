// Sphere traces the scene, one thread per pixel, and shades the hit.
//
// The scene is every Object in the objects buffer, each a shape placed by its transform, whose parts are callable
// shaders (march/shapes.slang): these passes are ray generation shaders that call them, and hold no shape code of
// their own. A pixel's primary ray steps by the nearest Object in its tile's list (slang/accel/tiles.slang). Shadow rays
// leave the tile's frustum: each walks the Object BVH once against its segment for a short list of
// its own (RayList), and occlusion samples search the BVH. Either way, Objects
// whose bounds are no nearer than the best so far are skipped. Shadows and ambient occlusion are traced live, through
// every Object.
// Shading follows sdf-demo's shader: sun and point lights with soft shadows, sky light with
// ambient occlusion, fog; plus PBR materials, blended by MaterialSet, textured triplanar. The
// sky is an HDR image: diffuse light from its spherical harmonics, reflections from its mips. Mirrors
// (kMirrorRoughness) reflect the scene instead, traced by rgReflect.

#include "common/Shared.h"

import march.shapes;
import sdf.core;
import sdf.surface;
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
    return mapDist(o.callable, toLocal(o, p), objectPose(o)) * o.scale;
}

float boxDistance(float3 p, float3 lo, float3 hi) {
    return sdBox(p - (lo + hi) * 0.5, (hi - lo) * 0.5);
}

// --- Tile lists ------------------------------------------------------------------

// The pixel's tile: where its list is, its count and start depth, read by loadTile at the start of rgMain and
// rgTransmit. Its rays see the list's Objects alone. s_tileTruncated: the tile saw more Objects than it kept. With
// g_pass.seeThrough, the transparent Objects (shadowTint) are left out of the tile's march: rgMain's rays pass straight
// through them, and rgTransmit draws them over what rgMain drew. s_glassCount is how many the list holds then.
static uint s_tileBase;
static uint s_tileCount;
static bool s_tileTruncated;
static float s_tileStart;
static uint s_glassCount;

void loadTile(uint2 tile) {
    StructuredBuffer<uint> lists = ResourceDescriptorHeap[g_pass.tileListsIndex];
    s_tileBase = (tile.y * g_pass.tilesPerRow + tile.x) * kTileListStride;
    uint header = lists[s_tileBase];
    s_tileCount = header & ~kTileTruncated;
    s_tileTruncated = (header & kTileTruncated) != 0;
    s_tileStart = asfloat(lists[s_tileBase + 1]);
    s_glassCount = 0;
    if (g_pass.seeThrough != 0)
        for (uint i = 0; i < s_tileCount; ++i)
            if (loadObject(lists[s_tileBase + kTileListHeader + i]).shadowTint != 0) ++s_glassCount;
}

// Where a distance query looks for Objects (objectsDistance).
static const uint kSourceAll = 0;      // every Object, through the static and the dynamic BVHs
static const uint kSourceRayList = 3;  // a shadow ray's own list
static const uint kSourceTile = 4;     // the tile's list in group shared memory
static const uint kSourceShadows = 5;     // what the dynamic Objects cast shadows with (shadow entries, or parts), through their BVH
static const uint kSourceAllShadows = 6;  // the static BVH, then kSourceShadows
static const uint kSourceTileGlass = 8;   // the tile's transparent Objects (rgTransmit)

// Which Objects a shadow ray sees: every one, the dynamic ones as they cast shadows (kSourceShadows).
static const uint kShadowAll = kSourceAllShadows;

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

RayList gatherShadowObjects(float3 origin, float3 direction, float tEnd, float reach, uint objects, uint self) {
    float3 invDirection = 1.0 / direction;
    // The static Objects' BVH, then the shadow list's.
    RayList list = emptyRayList();
    addBvhObjects(list, origin, invDirection, tEnd, reach, g_frame.bvhNodesIndex, g_frame.objectCount, kInvalidIndex);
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
                      bool skipTransparent = false) {
    float best = reach;
    nearest = kInvalidIndex;
    nearestTint = 0;

    // Where the static Objects' BVH is searched, the dynamic Objects' follows: over the dynamic list, or over the
    // shadow list for shadows. The dynamic or shadow sources search that one alone; the others are flat lists.
    bool shadows = source == kSourceShadows || source == kSourceAllShadows;
    bool searchBvh = source == kSourceAll || source == kSourceAllShadows;
    bool dynamicTree = searchBvh || source == kSourceShadows;
    uint dynamicLeaves = !dynamicTree ? 0 : shadows ? g_frame.shadowObjectCount : g_frame.dynamicObjectCount;
    uint count = dynamicTree                                                ? 0
                 : source == kSourceRayList                                 ? rays.count
                 : source == kSourceTile || source == kSourceTileGlass      ? s_tileCount
                                                                            : 0;
    // The tile's march sees its opaque Objects, rgTransmit's its transparent ones (loadTile).
    bool tileOpaque = source == kSourceTile && g_pass.seeThrough != 0;
    bool tileGlass = source == kSourceTileGlass;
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
            if (source == kSourceTile || source == kSourceTileGlass) {
                StructuredBuffer<uint> lists = ResourceDescriptorHeap[g_pass.tileListsIndex];
                candidate = lists[s_tileBase + kTileListHeader + next];
            } else {
                candidate = rays.indices[next];
            }
            o = loadObject(candidate);
            ++next;
        }

        if (sdBox(p - o.boundsCenter, o.boundsHalfSize) >= best || ownShadowEntry(o, self) || (skipTransparent && o.shadowTint != 0) ||
            (tileOpaque && o.shadowTint != 0) || (tileGlass && o.shadowTint == 0))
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

// From tStart to tEnd through source's Objects (the tile's rays are free of surfaces before s_tileStart,
// rgTileDepth). travelled is how far the ray came before origin, which the hit tolerance grows with. With
// skipTransparent, the transparent Objects are not seen.
//
// A distance below the tolerance (about a pixel) is a hit, but on an Object with refineHits, whose distance can be much
// less than the true distance near its surface: there the ray steps on by the tolerance, and once a step lands inside
// (the distance below 0), the hit is where the sign changes, found by halving the step until it is a sixteenth of the
// tolerance. One distance call, at the top of the loop, serves every step, so the scene's code is called from one place.
static const float kRefinedHit = 1.0 / 16.0;
Hit march(float3 origin, float3 direction, float tStart, float tEnd, uint source, float travelled, bool skipTransparent = false) {
    float2 range = sceneRange(origin, direction);
    float t = max(max(range.x, 0.0), tStart);
    tEnd = min(range.y, tEnd);

    Hit result;
    result.hit = false;
    result.steps = 0;
    result.object = kInvalidIndex;
    float outside = t;    // the farthest the ray is known to be outside
    float inside = -1.0;  // once a step landed inside a refined Object: the nearest it is known to be inside
    for (uint i = 0; i < g_pass.maxSteps && t < tEnd; ++i) {
        result.steps = i + 1;
        uint nearest, unusedTint;
        float d = objectsDistance(origin + direction * t, source, emptyRayList(), nearest, unusedTint, kSdfFar, kInvalidIndex, skipTransparent);
        float tolerance = max(g_pass.hitEpsilon * (travelled + t), 1e-4);
        if (inside >= 0.0) {
            if (d > 0.0) outside = t;
            else {
                inside = t;
                result.object = nearest;
            }
            if (inside - outside <= tolerance * kRefinedHit) {
                result.hit = true;
                t = inside;
                break;
            }
            t = 0.5 * (outside + inside);
            continue;
        }
        if (d < tolerance) {
            if (loadObject(nearest).refineHits == 0 || (d <= 0.0 && t <= outside)) {
                result.hit = true;
                result.object = nearest;
                break;
            }
            if (d <= 0.0) {
                inside = t;
                result.object = nearest;
                t = 0.5 * (outside + inside);
                continue;
            }
            outside = t;
            t += tolerance;
            continue;
        }
        outside = t;
        t += d;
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
// tap per pass of a loop, so the shape code is compiled once rather than four times. Even then a part that displaces by
// a volume has its analytic gradient (ShapeCalls), whose distance has creases a finite difference would see: a part
// without one answers mapGradient with a distance of kSdfFar.
float4 shapeGradient(GpuObject o, float3 local, float h, Pose pose) {
#if NORMALS_TETRAHEDRAL
    float4 analytic = mapGradient(o.callable, local, pose);
    if (analytic.w < kSdfFar) return analytic;
    // The corners sum to zero and their outer products to 4 I, so the taps weighted by the corners sum to 4 h times the
    // gradient, and their mean is the distance at local, both up to h squared.
    float4 sum = 0;
    [loop]
    for (uint i = 0; i < 4; ++i) {
        float3 k = tetrahedronCorner(i);
        float d = mapDist(o.callable, local + k * h, pose);
        sum += float4(k * d, d);
    }
    return float4(sum.xyz / (4.0 * h), 0.25 * sum.w);
#else
    return mapGradient(o.callable, local, pose);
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
// Transparent Objects (shadowTint) are not seen at all, and cast no shadow; with kSkipTransparency, they shadow like
// opaque ones. Returns the shadow: 0 in full shadow, 1 lit.
//
// The penumbra is a cone from origin that widens by 1 / k a meter. With a light's radius (lightRadius at lightDistance
// along the ray: a point light's bulb), it narrows again towards the light, down to the light's
// size: what is next to a light shadows only as much of it as it covers. Without, a lamp's fitting next to its bulb
// would darken a wide ring of floor, in bands as the steps fall differently near it.
//
// The first step is shortened by a different amount at each point and frame, so neighbouring pixels sample the
// occluders at different distances: the penumbra comes out noisy, which the temporal upscaler averages, rather than in
// bands where every pixel's steps fall alike.
float shadowDither(float3 p) {
    uint3 u = asuint(p) ^ (asuint(g_frame.jitter.xyx) * uint3(0x9E3779B9u, 0x85EBCA6Bu, 0xC2B2AE35u));
    uint h = u.x * 0x27D4EB2Du ^ u.y * 0x165667B1u ^ u.z;
    h = (h ^ (h >> 15)) * 0x2C1B3C6Du;
    h = (h ^ (h >> 12)) * 0x297A2D39u;
    h ^= h >> 15;
    return float(h >> 8) * (1.0 / 16777216.0);
}

float softShadow(float3 origin, float3 direction, float tEnd, float k, uint maxSteps, float maxStep, uint objects,
                 uint self, float tOffset = 0.0, float lightDistance = 0.0, float lightRadius = -1.0) {
    // An Object farther than (tEnd + tOffset) / k from the whole ray never has k * h / travelled
    // below 1, so it cannot darken the penumbra and is left out.
    RayList list = emptyRayList();
    list.count = kRayListOverflow;
    if ((g_pass.skip & kSkipRayLists) == 0) {
        list = gatherShadowObjects(origin, direction, tEnd, (tEnd + tOffset) / k, objects, self);
        if (list.count == 0) return 1.0;
    }
    // Without a list of its own, the ray searches all of its Objects at every step.
    uint source = list.count == kRayListOverflow ? objects : kSourceRayList;

    bool seeThrough = (g_pass.skip & kSkipTransparency) == 0;
    float result = 1.0;
    float t = 0.02;
    float previousH = 1000.0;
    float dither = shadowDither(origin);
    for (uint i = 0; i < maxSteps && t < tEnd; ++i) {
        float travelled = t + tOffset;
        float3 p = origin + direction * t;
        uint nearest, nearestTint;
        float h = objectsDistance(p, source, list, nearest, nearestTint, kSdfFar, self, seeThrough);
        float y = h * h / (2.0 * previousH);
        float d = sqrt(max(h * h - y * y, 0.0));
        float spread = travelled - y;
        if (lightRadius >= 0.0) spread = min(spread, k * lightRadius + max(lightDistance - t, 0.0));
        float penumbra = k * d / max(spread, 1e-4);
        // An Object with refineHits can give a distance far less than the true one near its surface: only its sign is
        // taken, inside it blocking the light, so its relief casts hard shadows and does not darken what passes near it.
        if (penumbra < result && loadObject(nearest).refineHits != 0) penumbra = h <= 0.0 ? 0.0 : result;
        result = min(result, penumbra);
        if (result < 0.001) break;
        previousH = h;
        // Capped so the penumbra of thin shapes (beams, legs) is sampled.
        t += clamp(h, 0.02, maxStep) * (i == 0 ? lerp(0.25, 1.0, dither) : 1.0);
    }
    result = saturate(result);
    return result * result * (3.0 - 2.0 * result);
}

// Every Object, as far as kAoReach, so Objects farther away are never evaluated. The dynamic Objects occlude as they
// cast shadows, but for self's shadow entry. Transparent Objects do not occlude, as they cast no shadow, unless
// kSkipTransparency draws them opaque.
float ambientOcclusion(float3 p, float3 n, uint self) {
    bool seeThrough = (g_pass.skip & kSkipTransparency) == 0;
    float occlusion = 0.0;
    // g_pass.aoSteps samples spread over the same 0.18 m, weighted so that any count darkens about as much as 3 do.
    uint steps = max(g_pass.aoSteps, 1);
    float spacing = 3.0 / float(steps);
    float decay = pow(0.6, spacing);
    float w = spacing;
    // The samples shift by up to half their spacing either way, differently at each point and frame (as the shadows'
    // first step does), so the occlusion fades smoothly rather than in rings where every pixel's samples fall alike.
    float dither = shadowDither(p) - 0.5;
    // Not unrolled: each pass would get a copy of the scene's distance code.
    [loop]
    for (uint i = 1; i <= steps; ++i) {
        // four times the reach of the first version: stands in for the rays not traced
        float h = 0.06 * spacing * (float(i) + dither);
        float3 q = p + n * h;
        uint unused, unusedTint;
        float d = objectsDistance(q, kSourceAllShadows, emptyRayList(), unused, unusedTint, kAoReach, self, seeThrough);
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

// How many point lights cast shadows at a point: the nearest ones in range. The others light it unshadowed. Their
// shadows are traced through every Object.
static const uint kShadowedPointLights = 2;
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

// One point light: it fades to zero at its range, so out-of-range pixels skip the shadow ray. shadowed: whether it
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

// The sun's shadow at a surface point, traced through every Object: the ray, which shade traces.
LiveShadow sunShadow(float3 p, float3 n) {
    float3 l = g_frame.sunDirection;
    LiveShadow ray;
    ray.trace = true;
    ray.origin = p + n * 0.002;
    ray.direction = l;
    ray.tEnd = min(sceneRange(p, l).y, 20.0);
    ray.k = 10.0;
    ray.steps = g_pass.sunShadowSteps;
    ray.objects = kShadowAll;
    ray.lightRadius = -1.0;
    return ray;
}

// One directional light: its shadow ray, when it casts shadows, goes through every Object as far as the sun's
// does. The light is lit * shadow, with shadow the live ray's, which shade traces.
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

// n is the shading normal (bent by a material's :height), for the BRDF and the sky. geometric is the normal before
// that: shadows and occlusion use it, since they sample along it and the bumps would read as occluding the surface
// itself. self is the Object p is on (its first entry).
//
// With mirror, the surface's reflection is left out, for rgReflect to trace: reflection is what rgReflect multiplies the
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
    uint lightEnd = lightCount + g_frame.directionalLightCount;
    // The sun's shadow (light 0), then the point lights (light i + 1 is lights[i]), then the directional lights, in one
    // loop: softShadow is compiled once per call.
    [loop]
    for (uint light = 0; light <= lightEnd; ++light) {
        LiveShadow ray = noLiveShadow();
        float3 lit = 0;
        float3 shadow = 1.0;
        float fade = 0.0;
        if (light == 0) {
            if (sunShadowed) ray = sunShadow(p, geometric);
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
            shadow = min(shadow, softShadow(ray.origin, ray.direction, ray.tEnd, ray.k, ray.steps, 0.4, ray.objects, self, 0.0,
                                            ray.lightDistance, ray.lightRadius));
        if (light != 0) color += lit * lerp(1.0, shadow, fade);
        else if (sunShadowed) sunVisibility = shadow;
    }
    sunVisibility = lerp(1.0, sunVisibility, g_frame.sunShadowStrength);
    color += evalBrdf(s, n, v, l) * g_frame.sunColor * sunVisibility;

    float ao = (g_pass.skip & kSkipAmbientOcclusion) == 0 ? ambientOcclusion(p, geometric, self) : 1.0;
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

// The hit's material slots (MaterialSet of the shape's slots, not yet the Object's material IDs), its UV, its
// motion: where a bone had the surface last frame, relative to local (zero off a rig), and how much of its amplitude
// the shape's displace moved the surface there.
MaterialSet surfaceMaterials(GpuObject o, float3 local, out SurfaceUv uv, out float3 motion, out float displacement) {
    MaterialSet slots;
    mapMaterial(o.callable, local, objectPose(o), slots, uv, motion, displacement);
    return slots;
}

// The material ID the Object gives a slot of its shape. A slot the Object gives no material shows its last one.
uint slotMaterial(GpuObject o, uint slot) {
    StructuredBuffer<uint> table = ResourceDescriptorHeap[g_frame.objectMaterialsIndex];
    return table[2 * (o.materialsOffset + min(slot, o.materialCount - 1))];
}

// Where the values of a slot's material's Params start among the Object's (paramsOffset), kInvalidIndex for none.
uint slotParams(GpuObject o, uint slot) {
    StructuredBuffer<uint> table = ResourceDescriptorHeap[g_frame.objectMaterialsIndex];
    return table[2 * (o.materialsOffset + min(slot, o.materialCount - 1)) + 1];
}

// How far into a corner the surface at p (world) facing n is, within radius: 0 on an open face, 1 where another
// surface meets it, falling off evenly over radius. Each sample out along the normal is nearer a surface than its height
// by as much as something is beside or above it, read from every Object; the strongest counts, so a crevice narrower
// than radius shows as well as a wide corner. The distances are taken from p's own, as the march stops short of the
// surface by as much as a small sample's height.
// How fast o's distance grows along n at p (world), a little way either side: 1 for an exact distance, less for one a
// modifier scales down to stay an underestimate (displace-noise, twist, bend, taper). Cavity and edge divide their
// readings by it, or such a shape would read as a crevice all over.
float distanceSlope(GpuObject o, float3 p, float3 n, float radius) {
    float e = 0.02 * radius;
    return clamp((objectDistance(o, p + n * e) - objectDistance(o, p - n * e)) / (2.0 * e), 0.05, 1.0);
}

float surfaceCavity(float3 p, float3 n, float radius, float slope) {
    float cavity = 0.0;
    float d0 = objectsDistance(p, kSourceAll, 2.0 * radius);
    [loop]
    for (uint i = 1; i <= 4; ++i) {
        float h = radius * float(i) * 0.25;
        cavity = max(cavity, saturate(1.0 - (objectsDistance(p + n * h, kSourceAll, 2.0 * radius) - d0) / (h * slope)));
    }
    return cavity;
}

// How near a convex edge the surface of o at p (world) facing n is, within radius: 0 on a flat face, 1 on the edge.
// The samples are a ring radius across about p in its tangent plane: on a flat face every one is on the surface; within
// radius of a convex edge, those past it are outside the Object, by more the nearer the edge. Their mean height over
// the surface is r / pi beside a straight edge (the mean of max(r cos a, 0)), and more on the edge itself, so it is the
// same whichever way the edge runs, and fades smoothly to 0 at radius. A concave corner's samples are inside, and count
// as on the surface. Read from o's own part, its distance taken from p's own, as the march stops short of the surface.
static const uint kEdgeSamples = 8;
float surfaceEdge(GpuObject o, float3 p, float3 n, float radius, float slope) {
    float3 t = normalize(cross(n, abs(n.y) < 0.9 ? float3(0.0, 1.0, 0.0) : float3(1.0, 0.0, 0.0)));
    float3 b = cross(n, t);
    float d0 = objectDistance(o, p);
    float outside = 0.0;
    [loop]
    for (uint i = 0; i < kEdgeSamples; ++i) {
        float angle = (float(i) + 0.5) * 6.2831853 / float(kEdgeSamples);
        float3 step = (t * cos(angle) + b * sin(angle)) * radius;
        outside += max(objectDistance(o, p + step) - d0, 0.0);
    }
    return saturate(outside / float(kEdgeSamples) / (radius * 0.31830989 * slope));
}

// A material's surface at a hit: p in the world, local in the shape's units, localNormal the shape's normal. A
// procedural material's color, roughness, metalness, emission and normal are its code's, which its own callable runs
// (mapSurface) with the slot's values of its Params, reading the cavity and edge only if the material does.
Surface materialSurface(uint id, uint slot, GpuObject o, float3 p, float3 localMeters, float3 localNormal, float footprint, SurfaceUv uv,
                        float displacement) {
    StructuredBuffer<GpuMaterial> materials = ResourceDescriptorHeap[g_frame.materialsIndex];
    GpuMaterial m = materials[id];
    Surface s;
    s.baseColor = m.baseColor;
    s.metallic = m.metallic;
    s.roughness = m.roughness;
    s.normal = localNormal;
    s.emissive = m.emissive;
    s.transmission = m.transmission;
    if (m.procedural != 0) {
        SurfaceInput input;
        input.p = localMeters;
        input.footprint = footprint;
        input.n = localNormal;
        input.world = p;
        float3 worldNormal = normalize(rotate(o.rotation, localNormal));
        if (m.cavityRadius > 0.0 || m.edgeRadius > 0.0) {
            float slope = distanceSlope(o, p, worldNormal, max(m.cavityRadius, m.edgeRadius) * o.scale);
            // Onto the surface first: the march stops a different way short of it at each pixel, which the masks would
            // read, and a sharp remap of them make speckle.
            float3 onSurface = p - worldNormal * (objectDistance(o, p) / slope);
            input.cavity = m.cavityRadius > 0.0 ? surfaceCavity(onSurface, worldNormal, m.cavityRadius * o.scale, slope) : 0.0;
            input.edge = m.edgeRadius > 0.0 ? surfaceEdge(o, onSurface, worldNormal, m.edgeRadius * o.scale, slope) : 0.0;
        } else {
            input.cavity = 0.0;
            input.edge = 0.0;
        }
        input.uv = uv;
        input.displacement = displacement;
        input.jitter = shadowDither(p);
        input.textures = g_frame.materialTexturesIndex;
        input.texturesOffset = m.texturesOffset;
        Pose pose = objectPose(o);
        uint block = slotParams(o, slot);
        if (block != kInvalidIndex) pose.paramsOffset += block;
        SurfaceValues values = mapSurface(m.callable, input, pose);
        s.baseColor = max(values.color, 0.0) * (1.0 - m.transmission.x);
        s.roughness = saturate(values.roughness);
        s.metallic = saturate(values.metallic);
        s.emissive = max(values.emission, 0.0);
        s.normal = values.normal;
    }
    // Drawn opaque (kSkipTransparency), a transparent material is a surface of its base color: what it lets through is
    // scattered back instead.
    if ((g_pass.skip & kSkipTransparency) != 0) {
        s.baseColor += s.transmission;
        s.transmission = 0;
    }
    if (m.procedural != 0) return s;
    if (m.baseColorTexture != kInvalidIndex)
        s.baseColor *= sampleTexture(m.baseColorTexture, localMeters, localNormal, m.textureScale, footprint, uv);
    if (m.emissiveTexture != kInvalidIndex)
        s.emissive *= sampleTexture(m.emissiveTexture, localMeters, localNormal, m.textureScale, footprint, uv);
    return s;
}

// The surfaces of the hit's material slots blended by weight: each material is sampled (textures included) and the
// sampled values blended, so textured materials blend correctly. A single material takes the fast path. p is the hit
// in the world, local in the shape's units.
Surface blendedSurface(MaterialSet slots, GpuObject o, float3 p, float3 local, float3 localNormal, float footprint, SurfaceUv uv,
                       float displacement) {
    float3 localMeters = local * o.scale;
    if (slots.count == 1) return materialSurface(slotMaterial(o, slots.ids.x), slots.ids.x, o, p, localMeters, localNormal, footprint, uv, displacement);
    Surface s = Surface.zero();
    float total = 0.0;
    for (uint i = 0; i < slots.count; ++i) {
        if (slots.weights[i] <= 1.0 / 256.0) continue;
        uint slot = slots.ids[i];
        s.addWeighted(materialSurface(slotMaterial(o, slot), slot, o, p, localMeters, localNormal, footprint, uv, displacement), slots.weights[i]);
        total += slots.weights[i];
    }
    s.baseColor /= total;
    s.metallic /= total;
    s.roughness /= total;
    s.normal = normalize(s.normal);
    s.emissive /= total;
    s.transmission /= total;
    return s;
}

// The UV view's checkerboard, 10 cm squares, where textures are read: on the primitive's own UV (orange and white),
// else on the plane of the local axes the normal faces most, as triplanar projects them (grays). Where a pixel's
// footprint (meters) nears a square, the squares fade to their average rather than alias. Shaded by how squarely
// the surface faces the camera, so its form shows.
float3 uvChecker(SurfaceUv uv, float3 localMeters, float3 localNormal, float footprint, float facing) {
    float2 at;
    if (uv.mapped != 0) {
        at = uv.uv;
    } else {
        float3 a = abs(localNormal);
        at = a.x >= a.y && a.x >= a.z ? localMeters.zy : a.y >= a.z ? localMeters.xz : localMeters.xy;
    }
    int2 cell = int2(floor(at / 0.1));
    bool odd = ((cell.x + cell.y) & 1) != 0;
    float3 a = uv.mapped != 0 ? float3(1.0, 0.45, 0.1) : float3(0.25);
    float3 b = uv.mapped != 0 ? float3(0.95) : float3(0.75);
    float3 color = lerp(0.5 * (a + b), odd ? a : b, saturate(1.0 - footprint / 0.05));
    return color * (0.35 + 0.65 * facing);
}

// A color for an ID, scattered so neighbouring IDs differ.
float3 idColor(uint id) {
    uint h = (id + 1) * 2654435761u;  // + 1 so ID 0 isn't black
    return float3((h >> 8) & 255, (h >> 16) & 255, (h >> 24) & 255) / 255.0;
}

float3 materialColor(GpuObject o, MaterialSet slots) {
    float3 color = 0;
    for (uint i = 0; i < slots.count; ++i) color += slots.weights[i] * idColor(slotMaterial(o, slots.ids[i]));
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
// rgMain starts them there, and listed Objects whose boxes lie wholly nearer than it are dropped:
// no ray reaches them from there on. The step: at depth t along the cone's axis a, a pixel ray u
// of the tile is at most t * |u - a| from the axis point, so its next s stays inside the axis
// point's free sphere of radius d while s <= d - t * |u - a|; |u - a| is largest at a corner pixel.
// The cone stops once that leaves less than half of d. With kSkipTileDepth the pass is not run.
static const uint kTileDepthMaxSteps = 16;

// The tile's Objects' distance from the list in the buffer, for rgTileDepth.
float bufferTileDistance(RWStructuredBuffer<uint> lists, uint base, uint count, float3 p) {
    float best = kSdfFar;
    for (uint i = 0; i < count; ++i) {
        GpuObject o = loadObject(lists[base + kTileListHeader + i]);
        if (sdBox(p - o.boundsCenter, o.boundsHalfSize) >= best) continue;
        best = min(best, objectDistance(o, p));
    }
    return best;
}

[shader("raygeneration")]
void rgTileDepth() {
    uint3 id = DispatchRaysIndex();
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
    uint objectId = kInvalidIndex;
    if (nearest != kInvalidIndex) {
        float3 p = origin + direction * t;
        GpuObject o = loadObject(nearest);
        objectId = o.object;
        float3 local = toLocal(o, p);
        float3 previousLocal;
        float3 n = objectNormal(o, local, max(g_pass.hitEpsilon * t, 1e-4) / o.scale, o.poseOffset == kInvalidIndex, previousLocal);
        float3 localNormal = rotateInverse(o.rotation, n);
        SurfaceUv uv;
        float3 localMotion;
        float displacement;
        MaterialSet materials = surfaceMaterials(o, local, uv, localMotion, displacement);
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
        Surface s = blendedSurface(materials, o, p, local, localNormal, footprint, uv, displacement);
        // The shading normal, bent by any :height: what the normals view shows.
        float3 shadingNormal = normalize(rotate(o.rotation, s.normal));

        if (g_pass.view == kViewNormals) {
            color = shadingNormal * 0.5 + 0.5;
        } else if (g_pass.view == kViewMaterials) {
            color = materialColor(o, materials);
        } else if (g_pass.view == kViewObjects) {
            color = idColor(o.object);
        } else if (g_pass.view == kViewParts) {
            color = idColor(o.part);
        } else if (g_pass.view == kViewCavity) {
            color = lerp(0.15 * (0.35 + 0.65 * saturate(dot(n, v))), 1.0, surfaceCavity(p, n, kDebugCavityRadius * o.scale, distanceSlope(o, p, n, kDebugCavityRadius * o.scale)));
        } else if (g_pass.view == kViewEdge) {
            color = lerp(0.15 * (0.35 + 0.65 * saturate(dot(n, v))), 1.0, surfaceEdge(o, p, n, kDebugEdgeRadius * o.scale, distanceSlope(o, p, n, kDebugEdgeRadius * o.scale)));
        } else if (g_pass.view == kViewUv) {
            color = uvChecker(uv, local * o.scale, localNormal, footprint, saturate(dot(n, v)));
        } else if (g_pass.view == kViewPreview) {
            // The base color, metals' too, lit by the sun without shadows and by the sky without occlusion; fogged.
            float sun = saturate(dot(shadingNormal, g_frame.sunDirection));
            color = s.emissive + s.baseColor * (g_frame.sunColor * sun * 0.31830989 + skyIrradiance(shadingNormal));
            float fog = 1.0 - exp(-g_frame.fogDensity * t * t);
            color = lerp(color, skyIrradiance(direction) * 0.31830989, fog);
        } else {
            bool mirror = g_pass.mirrors != 0 && s.roughness <= kMirrorRoughness;
            float4 reflection;
            color = shade(p, n, shadingNormal, v, s, o.object, mirror, reflection);
            // Fog takes on the sky's average light around the view direction, not the sky right
            // behind the surface: that would wash the sun's glow over everything seen near the sun.
            float fog = 1.0 - exp(-g_frame.fogDensity * t * t);
            color = lerp(color, skyIrradiance(direction) * 0.31830989, fog);
            if (mirror) {
                // rgReflect adds the reflection, which the fog before the mirror fades as it does the rest.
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
    RWTexture2D<uint> objectIdOut = ResourceDescriptorHeap[g_pass.objectIdIndex];
    objectIdOut[pixel] = objectId;
    if (g_pass.mirrors != 0) {
        RWTexture2D<float4> mirrorWeightOut = ResourceDescriptorHeap[g_pass.mirrorWeightIndex];
        RWTexture2D<float4> mirrorNormalOut = ResourceDescriptorHeap[g_pass.mirrorNormalIndex];
        mirrorWeightOut[pixel] = mirrorWeight;
        mirrorNormalOut[pixel] = mirrorNormal;
    }
}

// With g_pass.seeThrough, the tile's transparent Objects are left out of its march (loadTile): the rays pass straight
// through them, and rgTransmit draws them afterwards. One ray per pixel (DispatchRays over the render size).
[shader("raygeneration")]
void rgMain() {
    uint3 id = DispatchRaysIndex();
    if (any(id.xy >= uint2(g_frame.renderSize))) return;
    loadTile(id.xy / kTileSize);

    RWTexture2D<float> distanceOut = ResourceDescriptorHeap[g_pass.distanceIndex];
    RWTexture2D<uint> stepsOut = ResourceDescriptorHeap[g_pass.stepsIndex];

    float3 origin = g_frame.cameraPosition;
    float3 direction = pixelRay(float2(id.xy) + 0.5);
    Hit hit = march(origin, direction, s_tileStart, g_pass.maxDistance, kSourceTile, 0.0);
    uint nearest = hit.object;

    distanceOut[id.xy] = nearest != kInvalidIndex ? hit.t : asfloat(0x7F800000u);
    stepsOut[id.xy] = g_pass.view == kViewTileObjects ? (s_tileTruncated ? kMaxTileObjects + 1 : s_tileCount) : hit.steps;
    shadePixel(id.xy, direction, hit.t, nearest);
}

// --- Reflections --------------------------------------------------------------------------

// After rgMain, and before rgTransmit: the mirrors' reflections (kMirrorRoughness). rgMain left them out and wrote what
// they are multiplied by; here a pixel on a mirror marches the reflected ray through every Object (the BVHs: it leaves
// the tile's frustum), shades what it meets as rgMain would, that surface's reflection of the sky included, and adds it.
// A ray that meets nothing, or runs out of steps, reflects the sky, as rgMain would have. One bounce: a mirror seen in a
// mirror reflects only the sky. The transparent Objects that rgTransmit draws are not seen in a mirror (light goes
// straight through them).
// What a mirror reflects along r from `from` (off its surface), the ray having come travelled before it: what the ray
// meets, shaded as rgMain shades (its own reflection of the sky included) and fogged over the way, or the sky, by
// skyWeight. The transparent Objects that rgTransmit draws are not seen (light goes straight through them).
float3 mirrorLight(float3 from, float3 r, float travelled, float skyWeight) {
    Hit hit = march(from, r, 0.0, g_pass.maxDistance, kSourceAll, travelled, g_pass.seeThrough != 0);
    if (!hit.hit) return skyReflection(r, 0.0) * skyWeight;
    float3 p = from + r * hit.t;
    GpuObject o = loadObject(hit.object);
    float3 local = toLocal(o, p);
    float3 hitNormal = objectNormal(o, local, max(g_pass.hitEpsilon * (travelled + hit.t), 1e-4) / o.scale);
    float3 localNormal = rotateInverse(o.rotation, hitNormal);
    SurfaceUv uv;
    float3 localMotion;
    float displacement;
    MaterialSet materials = surfaceMaterials(o, local, uv, localMotion, displacement);
    uv.uv *= o.scale;
    uv.wrap *= o.scale;
    float3 v = -r;
    // The pixel's footprint spreads over the whole way, as if the mirror were flat.
    float footprint = (travelled + hit.t) * g_frame.pixelSpreadAngle / sqrt(max(abs(dot(hitNormal, v)), 0.05));
    Surface s = blendedSurface(materials, o, p, local, localNormal, footprint, uv, displacement);
    float3 shadingNormal = normalize(rotate(o.rotation, s.normal));
    float4 unusedReflection;
    float3 light = shade(p, hitNormal, shadingNormal, v, s, o.object, false, unusedReflection);
    // The fog between the mirror and what it shows.
    float fog = 1.0 - exp(-g_frame.fogDensity * hit.t * hit.t);
    return lerp(light, skyIrradiance(r) * 0.31830989, fog);
}

[shader("raygeneration")]
void rgReflect() {
    uint3 id = DispatchRaysIndex();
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
    float3 light = mirrorLight(from, r, travelled, weight.a);

    RWTexture2D<float4> colorOut = ResourceDescriptorHeap[g_pass.colorIndex];
    RWTexture2D<float> reactiveOut = ResourceDescriptorHeap[g_pass.reactiveIndex];
    float3 reflected = weight.rgb * light;
    float3 color = colorOut[id.xy].rgb + reflected;
    colorOut[id.xy] = float4(color, 1.0);
    // What a mirror shows moves unlike the mirror, whose motion the upscaler is given.
    reactiveOut[id.xy] = max(reactiveOut[id.xy], saturate(luminance(reflected) / max(luminance(color), 1e-4)));
}

// --- Transparency -------------------------------------------------------------------------

// After rgMain, which drew what is behind them: the tile's transparent Objects (loadTile), seen straight through. A
// pixel's ray marches them up to rgMain's hit; at the nearest one's surface, the color behind keeps what the surface
// does not reflect (envBrdf), tinted by the material's transmission; and the surface's own light (its reflections, and
// what it scatters back) is added. One layer: a transparent Object behind another is not drawn. A part of the surface with
// an opaque material is drawn over what is behind, as rgMain would draw it. Light does not bend.
[shader("raygeneration")]
void rgTransmit() {
    uint3 id = DispatchRaysIndex();
    if (any(id.xy >= uint2(g_frame.renderSize))) return;
    loadTile(id.xy / kTileSize);
    if (s_glassCount == 0) return;

    RWTexture2D<float> distanceOut = ResourceDescriptorHeap[g_pass.distanceIndex];
    float3 origin = g_frame.cameraPosition;
    float3 direction = pixelRay(float2(id.xy) + 0.5);
    float behind = min(distanceOut[id.xy], g_pass.maxDistance);
    Hit hit = march(origin, direction, s_tileStart, behind, kSourceTileGlass, 0.0);
    if (!hit.hit) return;
    float t = hit.t;
    uint glass = hit.object;
    float tolerance = max(g_pass.hitEpsilon * t, 1e-4);

    float3 p = origin + direction * t;
    GpuObject o = loadObject(glass);
    float3 local = toLocal(o, p);
    float3 previousLocal;
    float3 n = objectNormal(o, local, tolerance / o.scale, o.poseOffset == kInvalidIndex, previousLocal);
    float3 localNormal = rotateInverse(o.rotation, n);
    SurfaceUv uv;
    float3 localMotion;
    float displacement;
    MaterialSet materials = surfaceMaterials(o, local, uv, localMotion, displacement);
    uv.uv *= o.scale;
    uv.wrap *= o.scale;
    float3 v = -direction;
    float footprint = t * g_frame.pixelSpreadAngle / sqrt(max(abs(dot(n, v)), 0.05));
    Surface s = blendedSurface(materials, o, p, local, localNormal, footprint, uv, displacement);
    float3 shadingNormal = normalize(rotate(o.rotation, s.normal));

    // Mirror-smooth glass reflects the scene, as rgReflect does for an opaque mirror; other glass the sky alone.
    bool mirror = g_pass.mirrors != 0 && s.roughness <= kMirrorRoughness;
    float4 reflection;
    float3 light = shade(p, n, shadingNormal, v, s, o.object, mirror, reflection);
    if (mirror)
        light += reflection.rgb * mirrorLight(p + shadingNormal * (4.0 * tolerance), reflect(direction, shadingNormal), t, reflection.a);
    float fog = 1.0 - exp(-g_frame.fogDensity * t * t);

    RWTexture2D<float4> colorOut = ResourceDescriptorHeap[g_pass.colorIndex];
    RWTexture2D<float> reactiveOut = ResourceDescriptorHeap[g_pass.reactiveIndex];
    float3 color;
    if (any(s.transmission > 0.0)) {
        // The fog before the surface is in rgMain's color already: the surface's own light fades into it.
        light *= 1.0 - fog;
        color = light;
        float3 kept = s.transmission * (1.0 - envBrdf(s, saturate(dot(shadingNormal, v))));
        color += kept * colorOut[id.xy].rgb;
        // What is seen through moves unlike the surface, whose motion the upscaler is not given.
        reactiveOut[id.xy] = max(reactiveOut[id.xy], saturate(luminance(light) / max(luminance(color), 1e-4)));
    } else {
        // Opaque paint on a transparent Object: drawn as rgMain draws, over what is behind.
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
