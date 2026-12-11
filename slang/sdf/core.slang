// What a shape is (IShape, at the end) and the values it can evaluate to.
//
// A shape's eval<R> is written once and serves every use:
//   eval<float>      the distance alone, for marching and shadows (mapDist), and its gradient, for normals: Slang's
//                    automatic differentiation of eval<float> with respect to the point (mapGradient; a dev run's
//                    tetrahedral normals take finite differences of mapDist instead)
//   eval<SdfSample>  the distance, the MaterialSet, the SurfaceUv and the surface's motion, once per hit (mapMaterial)
// So eval and every function whose result the distance depends on are [Differentiable]; Slang reports one that is not.
// The bone parts of a rigged shape (bonePoint in modifiers.slang) and a shape's Params are read from the Pose of the
// Object being evaluated, which the generated scene module binds before it calls the shape (bindPose).

public static const float kSdfFar = 1e9;

// Slime's mod: a - b floor(a / b), as GLSL's, the remainder put back within [0, b) where the GPU's division, which is
// not exact, leaves it a whole b out: (mod 4 2) is 0, not 2. For b > 0.
public vector<float, N> modulo<let N : int>(vector<float, N> a, vector<float, N> b) {
    vector<float, N> r = a - b * floor(a / b);
    r = select(r >= b, r - b, r);
    return select(r < 0.0, r + b, r);
}
public float modulo(float a, float b) {
    float r = a - b * floor(a / b);
    r = r >= b ? r - b : r;
    return r < 0.0 ? r + b : r;
}

// One bone's displacement from the rest pose, as the rows of a 3x4 matrix: p' = rotation p + translation.
// Mirrors GpuBoneMatrix in slang/common/Shared.h.
public struct BoneMatrix {
    public float4 row0;
    public float4 row1;
    public float4 row2;

    [Differentiable, NoDiffThis] public float3x3 linear() { return float3x3(row0.xyz, row1.xyz, row2.xyz); }
    [Differentiable, NoDiffThis] public float3 translation() { return float3(row0.w, row1.w, row2.w); }
    [Differentiable, NoDiffThis] public float3 apply(float3 p) { return mul(linear(), p) + translation(); }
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
// by name (Object::Bind). A part is authored where the joint is in the rest pose (rest) and follows the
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
    [Differentiable]
    public float3 apply(float3 restPoint) {
        Pose pose = Pose.bound();
        if (!pose.posed()) return restPoint;
        return pose.bone(index).apply(restPoint);
    }
}

// Up to four (id, weight) pairs, weights summing to 1. Ids are material slots inside a shape and
// material IDs once mapped through an Object.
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

// The length of v. Its derivative is v / |v| (zero at zero), where the core module's keeps |v| from going below
// about 3e-4 and so shortens the gradient of a shorter vector: the outside part of a box, say, just outside its face.
// A shape file that imports sdf calls these rather than the core module's.
[Differentiable]
[ForwardDerivative(lengthForward)]
[BackwardDerivative(lengthBackward)]
public float length(float2 v) { return sqrt(dot(v, v)); }
[Differentiable]
[ForwardDerivative(lengthForward)]
[BackwardDerivative(lengthBackward)]
public float length(float3 v) { return sqrt(dot(v, v)); }

DifferentialPair<float> lengthForward(DifferentialPair<float2> v) {
    float l = sqrt(dot(v.p, v.p));
    return diffPair(l, l > 0.0 ? dot(v.p, v.d) / l : 0.0);
}
DifferentialPair<float> lengthForward(DifferentialPair<float3> v) {
    float l = sqrt(dot(v.p, v.p));
    return diffPair(l, l > 0.0 ? dot(v.p, v.d) / l : 0.0);
}
void lengthBackward(inout DifferentialPair<float2> v, float dOut) {
    float l = sqrt(dot(v.p, v.p));
    v = diffPair(v.p, l > 0.0 ? v.p * (dOut / l) : float2(0.0));
}
void lengthBackward(inout DifferentialPair<float3> v, float dOut) {
    float l = sqrt(dot(v.p, v.p));
    v = diffPair(v.p, l > 0.0 ? v.p * (dOut / l) : float3(0.0));
}

