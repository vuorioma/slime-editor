// The interfaces every SDF node implements, and the two values a node can evaluate to.
//
// A node is a struct implementing ISdf: primitives are plain structs, modifiers and operations
// are generic over their children (Transform<Box>, Union<A, B>). An SdfTree becomes one nested
// type plus a constant of that type (see core/SdfCodegen.cpp), and the compiler specializes it.
//
// eval<R> is written once per node and serves both uses:
//   eval<float>      the distance alone, for marching, normals and shadows (mapDist)
//   eval<SdfSample>  the distance and the MaterialSet, once per hit (mapMaterial)
// Mirrors SdfOps in src/core/Sdf.cpp.

public static const float kSdfFar = 1e9;

// Up to four (id, weight) pairs, weights summing to 1. Ids are material slots inside a tree and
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

// What a node evaluates to. The operations combine two children's values.
public interface ISdfValue {
    static This leaf(float d, uint slot);
    float distance();
    This withDistance(float d);

    static This opUnion(This a, This b);
    static This opSmoothUnion(This a, This b, float k);
    static This opIntersect(This a, This b);
    static This opSmoothIntersect(This a, This b, float k);
    static This opSubtract(This a, This b);  // a minus b
    static This opSmoothSubtract(This a, This b, float k);
}

public extension float : ISdfValue {
    public static float leaf(float d, uint slot) { return d; }
    public float distance() { return this; }
    public float withDistance(float d) { return d; }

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

    public static SdfSample leaf(float d, uint slot) {
        SdfSample s;
        s.d = d;
        s.m = MaterialSet.single(slot);
        return s;
    }
    public float distance() { return d; }
    public SdfSample withDistance(float distance) {
        SdfSample s = this;
        s.d = distance;
        return s;
    }

    public static SdfSample opUnion(SdfSample a, SdfSample b) { return a.d < b.d ? a : b; }
    public static SdfSample opSmoothUnion(SdfSample a, SdfSample b, float k) {
        float t;
        SdfSample s;
        s.d = smoothMin(a.d, b.d, k, t);
        s.m = MaterialSet.blend(a.m, b.m, t);
        return s;
    }
    public static SdfSample opIntersect(SdfSample a, SdfSample b) { return a.d > b.d ? a : b; }
    public static SdfSample opSmoothIntersect(SdfSample a, SdfSample b, float k) {
        float t;
        SdfSample s;
        s.d = -smoothMin(-a.d, -b.d, k, t);
        s.m = MaterialSet.blend(a.m, b.m, t);
        return s;
    }
    // The carved faces keep the first child's materials.
    public static SdfSample opSubtract(SdfSample a, SdfSample b) { return a.withDistance(max(a.d, -b.d)); }
    public static SdfSample opSmoothSubtract(SdfSample a, SdfSample b, float k) { return a.withDistance(-smoothMin(-a.d, b.d, k)); }
}

public interface ISdf {
    R eval<R : ISdfValue>(float3 p);
}

// Distance to a box centered on the origin; also used for bounds tests.
public float sdBox(float3 p, float3 halfSize) {
    float3 q = abs(p) - halfSize;
    return length(max(q, 0.0)) + min(max(q.x, max(q.y, q.z)), 0.0);
}
