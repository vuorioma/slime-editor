// The knight of the object library (content/objects/knight), rigged: its parts follow the bones of a Mixamo rig
// (examples/rig/Armature.glb). The body below the belt follows the hips, the chest, gorget and pauldrons the upper
// spine, the helm the head. Each limb is cut at its joints into pieces, each laid on its bone: the knight's joint on
// the rig's, the knight's limb turned from the rig's rest direction (a T pose) to its own and stretched to the rig's
// length. The right side is the left mirrored. Slots are the knight's. At rest (no pose) it is the knight as authored.
import sdf;
import knight;

public struct WalkingKnight : IShape {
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

    // The knight's boxes around its left arm and leg.
    static Aabb armBox() { return Aabb(float3(0.14, 0.76, -0.11), float3(0.36, 1.46, 0.11)); }
    static Aabb legBox() { return Aabb(float3(0.03, 0, -0.17), float3(0.27, 1.03, 0.27)); }

    // Whether a part of the knight inside box can be nearer than r, the knight's point m laid by l.
    static bool reachesLaid<R : ISdfValue>(float3 m, Laying l, Aabb box, R r) {
        return sdBox(m - box.center(), box.halfSize()) < r.distance() * l.stretch;
    }

    // The piece cut out of part where d <= 0, joined to r, following bone.
    [Differentiable]
    static R laid<R : ISdfValue>(R r, BonePoint b, Laying l, R part, float d) {
        R piece = cut(part, d);
        return R.opUnion(r, b.apply(piece.withDistance(piece.distance() / l.stretch)));
    }

    // An arm: the upper arm to the elbow, and the forearm with the gauntlet.
    [Differentiable]
    static R arm<R : ISdfValue>(R r, float3 p, Bone arm, Bone foreArm, Bone hand, float side) {
        Laying upper = limb(arm, foreArm, Knight.kShoulder, Knight.kElbow, side);
        BonePoint b = bonePoint(arm, p);
        float3 m = knightPoint(upper, b.p);
        if (reachesLaid(m, upper, armBox(), r)) r = laid(r, b, upper, Knight.arm<R>(m), past(m, Knight.kElbow, Knight.kElbow - Knight.kShoulder));

        Laying lower = limb(foreArm, hand, Knight.kElbow, Knight.kWrist, side);
        b = bonePoint(foreArm, p);
        m = knightPoint(lower, b.p);
        if (reachesLaid(m, lower, armBox(), r)) r = laid(r, b, lower, Knight.arm<R>(m), past(m, Knight.kElbow, Knight.kElbow - Knight.kWrist));
        return r;
    }

