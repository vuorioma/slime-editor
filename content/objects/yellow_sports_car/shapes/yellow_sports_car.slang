// A mid-engine sports car 4.8 m long, 2.15 m wide at the mirrors and 1.44 m tall at the wing, with an open cockpit
// behind its windows. Origin on the ground under the middle of the car; the nose is on +Z, the driver on +X. Slot 0
// paint, 1 black trim, 2 glass, 3 tires, 4 wheel metal, 5 headlights, 6 taillights, 7 interior, 8 vent mesh,
// 9 mirror chrome. It is in nine parts, each culled by its own box: the body, the interior, the rear wing, the
// left and right mirrors, and the front left, front right, rear left and rear right wheels.
import sdf;

public struct YellowSportsCar : IShapeParts {
    public struct Params {}

    public static const uint kParts = 9;
    static const uint kBody = 0;
    static const uint kInterior = 1;
    static const uint kWing = 2;
    static const uint kMirror = 3;  // left, then right
    static const uint kWheel = 5;   // front left, front right, rear left, rear right

    static const uint kPaint = 0;
    static const uint kTrim = 1;
    static const uint kGlass = 2;
    static const uint kTire = 3;
    static const uint kMetal = 4;
    static const uint kHeadlight = 5;
    static const uint kTaillight = 6;
    static const uint kInteriorSlot = 7;
    static const uint kMesh = 8;
    static const uint kChrome = 9;

    // Wheels: axle Z, radius, half width and distance of the center from the middle of the car.
    static const float3 kFrontWheel = float3(1.34, 0.345, 0.135);
    static const float3 kRearWheel = float3(-1.39, 0.355, 0.17);
    static const float kFrontTrack = 0.86;
    static const float kRearTrack = 0.83;

    // The headlight's pocket runs from A to B; its lights face out along kHeadlightOut.
    static const float3 kHeadlightA = float3(0.48, 0.44, 2.33);
    static const float3 kHeadlightB = float3(0.80, 0.54, 2.10);
    static const float3 kHeadlightOut = float3(0.25, 0.55, 0.8);

    public static Aabb bounds(Params prm) { return Aabb(float3(-1.08, 0, -2.46), float3(1.08, 1.44, 2.46)); }

    // A box of the left side (x >= 0), on the right side for a part number past the left's.
    static Aabb onSide(Aabb box, bool right) {
        return right ? Aabb(float3(-box.hi.x, box.lo.y, box.lo.z), float3(-box.lo.x, box.hi.y, box.hi.z)) : box;
    }

    public static Aabb partBounds(uint part, Params prm) {
        if (part == kBody) return Aabb(float3(-1.02, 0, -2.46), float3(1.02, 1.25, 2.46));
        if (part == kInterior) return Aabb(float3(-0.72, 0.25, -0.58), float3(0.72, 1.24, 0.86));
        if (part == kWing) return Aabb(float3(-1.0, 0.95, -2.35), float3(1.0, 1.44, -1.9));
        if (part < kWheel) return onSide(Aabb(float3(0.78, 0.84, 0.58), float3(1.08, 1.04, 0.82)), part == kMirror + 1);
        uint wheel = part - kWheel;
        // The front tire bulges past its half width.
        Aabb front = Aabb.centered(float3(kFrontTrack, kFrontWheel.y, kFrontWheel.x), float3(kFrontWheel.z + 0.015, kFrontWheel.y, kFrontWheel.y));
        Aabb rear = Aabb.centered(float3(kRearTrack, kRearWheel.y, kRearWheel.x), float3(kRearWheel.z, kRearWheel.y, kRearWheel.y));
        return onSide(wheel < 2 ? front : rear, wheel % 2 == 1);
    }

    // a with b carved out, the cut faces painted with b's material.
    [Differentiable]
    static R carve<R : ISdfValue>(R a, R b) { return R.opIntersect(a, b.withDistance(-b.distance())); }

