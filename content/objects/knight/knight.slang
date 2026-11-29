// A knight in plate armour and a tabard, 1.85 m tall at the tip of the helm, 0.72 m wide at the pauldrons. Origin on
// the floor between the feet; the knight faces +Z. Slot 0 steel, 1 brass trim, 2 tabard cloth, 3 leather, 4 padding
// (under the plates), 5 the tabard's chest (its lion and lines), 6 the dark inside the helm, 7 the tabard's back,
// 8 its hanging panels. Its parts are public for shapes that rig it (examples/courtyard/shapes/walking_knight.slang).
// It is in ten parts, each culled by its own box: the body, the helm, and the tassets, pauldron, arm and leg of the
// left side, then of the right.
import sdf;

public struct Knight : IShapeParts {
    public struct Params {}

    public static const uint kParts = 10;
    public static const uint kBody = 0;
    public static const uint kHelm = 1;
    public static const uint kLeft = 2;   // the left side's tassets, pauldron, arm and leg, in that order
    public static const uint kRight = 6;  // and the right side's

    public static const uint kSteel = 0;
    public static const uint kTrim = 1;
    public static const uint kCloth = 2;
    public static const uint kLeather = 3;
    public static const uint kPadding = 4;
    public static const uint kChest = 5;
    public static const uint kDark = 6;
    public static const uint kBack = 7;
    public static const uint kPanel = 8;

    // The joints of the left side (x >= 0), in the slight A pose of the reference.
    public static const float3 kShoulder = float3(0.20, 1.44, -0.02);
    public static const float3 kElbow = float3(0.27, 1.20, -0.04);
    public static const float3 kWrist = float3(0.30, 0.97, 0.01);
    public static const float3 kHip = float3(0.11, 1.00, 0.0);
    public static const float3 kKnee = float3(0.15, 0.58, 0.03);
    public static const float3 kAnkle = float3(0.17, 0.13, -0.03);

    // The box around every part.
    public static Aabb bounds(Params prm) { return Aabb(float3(-0.36, -0.01, -0.28), float3(0.36, 1.87, 0.29)); }

    public static Aabb partBounds(uint part, Params prm) {
        if (part == kBody) return Aabb(float3(-0.21, 0.38, -0.28), float3(0.21, 1.62, 0.22));
        if (part == kHelm) return Aabb(float3(-0.12, 1.49, -0.14), float3(0.12, 1.87, 0.16));
        uint limb = (part - kLeft) % 4;
        Aabb box = Aabb(float3(0.01, -0.01, -0.19), float3(0.29, 1.10, 0.29));  // the leg
        if (limb == 0) box = Aabb(float3(0.10, 0.80, -0.20), float3(0.27, 1.15, 0.20));
        if (limb == 1) box = Aabb(float3(0.11, 1.34, -0.18), float3(0.35, 1.65, 0.14));
        if (limb == 2) box = Aabb(float3(0.14, 0.76, -0.11), float3(0.36, 1.50, 0.11));
        return part < kRight ? box : Aabb(float3(-box.hi.x, box.lo.y, box.lo.z), float3(-box.lo.x, box.hi.y, box.hi.z));
    }

    [Differentiable]
    public static R evalPart<R : ISdfValue>(uint part, float3 p, Params prm) {
        if (part == kBody) return body<R>(p);
        if (part == kHelm) {
            Frame f = mirrored(p, true, false, false);
            return f.apply(helm<R>(f.p));
        }
        // A part of the left side, or the right side's mirror image of it.
        float3 m = float3(part < kRight ? p.x : -p.x, p.y, p.z);
        uint limb = (part - kLeft) % 4;
        if (limb == 0) return tassets<R>(m);
        if (limb == 1) return pauldron<R>(m);
        if (limb == 2) return arm<R>(m);
        return leg<R>(m);
    }

    // a with b carved out, the cut faces painted with b's material.
    [Differentiable]
    public static R carve<R : ISdfValue>(R a, R b) { return R.opIntersect(a, b.withDistance(-b.distance())); }

