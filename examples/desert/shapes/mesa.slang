// A mesa or a butte: a flat-topped block of layered rock of the given radius and height, its outline bent by noise
// (seed picks which), its cliffs stepping in a little at each stratum and leaning in toward the top, standing in a
// skirt of fallen rock and sand (slot 2). The cliff's strata alternate between slot 0 and slot 1. Its base is at
// y = 0 and goes on 40 m below, to stand on uneven ground.
import sdf;
import desert_noise;

public struct Mesa : IShape {
    public struct Params {
        public float radius;
        public float height;
        public float seed;
    }

    // The outline's noise moves the cliff by up to a quarter of the radius, and the strata and the lean by up to a
    // tenth of the height: a slope of about 1 in all, so the distances are scaled by this.
    static const float kFactor = 0.6;
    static const float kBelow = 40.0;
    static const float kStratum = 9.0;  // meters between the strata
    static const float kBlend = 0.6;    // how far the strata's slots blend

    public static Aabb bounds(Params prm) {
        float r = prm.radius * 1.8 + 0.4 * prm.height;
        return Aabb(float3(-r, -kBelow, -r), float3(r, prm.height * 1.05, r));
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float sx = prm.seed * 7919.0, sz = prm.seed * 3571.0;
        float outline = desertFractal(p.x + sx, p.z + sz, 1.3 / prm.radius, 3);
        float y = clamp(p.y / prm.height, 0.0, 1.0);
        // A step in at each stratum, sharp at its top: the cliff's bands.
        float band = p.y / kStratum;
        float step = desertSmooth((band - floor(band)) * 4.0) * 0.012 * prm.radius;
        float cliffRadius = prm.radius * (1.0 + 0.25 * outline) * (1.0 - 0.12 * y) - step;
        float r = length(p.xz);
        float top = p.y - prm.height * (1.0 + 0.03 * desertFractal(p.x - sz, p.z + sx, 2.0 / prm.radius, 2));
        float cliff = max(max(r - cliffRadius, top), -p.y - kBelow) * kFactor;

        // Strata: slot 0 and slot 1 by turns up the cliff, their edges bent with the outline.
        float layer = 0.5 + 0.5 * sin((p.y + 6.0 * outline) * 6.28318531 / (kStratum * 2.0));
        R rock = R.opSmoothUnion(R.leaf(cliff + kBlend * layer, 0), R.leaf(cliff + kBlend * (1.0 - layer), 1), kBlend);

        // The skirt: a cone of scree from about half the height down to well beyond the cliff's foot.
        float skirtRadius = prm.radius * (1.3 + 0.15 * outline) + 0.25 * prm.height;
        float skirt = max((r - skirtRadius) * 0.45 + p.y * 0.9, -p.y - kBelow) * kFactor;
        return R.opSmoothUnion(rock, R.leaf(skirt, 2), 0.08 * prm.height);
    }
}
