// A green slime 1 m across the arms and 0.55 m tall: a bell-shaped body on a ring of stubby legs standing in a thin
// puddle, two arms curling out to its sides (X) ending in round knobs, wobbling and lumpy, with two oval eyes on +Z
// that glance about and blink. Origin on the floor under its middle. Slot 0 the slime, slot 1 the eyes.
import sdf;

public struct Slime : IShape {
    public struct Params {
        public float time;  // seconds: drives the wobble, the legs, the arms and the eyes
    }

    static const float3 kBody = float3(0, 0.27, 0);  // the body sphere's middle, before squashing
    static const float kRadius = 0.26;    // the body sphere's radius
    static const uint kLegs = 8;          // around the rim, none under the arms
    static const float kWobble = 0.01;    // how far the ripples move the skin in and out
    static const float kWobbleCells = 6;  // ripples per meter
    static const float kLumps = 0.004;    // how far the noise moves the skin in and out
    static const float kLumpCells = 10;   // noise cells per meter
    static const float kLumpFactor = 0.78;  // noise3Factor(kLumps, kLumpCells, 2), so the distance stays an underestimate
    static const float kEyeRadius = 0.03;   // the eyes' half width
    static const float kEyeStretch = 0.028; // how far the eyes' round ends are apart, halved

    // The arms' knobs reach 0.51 m out and the puddle 0.37 m; the body is 0.53 m tall. Squashing scales these by up to
    // 1.03 across and 1.05 up; the ripples and the noise add their amplitudes.
    public static Aabb bounds(Params prm) {
        return Aabb(float3(-0.53, 0, -0.39), float3(0.53, 0.56, 0.39)).grown(kWobble + kLumps);
    }

    // How much the slime is squashed at time t: its points scale by this about the floor. Its volume stays.
    static float3 squashed(float t) {
        float h = 1.0 + 0.05 * sin(2.2 * t);
        float w = 1.0 / sqrt(h);
        return float3(w, h, w);
    }

    // The slime's flesh, unsquashed: the body, its legs, its arms and the puddle.
    [Differentiable]
    static R flesh<R : ISdfValue>(float3 q, float t) {
        // A bell: the body sphere melted into a wider, lower one that flares out over the legs.
        R slime = sdfSphere<R>(q - kBody, kRadius, 0);
        slime = R.opSmoothUnion(slime, sdfSphere<R>(q - float3(0, 0.1, 0), 0.25, 0), 0.12);

        // Stubby legs from under the body down to the floor, each foot shuffling in and out on its own beat.
        for (uint i = 0; i < kLegs; ++i) {
            float angle = 0.3926991 + 0.7853982 * float(i);
            float2 out = float2(cos(angle), sin(angle));
            float reach = 0.3 + 0.015 * sin(1.5 * t + 0.8 * float(i));
            float3 foot = float3(reach * out.x, 0.02, reach * out.y);
            float3 hip = float3(0.2 * out.x, 0.09, 0.2 * out.y);
            slime = R.opSmoothUnion(slime, sdfRoundCone<R>(q, foot, hip, 0.04, 0.06, 0), 0.04);
        }

        // Two arms reaching out to the sides and curling up into knobs that bob.
        Frame arms = mirrored(q, true, false, false);
        float bob = 0.02 * sin(1.8 * t);
        R arm = sdfRoundCone<R>(arms.p, float3(0.4, 0.07 + 0.5 * bob, 0), float3(0.2, 0.14, 0), 0.04, 0.07, 0);
        arm = R.opSmoothUnion(arm, sdfSphere<R>(arms.p - float3(0.46, 0.1 + bob, 0), 0.05, 0), 0.04);
        slime = R.opSmoothUnion(slime, arms.apply(arm), 0.05);

        // A thin puddle on the floor that the feet melt into.
        return R.opSmoothUnion(slime, sdfCylinder<R>(q, 0.36, 0.006, 0.005, 0), 0.04);
    }

    // An eye on side (1 or -1 along X), looking look meters aside and opened by open (1 open, small shut), as a slot
    // with round ends standing on the body sphere's surface, grown by grow.
    [Differentiable]
    static R eye<R : ISdfValue>(float3 p, float3 k, float side, float look, float open, float grow, float sink, uint slot) {
        float3 c = float3(0.075 * side + look, 0.3, 0);
        float2 across = (c - kBody).xy;
        c.z = sqrt(kRadius * kRadius - dot(across, across)) - sink;
        float3 e = p - k * c;
        R r = sdfCapsule<R>(e / float3(1, open, 1), kEyeRadius + grow, kEyeStretch, slot);
        return r.withDistance(r.distance() * open);
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float t = prm.time;

        // The flesh squashed by gravity about the floor: the distance is scaled down by the smaller scale, so it stays
        // an underestimate. Ripples run over it as time moves them through.
        float3 k = no_diff(squashed(t));
        R slime = flesh<R>(p / k, t);
        slime = slime.withDistance(slime.distance() * min(k.x, k.y));
        slime = displaced<R>(slime, p + float3(0.3 * t, 0.5 * t, 0.2 * t), kWobble, kWobbleCells);

        // Lumps flow slowly up over the skin.
        slime = withNoise3<R>(slime, p - float3(0, 0.04 * t, 0), kLumps, kLumpCells, 2, kLumpFactor);

        // Its bottom cut off at the floor.
        slime = R.opSubtract(slime, sdfPlane<R>(p, float3(0, 1, 0), 0, 0));

        // The eyes glance left and right, resting at each side, and blink twice about every 3.5 s; their sockets
        // close with them, so the skin heals over a shut eye.
        float look = 0.012 * clamp(3.0 * sin(0.9 * t), -1.0, 1.0);
        float beat = frac(0.29 * t);
        float shut = max(1.0 - no_diff(smoothstep(0.0, 0.025, abs(beat - 0.5))), 1.0 - no_diff(smoothstep(0.0, 0.025, abs(beat - 0.58))));
        float open = max(0.12, 1.0 - shut);

        // Shallow sockets cut with smooth edges, and a glowing eye in the middle of each, nearly flush with the skin.
        for (int side = -1; side <= 1; side += 2) {
            slime = R.opSmoothSubtract(slime, eye<R>(p, k, float(side), look, open, 0.006, 0.012, 0), 0.015);
            slime = R.opUnion(slime, eye<R>(p, k, float(side), look, open, 0.0, 0.022, 1));
        }
        return slime;
    }
}