    // The surface of a part painted with slot, a layer thick, where the 2D distance d is inside. skin is the part's
    // distance.
    [Differentiable]
    public static R decal<R : ISdfValue>(R r, float skin, float d, float layer, uint slot) {
        return R.opUnion(r, R.leaf(max(skin - layer, d), slot));
    }

    // How far p is along the axis from a to b, from a.
    [Differentiable]
    public static float along(float3 p, no_diff float3 a, no_diff float3 b) { return dot(p - a, normalize(b - a)); }

    // The point with Z stretched by k, for parts round in plan that follow the body, which is deeper than it is wide
    // only k times less.
    [Differentiable]
    public static Frame squashedZ(float3 p, no_diff float k) { return Frame(float3(p.x, p.y, p.z * k), float3x3(1, 0, 0, 0, 1, 0, 0, 0, 1), 1.0 / k); }

    // A round plate on the outside of a joint, its face toward +X: a disc with a brass rim and a rivet.
    [Differentiable]
    public static R fan<R : ISdfValue>(float3 m, no_diff float3 center, float radius) {
        R r = sdfCylinder<R>(m, center - float3(0.008, 0, 0), center + float3(0.008, 0, 0), radius, 0.004, kSteel);
        float3 q = m - center;
        r = R.opUnion(r, sdfTorus<R>(float3(q.y, q.x, q.z), radius - 0.003, 0.006, kTrim));
        return R.opUnion(r, sdfSphere<R>(q - float3(0.008, 0, 0), 0.008, kTrim));
    }

    // The great helm: a pointed dome with a crest ridge, a visor with an eye slit and breaths, brass bands round its
    // brow and rim.
    [Differentiable]
    public static R helm<R : ISdfValue>(float3 m) {
        float3 h = m - float3(0, 1.585, 0);
        float3 e = elongated(h, float3(0, 0, 0.02));
        R r = sdfCylinder<R>(e - float3(0, 0.075, 0), 0.10, 0.075, 0.015, kSteel);
        r = R.opSmoothUnion(r, sdfSphere<R>(e - float3(0, 0.15, 0), 0.10, kSteel), 0.02);
        r = R.opSmoothUnion(r, sdfCone<R>(e - float3(0, 0.23, 0), 0.04, 0.05, 0.004, kSteel), 0.03);
        // The visor stands out from the front, its face turned back from a ridge down the middle.
        Frame visor = rotatedY(h - float3(0, 0.07, 0.10), 15);
        r = R.opSmoothUnion(r, visor.apply(sdfBox<R>(visor.p, float3(0.09, 0.065, 0.03), 0.015, kSteel)), 0.02);
        float skin = r.distance();

        // Brass: the brow band over the eye slit, the crest along the top, the visor's middle and sides.
        float brow = max(abs(h.y - 0.148) - 0.009, -h.z);
        float crest = max(m.x - 0.007, 0.15 - h.y);
        float middle = max(max(m.x - 0.005, h.y - 0.118), 0.08 - h.z);
        float sides = max(max(abs(m.x - 0.088) - 0.006, h.y - 0.135), 0.07 - h.z);
        r = decal(r, skin, min(min(brow, crest), min(middle, sides)), 0.004, kTrim);
        r = R.opUnion(r, sdfTorus<R>(e - float3(0, 0.004, 0), 0.10, 0.008, kTrim));

        // The eye slit, and two columns of three breaths each side of the middle.
        r = carve(r, sdfBox<R>(h - float3(0, 0.125, 0.13), float3(0.08, 0.008, 0.05), 0.003, kDark));
        float3 breath = h - float3(0, 0.055, 0.13);
        breath.x = abs(breath.x - 0.045) - 0.01;
        breath = repeated(breath, float3(0, 0.024, 0), float3(0, 1, 0));
        return carve(r, sdfCylinder<R>(float3(breath.x, breath.z, breath.y), 0.0045, 0.04, 0, kDark));
    }