    // r painted all over with one slot.
    [Differentiable]
    static R paint<R : ISdfValue>(R r, uint slot) { return R.leaf(r.distance(), slot); }

    // The point of the segment from a to b nearest to p.
    [Differentiable]
    static float3 closestOnSegment(float3 p, no_diff float3 a, no_diff float3 b) {
        float3 ab = b - a;
        return a + ab * clamp(dot(p - a, ab) / dot(ab, ab), 0.0, 1.0);
    }

    // A plate in its own XY plane, halfSize across and 1.2 cm thick, pierced by a grid of hexagons 4 cm apart.
    [Differentiable]
    static R grille<R : ISdfValue>(float3 q, float2 halfSize) {
        float3 cell = repeated(q, float3(0.04, 0.04, 0), float3(30, 30, 0));
        R plate = sdfBox<R>(q, float3(halfSize, 0.006), 0, kMesh);
        return paint(R.opSubtract(plate, sdfHexPrism<R>(float3(cell.x, cell.z, cell.y), 0.015, 0.05, kMesh)), kMesh);
    }

    // The body seen from above, (x, z): the core between the fenders. It runs past the middle to x = -0.5, so its
    // inner edge is never the nearest.
    [Differentiable]
    static R plan<R : ISdfValue>(float3 m) {
        static const float2 kPlan[7] = {
            float2(-0.5, 2.40), float2(0.50, 2.40), float2(0.80, 2.28), float2(0.90, 2.0), float2(0.90, -2.0),
            float2(0.84, -2.38), float2(-0.5, -2.38)
        };
        return sdfPolygon<R, 7>(float3(m.x, m.z, 0), kPlan, kPaint);
    }

    // The room in the middle of the car, from the floor to the bottom of the cabin.
    [Differentiable]
    static R cockpit<R : ISdfValue>(float3 m, float top, uint slot) {
        return sdfBox<R>(m - float3(0, (0.27 + top) * 0.5, 0.15), float3(0.70, (top - 0.27) * 0.5, 0.62), 0.08, slot);
    }

