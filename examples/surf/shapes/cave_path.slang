// cave_path.slang: the surf map's path, for the tunnel and ramp shapes, each placed where its stretch of it starts
// and found along it in its own space, where numbers stay small and its normals precise. A stretch starts at start
// heading yaw degrees (0 along +Z, 90 along +X),
// runs length meters while turning turn degrees in all at a constant rate (positive toward its +X side, as yaw
// grows), and goes down grade meters per meter. Its point (across, up, along): meters to its +X side, above the path
// and along it from the start. main.cpp places things with the same formulas.
import sdf;

public struct Stretch {
    public float3 start;
    public float yaw;
    public float length;
    public float turn;
    public float grade;

    public __init(float3 start, float yaw, float length, float turn, float grade) {
        this.start = start;
        this.yaw = yaw;
        this.length = length;
        this.turn = turn;
        this.grade = grade;
    }

    public bool curved() { return abs(turn) > 0.01; }
    public float radius() { return length / radians(abs(turn)); }

    // The world point at (across, up, along).
    public float3 place(float3 a) {
        float x = a.x;
        float z = a.z;
        if (curved()) {
            float side = turn < 0.0 ? -1.0 : 1.0;
            float r0 = radius();
            float r = r0 - side * a.x;
            float phi = a.z / r0;
            x = side * (r0 - r * cos(phi));
            z = r * sin(phi);
        }
        float s, c;
        sincos(radians(yaw), s, c);
        return start + float3(x * c + z * s, a.y - grade * a.z, -x * s + z * c);
    }

    // What the distance of a part laid out along the stretch is scaled by to stay an underestimate, for a part reach
    // meters across at most: the largest stretch of the map from the world to (across, up, along), where the inside
    // of a curve is shorter and the grade shears up along the path.
    public float factor(float reach) {
        float k = 1.0;
        if (curved()) {
            float r0 = radius();
            k = r0 / max(r0 - reach, 0.25 * r0);
        }
        float t = k * k * (1.0 + grade * grade) + 1.0;
        float largest = 0.5 * (t + sqrt(max(t * t - 4.0 * k * k, 0.0)));
        return 1.0 / sqrt(largest);
    }

    // The box around the part of the stretch between lo and hi in (across, up, along): sampled along it, grown by what
    // an arc bulges between the samples.
    public Aabb bounds(float3 lo, float3 hi) {
        const uint kSamples = 16;
        Aabb box = Aabb(place(lo), place(lo));
        for (uint i = 0; i <= kSamples; ++i) {
            float along = lerp(lo.z, hi.z, float(i) / float(kSamples));
            for (uint corner = 0; corner < 4; ++corner) {
                float3 a = float3((corner & 1) != 0 ? hi.x : lo.x, (corner & 2) != 0 ? hi.y : lo.y, along);
                float3 w = place(a);
                box = box.join(Aabb(w, w));
            }
        }
        float bulge = 0.0;
        if (curved()) {
            float step = (hi.z - lo.z) / radius() / float(kSamples);
            bulge = (radius() + max(abs(lo.x), abs(hi.x))) * (1.0 - cos(step * 0.5));
        }
        return box.grown(float3(bulge + 0.1));
    }
}

// The point p as (across, up, along) on the stretch. Past the ends, along keeps on going: a curve's along is its
// angle, measured from the curve's middle so that it is continuous all around but opposite.
[Differentiable]
public float3 locate(Stretch st, float3 p) {
    float3 q = p - st.start;
    float s, c;
    sincos(radians(st.yaw), s, c);
    float x = q.x * c - q.z * s;
    float z = q.x * s + q.z * c;
    float across = x;
    float along = z;
    if (st.curved()) {
        float side = st.turn < 0.0 ? -1.0 : 1.0;
        float r0 = st.radius();
        // From the center of the curve, at (side * r0, 0) in the stretch's frame.
        float2 v = float2(r0 - side * x, z);
        float half = radians(abs(st.turn)) * 0.5;
        float hs, hc;
        sincos(half, hs, hc);
        float2 turned = float2(v.x * hc + v.y * hs, v.y * hc - v.x * hs);
        float phi = half + atan2(turned.y, turned.x);
        across = side * (r0 - length(v));
        along = r0 * phi;
    }
    return float3(across, q.y + st.grade * along, along);
}