    // The gorget round the neck and the collar plate fanning out over the shoulders, brass edged.
    [Differentiable]
    public static R gorget<R : ISdfValue>(float3 m) {
        R r = sdfCylinder<R>(m - float3(0, 1.555, 0.01), 0.085, 0.04, 0.01, kSteel);
        r = R.opUnion(r, sdfTorus<R>(m - float3(0, 1.545, 0.01), 0.088, 0.006, kTrim));
        Frame s = squashedZ(m - float3(0, 1.51, 0.0), 1.4);
        R collar = sdfCone<R>(s.p, 0.03, 0.17, 0.09, kSteel);
        collar = R.opUnion(collar, sdfTorus<R>(s.p + float3(0, 0.027, 0), 0.165, 0.008, kTrim));
        return R.opUnion(r, s.apply(collar));
    }

    // The body under the tabard: broader at the chest, narrowing to the waist.
    [Differentiable]
    public static R torso<R : ISdfValue>(float3 m) {
        float3 t = m - float3(0, 1.33, 0);
        R r = sdfBox<R>(t, float3(0.165, 0.19, 0.11), 0.09, kCloth);
        r = R.opSmoothUnion(r, sdfEllipsoid<R>(t - float3(0, 0.05, 0.03), float3(0.15, 0.13, 0.10), kCloth), 0.04);
        return R.opSmoothIntersect(r, sdfIsoscelesTrapezoid<R>(float3(t.x, t.y, 0), 0.15, 0.20, 0.25, kCloth), 0.04);
    }

    // The texture of the hanging panels (TabardPanel) covers this many meters each way: a panel maps it once.
    public static const float kPanelTexture = 0.65;

    // One of the tabard's hanging panels, flat in its own frame: top edge at y = 0, the sides drop to sides and the
    // point to tip. Its texture, with the border and chevron, is stretched over it from its top corner.
    [Differentiable]
    public static R flatPanel<R : ISdfValue>(float3 q, float halfWidth, float sides, float tip) {
        float2 corners[5] = { float2(-halfWidth, 0), float2(halfWidth, 0), float2(halfWidth, -sides), float2(0, -tip), float2(-halfWidth, -sides) };
        Extrusion e = extruded(q, 0.006);
        float d = e.apply(sdfPolygon<float, 5>(e.p, corners, 0));
        float2 uv = float2((q.x + halfWidth) / (2.0 * halfWidth), -q.y / tip) * kPanelTexture;
        return R.leafUv(d, kPanel, SurfaceUv.planar(uv));
    }

    // A panel hanging from the belt's edge, wrapped round the legs: on a cylinder about Y of radius at the top,
    // widening by flare per meter it drops, centered on the side z points to. Its width is measured round the
    // cylinder at the top.
    [Differentiable]
    public static R panel<R : ISdfValue>(float3 m, no_diff float z, float radius, float flare, float halfWidth, float sides, float tip) {
        float y = m.y - 1.13;
        float3 q = float3(atan2(m.x, m.z * z) * radius, y, length(m.xz) - (radius - flare * y));
        // The wrap stretches the arc at most by the ratio of the radii, and the flare slants the surface: a bound.
        R r = flatPanel<R>(q, halfWidth, sides, tip);
        return r.withDistance(r.distance() / 1.4);
    }

    // The tabard: the body, the skirt to mid thigh with the front and back panels hanging from the belt. The lines
    // down its front and back and the lion are its chest's and back's textures, which eval lays on.
    [Differentiable]
    public static R tabard<R : ISdfValue>(float3 m) {
        R r = torso<R>(m);
        Frame s = squashedZ(m - float3(0, 0.97, 0), 1.35);
        r = R.opUnion(r, s.apply(sdfCone<R>(s.p, 0.16, 0.19, 0.16, kCloth)));

        r = R.opUnion(r, panel<R>(m, 1, 0.145, 0.08, 0.11, 0.51, 0.61));
        return R.opUnion(r, panel<R>(m, -1, 0.14, 0.15, 0.12, 0.63, 0.73));
    }

    // The belt, round in plan, over the tabard at the waist.
    [Differentiable]
    public static R belt<R : ISdfValue>(float3 m) {
        Extrusion e = extruded(float3(m.x, m.z, m.y - 1.15), 0.024);
        return e.apply(sdfRectangle<R>(e.p, float2(0.178, 0.13), 0.09, kLeather));
    }

