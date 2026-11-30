// The knight of the object library (content/objects/knight), rigged: its parts follow the bones of a Mixamo rig
// (Armature.glb beside it, scaled to the knight by WalkingKnightRig in walking_knight.cpp, so its joints are about
// the knight's). The body below the belt follows the hips, the chest, gorget and pauldrons the upper
// spine, the helm the head. Each limb is cut at its joints into pieces, each laid on its bone: the knight's joint on
// the rig's, the knight's limb turned from the rig's rest direction (a T pose) to its own and stretched to the rig's
// length. The right side is the left mirrored. Slots are the knight's. At rest (no pose) it is the knight as authored.
// It is in thirteen parts, each with a box that follows its bone: the body below the belt, the chest, the helm, and
// each side's upper arm, forearm, thigh, shin and sabaton, the left side's first. It casts its shadows with fourteen
// capsules on its bones.
import sdf;
import knight;

public struct WalkingKnight : IShapeParts, IShadowShape {
    public struct Params {
        public Bone hips;
        public Bone spine2;
        public Bone head;

        public Bone leftArm;
        public Bone leftForeArm;
        public Bone leftHand;
        public Bone leftUpLeg;
        public Bone leftLeg;
        public Bone leftFoot;

        public Bone rightArm;
        public Bone rightForeArm;
        public Bone rightHand;
        public Bone rightUpLeg;
        public Bone rightLeg;
        public Bone rightFoot;
    }

    public static const uint kParts = 13;
    static const uint kLower = 0;
    static const uint kUpper = 1;
    static const uint kHelm = 2;
    static const uint kLeft = 3;   // the left side's upper arm, forearm, thigh, shin and sabaton
    static const uint kRight = 8;  // and the right side's

    static const float3x3 kIdentity = float3x3(1, 0, 0, 0, 1, 0, 0, 0, 1);

    // How a piece of the knight's left side lies on a bone: a point of the rig's rest pose goes to the knight at
    // kFrom + toKnight (p - from), then to the left side.
    struct Laying {
        float3 from;        // the rig's joint, in the rest pose
        float3 kFrom;       // the knight's, on this side
        float3x3 toKnight;  // rigid but for a stretch along the bone
        float stretch;      // the most toKnight stretches by, which the distance is divided by
        float side;         // 1 on the left, -1 on the right
    }

    // The knight's joint k on this side.
    static float3 sided(float3 k, float side) { return float3(k.x * side, k.y, k.z); }

    // The joint's piece moved with the joint, unturned.
    static Laying anchored(Bone joint, float3 k, float side) {
        Laying l;
        l.kFrom = sided(k, side);
        l.from = Pose.bound().posed() ? joint.rest() : l.kFrom;
        l.toKnight = kIdentity;
        l.stretch = 1;
        l.side = side;
        return l;
    }

    // The rotation turning the unit vector u to v.
    static float3x3 turn(float3 u, float3 v) {
        float3 w = cross(u, v);
        float3x3 k = float3x3(0, -w.z, w.y, w.z, 0, -w.x, -w.y, w.x, 0);
        return kIdentity + k + mul(k, k) / (1 + dot(u, v));
    }

    // The piece of the knight's limb from its joint kFrom to kTo, laid on the bone from the rig's joint from to to.
    static Laying limb(Bone from, Bone to, float3 kFrom, float3 kTo, float side) {
        Laying l = anchored(from, kFrom, side);
        if (!Pose.bound().posed()) return l;
        float3 rig = to.rest() - l.from;
        float3 own = sided(kTo, side) - l.kFrom;
        float3 u = normalize(rig);
        float s = length(own) / length(rig);
        float3x3 stretched = kIdentity + (s - 1) * float3x3(u.x * u, u.y * u, u.z * u);
        l.toKnight = mul(turn(u, normalize(own)), stretched);
        l.stretch = max(s, 1);
        return l;
    }

    // The point of the knight's left side that p, a point of the rig's rest pose, lies at.
    [Differentiable]
    static float3 knightPoint(Laying l, float3 p) {
        float3 m = l.kFrom + mul(l.toKnight, p - l.from);
        return float3(m.x * l.side, m.y, m.z);
    }

