// The desert's ground: desertHeight (desert_noise.slang) over a square of side 2 * halfSize, dune sand (slot 0) in the
// dune fields and hardpan (slot 1) between them, blended where one turns into the other.
import sdf;
import desert_noise;

public struct DesertTerrain : IShape {
    public struct Params {
        public float halfSize;
    }

    // The ground is a height field, so p.y - height is no distance: divided by sqrt(1 + slope^2) at the steepest slope
    // (about 0.95, desertHeight), it is never more than one.
    static const float kFactor = 0.68;
    // The blend between the slots: each slot's distance is moved out by up to this, as the other takes over.
    static const float kBlend = 0.3;

    public static Aabb bounds(Params prm) {
        return Aabb(float3(-prm.halfSize, -80, -prm.halfSize), float3(prm.halfSize, 90, prm.halfSize));
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float d = (p.y - desertHeight(p.x, p.z)) * kFactor;
        float hardpan = 1.0 - desertDuneField(p.x, p.z);
        R sand = R.leaf(d + kBlend * hardpan, 0);
        R pan = R.leaf(d + kBlend * (1.0 - hardpan), 1);
        R ground = R.opSmoothUnion(sand, pan, kBlend);
        // The square's sides, so that the ground ends inside its bounds.
        float2 q = abs(p.xz) - prm.halfSize;
        return ground.withDistance(max(ground.distance(), max(q.x, q.y)));
    }
}