// The functions that round or take a sign, which the core module gives no derivative, so that a shape can call them
// with a value that depends on the point. Their derivative is zero, as they are flat where they do not jump. floor
// is x - frac(x), which is exact.
[Differentiable] public float floor(float x) { return x - frac(x); }
[Differentiable] public float2 floor(float2 x) { return x - frac(x); }
[Differentiable] public float3 floor(float3 x) { return x - frac(x); }
[Differentiable] public float ceil(float x) { return -floor(-x); }
[Differentiable] public float2 ceil(float2 x) { return -floor(-x); }
[Differentiable] public float3 ceil(float3 x) { return -floor(-x); }
[Differentiable] public float round(float x) { return floor(x + 0.5); }
[Differentiable] public float2 round(float2 x) { return floor(x + 0.5); }
[Differentiable] public float3 round(float3 x) { return floor(x + 0.5); }
[Differentiable] public float trunc(float x) { return x < 0.0 ? ceil(x) : floor(x); }
[Differentiable] public float sign(float x) { return x < 0.0 ? -1.0 : (x > 0.0 ? 1.0 : 0.0); }
[Differentiable] public float step(float edge, float x) { return x >= edge ? 1.0 : 0.0; }

// Smooth minimum (Inigo Quilez's quadratic polynomial), and the weight of b in the blend.
public float smoothMin(float a, float b, float k, out float weightOfB) {
    float h = max(k - abs(a - b), 0.0) / k;
    float m = h * h * 0.5;
    weightOfB = a < b ? m : 1.0 - m;
    return min(a, b) - h * h * k * 0.25;
}

// The weight of b in the materials of a smooth minimum whose materials blend over width k: a step where b becomes
// the nearer, for k 0.
public float paintWeight(float a, float b, float k) {
    if (k <= 0.0) return a < b ? 0.0 : 1.0;
    float t;
    smoothMin(a, b, k, t);
    return t;
}

[Differentiable]
public float smoothMin(float a, float b, float k) {
    float h = max(k - abs(a - b), 0.0) / k;
    return min(a, b) - h * h * k * 0.25;
}

// A surface's UV in its primitive's own frame, in meters, for the primitives that have one. Where mapped is 0 the surface is projected triplanar instead. wrap holds,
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

// What a shape evaluates to. The operations combine two parts' values. A leaf gives its distance, painted with a
// material slot, and optionally the UV of its surface (float ignores both). A modifier changes a part's distance
// with withDistance. A bone part sets the surface's motion (withMotion): where it was last frame, relative to the
// point. Only SdfSample keeps it, and the modifiers that turn or scale their child turn it with them (turnMotion).
// A displace by a volume notes how much of its amplitude it moved the surface (withDisplacement), which the material
// at a hit reads as (displacement); only SdfSample keeps it, and the innermost displace's stands.
//
// A value is IDifferentiable and the requirements are [Differentiable], so that the derivative of eval<float> goes
// through R: float's are differentiated, and SdfSample's are [TreatAsDifferentiable], as nothing takes the gradient of
// a sample. Without IDifferentiable, Slang would take a generic R as no_diff and drop the derivative.
public interface ISdfValue : IDifferentiable {
    [Differentiable] static This leaf(float d, uint slot);
    [Differentiable] static This leafUv(float d, uint slot, SurfaceUv uv);
    [Differentiable] float distance();
    [Differentiable] This withDistance(float d);
    [Differentiable] This withMotion(no_diff float3 motion);
    [Differentiable] This turnMotion(no_diff float3x3 m);
    // How much of its amplitude a displace moved the surface here, 0 to 1, unless one inside it has said already.
    [Differentiable] This withDisplacement(no_diff float mask);
    // Whether it carries the surface's materials: true for SdfSample, which is evaluated once per hit, so a modifier
    // that skips reading a texture far from the surface reads it anyway for the material.
    static bool carriesSurface();
    // The same value painted with another material slot: its distance, UV and motion kept.
    [Differentiable] This withSlot(no_diff uint slot);

    [Differentiable] static This opUnion(This a, This b);
    [Differentiable] static This opSmoothUnion(This a, This b, float k);
    // paint: how much of the blend the materials blend over, from 0 (a sharp seam) to 1 (all of it, as without).
    [Differentiable] static This opSmoothUnion(This a, This b, float k, float paint);
    [Differentiable] static This opIntersect(This a, This b);
    [Differentiable] static This opSmoothIntersect(This a, This b, float k);
    [Differentiable] static This opSmoothIntersect(This a, This b, float k, float paint);
    [Differentiable] static This opSubtract(This a, This b);  // a minus b
    [Differentiable] static This opSmoothSubtract(This a, This b, float k);
}

public extension float : ISdfValue {
    [Differentiable] public static float leaf(float d, uint slot) { return d; }
    [Differentiable] public static float leafUv(float d, uint slot, SurfaceUv uv) { return d; }
    [Differentiable] public float distance() { return this; }
    [Differentiable] public float withDistance(float d) { return d; }
    [Differentiable] public float withMotion(no_diff float3 motion) { return this; }
    [Differentiable] public float turnMotion(no_diff float3x3 m) { return this; }
    [Differentiable] public float withDisplacement(no_diff float mask) { return this; }
    public static bool carriesSurface() { return false; }
    [Differentiable] public float withSlot(no_diff uint slot) { return this; }