    // The tassets: three lames at the hip, each lower one flaring wider, open over the tabard's panels.
    [Differentiable]
    public static R tassets<R : ISdfValue>(float3 m) {
        R r = sdfNone<R>();
        for (int i = 0; i < 3; ++i) {
            float top = 1.12 - 0.095 * float(i);
            float radius = 0.185 + 0.02 * float(i);
            Frame s = squashedZ(m - float3(0, top - 0.055, 0), 1.3);
            R lame = s.apply(onion(sdfCone<R>(s.p, 0.055, radius + 0.022, radius, kSteel), 0.004));
            lame = R.opIntersect(lame, R.leaf(0.11 - m.x, kSteel));
            float edge = min(m.y - (top - 0.098), m.x - 0.123);
            r = R.opUnion(r, decal(lame, lame.distance(), edge, 0.002, kTrim));
        }
        return r;
    }

    // The pauldron: a cap and two lames below it, each a band of a shallow dome tilted out over the arm, narrower
    // front to back than across, brass edged and riveted.
    [Differentiable]
    public static R pauldron<R : ISdfValue>(float3 m) {
        Frame tilt = rotatedZ(m - float3(0.15, 1.46, -0.02), -20);
        Frame s = squashedZ(tilt.p, 1.25);
        R r = sdfNone<R>();
        for (int i = 0; i < 3; ++i) {
            float radius = 0.16 + 0.005 * float(i);
            float lo = 0.08 - 0.04 * float(i);
            float hi = i == 0 ? 1.0 : lo + 0.05;
            R lame = onion(sdfSphere<R>(s.p, radius, kSteel), 0.006);
            lame = R.opIntersect(lame, R.leaf(max(lo - s.p.y, s.p.y - hi), kSteel));
            float edge = min(s.p.y - lo - 0.013, m.x - 0.127);
            lame = decal(lame, lame.distance(), edge, 0.002, kTrim);
            Frame ring = repeatedPolar(s.p, 14);
            float h = lo + 0.022;
            lame = R.opUnion(lame, ring.apply(sdfSphere<R>(ring.p - float3(sqrt(radius * radius - h * h) + 0.006, h, 0), 0.006, kTrim)));
            r = R.opUnion(r, lame);
        }
        r = tilt.apply(s.apply(r));
        return R.opIntersect(r, R.leaf(0.115 - m.x, kSteel));
    }

    // The arm: padding under a rerebrace, the elbow's couter with its fan, the vambrace and the gauntlet.
    [Differentiable]
    public static R arm<R : ISdfValue>(float3 m) {
        R r = sdfCapsule<R>(m, kShoulder, kElbow, 0.047, kPadding);
        r = R.opUnion(r, sdfCapsule<R>(m, kElbow, kWrist, 0.04, kPadding));

        float3 upper = float3(0, -0.07, 0);
        R plates = sdfRoundCone<R>(m, kShoulder + upper, kElbow - upper * 0.6, 0.062, 0.055, kSteel);
        float t = along(m, kShoulder, kElbow);
        float bands = min(abs(t - 0.10) - 0.006, abs(t - 0.175) - 0.006);
        plates = decal(plates, plates.distance(), bands, 0.003, kTrim);
        plates = decal(plates, plates.distance(), abs(t - 0.14) - 0.012, 0.005, kLeather);

        float3 down = normalize(kWrist - kElbow);
        R vambrace = sdfRoundCone<R>(m, kElbow + down * 0.05, kWrist, 0.052, 0.042, kSteel);
        float s = along(m, kElbow, kWrist);
        vambrace = decal(vambrace, vambrace.distance(), min(abs(s - 0.06) - 0.006, abs(s - 0.215) - 0.006), 0.003, kTrim);
        vambrace = decal(vambrace, vambrace.distance(), abs(s - 0.14) - 0.011, 0.005, kLeather);
        plates = R.opUnion(plates, vambrace);

        plates = R.opUnion(plates, sdfSphere<R>(m - kElbow, 0.064, kSteel));
        plates = R.opUnion(plates, fan<R>(m, kElbow + float3(0.06, 0, 0), 0.058));
        return R.opUnion(r, R.opUnion(plates, gauntlet<R>(m)));
    }

