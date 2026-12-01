// cave_tunnel.slang: one section of the cave, a stretch of the path (cave_path.slang) hollowed out of rough rock: a
// rounded tunnel size0 half wide and half high at the start, size1 at the end, its middle kCenterUp above the path,
// carved out of a hull kShell thicker. The tunnel's walls are lumpy with solid noise of the world point, so that
// neighboring sections meet without a seam: each section's rock ends square at its ends, while its tunnel runs
// kOverlap on into the next one. capStart and capEnd close the tunnel at that end instead, with a dome. Origin where
// the stretch starts, which is origin in the world. Slot 0 the rock.
import sdf;
import cave_path;

public struct CaveTunnel : IShape {
    public struct Params {
        public float3 origin;  // in the world, for the noise
        public float yaw;
        public float length;
        public float turn;
        public float grade;
        public float2 size0;
        public float2 size1;
        public uint capStart;
        public uint capEnd;
    }

    static const float kCenterUp = 3.0;
    static const float kShell = 9.0;
    static const float kOverlap = 12.0;
    static const float kDome = 7.5;  // how round a closed end is
    static const float kNoiseAmplitude = 3.3;
    static const float kNoiseFrequency = 0.047;
    static const uint kNoiseOctaves = 4;

    static Stretch stretch(Params prm) { return Stretch(float3(0), prm.yaw, prm.length, prm.turn, prm.grade); }
    static float reach(Params prm) { return max(prm.size0.x, prm.size1.x) + kShell; }

    public static Aabb bounds(Params prm) {
        float2 most = max(prm.size0, prm.size1);
        float across = most.x + kShell;
        float3 lo = float3(-across, kCenterUp - most.y - kShell, prm.capStart != 0 ? -kShell : 0.0);
        float3 hi = float3(across, kCenterUp + most.y + kShell, prm.capEnd != 0 ? prm.length + kShell : prm.length);
        return stretch(prm).bounds(lo, hi);
    }

    // The distance of a box in (cross section, along) from its 2D cross section's distance d and dz along.
    [Differentiable]
    static float capped(float d, float dz) {
        float2 w = float2(d, dz);
        return length(max(w, float2(0.0))) + min(max(w.x, w.y), 0.0);
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        Stretch st = stretch(prm);
        float3 a = locate(st, p);
        float2 size = lerp(prm.size0, prm.size1, saturate(a.z / prm.length));
        float rounding = min(size.x, size.y) * 0.8;
        float section = sdfRectangle<float>(float3(a.x, a.y - kCenterUp, 0.0), size, rounding, 0);

        // The tunnel: on past an open end, a dome at a closed one.
        float lo = prm.capStart != 0 ? 0.0 : -kOverlap;
        float hi = prm.capEnd != 0 ? prm.length : prm.length + kOverlap;
        float dz = abs(a.z - (lo + hi) * 0.5) - (hi - lo) * 0.5;
        float tunnel = capped(section + kDome, dz + kDome) - kDome;
        R hollow = withNoise3(R.leaf(tunnel, 0), p + prm.origin, kNoiseAmplitude, kNoiseFrequency, kNoiseOctaves,
                              noise3Factor(kNoiseAmplitude, kNoiseFrequency, kNoiseOctaves));

        // The rock around it, ending square where the section does, or past a closed end.
        float rockLo = prm.capStart != 0 ? -kShell : 0.0;
        float rockHi = prm.capEnd != 0 ? prm.length + kShell : prm.length;
        float rockDz = abs(a.z - (rockLo + rockHi) * 0.5) - (rockHi - rockLo) * 0.5;
        R rock = R.leaf(max(section - kShell, rockDz), 0);

        R cave = R.opSubtract(rock, hollow);
        return cave.withDistance(cave.distance() * no_diff(st.factor(reach(prm))));
    }
}