    [Differentiable] public static float opUnion(float a, float b) { return min(a, b); }
    [Differentiable] public static float opSmoothUnion(float a, float b, float k) { return smoothMin(a, b, k); }
    [Differentiable] public static float opSmoothUnion(float a, float b, float k, float paint) { return smoothMin(a, b, k); }
    [Differentiable] public static float opIntersect(float a, float b) { return max(a, b); }
    [Differentiable] public static float opSmoothIntersect(float a, float b, float k) { return -smoothMin(-a, -b, k); }
    [Differentiable] public static float opSmoothIntersect(float a, float b, float k, float paint) { return -smoothMin(-a, -b, k); }
    [Differentiable] public static float opSubtract(float a, float b) { return max(a, -b); }
    [Differentiable] public static float opSmoothSubtract(float a, float b, float k) { return -smoothMin(-a, b, k); }
}

public struct SdfSample : ISdfValue {
    public float d;
    public MaterialSet m;
    public SurfaceUv uv;
    public float3 motion;  // where the surface was last frame, relative to the point; zero unless a bone moves it
    public float displacement;  // how much of its amplitude a displace moved the surface, 0 to 1; 0 where none did
    public uint displaced;      // whether a displace has set displacement

    [TreatAsDifferentiable]
    public static SdfSample leaf(float d, uint slot) {
        SdfSample s;
        s.d = d;
        s.m = MaterialSet.single(slot);
        s.uv = SurfaceUv.none();
        s.motion = 0.0;
        s.displacement = 0.0;
        s.displaced = 0;
        return s;
    }
    [TreatAsDifferentiable]
    public static SdfSample leafUv(float d, uint slot, SurfaceUv uv) {
        SdfSample s = leaf(d, slot);
        s.uv = uv;
        return s;
    }
    [TreatAsDifferentiable]
    public SdfSample withMotion(no_diff float3 motion) {
        SdfSample s = this;
        s.motion = motion;
        return s;
    }
    [TreatAsDifferentiable]
    public SdfSample turnMotion(no_diff float3x3 m) { return withMotion(mul(m, motion)); }
    public static bool carriesSurface() { return true; }
    [TreatAsDifferentiable]
    public SdfSample withDisplacement(no_diff float mask) {
        if (displaced != 0) return this;
        SdfSample s = this;
        s.displacement = mask;
        s.displaced = 1;
        return s;
    }
    [TreatAsDifferentiable]
    public SdfSample withSlot(no_diff uint slot) {
        SdfSample s = this;
        s.m = MaterialSet.single(slot);
        return s;
    }
    [TreatAsDifferentiable]
    public float distance() { return d; }
    [TreatAsDifferentiable]
    public SdfSample withDistance(float distance) {
        SdfSample s = this;
        s.d = distance;
        return s;
    }

    // The UV goes with the surface the distance comes from.
    [TreatAsDifferentiable]
    public static SdfSample opUnion(SdfSample a, SdfSample b) { return a.d < b.d ? a : b; }
    [TreatAsDifferentiable]
    public static SdfSample opSmoothUnion(SdfSample a, SdfSample b, float k) { return opSmoothUnion(a, b, k, 1.0); }
    [TreatAsDifferentiable]
    public static SdfSample opSmoothUnion(SdfSample a, SdfSample b, float k, float paint) {
        float t;
        SdfSample s;
        s.d = smoothMin(a.d, b.d, k, t);
        float w = paintWeight(a.d, b.d, k * paint);
        s.m = MaterialSet.blend(a.m, b.m, w);
        s.uv = w < 0.5 ? a.uv : b.uv;
        // Across a joint the two bones' motions blend with the shapes, and so do the displacements.
        s.motion = lerp(a.motion, b.motion, t);
        s.displacement = lerp(a.displacement, b.displacement, t);
        s.displaced = a.displaced | b.displaced;
        return s;
    }
    [TreatAsDifferentiable]
    public static SdfSample opIntersect(SdfSample a, SdfSample b) { return a.d > b.d ? a : b; }
    [TreatAsDifferentiable]
    public static SdfSample opSmoothIntersect(SdfSample a, SdfSample b, float k) { return opSmoothIntersect(a, b, k, 1.0); }
    [TreatAsDifferentiable]
    public static SdfSample opSmoothIntersect(SdfSample a, SdfSample b, float k, float paint) {
        float t;
        SdfSample s;
        s.d = -smoothMin(-a.d, -b.d, k, t);
        float w = paintWeight(-a.d, -b.d, k * paint);
        s.m = MaterialSet.blend(a.m, b.m, w);
        s.uv = w < 0.5 ? a.uv : b.uv;
        s.motion = lerp(a.motion, b.motion, t);
        s.displacement = lerp(a.displacement, b.displacement, t);
        s.displaced = a.displaced | b.displaced;
        return s;
    }
    // The carved faces keep the first child's materials. Its walls are the cutter's own surface, so
    // they take the cutter's UV and displacement.
    [TreatAsDifferentiable]
    public static SdfSample opSubtract(SdfSample a, SdfSample b) {
        SdfSample s = a.withDistance(max(a.d, -b.d));
        if (-b.d > a.d) {
            s.uv = b.uv;
            s.displacement = b.displacement;
            s.displaced = b.displaced;
        }
        return s;
    }
    [TreatAsDifferentiable]
    public static SdfSample opSmoothSubtract(SdfSample a, SdfSample b, float k) {
        float t;
        SdfSample s = a.withDistance(-smoothMin(-a.d, b.d, k, t));
        s.uv = t < 0.5 ? a.uv : b.uv;
        s.displacement = lerp(a.displacement, b.displacement, t);
        s.displaced = a.displaced | b.displaced;
        return s;
    }
}

