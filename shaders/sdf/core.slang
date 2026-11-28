// The interfaces every SDF node implements, and the two values a node can evaluate to.
//
// A node is a struct implementing ISdf: primitives are plain structs, modifiers and operations
// are generic over their children (Transform<Box>, Union<A, B>). A shape becomes one nested
// type plus a constant of that type (see core/SdfCodegen.cpp), and the compiler specializes it.
//
// eval<R> is written once per node and serves every use:
//   eval<float>      the distance alone, for marching and shadows (mapDist)
//   eval<SdfSample>  the distance, the MaterialSet, the SurfaceUv and the surface's motion, once per hit (mapMaterial)
//   eval<SdfGrad>    the distance and its gradient, for normals (mapGradient)
// The bone parts of a rigged shape (BoneTransform in modifiers.slang) also read the Pose of the Object being
// evaluated, which is bound before eval (bindPose) rather than handed down through every node.
// Mirrors SdfOps in src/core/Sdf.cpp.

public static const float kSdfFar = 1e9;

// One bone's displacement from the rest pose, as the rows of a 3x4 matrix: p' = rotation p + translation.
// Mirrors GpuBoneMatrix in shaders/common/Shared.h.
public struct BoneMatrix {
    public float4 row0;
    public float4 row1;
    public float4 row2;

    public float3x3 linear() { return float3x3(row0.xyz, row1.xyz, row2.xyz); }
    public float3 translation() { return float3(row0.w, row1.w, row2.w); }
    public float3 apply(float3 p) { return mul(linear(), p) + translation(); }
}

// What a shape needs of the Object being evaluated. Its bones: a span of the poses buffer for this frame, and one
// for where the bones were last frame, for motion vectors. And the values of its shape's Params. A shape is shared
// by its Objects, so these are not part of it: the generated mapDist, mapMaterial and mapGradient bind them
// (bindPose) before they evaluate a shape with bone parts or Params, which read the bound ones. At rest (no pose)
// bone parts stay where they were authored.
public struct Pose {
    public static const uint kNone = 0xFFFFFFFF;

    public uint buffer;          // descriptor heap index of a StructuredBuffer<BoneMatrix>, kNone at rest
    public uint offset;          // the Object's first bone in it
    public uint previousOffset;  // and the first of last frame's, which map rest positions to where the surface was
    public uint restOffset;      // and the first of the joints' rest poses in object space, where parts are authored
    public uint params;          // descriptor heap index of a StructuredBuffer<uint>, the params buffer
    public uint paramsOffset;    // the Object's first value in it

    public static Pose rest() {
        Pose pose;
        pose.buffer = kNone;
        pose.offset = 0;
        pose.previousOffset = 0;
        pose.restOffset = 0;
        pose.params = kNone;
        pose.paramsOffset = 0;
        return pose;
    }

    public bool posed() { return buffer != kNone; }
    public BoneMatrix bone(uint index) {
        StructuredBuffer<BoneMatrix> bones = ResourceDescriptorHeap[buffer];
        return bones[offset + index];
    }
    public BoneMatrix previousBone(uint index) {
        StructuredBuffer<BoneMatrix> bones = ResourceDescriptorHeap[buffer];
        return bones[previousOffset + index];
    }
    public BoneMatrix restBone(uint index) {
        StructuredBuffer<BoneMatrix> bones = ResourceDescriptorHeap[buffer];
        return bones[restOffset + index];
    }

    public static Pose bound() { return s_boundPose; }
}

// The pose of the Object being evaluated, for this shader invocation. Only the generated scene module binds it,
// in the same statement that evaluates the shape, so no path to a bone part can miss it.
static Pose s_boundPose;
public void bindPose(Pose pose) { s_boundPose = pose; }

// A bone of the rig of the Object being evaluated, as a field of a shape's Params: C++ binds the field to a joint
// by name (ShapeComponent::Bind). A part is authored where the joint is in the rest pose (rest) and follows the
// bone with bonePoint (modifiers.slang). On an Object without a pose the bone stays at rest.
public struct Bone {
    public uint index;  // the joint's index in the skeleton