    // The part of a piece on the side of a cut where d <= 0, its cut face padding, which hides it.
    [Differentiable]
    static R cut<R : ISdfValue>(R r, float d) { return R.opIntersect(r, R.leaf(d, Knight.kPadding)); }

    // How far m is past the plane through a with normal n.
    [Differentiable]
    static float past(float3 m, no_diff float3 a, no_diff float3 n) { return dot(m - a, normalize(n)); }

    // The piece cut out of part where d <= 0, following bone.
    [Differentiable]
    static R laid<R : ISdfValue>(BonePoint b, Laying l, R part, float d) {
        R piece = cut(part, d);
        return b.apply(piece.withDistance(piece.distance() / l.stretch));
    }

    // One side's bones.
    struct Side {
        Bone arm, foreArm, hand, upLeg, leg, foot;
        float side;  // 1 on the left, -1 on the right
    }
    static Side sideOf(uint part, Params prm) {
        Side s = { prm.leftArm, prm.leftForeArm, prm.leftHand, prm.leftUpLeg, prm.leftLeg, prm.leftFoot, 1.0 };
        if (part >= kRight) s = { prm.rightArm, prm.rightForeArm, prm.rightHand, prm.rightUpLeg, prm.rightLeg, prm.rightFoot, -1.0 };
        return s;
    }

    // A piece of a limb: 0 the upper arm to the elbow, 1 the forearm with the gauntlet, 2 the thigh to the knee, 3 the
    // shin to the ankle, 4 the sabaton.
    [Differentiable]
    static R piece<R : ISdfValue>(uint which, float3 p, Side s) {
        if (which == 0) {
            Laying l = limb(s.arm, s.foreArm, Knight.kShoulder, Knight.kElbow, s.side);
            BonePoint b = bonePoint(s.arm, p);
            float3 m = knightPoint(l, b.p);
            return laid(b, l, Knight.arm<R>(m), past(m, Knight.kElbow, Knight.kElbow - Knight.kShoulder));
        }
        if (which == 1) {
            Laying l = limb(s.foreArm, s.hand, Knight.kElbow, Knight.kWrist, s.side);
            BonePoint b = bonePoint(s.foreArm, p);
            float3 m = knightPoint(l, b.p);
            return laid(b, l, Knight.arm<R>(m), past(m, Knight.kElbow, Knight.kElbow - Knight.kWrist));
        }
        if (which == 2) {
            Laying l = limb(s.upLeg, s.leg, Knight.kHip, Knight.kKnee, s.side);
            BonePoint b = bonePoint(s.upLeg, p);
            float3 m = knightPoint(l, b.p);
            return laid(b, l, Knight.leg<R>(m), past(m, Knight.kKnee, Knight.kKnee - Knight.kHip));
        }
        if (which == 3) {
            Laying l = limb(s.leg, s.foot, Knight.kKnee, Knight.kAnkle, s.side);
            BonePoint b = bonePoint(s.leg, p);
            float3 m = knightPoint(l, b.p);
            return laid(b, l, Knight.leg<R>(m), max(past(m, Knight.kKnee, Knight.kKnee - Knight.kAnkle), Knight.kAnkle.y - m.y));
        }
        Laying l = anchored(s.foot, Knight.kAnkle, s.side);
        BonePoint b = bonePoint(s.foot, p);
        float3 m = knightPoint(l, b.p);
        return laid(b, l, Knight.leg<R>(m), m.y - Knight.kAnkle.y);
    }

    // The left half below the chest, x >= 0: the tabard's skirt and panels, the belt and the tassets.
    [Differentiable]
    static R lowerSide<R : ISdfValue>(float3 m) {
        Frame s = Knight.squashedZ(m - float3(0, 0.97, 0), 1.35);
        R r = s.apply(sdfCone<R>(s.p, 0.16, 0.19, 0.16, Knight.kCloth));
        r = R.opUnion(r, Knight.panel<R>(m, 1, 0.145, 0.08, 0.11, 0.51, 0.61));
        r = R.opUnion(r, Knight.panel<R>(m, -1, 0.14, 0.15, 0.12, 0.63, 0.73));
        r = R.opUnion(r, Knight.belt<R>(m));
        if (reaches(m, Aabb(float3(0.10, 0.80, -0.20), float3(0.27, 1.15, 0.20)), r)) r = R.opUnion(r, Knight.tassets<R>(m));
        return r;
    }