// The sign of a coordinate, with +1 at zero. Its derivative is zero.
[Differentiable]
public float signOf(float v) { return v < 0.0 ? -1.0 : 1.0; }

[Differentiable]
public float3x3 diagonal(float3 s) { return float3x3(s.x, 0, 0, 0, s.y, 0, 0, 0, s.z); }

// Distance to a box centered on the origin; also used for bounds tests.
[Differentiable]
public float sdBox(float3 p, float3 halfSize) {
    float3 q = abs(p) - halfSize;
    return length(max(q, 0.0)) + min(max(q.x, max(q.y, q.z)), 0.0);
}

// Distance in two dimensions to a rectangle's corner bevelled flat at 45 degrees, cut back chamfer along both sides;
// q is abs(p) - halfSize. Exact, and with chamfer 0 the plain rectangle's. Inigo Quilez's.
[Differentiable]
public float sdChamferedCorner(float2 q, float chamfer) {
    q = q.y > q.x ? q.yx : q;
    q.y += chamfer;
    if (q.y < 0.0 && q.y - 0.41421356 * q.x < 0.0) return q.x;
    if (q.x < q.y) return (q.x + q.y) * 0.70710678;
    return length(q);
}

// Distance in two dimensions to a circle of r1 at the origin, one of r2 at (0, h), and the tangents that join them:
// the cross section of a round cone, and the uneven capsule. Inigo Quilez's.
[Differentiable]
public float sdRoundCone(float2 q, float r1, float r2, float h) {
    q.x = abs(q.x);
    float b = (r1 - r2) / h;
    float a = sqrt(1.0 - b * b);
    float k = dot(q, float2(-b, a));
    if (k < 0.0) return length(q) - r1;
    if (k > a * h) return length(q - float2(0.0, h)) - r2;
    return dot(q, float2(a, b)) - r1;
}

// The value of no surface at all: what a union of parts starts from.
[Differentiable]
public R sdfNone<R : ISdfValue>() { return R.leaf(kSdfFar, 0); }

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
//   eval    the value at a local point: the distance alone (float), or with the material slots, UV and motion
//           (SdfSample). It must be exact or an underestimate of the distance. It is [Differentiable]: the normal
//           is its gradient with respect to p.
public interface IShape {
    associatedtype Params;
    static Aabb bounds(Params prm);
    [Differentiable] static R eval<R : ISdfValue>(float3 p, Params prm);
}

// A shape in parts: what a shape with many parts declares instead of IShape, so that the renderer culls its parts
// one by one, as it culls Objects, and a hit evaluates only the part it hit. The shape is the union of its parts, so
// what blends, carves or paints across parts goes in one part. Every part paints with the shape's material slots.
//
//   kParts      how many parts: a static const uint of the struct, which reflection reads
//   partBounds  the box in the shape's space that contains part's surface at these parameters
//   evalPart    the value of part at a local point, as eval's (exact or an underestimate; [Differentiable])
public interface IShapeParts {
    associatedtype Params;
    static Aabb partBounds(uint part, Params prm);
    [Differentiable] static R evalPart<R : ISdfValue>(uint part, float3 p, Params prm);
}

// A shadow shape: what a shape may declare as well, so that a dynamic Object of it casts its sun shadow, point light
// shadows and ambient occlusion with something cheaper than itself: usually a few capsules or boxes. An Object does
// not shadow itself with it. Without one, the Object casts them with its own shape. Static Objects always cast them
// with their own shape, so only dynamic ones use it.
//
//   shadowBounds  the box in the shape's space that contains the shadow shape at these parameters
//   shadow        the shadow shape's distance at a local point (exact or an underestimate)
public interface IShadowShape {
    associatedtype Params;
    static Aabb shadowBounds(Params prm);
    static float shadow(float3 p, Params prm);
}