    // Where the joint is in the rest pose, in the Object's space.
    public float3 rest() {
        Pose pose = Pose.bound();
        if (!pose.posed()) return float3(0.0);
        return pose.restBone(index).translation();
    }
    // The bone's displacement from the rest pose, this frame and last.
    public BoneMatrix matrix() { return Pose.bound().bone(index); }
    public BoneMatrix previousMatrix() { return Pose.bound().previousBone(index); }
    // Where a point of the rest pose is now.
    public float3 apply(float3 restPoint) {
        Pose pose = Pose.bound();
        if (!pose.posed()) return restPoint;
        return pose.bone(index).apply(restPoint);
    }
}

// Up to four (id, weight) pairs, weights summing to 1. Ids are material slots inside a shape and
// material IDs once mapped through an Object. Mirrors src/core/MaterialSet.h.
public struct MaterialSet {
    public static const uint kMaxEntries = 4;

    public uint4 ids;
    public float4 weights;
    public uint count;

    public static MaterialSet single(uint id) {
        MaterialSet s;
        s.ids = uint4(id, 0, 0, 0);
        s.weights = float4(1, 0, 0, 0);
        s.count = 1;
        return s;
    }

    public static MaterialSet empty() {
        MaterialSet s;
        s.ids = 0;
        s.weights = 0;
        s.count = 0;
        return s;
    }

    // a weighted by 1 - t plus b weighted by t; past four entries the smallest weights are dropped.
    public static MaterialSet blend(MaterialSet a, MaterialSet b, float t) {
        if (t <= 0.0) return a;
        if (t >= 1.0) return b;
        MaterialSet r = empty();
        for (uint i = 0; i < a.count; ++i) r.add(a.ids[i], a.weights[i] * (1.0 - t));
        for (uint i = 0; i < b.count; ++i) r.add(b.ids[i], b.weights[i] * t);
        r.normalize();
        return r;
    }

    [mutating]
    public void add(uint id, float weight) {
        for (uint i = 0; i < count; ++i) {
            if (ids[i] == id) {
                weights[i] += weight;
                return;
            }
        }
        if (count < kMaxEntries) {
            ids[count] = id;
            weights[count] = weight;
            ++count;
            return;
        }
        uint smallest = 0;
        for (uint i = 1; i < count; ++i)
            if (weights[i] < weights[smallest]) smallest = i;
        if (weight > weights[smallest]) {
            ids[smallest] = id;
            weights[smallest] = weight;
        }
    }

    [mutating]
    public void normalize() {
        float total = weights.x + weights.y + weights.z + weights.w;
        if (total > 0.0) weights /= total;
    }
}

// Smooth minimum (Inigo Quilez's quadratic polynomial), and the weight of b in the blend.
public float smoothMin(float a, float b, float k, out float weightOfB) {
    float h = max(k - abs(a - b), 0.0) / k;
    float m = h * h * 0.5;
    weightOfB = a < b ? m : 1.0 - m;
    return min(a, b) - h * h * k * 0.25;
}

public float smoothMin(float a, float b, float k) {
    float unused;
    return smoothMin(a, b, k, unused);
}

// A surface's UV in its primitive's own frame, in meters, for the primitives that have one. Mirrors
// SurfaceUv in src/core/Sdf.h. Where mapped is 0 the surface is projected triplanar instead. wrap holds,
// for each axis, the length it takes once around a circle (0 when the axis does not wrap), so the
// texture can take a whole number of repeats round.
public struct SurfaceUv {
    public float2 uv;
    public float2 wrap;
    public uint mapped;

    public static SurfaceUv none() {
        SurfaceUv s;
        s.uv = 0;
        s.wrap = 0;
        s.mapped = 0;
        return s;
    }

    public static SurfaceUv planar(float2 uv) {
        SurfaceUv s;
        s.uv = uv;
        s.wrap = 0;
        s.mapped = 1;
        return s;
    }

    public static SurfaceUv wrapped(float2 uv, float2 wrap) {
        SurfaceUv s;
        s.uv = uv;
        s.wrap = wrap;
        s.mapped = 1;
        return s;
    }
}

// What a node evaluates to. The operations combine two children's values. A leaf gives its distance and its
// gradient (SdfGrad ignores the UV, the other two ignore the gradient). A modifier that moves the point maps the
// child's value back with remap: the new distance, and the child's gradient transformed by m, plus offset.
// A bone part sets the surface's motion (withMotion): where it was last frame, relative to the point. Only
// SdfSample keeps it, and the modifiers that turn or scale their child turn it with them (turnMotion).
public interface ISdfValue {
    static This leafGrad(float d, float3 g, uint slot, SurfaceUv uv);
    static This leafRaw(float d, uint slot);  // a distance whose gradient is not known (sdfRaw)
    float distance();
    This withDistance(float d);
    This remap(float d, float3x3 m, float3 offset);
    This withMotion(float3 motion);
    This turnMotion(float3x3 m);

