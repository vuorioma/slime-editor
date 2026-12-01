// A green slime 3.8 m across the arms and 2 m tall: a bell-shaped body on a ring of stubby legs, two arms curling out
// to its sides (X) ending in round knobs, wobbling and lumpy, with two oval eyes on +Z that glance about and blink. Origin on the floor under its middle. Slot 0 the slime, slot 1 the eyes.
import sdf;

public struct Slime : IShape, IShadowShape {
    public struct Params {
        public float time;  // seconds: drives the wobble, the legs, the arms and the eyes
    }

    static const float kScale = 3.75;     // the slime is modeled 0.53 m tall, then scaled up by this
    static const float3 kBody = float3(0, 0.27, 0);  // the body sphere's middle, before squashing
    static const float kRadius = 0.26;    // the body sphere's radius
    static const uint kLegs = 8;          // around the rim, none under the arms
    static const float kWobble = 0.01;    // how far the ripples move the skin in and out
    static const float kWobbleCells = 2;  // ripples per meter
    static const float kLumps = 0.03;    // how far the noise moves the skin in and out
    static const float kLumpCells = 6;   // noise cells per meter
    static const float kLumpFactor = 0.78;  // noise3Factor(kLumps, kLumpCells, 2), so the distance stays an underestimate
    static const float kEyeRadius = 0.03;   // the eyes' half width
    static const float kEyeStretch = 0.028; // how far the eyes' round ends are apart, halved

    // Modeled, the arms' knobs reach 0.51 m out and the feet 0.36 m; the body is 0.53 m tall. Squashing scales these by
    // up to 1.03 across and 1.05 up; the ripples and the noise add their amplitudes; then all of it by kScale.
    public static Aabb bounds(Params prm) {
        float3 reach = float3(0.53, 0.56, 0.37) + kWobble + kLumps;
        return Aabb(kScale * float3(-reach.x, 0, -reach.z), kScale * reach);
    }

    // What the slime casts shadows and occlusion with, as modeled and still (no squashing, ripples, lumps or eyes): a
    // round cone for the body, the bell's lower sphere for its flare, and a capsule for each arm. The legs are left out:
    // they are small and mostly under the body, and anything reaching past the skin rings the floor in shadow.
    public static float shadow(float3 p, Params prm) {
        float3 q = p / kScale;
        float d = sdfRoundCone<float>(q - float3(0, 0.31, 0), 0.26, 0.11, 0.11, 0);
        d = min(d, sdfSphere<float>(q - float3(0, 0.1, 0), 0.25, 0));
        d = min(d, sdfCapsule<float>(float3(abs(q.x), q.yz), float3(0.2, 0.13, 0), float3(0.46, 0.1, 0), 0.055, 0));
        return d * kScale;
    }

    public static Aabb shadowBounds(Params prm) { return bounds(prm); }

    // How much the slime is squashed at time t: its points scale by this about the floor. Its volume stays.
    static float3 squashed(float t) {
        float h = 1.0 + 0.05 * sin(2.2 * t);
        float w = 1.0 / sqrt(h);
        return float3(w, h, w);
    }

    // The slime's flesh, unsquashed: the body, its legs and its arms.
    [Differentiable]
    static R flesh<R : ISdfValue>(float3 q, float t) {
        // A bell: the body sphere, narrowed from the eyes up towards a blunt cone at the crown, melted into a wider,
        // lower one that flares out over the legs. The narrowing eases in (squared, so the skin has no crease where it
        // starts) to 1.3 across at the crown, and leans space by up to 0.35 where the skin is, so the distance is
        // scaled down by 1 / 1.45 to stay an underestimate.
        float3 b = q - kBody;
        float above = max(q.y - 0.3, 0.0);
        b.xz *= 1.0 + 5.7 * above * above;
        R slime = sdfSphere<R>(b, kRadius, 0);
        slime = slime.withDistance(slime.distance() * 0.69);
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
        return R.opSmoothUnion(slime, arms.apply(arm), 0.05);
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
        Frame f = scaled(p, kScale);
        return f.apply(modeled<R>(f.p, prm.time));
    }

    // The slime as modeled, 0.53 m tall.
    [Differentiable]
    static R modeled<R : ISdfValue>(float3 p, float t) {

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
        // narrow with them. A blink stops at 40% open: shut further, the squashed eye distorts the skin around it.
        float look = 0.012 * clamp(3.0 * sin(0.9 * t), -1.0, 1.0);
        float beat = frac(0.29 * t);
        float shut = max(1.0 - no_diff(smoothstep(0.0, 0.025, abs(beat - 0.5))), 1.0 - no_diff(smoothstep(0.0, 0.025, abs(beat - 0.58))));
        float open = max(0.4, 1.0 - shut);

        // Shallow sockets cut with smooth edges, and a glowing eye in the middle of each, nearly flush with the skin.
        for (int side = -1; side <= 1; side += 2) {
            slime = R.opSmoothSubtract(slime, eye<R>(p, k, float(side), look, open, 0.006, 0.012, 0), 0.015);
            slime = R.opUnion(slime, eye<R>(p, k, float(side), look, open, 0.0, 0.022, 1));
        }
        return slime;
    }
}