    // The painted body, its cockpit, intakes, vents, wheel arches, seams and light pockets carved in. At m, x >= 0.
    [Differentiable]
    static R body<R : ISdfValue>(float3 m) {
        // Seen from the side (z, y) and from the front (x, y), as plan.
        static const float2 kSide[16] = {
            float2(2.42, 0.20), float2(2.40, 0.40), float2(2.24, 0.55), float2(1.90, 0.67), float2(1.40, 0.78),
            float2(0.95, 0.86), float2(0.20, 0.90), float2(-0.60, 0.97), float2(-1.40, 1.00), float2(-2.20, 1.00),
            float2(-2.36, 0.98), float2(-2.38, 0.40), float2(-2.26, 0.22), float2(-2.00, 0.14), float2(2.00, 0.12),
            float2(2.30, 0.14)
        };
        static const float2 kFront[6] = {
            float2(-0.5, 0.0), float2(0.90, 0.0), float2(0.92, 0.40), float2(0.85, 0.75), float2(0.62, 1.0),
            float2(-0.5, 1.05)
        };
        R outline = sdfPolygon<R, 16>(float3(m.z, m.y, 0), kSide, kPaint);
        R r = R.opSmoothIntersect(outline, plan<R>(m), 0.1);
        r = R.opSmoothIntersect(r, sdfPolygon<R, 6>(float3(m.x, m.y, 0), kFront, kPaint), 0.15);

        // Fenders swelling over the wheels, the front ones above the hood, tapering into the doors, kept inside the
        // outline.
        R fenders = sdfRoundCone<R>(m, float3(0.72, 0.50, 1.95), float3(0.72, 0.50, 0.20), 0.30, 0.16, kPaint);
        fenders = R.opUnion(fenders, sdfRoundCone<R>(m, float3(0.68, 0.60, -2.05), float3(0.68, 0.60, -0.30), 0.35, 0.2, kPaint));
        r = R.opSmoothUnion(r, fenders, 0.2);
        r = R.opSmoothIntersect(r, outline.withDistance(outline.distance() + 0.03), 0.06);
        r = carve(r, cockpit<R>(m, 1.21, kInteriorSlot));

        // The hood sits lower than the fenders, following the nose down at 12 degrees, with a V of slatted vents
        // across it, and three louvers on top of each front fender behind the wheel.
        Frame hood = rotatedX(m - float3(0, 0.92, 1.6), 12);
        r = R.opSmoothSubtract(r, hood.apply(sdfBox<R>(hood.p, float3(0.5, 0.25, 0.7), 0.1, kPaint)), 0.12);
        Frame vent = rotatedX(m - float3(0, 0.64, 1.80), 12);
        Frame wing = rotatedY(vent.p - float3(0.22, 0, 0), -7);
        r = carve(r, vent.apply(wing.apply(sdfBox<R>(wing.p, float3(0.24, 0.04, 0.035), 0.012, kTrim))));
        float3 slat = repeated(wing.p + float3(0, 0.045, 0), float3(0.06, 0, 0), float3(4, 0, 0));
        r = R.opUnion(r, vent.apply(wing.apply(sdfBox<R>(slat, float3(0.005, 0.012, 0.03), 0.002, kMesh))));
        float3 louver = repeated(m - float3(0.74, 0.80, 0.95), float3(0, 0, 0.07), float3(0, 0, 1));
        r = carve(r, sdfBox<R>(louver, float3(0.10, 0.04, 0.015), 0.008, kTrim));

        if (reaches(m, Aabb(float3(0.38, 0.34, 1.98), float3(0.92, 0.66, 2.45)), r)) r = headlight<R>(m, r);

        // The front intakes, wrapping round the corners, and the low one in the middle, with a hexagon mesh inside
        // them.
        static const float2 kOuterIntake[4] = { float2(0.40, 0.17), float2(0.88, 0.17), float2(0.94, 0.44), float2(0.50, 0.38) };
        static const float2 kMiddleIntake[4] = { float2(-0.5, 0.15), float2(0.33, 0.15), float2(0.28, 0.30), float2(-0.5, 0.30) };
        Extrusion nose = extruded(m - float3(0, 0, 2.44), 0.14);
        R intakes = R.opUnion(nose.apply(sdfPolygon<R, 4>(nose.p, kOuterIntake, kTrim)), nose.apply(sdfPolygon<R, 4>(nose.p, kMiddleIntake, kTrim)));
        r = carve(r, intakes);
        if (reaches(m, Aabb(float3(0, 0.15, 2.30), float3(0.94, 0.44, 2.32)), r))
            r = R.opUnion(r, paint(R.opIntersect(grille<R>(m - float3(0, 0.30, 2.31), float2(0.94, 0.15)), intakes), kMesh));

        // The side scoop behind the door, opening into an intake leaning back at the top, a mesh at its back.
        r = R.opSmoothSubtract(r, sdfCapsule<R>(m, float3(1.14, 0.56, 0.05), float3(1.14, 0.56, -0.75), 0.26, kPaint), 0.1);
        Frame intake = rotatedX(m - float3(0.98, 0.56, -0.78), -18);
        r = carve(r, intake.apply(sdfBox<R>(intake.p, float3(0.14, 0.2, 0.22), 0.04, kTrim)));
        if (reaches(m, Aabb(float3(0.86, 0.32, -1.06), float3(0.95, 0.80, -0.50)), r))
            r = R.opUnion(r, intake.apply(grille<R>(float3(intake.p.z, intake.p.y, intake.p.x + 0.06), float2(0.21, 0.19))));
        // An intake on the rear fender, behind the side window, with a mesh in it.
        r = carve(r, sdfBox<R>(m - float3(0.80, 0.98, -0.98), float3(0.08, 0.04, 0.16), 0.02, kTrim));
        r = R.opUnion(r, grille<R>(float3(m.x - 0.80, m.z + 0.98, m.y - 0.955), float2(0.07, 0.15)));

        // The door's seam: the outline of a rounded rectangle, cut through the skin of the side.
        R seam = R.opIntersect(onion(sdfRectangle<R>(float3(m.z - 0.30, m.y - 0.53, 0), float2(0.6, 0.33), 0.1, kTrim), 0.006),
                               sdfBox<R>(m - float3(0.95, 0.5, 0.3), float3(0.2, 0.5, 1.0), 0, kTrim));
        r = carve(r, seam);

        // Wheel arches, open to the outside only.
        r = carve(r, sdfCylinder<R>(m, float3(0.55, kFrontWheel.y + 0.01, kFrontWheel.x), float3(1.3, kFrontWheel.y + 0.01, kFrontWheel.x), kFrontWheel.y + 0.035, 0, kTrim));
        r = carve(r, sdfCylinder<R>(m, float3(0.55, kRearWheel.y + 0.01, kRearWheel.x), float3(1.3, kRearWheel.y + 0.01, kRearWheel.x), kRearWheel.y + 0.035, 0, kTrim));

        // Louvers over the engine, the black band across the tail, the meshed vents at its corners and the
        // taillight pockets, wrapping round to the sides.
        float3 engine = repeated(m - float3(0, 1.0, -1.88), float3(0, 0, 0.09), float3(0, 0, 2));
        r = carve(r, sdfBox<R>(engine, float3(0.36, 0.025, 0.02), 0.008, kTrim));
        r = carve(r, sdfBox<R>(m - float3(0, 0.55, -2.40), float3(0.62, 0.13, 0.08), 0.03, kTrim));
        r = carve(r, sdfBox<R>(m - float3(0.80, 0.52, -2.40), float3(0.10, 0.09, 0.08), 0.03, kTrim));
        r = R.opUnion(r, grille<R>(m - float3(0.80, 0.52, -2.34), float2(0.09, 0.08)));
        r = carve(r, sdfCapsule<R>(m, float3(0.40, 0.88, -2.38), float3(0.82, 0.86, -2.30), 0.035, kTrim));
        return carve(r, sdfCapsule<R>(m, float3(0.82, 0.86, -2.30), float3(0.90, 0.84, -2.10), 0.03, kTrim));
    }