    static This opUnion(This a, This b);
    static This opSmoothUnion(This a, This b, float k);
    static This opIntersect(This a, This b);
    static This opSmoothIntersect(This a, This b, float k);
    static This opSubtract(This a, This b);  // a minus b
    static This opSmoothSubtract(This a, This b, float k);
}

public extension float : ISdfValue {
    public static float leafGrad(float d, float3 g, uint slot, SurfaceUv uv) { return d; }
    public static float leafRaw(float d, uint slot) { return d; }
    public float distance() { return this; }
    public float withDistance(float d) { return d; }
    public float remap(float d, float3x3 m, float3 offset) { return d; }
    public float withMotion(float3 motion) { return this; }
    public float turnMotion(float3x3 m) { return this; }

    public static float opUnion(float a, float b) { return min(a, b); }
    public static float opSmoothUnion(float a, float b, float k) { return smoothMin(a, b, k); }
    public static float opIntersect(float a, float b) { return max(a, b); }
    public static float opSmoothIntersect(float a, float b, float k) { return -smoothMin(-a, -b, k); }
    public static float opSubtract(float a, float b) { return max(a, -b); }
    public static float opSmoothSubtract(float a, float b, float k) { return -smoothMin(-a, b, k); }
}

public struct SdfSample : ISdfValue {
    public float d;
    public MaterialSet m;
    public SurfaceUv uv;
    public float3 motion;  // where the surface was last frame, relative to the point; zero unless a bone moves it

    public static SdfSample leaf(float d, uint slot) {
        SdfSample s;
        s.d = d;
        s.m = MaterialSet.single(slot);
        s.uv = SurfaceUv.none();
        s.motion = 0.0;
        return s;
    }
    public static SdfSample leafUv(float d, uint slot, SurfaceUv uv) {
        SdfSample s = leaf(d, slot);
        s.uv = uv;
        return s;
    }
    public static SdfSample leafGrad(float d, float3 g, uint slot, SurfaceUv uv) { return leafUv(d, slot, uv); }
    public static SdfSample leafRaw(float d, uint slot) { return leaf(d, slot); }
    public SdfSample remap(float distance, float3x3 m, float3 offset) { return withDistance(distance); }
    public SdfSample withMotion(float3 motion) {
        SdfSample s = this;
        s.motion = motion;
        return s;
    }
    public SdfSample turnMotion(float3x3 m) { return withMotion(mul(m, motion)); }
    public float distance() { return d; }
    public SdfSample withDistance(float distance) {
        SdfSample s = this;
        s.d = distance;
        return s;
    }

    // The UV goes with the surface the distance comes from.
    public static SdfSample opUnion(SdfSample a, SdfSample b) { return a.d < b.d ? a : b; }
    public static SdfSample opSmoothUnion(SdfSample a, SdfSample b, float k) {
        float t;
        SdfSample s;
        s.d = smoothMin(a.d, b.d, k, t);
        s.m = MaterialSet.blend(a.m, b.m, t);
        s.uv = t < 0.5 ? a.uv : b.uv;
        // Across a joint the two bones' motions blend like their materials.
        s.motion = lerp(a.motion, b.motion, t);
        return s;
    }
    public static SdfSample opIntersect(SdfSample a, SdfSample b) { return a.d > b.d ? a : b; }
    public static SdfSample opSmoothIntersect(SdfSample a, SdfSample b, float k) {
        float t;
        SdfSample s;
        s.d = -smoothMin(-a.d, -b.d, k, t);
        s.m = MaterialSet.blend(a.m, b.m, t);
        s.uv = t < 0.5 ? a.uv : b.uv;
        s.motion = lerp(a.motion, b.motion, t);
        return s;
    }
    // The carved faces keep the first child's materials. Its walls are the cutter's own surface, so
    // they take the cutter's UV.
    public static SdfSample opSubtract(SdfSample a, SdfSample b) {
        SdfSample s = a.withDistance(max(a.d, -b.d));
        if (-b.d > a.d) s.uv = b.uv;
        return s;
    }
    public static SdfSample opSmoothSubtract(SdfSample a, SdfSample b, float k) {
        float t;
        SdfSample s = a.withDistance(-smoothMin(-a.d, b.d, k, t));
        s.uv = t < 0.5 ? a.uv : b.uv;
        return s;
    }
}