    // The gauntlet: a flared cuff, the back of the hand and four steel fingers curling in, and the thumb on the
    // front. The palm faces the body.
    [Differentiable]
    public static R gauntlet<R : ISdfValue>(float3 m) {
        float3 w = m - kWrist;
        R r = sdfCone<R>(w + float3(0, 0.035, 0), 0.035, 0.042, 0.056, kSteel);
        r = R.opUnion(r, sdfTorus<R>(w - float3(0, 0.033, 0), 0.054, 0.006, kTrim));

        float3 hand = w + float3(0, 0.08, 0);
        r = R.opUnion(r, sdfBox<R>(hand, float3(0.022, 0.045, 0.04), 0.016, kSteel));
        float knuckles = max(abs(hand.y + 0.03) - 0.005, -hand.x);
        r = decal(r, r.distance(), knuckles, 0.003, kTrim);

        // Four fingers: the two each side of the middle fold onto one.
        float3 f = hand;
        f.z = abs(abs(f.z) - 0.018) - 0.009;
        R fingers = sdfCapsule<R>(f, float3(0, -0.035, 0), float3(-0.004, -0.07, 0), 0.0095, kSteel);
        fingers = R.opUnion(fingers, sdfCapsule<R>(f, float3(-0.004, -0.07, 0), float3(-0.016, -0.098, 0), 0.0088, kSteel));
        r = R.opUnion(r, fingers);
        return R.opUnion(r, sdfCapsule<R>(hand, float3(-0.01, 0.0, 0.035), float3(-0.022, -0.04, 0.052), 0.011, kSteel));
    }

    // The leg: padding under the cuisse, the poleyn with its diamond plate and fan, the greave and the sabaton.
    [Differentiable]
    public static R leg<R : ISdfValue>(float3 m) {
        R r = sdfCapsule<R>(m, kHip, kKnee, 0.075, kPadding);
        r = R.opUnion(r, sdfCapsule<R>(m, kKnee, kAnkle, 0.055, kPadding));

        // The cuisse, brass banded above the knee.
        R cuisse = sdfRoundCone<R>(m, kHip - float3(0, 0.05, 0), kKnee + float3(0, 0.08, 0), 0.088, 0.072, kSteel);
        float t = along(m, kHip, kKnee);
        R plates = decal(cuisse, cuisse.distance(), min(abs(t - 0.30) - 0.006, abs(t - 0.36) - 0.006), 0.003, kTrim);

        // The greave: a ridge down its front, brass at both ends, two leather straps round its back.
        R greave = sdfRoundCone<R>(m, kKnee - float3(0, 0.07, 0), kAnkle + float3(0, 0.05, 0), 0.072, 0.058, kSteel);
        greave = R.opSmoothUnion(greave, sdfEllipsoid<R>(m - (kKnee + float3(0, -0.17, -0.02)), float3(0.068, 0.12, 0.068), kSteel), 0.03);
        greave = R.opUnion(greave, sdfCapsule<R>(m, kKnee + float3(0, -0.10, 0.072), kAnkle + float3(0, 0.10, 0.06), 0.006, kSteel));
        float s = along(m, kKnee, kAnkle);
        greave = decal(greave, greave.distance(), min(abs(s - 0.08) - 0.007, abs(s - 0.40) - 0.007), 0.003, kTrim);
        float straps = max(min(abs(s - 0.13) - 0.01, abs(s - 0.33) - 0.01), m.z - kKnee.z + 0.01);
        greave = decal(greave, greave.distance(), straps, 0.005, kLeather);
        plates = R.opUnion(plates, greave);

        // The poleyn: a cop over the knee, a diamond plate on its front with a brass edge and a pyramid boss, and a
        // fan on its outer side.
        plates = R.opUnion(plates, sdfSphere<R>(m - (kKnee + float3(0, 0, 0.01)), 0.075, kSteel));
        Frame d = rotatedZ(m - (kKnee + float3(0, 0, 0.076)), 45);
        R diamond = sdfBox<R>(d.p, float3(0.045, 0.045, 0.01), 0.004, kSteel);
        float edge = abs(sdBox(float3(d.p.x, d.p.y, 0), float3(0.045, 0.045, 1)) + 0.008) - 0.005;
        diamond = decal(diamond, diamond.distance(), edge, 0.002, kTrim);
        diamond = R.opUnion(diamond, sdfPyramid<R>(float3(d.p.x, d.p.z - 0.022, -d.p.y), 0.025, 0.012, kTrim));
        plates = R.opUnion(plates, d.apply(diamond));
        plates = R.opUnion(plates, fan<R>(m, kKnee + float3(0.078, 0, -0.01), 0.05));

        return R.opUnion(r, R.opUnion(plates, sabaton<R>(m)));
    }