    // The cabin: a shell 2.5 cm thick with the windshield and side windows open, a black roof panel, painted
    // windshield pillars and rear quarters, and the glass over the engine. At m, x >= 0.
    [Differentiable]
    static R cabin<R : ISdfValue>(float3 m) {
        static const float2 kSide[7] = {
            float2(1.05, 0.80), float2(0.20, 1.20), float2(-0.20, 1.235), float2(-0.60, 1.22), float2(-0.95, 1.12),
            float2(-1.60, 0.98), float2(-1.60, 0.80)
        };
        R outer = sdfPolygon<R, 7>(float3(m.z, m.y, 0), kSide, kGlass);
        // Narrowing toward the roof: 0.8 m each side at y = 0.8, 0.56 m at y = 1.25.
        outer = R.opSmoothIntersect(outer, sdfIsoscelesTrapezoid<R>(float3(m.x, m.y - 1.025, 0), 0.80, 0.56, 0.225, kGlass), 0.06);
        // Lined inside with the interior's material.
        R r = carve(outer, R.opUnion(outer.withDistance(outer.distance() + 0.025), cockpit<R>(m, 0.9, kInteriorSlot)));

        // The panels are the outer part of the shell grown a little, where a region holds them.
        float skin = max(outer.distance() - 0.004, -outer.distance() - 0.02);
        r = R.opUnion(r, R.leaf(max(skin, sdBox(m - float3(0, 1.24, -0.25), float3(0.50, 0.05, 0.42)) - 0.05), kTrim));
        r = R.opUnion(r, R.leaf(max(skin, length(m - closestOnSegment(m, float3(0.78, 0.81, 1.03), float3(0.575, 1.19, 0.21))) - 0.045), kPaint));
        r = R.opUnion(r, R.leaf(max(skin, sdBox(m - float3(0.85, 1.0, -1.25), float3(0.32, 0.3, 0.62))), kPaint));

        // The windshield's opening: a slab along its slope, 25 degrees up from level, inside the pillars.
        Frame shield = rotatedX(m - float3(0, 1.0, 0.625), 25.2);
        float pillars = sdfIsoscelesTrapezoid<float>(float3(m.x, m.y - 1.025, 0), 0.77, 0.45, 0.30, 0);
        r = R.opSubtract(r, R.leaf(max(sdBox(shield.p, float3(2.0, 0.06, 0.40)), pillars), kGlass));
        // The side window's opening, seen from the side (z, y), through the outer wall only.
        static const float2 kWindow[6] = {
            float2(0.80, 0.88), float2(0.22, 1.14), float2(-0.25, 1.17), float2(-0.44, 1.12), float2(-0.48, 0.92),
            float2(-0.45, 0.88)
        };
        return R.opSubtract(r, R.leaf(max(sdfPolygon<float, 6>(float3(m.z, m.y, 0), kWindow, 0), 0.45 - m.x), kGlass));
    }