    // The left half of the chest: the tabard's body, the gorget and the pauldron.
    [Differentiable]
    static R upperSide<R : ISdfValue>(float3 m) {
        R r = Knight.torso<R>(m);
        r = R.opUnion(r, Knight.gorget<R>(m));
        if (reaches(m, Aabb(float3(0.11, 1.34, -0.18), float3(0.35, 1.65, 0.14)), r)) r = R.opUnion(r, Knight.pauldron<R>(m));
        return r;
    }

    [Differentiable]
    public static R evalPart<R : ISdfValue>(uint part, float3 p, Params prm) {
        // The body and the helm are where the knight has them in the rig's rest pose, which also stands on the floor.
        if (part == kLower) {
            BonePoint b = bonePoint(prm.hips, p);
            Frame f = mirrored(b.p, true, false, false);
            R lower = f.apply(lowerSide<R>(f.p));
            if (reaches(b.p, Aabb(float3(-0.05, 1.12, 0.11), float3(0.08, 1.18, 0.15)), lower)) {
                float3 q = b.p;
                lower = R.opUnion(lower, sdfBoxFrame<R>(q - float3(-0.01, 1.15, 0.134), float3(0.03, 0.024, 0.004), 0.005, Knight.kTrim));
                lower = R.opUnion(lower, sdfCapsule<R>(q, float3(-0.035, 1.15, 0.137), float3(0.005, 1.15, 0.137), 0.003, Knight.kTrim));
                lower = R.opUnion(lower, sdfBox<R>(q - float3(0.045, 1.15, 0.132), float3(0.03, 0.018, 0.004), 0.002, Knight.kLeather));
            }
            return b.apply(lower);
        }
        if (part == kUpper) {
            BonePoint b = bonePoint(prm.spine2, p);
            Frame f = mirrored(b.p, true, false, false);
            R upper = f.apply(upperSide<R>(f.p));
            if (reaches(b.p, Aabb(float3(-0.13, 1.14, -0.13), float3(0.13, 1.52, 0.16)), upper)) {
                float3 q = b.p;
                float region = max(abs(q.x) - 0.12, abs(q.y - 1.33) - 0.175);
                uint slot = q.z > 0.0 ? Knight.kChest : Knight.kBack;
                upper = R.opUnion(upper, R.leafUv(max(Knight.torso<float>(q) - 0.001, region), slot, SurfaceUv.planar(q.xy)));
            }
            return b.apply(upper);
        }
        if (part == kHelm) {
            BonePoint b = bonePoint(prm.head, p);
            Frame f = mirrored(b.p, true, false, false);
            return b.apply(f.apply(Knight.helm<R>(f.p)));
        }
        return piece<R>((part - kLeft) % 5, p, sideOf(part, prm));
    }

    // The box around a piece in the pose: a segment of the rig's rest pose, moved by the bone the piece follows, and
    // grown a little.
    static Aabb pieceBox(Bone bone, float3 a, float3 b, float radius) {
        return Aabb.around(bone.apply(a), bone.apply(b), radius).grown(0.02);
    }