// The weight of b in the gradient of smoothMin(a, b, k): its derivative with respect to b, which is h / 2 where a
// is the smaller and 1 - h / 2 where b is (SmoothMinGradientWeight in src/core/Sdf.cpp).
public float smoothMinGradientWeight(float a, float b, float k) {
    float h = max(k - abs(a - b), 0.0) / k;
    return a < b ? h * 0.5 : 1.0 - h * 0.5;
}

// The distance and its gradient: the partial derivatives of the distance with respect to the point. Mirrors
// SdfGradient in src/core/Sdf.h. Hard operations take the gradient of the child they pick, and smooth ones blend
// the children's gradients by the derivative of the distance (the weights of smoothMinGradientWeight).
// A distance from a file's own math has no gradient to give (sdfRaw): it marks the value as unknown, the mark
// follows the value through everything that keeps a part of it, and whoever wanted the gradient takes it by
// finite differences of the distance instead (objectNormal in march/march.slang).
public struct SdfGrad : ISdfValue {
    public float d;
    public float3 g;
    public bool unknown;

    public static SdfGrad leafGrad(float d, float3 g, uint slot, SurfaceUv uv) {
        SdfGrad s;
        s.d = d;
        s.g = g;
        s.unknown = false;
        return s;
    }
    public static SdfGrad leafRaw(float d, uint slot) {
        SdfGrad s;
        s.d = d;
        s.g = 0.0;
        s.unknown = true;
        return s;
    }
    public float distance() { return d; }
    public SdfGrad withDistance(float distance) {
        SdfGrad s = this;
        s.d = distance;
        return s;
    }
    public SdfGrad remap(float distance, float3x3 m, float3 offset) {
        SdfGrad s;
        s.d = distance;
        s.g = mul(m, g) + offset;
        s.unknown = unknown;
        return s;
    }
    public SdfGrad withMotion(float3 motion) { return this; }
    public SdfGrad turnMotion(float3x3 m) { return this; }

    // a weighted by 1 - wb plus b by wb, at the distance given.
    static SdfGrad blendGrad(SdfGrad a, SdfGrad b, float wb, float distance) {
        SdfGrad s;
        s.d = distance;
        s.g = a.g * (1.0 - wb) + b.g * wb;
        s.unknown = (a.unknown && wb < 1.0) || (b.unknown && wb > 0.0);
        return s;
    }
    static SdfGrad negated(SdfGrad a) {
        SdfGrad s;
        s.d = -a.d;
        s.g = -a.g;
        s.unknown = a.unknown;
        return s;
    }

    public static SdfGrad opUnion(SdfGrad a, SdfGrad b) { return a.d < b.d ? a : b; }
    public static SdfGrad opSmoothUnion(SdfGrad a, SdfGrad b, float k) {
        return blendGrad(a, b, smoothMinGradientWeight(a.d, b.d, k), smoothMin(a.d, b.d, k));
    }
    public static SdfGrad opIntersect(SdfGrad a, SdfGrad b) { return a.d > b.d ? a : b; }
    public static SdfGrad opSmoothIntersect(SdfGrad a, SdfGrad b, float k) {
        return blendGrad(a, b, smoothMinGradientWeight(-a.d, -b.d, k), -smoothMin(-a.d, -b.d, k));
    }
    public static SdfGrad opSubtract(SdfGrad a, SdfGrad b) { return a.d > -b.d ? a : negated(b); }
    public static SdfGrad opSmoothSubtract(SdfGrad a, SdfGrad b, float k) {
        return blendGrad(a, negated(b), smoothMinGradientWeight(-a.d, b.d, k), -smoothMin(-a.d, b.d, k));
    }
}

// The sign of a coordinate, with +1 at zero: the derivative of |x| on the side it is taken.
public float signOf(float v) { return v < 0.0 ? -1.0 : 1.0; }

// v normalized, or fallback where v is zero.
public float3 unitOr(float3 v, float3 fallback) {
    float l = length(v);
    return l > 1e-9 ? v / l : fallback;
}

