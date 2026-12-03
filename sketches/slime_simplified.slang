// SKETCH, not compiled: content/objects/slime/shapes/slime.slang written against a simplified Slang library. What the
// library would change: no <R> generic (one Sdf type, specialized by the engine), free functions instead of R.opX,
// materials painted on with paint() instead of a slot on every primitive, full sizes, and warps (stretch, noise) that
// keep the distance a bound themselves.
//
// A green slime 3.8 m across the arms and 2 m tall: a bell-shaped body on a ring of stubby legs, two arms curling out
// to its sides (X) ending in round knobs, wobbling and lumpy, with two oval eyes on +Z that glance about and blink.
// Origin on the floor under its middle.
import sdf;

public struct Slime : IShape, IShadowShape {
    public struct Params {
        public float time;  // seconds: drives the wobble, the legs, the arms and the eyes
    }

    static const uint kSlime = 0;
    static const uint kEyes = 1;
    static const float kScale = 3.75;               // modeled 0.53 m tall, then scaled up by this
    static const float3 kBody = float3(0, 0.27, 0);  // the body sphere's middle
    static const float kRadius = 0.26;

    // Everything the slime reaches as it moves: the arms' knobs, the squash and the ripples, scaled up.
    public static Aabb bounds(Params prm) { return Aabb(float3(-2.14, 0, -1.54), float3(2.14, 2.25, 1.54)); }

    // Shadows: the bell as a round cone and a sphere, and a capsule for each arm, still.
    public static float shadow(float3 p, Params prm) {
        Frame f = scale(p, kScale);
        float3 q = f.p;
        Sdf d = merge(roundCone(q - float3(0, 0.31, 0), 0.26, 0.11, 0.22), sphere(q - float3(0, 0.1, 0), 0.25));
        d = merge(d, capsule(mirrorX(q).p, float3(0.2, 0.13, 0), float3(0.46, 0.1, 0), 0.055));
        return f.apply(d).distance();
    }

    public static Sdf eval(float3 p, Params prm) {
        Frame f = scale(p, kScale);
        return f.apply(modeled(f.p, prm.time));
    }

    // The bell, its legs and its arms.
    static Sdf flesh(float3 p, float t) {
        // The body sphere narrowed towards a blunt crown, from the eyes up: a lean of our own, up to 0.45, so the
        // distance is divided by 1.45. Melted into a wider, lower sphere that flares out over the legs.
        float3 b = p - kBody;
        float above = max(p.y - 0.3, 0.0);
        b.xz *= 1.0 + 5.7 * above * above;
        Sdf body = smoothMerge(sphere(b, kRadius).scaledBy(1.0 / 1.45), sphere(p - float3(0, 0.1, 0), 0.25), 0.12);

        // Stubby legs, each foot shuffling in and out on its own beat.
        for (uint i = 0; i < 8; ++i) {
            float angle = radians(22.5 + 45.0 * i);
            float3 out = float3(cos(angle), 0, sin(angle));
            float reach = 0.3 + 0.015 * sin(1.5 * t + 0.8 * i);
            body = smoothMerge(body, roundCone(p, reach * out + float3(0, 0.02, 0), 0.2 * out + float3(0, 0.09, 0), 0.04, 0.06), 0.04);
        }

        // Two arms curling up into knobs that bob, modeled on +X.
        Frame arms = mirrorX(p);
        float bob = 0.02 * sin(1.8 * t);
        Sdf arm = smoothMerge(roundCone(arms.p, float3(0.4, 0.07 + 0.5 * bob, 0), float3(0.2, 0.14, 0), 0.04, 0.07),
                              sphere(arms.p - float3(0.46, 0.1 + bob, 0), 0.05), 0.04);
        return smoothMerge(body, arms.apply(arm), 0.05);
    }

    // An eye on side (1 or -1), glancing look meters aside and opened by open, standing on the body sphere's surface
    // where squash has moved it; grown by grow and sunk by sink.
    static Sdf eye(float3 p, float3 squash, float side, float look, float open, float grow, float sink) {
        float3 c = float3(0.075 * side + look, 0.3, 0);
        float2 across = (c - kBody).xy;
        c.z = sqrt(kRadius * kRadius - dot(across, across)) - sink;
        Frame f = stretch(p - squash * c, float3(1, open, 1));
        return f.apply(capsule(f.p, 0.03 + grow, 0.116 + 2 * grow));
    }

    // The slime as modeled, 0.53 m tall.
    static Sdf modeled(float3 p, float t) {
        // Squashed by gravity about the floor, its volume kept; ripples and lumps flow over the skin.
        float h = 1.0 + 0.05 * sin(2.2 * t);
        float3 squash = float3(rsqrt(h), h, rsqrt(h));
        Frame f = stretch(p, squash);
        Sdf slime = f.apply(flesh(f.p, t));
        slime = displace(slime, p + t * float3(0.3, 0.5, 0.2), 0.01, 2);
        slime = noise(slime, p - float3(0, 0.04 * t, 0), 0.03, 6, 2);
        slime = paint(kSlime, subtract(slime, halfSpace(p, float3(0, 1, 0))));

        // The eyes glance left and right and blink twice about every 3.5 s, stopping at 40% open.
        float look = 0.012 * clamp(3.0 * sin(0.9 * t), -1.0, 1.0);
        float beat = frac(0.29 * t);
        float shut = max(1.0 - smoothstep(0.0, 0.025, abs(beat - 0.5)), 1.0 - smoothstep(0.0, 0.025, abs(beat - 0.58)));
        float open = max(0.4, 1.0 - shut);

        // Shallow sockets cut with smooth edges, a glowing eye in each.
        for (int side = -1; side <= 1; side += 2) {
            slime = smoothSubtract(slime, eye(p, squash, side, look, open, 0.006, 0.012), 0.015);
            slime = merge(slime, paint(kEyes, eye(p, squash, side, look, open, 0.0, 0.022)));
        }
        return slime;
    }
}