    // The sabaton: a cuff at the ankle and a pointed foot of overlapping lames on a leather sole.
    [Differentiable]
    public static R sabaton<R : ISdfValue>(float3 m) {
        R r = sdfCone<R>(m, kAnkle - float3(0, 0.03, 0), kAnkle + float3(0, 0.05, 0), 0.078, 0.064, kSteel);
        r = R.opUnion(r, sdfTorus<R>(m - (kAnkle - float3(0, 0.028, 0)), 0.076, 0.006, kTrim));

        float3 heel = float3(kAnkle.x, 0.06, kAnkle.z - 0.07);
        float3 toe = float3(kAnkle.x + 0.012, 0.026, kAnkle.z + 0.275);
        R foot = sdfRoundCone<R>(m, heel, toe, 0.06, 0.018, kSteel);
        foot = R.opIntersect(foot, R.leaf(0.014 - m.y, kSteel));
        float lames = abs(repeated(m - float3(0, 0, kAnkle.z + 0.11), float3(0, 0, 0.06), float3(0, 0, 1)).z) - 0.005;
        foot = decal(foot, foot.distance(), max(lames, 0.02 - m.y), 0.003, kTrim);
        r = R.opSmoothUnion(r, foot, 0.01);
        return R.opUnion(r, sdfBox<R>(m - float3(kAnkle.x + 0.006, 0.008, kAnkle.z + 0.09), float3(0.05, 0.008, 0.18), 0.006, kLeather));
    }

    // The body: the tabard, the belt and the gorget, mirrored. Then, not mirrored: the middle of the tabard's chest,
    // with the lion, and of its back, with their textures projected along Z in the shape's meters as the plain cloth's
    // is, so their cloth meets it; and the belt's buckle, a little to the right of the middle.
    [Differentiable]
    public static R body<R : ISdfValue>(float3 p) {
        Frame f = mirrored(p, true, false, false);
        R r = tabard<R>(f.p);
        r = R.opUnion(r, belt<R>(f.p));
        r = f.apply(R.opUnion(r, gorget<R>(f.p)));

        if (reaches(p, Aabb(float3(-0.13, 1.14, -0.13), float3(0.13, 1.52, 0.16)), r)) {
            float region = max(abs(p.x) - 0.12, abs(p.y - 1.33) - 0.175);
            r = R.opUnion(r, R.leafUv(max(torso<float>(p) - 0.001, region), p.z > 0.0 ? kChest : kBack, SurfaceUv.planar(p.xy)));
        }
        if (reaches(p, Aabb(float3(-0.05, 1.12, 0.11), float3(0.08, 1.18, 0.15)), r)) {
            r = R.opUnion(r, sdfBoxFrame<R>(p - float3(-0.01, 1.15, 0.134), float3(0.03, 0.024, 0.004), 0.005, kTrim));
            r = R.opUnion(r, sdfCapsule<R>(p, float3(-0.035, 1.15, 0.137), float3(0.005, 1.15, 0.137), 0.003, kTrim));
            r = R.opUnion(r, sdfBox<R>(p - float3(0.045, 1.15, 0.132), float3(0.03, 0.018, 0.004), 0.002, kLeather));
        }
        return r;
    }
}