public float3x3 diagonal(float3 s) { return float3x3(s.x, 0, 0, 0, s.y, 0, 0, 0, s.z); }

public interface ISdf {
    R eval<R : ISdfValue>(float3 p);
}

// Distance to a box centered on the origin; also used for bounds tests.
public float sdBox(float3 p, float3 halfSize) {
    float3 q = abs(p) - halfSize;
    return length(max(q, 0.0)) + min(max(q.x, max(q.y, q.z)), 0.0);
}

// The value of a distance d that a shape file works out with its own math, painted with a material slot. Its
// surface has no UV (it is textured triplanar), and its normal is taken by finite differences of the distance,
// which costs four more evaluations of the shape per pixel it covers. A file that knows the gradient of its math
// gives it with R.leafGrad instead, and Slang can work it out (bwd_diff of a [Differentiable] function of p).
public R sdfRaw<R : ISdfValue>(float d, uint slot) { return R.leafRaw(d, slot); }

// The value of no surface at all: what a union of parts starts from.
public R sdfNone<R : ISdfValue>() { return R.leafGrad(kSdfFar, float3(0, 1, 0), 0, SurfaceUv.none()); }

// --- Shapes ---------------------------------------------------------------------------------------------------

// An axis-aligned box in a shape's local space: what a shape's bounds function returns. The methods build the box of
// a shape from the boxes of its parts, the way the parts are combined.
public struct Aabb {
    public float3 lo;
    public float3 hi;

    public __init(float3 lo, float3 hi) {
        this.lo = lo;
        this.hi = hi;
    }
    public static Aabb centered(float3 center, float3 halfSize) { return Aabb(center - halfSize, center + halfSize); }
    // The box around the segment from a to b swept by a sphere: a capsule, or a limb.
    public static Aabb around(float3 a, float3 b, float radius) { return Aabb(min(a, b) - radius, max(a, b) + radius); }

    public float3 center() { return (lo + hi) * 0.5; }
    public float3 halfSize() { return (hi - lo) * 0.5; }

    public Aabb join(Aabb other) { return Aabb(min(lo, other.lo), max(hi, other.hi)); }
    public Aabb moved(float3 offset) { return Aabb(lo + offset, hi + offset); }
    public Aabb grown(float3 amount) { return Aabb(lo - amount, hi + amount); }
    public Aabb scaled(float k) { return Aabb(min(lo * k, hi * k), max(lo * k, hi * k)); }
    // The box plus its mirror image across the chosen planes through the origin.
    public Aabb mirrored(bool x, bool y, bool z) {
        bool3 axes = bool3(x, y, z);
        return Aabb(select(axes, min(lo, -hi), lo), select(axes, max(hi, -lo), hi));
    }
    // The box around this one turned by a rotation matrix (p' = rotation p): the box around its eight corners.
    public Aabb turned(float3x3 rotation) {
        float3 h = halfSize();
        float3 extent = float3(dot(abs(rotation[0]), h), dot(abs(rotation[1]), h), dot(abs(rotation[2]), h));
        return Aabb.centered(mul(rotation, center()), extent);
    }
    // A box that holds this one at any angle about the Y axis: for copies around Y, and twists.
    public Aabb aroundY() {
        float2 far = max(abs(lo.xz), abs(hi.xz));
        float r = length(far);
        return Aabb(float3(-r, lo.y, -r), float3(r, hi.y, r));
    }
    // A box that holds this one at any rotation about the origin.
    public Aabb anyRotation() {
        float r = length(max(abs(lo), abs(hi)));
        return Aabb(float3(-r), float3(r));
    }
}

// A shape: what a .slang shape file declares, as a struct with only static members. C++ names the file, places
// Objects that show it, gives each slot its material and sets the values of Params per Object.
//
//   Params  every value C++ can set. Fields are float, int, uint, float2, float3, float4 or Bone. All of them are
//           read from the Object's span of the params buffer, so changing one never compiles; a constant that should
//           fold goes in the code or in a static const.
//   bounds  the local box that contains the surface at these parameters. It need not be tight.
//   eval    the value at a local point: the distance alone (float), with the material slots, UV and motion
//           (SdfSample), or with the gradient (SdfGrad). It must be exact or an underestimate of the distance.
public interface IShape {
    associatedtype Params;
    static Aabb bounds(Params prm);
    static R eval<R : ISdfValue>(float3 p, Params prm);
}