    // The seats, dashboard, steering wheel, console and the bulkhead behind the seats, at p: the steering wheel is
    // on the driver's side, +X.
    [Differentiable]
    static R interior<R : ISdfValue>(float3 p) {
        // Two bucket seats, each with bolsters along its cushion and back and a painted stripe down the back.
        Frame seats = mirrored(p, true, false, false);
        float3 s = seats.p - float3(0.38, 0, 0);
        R seat = sdfBox<R>(s - float3(0, 0.38, -0.05), float3(0.21, 0.06, 0.23), 0.05, kInteriorSlot);
        Frame back = rotatedX(s - float3(0, 0.70, -0.30), -14);
        seat = R.opSmoothUnion(seat, back.apply(sdfBox<R>(back.p, float3(0.20, 0.30, 0.06), 0.05, kInteriorSlot)), 0.05);
        Frame edge = mirrored(back.p, true, false, false);
        seat = R.opUnion(seat, back.apply(edge.apply(sdfCapsule<R>(edge.p, float3(0.19, -0.22, 0.05), float3(0.19, 0.18, 0.05), 0.045, kInteriorSlot))));
        seat = R.opUnion(seat, back.apply(sdfBox<R>(back.p - float3(0, 0.05, 0.062), float3(0.03, 0.2, 0.006), 0.003, kPaint)));
        Frame cushion = mirrored(s, true, false, false);
        seat = R.opUnion(seat, cushion.apply(sdfCapsule<R>(cushion.p, float3(0.19, 0.44, 0.15), float3(0.19, 0.44, -0.22), 0.045, kInteriorSlot)));
        R r = seats.apply(seat);

        // The console between the seats, the dashboard with the instruments' hood over the driver's side and a
        // screen in the middle, and the bulkhead.
        r = R.opUnion(r, sdfBox<R>(p - float3(0, 0.45, 0.25), float3(0.10, 0.16, 0.42), 0.04, kInteriorSlot));
        r = R.opUnion(r, sdfBox<R>(p - float3(0, 0.78, 0.70), float3(0.70, 0.09, 0.16), 0.06, kInteriorSlot));
        r = R.opUnion(r, sdfBox<R>(p - float3(0.38, 0.87, 0.60), float3(0.17, 0.035, 0.07), 0.03, kInteriorSlot));
        Frame screen = rotatedX(p - float3(0, 0.84, 0.56), -20);
        r = R.opUnion(r, screen.apply(sdfBox<R>(screen.p, float3(0.10, 0.06, 0.008), 0.004, kGlass)));
        r = R.opUnion(r, sdfBox<R>(p - float3(0, 0.75, -0.52), float3(0.72, 0.47, 0.03), 0.02, kInteriorSlot));

        // The steering wheel, facing the driver 20 degrees back from upright, on its column.
        float3 hub = float3(0.38, 0.74, 0.42);
        Frame steer = rotatedX(p - hub, -70);
        R wheel = sdfTorus<R>(steer.p, 0.17, 0.018, kInteriorSlot);
        wheel = R.opUnion(wheel, sdfBox<R>(steer.p, float3(0.16, 0.012, 0.02), 0.008, kInteriorSlot));
        wheel = R.opUnion(wheel, sdfBox<R>(steer.p + float3(0, 0, 0.08), float3(0.02, 0.012, 0.08), 0.008, kInteriorSlot));
        wheel = R.opUnion(wheel, sdfCylinder<R>(steer.p, 0.05, 0.02, 0.01, kInteriorSlot));
        r = R.opUnion(r, steer.apply(wheel));
        return R.opUnion(r, sdfCapsule<R>(p, hub, float3(0.38, 0.80, 0.66), 0.03, kInteriorSlot));
    }

