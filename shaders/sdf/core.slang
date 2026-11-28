// The interfaces every SDF node implements, and the two values a node can evaluate to.
//
// A node is a struct implementing ISdf: primitives are plain structs, modifiers and operations
// are generic over their children (Transform<Box>, Union<A, B>). A shape becomes one nested
// type plus a constant of that type (see core/SdfCodegen.cpp), and the compiler specializes it.
//
// eval<R> is written once per node and serves both uses:
//   eval<float>      the distance alone, for marching, normals and shadows (mapDist)
//   eval<SdfSample>  the distance, the MaterialSet and the SurfaceUv, once per hit (mapMaterial)
// Mirrors SdfOps in src/core/Sdf.cpp.

public static const float kSdfFar = 1e9;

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
public interface ISdfValue {
    static This leafGrad(float d, float3 g, uint slot, SurfaceUv uv);
    float distance();
    This withDistance(float d);
    This remap(float d, float3x3 m, float3 offset);

    static This opUnion(This a, This b);
    static This opSmoothUnion(This a, This b, float k);
    static This opIntersect(This a, This b);
    static This opSmoothIntersect(This a, This b, float k);
    static This opSubtract(This a, This b);  // a minus b
    static This opSmoothSubtract(This a, This b, float k);
}

public extension float : ISdfValue {
    public static float leafGrad(float d, float3 g, uint slot, SurfaceUv uv) { return d; }
    public float distance() { return this; }
    public float withDistance(float d) { return d; }
    public float remap(float d, float3x3 m, float3 offset) { return d; }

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

    public static SdfSample leaf(float d, uint slot) {
        SdfSample s;
        s.d = d;
        s.m = MaterialSet.single(slot);
        s.uv = SurfaceUv.none();
        return s;
    }
    public static SdfSample leafUv(float d, uint slot, SurfaceUv uv) {
        SdfSample s = leaf(d, slot);
        s.uv = uv;
        return s;
    }
    public static SdfSample leafGrad(float d, float3 g, uint slot, SurfaceUv uv) { return leafUv(d, slot, uv); }
    public SdfSample remap(float distance, float3x3 m, float3 offset) { return withDistance(distance); }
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
        return s;
    }
    public static SdfSample opIntersect(SdfSample a, SdfSample b) { return a.d > b.d ? a : b; }
    public static SdfSample opSmoothIntersect(SdfSample a, SdfSample b, float k) {
        float t;
        SdfSample s;
        s.d = -smoothMin(-a.d, -b.d, k, t);
        s.m = MaterialSet.blend(a.m, b.m, t);
        s.uv = t < 0.5 ? a.uv : b.uv;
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
public struct SdfGrad : ISdfValue {
    public float d;
    public float3 g;

    public static SdfGrad leafGrad(float d, float3 g, uint slot, SurfaceUv uv) {
        SdfGrad s;
        s.d = d;
        s.g = g;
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
        return s;
    }

    // a weighted by 1 - wb plus b by wb, at the distance given.
    static SdfGrad blendGrad(SdfGrad a, SdfGrad b, float wb, float distance) {
        SdfGrad s;
        s.d = distance;
        s.g = a.g * (1.0 - wb) + b.g * wb;
        return s;
    }
    static SdfGrad negated(SdfGrad a) {
        SdfGrad s;
        s.d = -a.d;
        s.g = -a.g;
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