    // A leg: the thigh to the knee, the shin to the ankle and the sabaton.
    [Differentiable]
    static R leg<R : ISdfValue>(R r, float3 p, Bone upLeg, Bone leg, Bone foot, float side) {
        Laying thigh = limb(upLeg, leg, Knight.kHip, Knight.kKnee, side);
        BonePoint b = bonePoint(upLeg, p);
        float3 m = knightPoint(thigh, b.p);
        if (reachesLaid(m, thigh, legBox(), r)) r = laid(r, b, thigh, Knight.leg<R>(m), past(m, Knight.kKnee, Knight.kKnee - Knight.kHip));

        Laying shin = limb(leg, foot, Knight.kKnee, Knight.kAnkle, side);
        b = bonePoint(leg, p);
        m = knightPoint(shin, b.p);
        if (reachesLaid(m, shin, legBox(), r)) {
            float d = max(past(m, Knight.kKnee, Knight.kKnee - Knight.kAnkle), Knight.kAnkle.y - m.y);
            r = laid(r, b, shin, Knight.leg<R>(m), d);
        }

        Laying sabaton = anchored(foot, Knight.kAnkle, side);
        b = bonePoint(foot, p);
        m = knightPoint(sabaton, b.p);
        if (reachesLaid(m, sabaton, legBox(), r)) r = laid(r, b, sabaton, Knight.leg<R>(m), m.y - Knight.kAnkle.y);
        return r;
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
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        // The body and the helm are where the knight has them in the rig's rest pose, which also stands on the floor.
        BonePoint b = bonePoint(prm.hips, p);
        Frame f = mirrored(b.p, true, false, false);
        R lower = f.apply(lowerSide<R>(f.p));
        if (reaches(b.p, Aabb(float3(-0.05, 1.12, 0.11), float3(0.08, 1.18, 0.15)), lower)) {
            float3 q = b.p;
            lower = R.opUnion(lower, sdfBoxFrame<R>(q - float3(-0.01, 1.15, 0.134), float3(0.03, 0.024, 0.004), 0.005, Knight.kTrim));
            lower = R.opUnion(lower, sdfCapsule<R>(q, float3(-0.035, 1.15, 0.137), float3(0.005, 1.15, 0.137), 0.003, Knight.kTrim));
            lower = R.opUnion(lower, sdfBox<R>(q - float3(0.045, 1.15, 0.132), float3(0.03, 0.018, 0.004), 0.002, Knight.kLeather));
        }
        R r = b.apply(lower);

        b = bonePoint(prm.spine2, p);
        f = mirrored(b.p, true, false, false);
        R upper = f.apply(upperSide<R>(f.p));
        if (reaches(b.p, Aabb(float3(-0.13, 1.14, -0.13), float3(0.13, 1.52, 0.16)), upper)) {
            float3 q = b.p;
            float region = max(abs(q.x) - 0.12, abs(q.y - 1.33) - 0.175);
            uint slot = q.z > 0.0 ? Knight.kChest : Knight.kBack;
            upper = R.opUnion(upper, R.leafUv(max(Knight.torso<float>(q) - 0.001, region), slot, SurfaceUv.planar(q.xy)));
        }
        r = R.opUnion(r, b.apply(upper));

        b = bonePoint(prm.head, p);
        f = mirrored(b.p, true, false, false);
        if (reaches(f.p, Aabb(float3(0, 1.49, -0.14), float3(0.12, 1.87, 0.16)), r)) r = R.opUnion(r, b.apply(f.apply(Knight.helm<R>(f.p))));

        r = arm(r, p, prm.leftArm, prm.leftForeArm, prm.leftHand, 1);
        r = arm(r, p, prm.rightArm, prm.rightForeArm, prm.rightHand, -1);
        r = leg(r, p, prm.leftUpLeg, prm.leftLeg, prm.leftFoot, 1);
        return leg(r, p, prm.rightUpLeg, prm.rightLeg, prm.rightFoot, -1);
    }

    // The box around a piece in the pose: a segment of the rig's rest pose, moved by the bone the piece follows.
    static Aabb pieceBox(Aabb box, Bone bone, float3 a, float3 b, float radius) {
        return box.join(Aabb.around(bone.apply(a), bone.apply(b), radius));
    }
    static Aabb sideBox(Aabb box, Bone arm, Bone foreArm, Bone hand, Bone upLeg, Bone leg, Bone foot) {
        box = pieceBox(box, arm, arm.rest(), foreArm.rest(), 0.1);
        // The gauntlet reaches past the rig's wrist, stretched to the rig's forearm.
        box = pieceBox(box, foreArm, foreArm.rest(), lerp(foreArm.rest(), hand.rest(), 1.8), 0.1);
        box = pieceBox(box, upLeg, upLeg.rest(), leg.rest(), 0.14);
        box = pieceBox(box, leg, leg.rest(), foot.rest(), 0.14);
        return pieceBox(box, foot, foot.rest() + float3(0, -0.05, -0.08), foot.rest() + float3(0, -0.06, 0.26), 0.12);
    }

    public static Aabb bounds(Params prm) {
        if (!Pose.bound().posed()) {
            Knight.Params none = {};
            return Knight.bounds(none);
        }
        Aabb box = Aabb.around(prm.hips.apply(float3(0, 0.4, 0)), prm.hips.apply(float3(0, 1.2, 0)), 0.3);
        box = pieceBox(box, prm.spine2, float3(0, 1.12, 0), float3(0, 1.6, 0), 0.37);
        box = pieceBox(box, prm.head, float3(0, 1.5, 0), float3(0, 1.88, 0), 0.17);
        box = sideBox(box, prm.leftArm, prm.leftForeArm, prm.leftHand, prm.leftUpLeg, prm.leftLeg, prm.leftFoot);
        box = sideBox(box, prm.rightArm, prm.rightForeArm, prm.rightHand, prm.rightUpLeg, prm.rightLeg, prm.rightFoot);
        return box.grown(0.02);
    }
}