    // The surface of r painted with slot, a layer thick, where the 2D distance d is inside.
    [Differentiable]
    static R decal<R : ISdfValue>(R r, R skin, float d, float layer, uint slot) {
        return R.opUnion(r, R.leaf(max(skin.distance() - layer, d), slot));
    }

    // The headlight painted onto the body r, so it follows its surface: seen along kHeadlightOut, a dark lens
    // widening outward, two chrome projector rings with glass in them, and a strip of light along the top of the
    // lens that hooks down at its inner end.
    [Differentiable]
    static R headlight<R : ISdfValue>(float3 m, R r) {
        float3 out = normalize(kHeadlightOut);
        float3 along = kHeadlightB - kHeadlightA;
        float span = sqrt(dot(along, along));
        float3 u = along / span;
        float3 v = normalize(cross(out, u));
        float3 q = m - kHeadlightA;
        float2 s = float2(dot(q, u), dot(q, v));
        // Only near the body's front corner, not where the line of sight passes through the car.
        float depth = abs(dot(q, out)) - 0.12;
        float t = clamp(s.x / span, 0.0, 1.0);
        float lens = max(sqrt(dot(s - float2(t * span, 0), s - float2(t * span, 0))) - lerp(0.035, 0.055, t), depth);
        R skin = r;
        r = decal(r, skin, lens, 0.003, kGlass);
        for (int i = 0; i < 2; ++i) {
            float2 c = float2(span * (0.4 + 0.3 * float(i)), -0.004);
            float ring = sqrt(dot(s - c, s - c));
            r = decal(r, skin, max(ring - 0.024, depth), 0.004, kChrome);
            r = decal(r, skin, max(ring - 0.015, depth), 0.005, kGlass);
        }
        // The strip, along the lens's upper edge, and its hook.
        float2 a = float2(0.0, 0.026);
        float2 b = float2(span, 0.042);
        float2 hook = float2(-0.012, -0.02);
        float2 ab = b - a;
        float2 ah = hook - a;
        float2 ns = s - a - ab * clamp(dot(s - a, ab) / dot(ab, ab), 0.0, 1.0);
        float2 nh = s - a - ah * clamp(dot(s - a, ah) / dot(ah, ah), 0.0, 1.0);
        float strip = min(sqrt(dot(ns, ns)), sqrt(dot(nh, nh))) - 0.007;
        return decal(r, skin, max(strip, depth), 0.006, kHeadlight);
    }

