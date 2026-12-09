// The gallery's stations: every primitive, modifier, operation and profile of the library, one per station, chosen
// by the station's number and modeled around its own origin. Slot 0 everywhere; the Slot and SmoothUnion stations
// paint a second part with slot 1.
import sdf;

public struct Stations : IShape {
    public struct Params {
        public uint station;
    }

    // The box of each station.
    static Aabb modeled(uint station) {
        switch (station) {
        // Primitives.
        case 0: return Aabb.centered(float3(0.0), float3(0.4));                              // sphere
        case 1: return Aabb.centered(float3(0.0), float3(0.35));                             // box
        case 2: return Aabb.centered(float3(0.0), float3(0.25, 0.45, 0.25));                 // capsule
        case 3: return Aabb.centered(float3(0.0), float3(0.35, 0.4, 0.35));                  // cylinder
        case 4: return Aabb.centered(float3(0.0), float3(0.47, 0.12, 0.47));                 // torus
        case 5: return Aabb.centered(float3(0.0), float3(0.4));                              // cone
        case 6: return Aabb.centered(float3(0.0), float3(0.45, 0.3, 0.35));                  // ellipsoid
        case 7: return Aabb.centered(float3(0.0), float3(0.495, 0.495, 0.01));               // plane
        // Modifiers.
        case 8: return Aabb.centered(float3(0.0), float3(0.5447, 0.4673, 0.4596));           // transform
        case 9: return Aabb.centered(float3(0.0), float3(0.48, 0.3, 0.48));                  // repeat
        case 10: return Aabb.centered(float3(0.0), float3(0.5523, 0.2, 0.5523));             // repeat polar
        case 11: return Aabb(float3(-0.42, 0, -0.42), float3(0.42, 0.5, 0.42));              // mirror
        case 12: return Aabb.centered(float3(0.0), float3(0.2121, 0.6, 0.2121));             // twist
        case 13: return Aabb.centered(float3(0.0), float3(0.5196));                          // bend
        case 14: return Aabb.centered(float3(0.0), float3(0.45));                            // displace
        case 15: return Aabb.centered(float3(0.0), float3(0.68, 0.28, 0.68));                // noise
        case 16: return Aabb.centered(float3(0.0), float3(0.3));                             // round
        case 17: return Aabb.centered(float3(0.0), float3(0.45));                            // onion
        case 18: return Aabb(float3(-0.35, -0.1, -0.35), float3(0.35, 0.5, 0.35));           // slot
        // Operations.
        case 19: return Aabb(float3(-0.45, 0, -0.35), float3(0.55, 0.7, 0.35));              // union
        case 20: return Aabb(float3(-0.5, -0.05, -0.4), float3(0.6, 0.75, 0.4));             // smooth union
        case 21:
        case 22:
        case 23: return Aabb.centered(float3(0.0), float3(0.35));                            // subtract, smoothed, intersect
        case 24: return Aabb.centered(float3(0.0), float3(0.25, 0.4, 0.25));                 // smooth intersect
        case 25: return Aabb(float3(-0.55, 0, -0.2), float3(0.55, 0.4, 0.5));                // union of a list
        case 26: return Aabb(float3(-0.4875, -0.0575, -0.3875), float3(0.5575, 0.6375, 0.3575));  // smooth union of a list
        // Profiles.
        case 27: return Aabb.centered(float3(0.0), float3(0.3, 0.2, 0.125));                 // extruded rectangle
        case 28: return Aabb(float3(-0.34, -0.2521, -0.125), float3(0.34, 0.34, 0.125));     // extruded arc
        case 29: return Aabb(float3(-0.32, -0.27, -0.15), float3(0.32, 0.32, 0.15));         // extruded triangle
        case 30: return Aabb.centered(float3(0.0), float3(0.35, 0.2, 0.35));                 // revolved rectangle
        case 31: return Aabb(float3(-0.6, -0.4, -0.6), float3(0.6, 0.42, 0.6));              // goblet
        case 32: return Aabb(float3(-0.425, -0.225, -0.425), float3(0.425, 0.445, 0.425));   // revolved smooth union
        default: return Aabb.centered(float3(0.0), float3(0.15, 0.26, 0.31));                // extruded segment
        }
    }