    public static Aabb partBounds(uint part, Params prm) {
        // Without a pose, the knight as authored.
        if (!Pose.bound().posed()) {
            Knight.Params none = {};
            return Knight.bounds(none);
        }
        if (part == kLower) return pieceBox(prm.hips, float3(0, 0.4, 0), float3(0, 1.2, 0), 0.3);
        if (part == kUpper) return pieceBox(prm.spine2, float3(0, 1.12, 0), float3(0, 1.6, 0), 0.37);
        if (part == kHelm) return pieceBox(prm.head, float3(0, 1.5, 0), float3(0, 1.88, 0), 0.17);
        Side s = sideOf(part, prm);
        uint which = (part - kLeft) % 5;
        if (which == 0) return pieceBox(s.arm, s.arm.rest(), s.foreArm.rest(), 0.1);
        // The gauntlet reaches past the rig's wrist, stretched to the rig's forearm.
        if (which == 1) return pieceBox(s.foreArm, s.foreArm.rest(), lerp(s.foreArm.rest(), s.hand.rest(), 1.8), 0.1);
        if (which == 2) return pieceBox(s.upLeg, s.upLeg.rest(), s.leg.rest(), 0.14);
        if (which == 3) return pieceBox(s.leg, s.leg.rest(), s.foot.rest(), 0.14);
        return pieceBox(s.foot, s.foot.rest() + float3(0, -0.05, -0.08), s.foot.rest() + float3(0, -0.06, 0.26), 0.12);
    }

    // The shadow shape: capsules from a to b in the rig's rest pose, of radius r, each following its bone. The body's
    // are where the knight has them; then each side's upper arm, forearm, thigh, shin and sabaton, from the rig's
    // joints.
    static const uint kCapsules = 14;
    struct Capsule {
        Bone bone;
        float3 a, b;
        float r;
    }
    static Capsule capsule(uint i, Params prm) {
        Capsule c;
        if (i == 0) { c.bone = prm.hips;   c.a = float3(0, 0.62, 0);     c.b = float3(0, 1.1, 0);      c.r = 0.19; return c; }
        if (i == 1) { c.bone = prm.spine2; c.a = float3(0, 1.15, 0);     c.b = float3(0, 1.4, 0);      c.r = 0.19; return c; }
        if (i == 2) { c.bone = prm.spine2; c.a = float3(-0.22, 1.44, 0); c.b = float3(0.22, 1.44, 0);  c.r = 0.09; return c; }
        if (i == 3) { c.bone = prm.head;   c.a = float3(0, 1.62, 0.01);  c.b = float3(0, 1.74, 0.01);  c.r = 0.13; return c; }
        Side s = sideOf(i < 9 ? kLeft : kRight, prm);
        uint which = (i - 4) % 5;
        if (which == 0) { c.bone = s.arm;     c.a = s.arm.rest();     c.b = s.foreArm.rest(); c.r = 0.07; return c; }
        if (which == 1) { c.bone = s.foreArm; c.a = s.foreArm.rest(); c.b = lerp(s.foreArm.rest(), s.hand.rest(), 1.5); c.r = 0.06; return c; }
        if (which == 2) { c.bone = s.upLeg;   c.a = s.upLeg.rest();   c.b = s.leg.rest();     c.r = 0.08; return c; }
        if (which == 3) { c.bone = s.leg;     c.a = s.leg.rest();     c.b = s.foot.rest();    c.r = 0.07; return c; }
        c.bone = s.foot;
        c.a = s.foot.rest() + float3(0, -0.04, -0.04);
        c.b = s.foot.rest() + float3(0, -0.05, 0.2);
        c.r = 0.05;
        return c;
    }

    public static float shadow(float3 p, Params prm) {
        // Without a pose, the knight's box.
        if (!Pose.bound().posed()) {
            Knight.Params none = {};
            Aabb box = Knight.bounds(none);
            return sdfBox<float>(p - box.center(), box.halfSize(), 0, 0);
        }
        float d = kSdfFar;
        [loop]
        for (uint i = 0; i < kCapsules; ++i) {
            Capsule c = capsule(i, prm);
            d = min(d, sdfCapsule<float>(p, c.bone.apply(c.a), c.bone.apply(c.b), c.r, 0));
        }
        return d;
    }

    public static Aabb shadowBounds(Params prm) {
        if (!Pose.bound().posed()) {
            Knight.Params none = {};
            return Knight.bounds(none);
        }
        Capsule c = capsule(0, prm);
        Aabb box = Aabb.around(c.bone.apply(c.a), c.bone.apply(c.b), c.r);
        for (uint i = 1; i < kCapsules; ++i) {
            c = capsule(i, prm);
            box = box.join(Aabb.around(c.bone.apply(c.a), c.bone.apply(c.b), c.r));
        }
        return box.grown(0.01);
    }
}