    // A wheel in its own frame: the axle along Y, the outer face on +Y.
    [Differentiable]
    static R wheel<R : ISdfValue>(float3 w, float radius, float halfWidth) {
        float rim = radius - 0.08;
        // The tire, with three grooves round its tread, blocks cut into its shoulders and a ring on its sidewall.
        R tire = sdfCylinder<R>(w, radius, halfWidth, 0.05, kTire);
        tire = R.opSubtract(tire, sdfCylinder<R>(w, rim, halfWidth + 0.1, 0, kTire));
        for (int i = -1; i <= 1; ++i)
            tire = R.opSubtract(tire, sdfTorus<R>(w - float3(0, 0.4 * halfWidth * float(i), 0), radius, 0.009, kTire));
        Frame tread = repeatedPolar(w, 64);
        Frame shoulder = mirrored(tread.p, false, true, false);
        tire = R.opSubtract(tire, tread.apply(shoulder.apply(sdfBox<R>(shoulder.p - float3(radius, halfWidth - 0.03, 0), float3(0.012, 0.025, 0.005), 0, kTire))));
        tire = R.opUnion(tire, sdfTorus<R>(w - float3(0, halfWidth - 0.002, 0), radius - 0.045, 0.005, kTire));

        // A barrel with a deep dish in its outer face, the brake inside and five pairs of spokes across it.
        R r = sdfCylinder<R>(w + float3(0, 0.005, 0), rim + 0.005, halfWidth - 0.01, 0.01, kMetal);
        r = R.opSubtract(r, sdfCylinder<R>(w - float3(0, halfWidth, 0), rim - 0.018, 0.14, 0, kMetal));
        r = R.opUnion(r, sdfCylinder<R>(w - float3(0, halfWidth - 0.12, 0), 0.2, 0.014, 0.003, kMetal));
        r = R.opUnion(r, sdfBox<R>(w - float3(-0.15, halfWidth - 0.10, 0.09), float3(0.05, 0.035, 0.09), 0.02, kPaint));
        Frame pair = repeatedPolar(w, 5);
        Frame spoke = mirrored(pair.p, false, false, true);
        // Turned toward +Z, the side the mirror keeps.
        Frame turned = rotatedY(spoke.p, -7);
        R spokes = turned.apply(sdfBox<R>(turned.p - float3(rim * 0.5 + 0.03, halfWidth - 0.035, 0), float3(rim * 0.5 - 0.02, 0.025, 0.011), 0.006, kMetal));
        r = R.opUnion(r, pair.apply(spoke.apply(spokes)));
        r = R.opUnion(r, sdfCylinder<R>(w - float3(0, halfWidth - 0.04, 0), 0.08, 0.03, 0.012, kMetal));
        r = R.opUnion(r, sdfCylinder<R>(w - float3(0, halfWidth - 0.025, 0), 0.03, 0.03, 0.005, kTrim));
        return R.opUnion(tire, r);
    }

    // The mirror: a base on the door, an arm and a swept housing with the mirror glass in its back.
    [Differentiable]
    static R mirror<R : ISdfValue>(float3 m) {
        R r = sdfBox<R>(m - float3(0.82, 0.88, 0.74), float3(0.03, 0.02, 0.07), 0.015, kTrim);
        r = R.opUnion(r, sdfCapsule<R>(m, float3(0.83, 0.89, 0.73), float3(0.93, 0.95, 0.70), 0.016, kTrim));
        Frame housing = rotatedY(m - float3(0.99, 0.965, 0.69), -12);
        R shell = sdfBox<R>(housing.p + float3(0, 0, 0.01), float3(0.085, 0.045, 0.03), 0.025, kTrim);
        shell = R.opSmoothUnion(shell, sdfEllipsoid<R>(housing.p - float3(0, 0, 0.015), float3(0.09, 0.05, 0.045), kTrim), 0.03);
        shell = carve(shell, sdfBox<R>(housing.p + float3(0, 0, 0.045), float3(0.075, 0.037, 0.012), 0.02, kChrome));
        return R.opUnion(r, housing.apply(shell));
    }