    // The profile of a goblet: a base, a stem and a hollow bowl.
    [Differentiable]
    static R goblet<R : ISdfValue>(float3 p) {
        R r = sdfRectangle<R>(p - float3(0.3, -0.37, 0), float2(0.3, 0.03), 0, 0);
        r = R.opUnion(r, sdfRectangle<R>(p - float3(0.04, -0.15, 0), float2(0.04, 0.25), 0, 0));
        R bowl = R.opSubtract(sdfCircle<R>(p - float3(0, 0.2, 0), 0.22, 0), sdfCircle<R>(p - float3(0, 0.27, 0), 0.18, 0));
        return R.opUnion(r, bowl);
    }

    [Differentiable]
    static R station<R : ISdfValue>(uint station, float3 p) {
        switch (station) {
        // Primitives: sphere, box, capsule, cylinder, torus, cone, ellipsoid and plane. Each is centered on its origin.
        case 0: return sdfSphere<R>(p, 0.4, 0);
        case 1: return sdfBox<R>(p, float3(0.35), 0.05, 0);
        case 2: return sdfCapsule<R>(p, 0.25, 0.2, 0);
        case 3: return sdfCylinder<R>(p, 0.35, 0.4, 0.02, 0);
        case 4: return sdfTorus<R>(p, 0.35, 0.12, 0);
        case 5: return sdfCone<R>(p, 0.4, 0.4, 0, 0);
        case 6: return sdfEllipsoid<R>(p, float3(0.45, 0.3, 0.35), 0);
        // A plane is a half-space, so it is bounded by a 0.99 m by 2 cm box, which leaves a plate standing on its bottom edge.
        case 7: return R.opIntersect(sdfPlane<R>(p, float3(0, 0, 1), 0, 0), sdfBox<R>(p, float3(0.495, 0.495, 0.01), 0, 0));

        // Modifiers: each takes one shape and changes it.
        case 8: {
            // Turned about Y, then about Z, then scaled.
            Frame s = scaled(p, 1.1);
            Frame z = rotatedZ(s.p, 20);
            Frame y = rotatedY(z.p, 35);
            return s.apply(z.apply(y.apply(sdfBox<R>(y.p, float3(0.3), 0.05, 0))));
        }
        // A 3 by 3 grid of copies.
        case 9: return sdfCylinder<R>(repeated(p, float3(0.4, 0, 0.4), float3(1, 0, 1)), 0.08, 0.3, 0, 0);
        case 10: {
            // Eight copies around the Y axis.
            Frame f = repeatedPolar(p, 8);
            return f.apply(sdfBox<R>(f.p - float3(0.5, 0, 0), float3(0.05, 0.2, 0.05), 0, 0));
        }
        case 11: {
            // One cylinder mirrored across the X and Z planes gives four.
            Frame f = mirrored(p, true, false, true);
            return f.apply(sdfCylinder<R>(f.p - float3(0.3, 0.25, 0.3), 0.12, 0.25, 0, 0));
        }
        case 12: {
            // A pillar turned about Y, 150 degrees per meter. Its corners are 0.2121 m from the axis.
            Frame f = twisted(p, 150, twistFactor(150, 0.2121));
            return f.apply(sdfBox<R>(f.p, float3(0.15, 0.6, 0.15), 0, 0));
        }
        case 13: {
            // A bar bent in the XY plane, 90 degrees per meter. Its corners are 0.5196 m from the origin.
            Frame f = bent(p, 90, bendFactor(90, 0.5196));
            return f.apply(sdfBox<R>(f.p, float3(0.5, 0.1, 0.1), 0, 0));
        }
        // A sphere with sine ripples.
        case 14: return displaced(sdfSphere<R>(p, 0.4, 0), p, 0.05, 18);
        // A box whose top is terrain.
        case 15: return withNoise(sdfBox<R>(p, float3(0.6, 0.2, 0.6), 0, 0), p, 0.08, 3, 4, noiseFactor(0.08, 3, 4));
        // A cube inflated by its rounding radius.
        case 16: return rounded(sdfBox<R>(p, float3(0.15), 0, 0), 0.15);
        // A hollow shell.
        case 17: return onion(sdfSphere<R>(p, 0.4, 0), 0.05);
        // A base in one material and a ball in another, picked by slot.
        case 18: return R.opUnion(sdfBox<R>(p, float3(0.35, 0.1, 0.35), 0, 0), sdfSphere<R>(p - float3(0, 0.3, 0), 0.2, 1));

        // Operations: each combines two or more shapes.
        case 19: return R.opUnion(sdfBox<R>(p - float3(-0.2, 0.25, 0), float3(0.25), 0, 0), sdfSphere<R>(p - float3(0.2, 0.35, 0), 0.35, 0));
        case 20: return R.opSmoothUnion(sdfBox<R>(p - float3(-0.2, 0.25, 0), float3(0.25), 0, 0), sdfSphere<R>(p - float3(0.2, 0.35, 0), 0.35, 1), 0.2);
        case 21: return R.opSubtract(sdfBox<R>(p, float3(0.35), 0, 0), sdfSphere<R>(p, 0.45, 0));
        case 22: return R.opSmoothSubtract(sdfBox<R>(p, float3(0.35), 0.05, 0), sdfCylinder<R>(p, 0.25, 0.5, 0, 0), 0.1);
        case 23: return R.opIntersect(sdfBox<R>(p, float3(0.35), 0, 0), sdfSphere<R>(p, 0.45, 0));
        case 24: return R.opSmoothIntersect(sdfCylinder<R>(p, 0.35, 0.4, 0, 0), sdfBox<R>(p, float3(0.25, 0.5, 0.25), 0, 0), 0.05);
        case 25: {
            R r = sdfSphere<R>(p - float3(-0.35, 0.2, 0), 0.2, 0);
            r = R.opUnion(r, sdfSphere<R>(p - float3(0.35, 0.2, 0), 0.2, 0));
            return R.opUnion(r, sdfSphere<R>(p - float3(0, 0.2, 0.3), 0.2, 0));
        }
        case 26: {
            R r = sdfSphere<R>(p - float3(0, 0.3, 0), 0.3, 0);
            r = R.opSmoothUnion(r, sdfSphere<R>(p - float3(0.3, 0.2, 0.1), 0.22, 0), 0.15);
            return R.opSmoothUnion(r, sdfSphere<R>(p - float3(-0.25, 0.2, -0.15), 0.2, 0), 0.15);
        }

        // Profiles: 2D shapes in the XY plane, made solid by extruded (along Z) or revolved (about Y).
        case 27: {
            // A rectangle with a hole through it.
            Extrusion e = extruded(p, 0.125);
            return e.apply(R.opSubtract(sdfRectangle<R>(e.p, float2(0.3, 0.2), 0.08, 0), sdfCircle<R>(e.p, 0.12, 0)));
        }
        case 28: {
            // A 270 degree arc, a C-shaped stroke.
            Extrusion e = extruded(p, 0.125);
            return e.apply(sdfArc<R>(e.p, 0.3, 270, 0.04, 0));
        }
        case 29: {
            // A triangle, a prism.
            Extrusion e = extruded(p, 0.15);
            return e.apply(rounded(sdfTriangle<R>(e.p, float2(-0.3, -0.25), float2(0.3, -0.25), float2(0, 0.3), 0), 0.02));
        }
        case 30: {
            // A rounded rectangle set off the axis by 0.3 m: a ring with a square section.
            Frame f = revolved(p, 0.3);
            return f.apply(sdfRectangle<R>(f.p, float2(0.05, 0.2), 0.03, 0));
        }
        case 31: {
            Frame f = revolved(p, 0);
            return f.apply(goblet<R>(f.p));
        }
        case 32: {
            // A bulb with soft joins: two circles smoothly unioned in the profile.
            Frame f = revolved(p, 0);
            return f.apply(R.opSmoothUnion(sdfCircle<R>(f.p - float3(0.2, 0, 0), 0.2, 0), sdfCircle<R>(f.p - float3(0.15, 0.3, 0), 0.12, 0), 0.1));
        }
        default: {
            // A rounded segment extruded into a capsule-like bar, then turned a quarter about Y.
            Frame f = rotatedY(p, 90);
            Extrusion e = extruded(f.p, 0.15);
            return f.apply(e.apply(rounded(sdfSegment<R>(e.p, float2(-0.25, -0.2), float2(0.25, 0.2), 0), 0.06)));
        }
        }
    }

    public static Aabb bounds(Params prm) { return modeled(prm.station); }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) { return station<R>(prm.station, p); }
}