    // The body of one side of the car, x >= 0: all but the parts of their own.
    [Differentiable]
    static R side<R : ISdfValue>(float3 m) {
        R r = R.opUnion(body<R>(m), cabin<R>(m));

        // The splitter under the nose, following its outline; side skirt, and the diffuser with its fins.
        R splitter = R.opIntersect(sdfBox<R>(m - float3(0, 0.12, 2.0), float3(1.0, 0.012, 0.5), 0.006, kTrim), rounded(plan<R>(m), 0.05));
        r = R.opUnion(r, paint(splitter, kTrim));
        r = R.opUnion(r, sdfBox<R>(m - float3(0.90, 0.15, -0.03), float3(0.05, 0.035, 0.92), 0.02, kTrim));
        r = R.opUnion(r, sdfBox<R>(m - float3(0, 0.22, -2.30), float3(0.78, 0.07, 0.10), 0.02, kTrim));
        float3 fin = repeated(m - float3(0, 0.18, -2.36), float3(0.25, 0, 0), float3(2, 0, 0));
        r = R.opUnion(r, sdfBox<R>(fin, float3(0.008, 0.06, 0.06), 0.003, kTrim));

        // The lights, in their pockets.
        r = R.opUnion(r, sdfCapsule<R>(m, float3(0.40, 0.88, -2.36), float3(0.82, 0.86, -2.28), 0.016, kTaillight));
        r = R.opUnion(r, sdfCapsule<R>(m, float3(0.82, 0.86, -2.28), float3(0.89, 0.84, -2.10), 0.014, kTaillight));

        // Two of the four exhausts, in the middle of the tail.
        for (uint i = 0; i < 2; ++i) {
            float x = 0.07 + 0.135 * float(i);
            R pipe = sdfCylinder<R>(m, float3(x, 0.52, -2.30), float3(x, 0.52, -2.45), 0.055, 0.006, kMetal);
            r = R.opUnion(r, carve(pipe, sdfCylinder<R>(m, float3(x, 0.52, -2.32), float3(x, 0.52, -2.5), 0.042, 0, kTrim)));
        }

        return r;
    }

    // The rear wing: an upright, the blade and its end plate.
    [Differentiable]
    static R rearWing<R : ISdfValue>(float3 m) {
        Frame upright = rotatedX(m - float3(0.55, 1.17, -2.06), 10);
        R r = upright.apply(sdfBox<R>(upright.p, float3(0.012, 0.17, 0.05), 0.005, kTrim));
        Frame wing = rotatedX(m - float3(0, 1.36, -2.14), -6);
        r = R.opUnion(r, wing.apply(sdfBox<R>(wing.p, float3(0.98, 0.012, 0.15), 0.008, kTrim)));
        return R.opUnion(r, sdfBox<R>(m - float3(0.98, 1.33, -2.14), float3(0.008, 0.08, 0.18), 0.005, kTrim));
    }

    [Differentiable]
    public static R evalPart<R : ISdfValue>(uint part, float3 p, Params prm) {
        // The interior is not the same on both sides, so it is left out of the mirror.
        if (part == kInterior) return interior<R>(p);
        if (part == kBody || part == kWing) {
            Frame f = mirrored(p, true, false, false);
            return f.apply(part == kBody ? side<R>(f.p) : rearWing<R>(f.p));
        }
        // A part of the left side, or the right side's mirror image of it.
        bool right = part < kWheel ? part == kMirror + 1 : (part - kWheel) % 2 == 1;
        float3 m = float3(right ? -p.x : p.x, p.y, p.z);
        if (part < kWheel) return mirror<R>(m);
        // Wheels, in a frame turned so the axle is along Y: (z, x, y) of the offset from the hub.
        if (part - kWheel < 2) {
            float3 front = m - float3(kFrontTrack, kFrontWheel.y, kFrontWheel.x);
            return wheel<R>(float3(front.z, front.x, front.y), kFrontWheel.y, kFrontWheel.z);
        }
        float3 rear = m - float3(kRearTrack, kRearWheel.y, kRearWheel.x);
        return wheel<R>(float3(rear.z, rear.x, rear.y), kRearWheel.y, kRearWheel.z);
    }
}
