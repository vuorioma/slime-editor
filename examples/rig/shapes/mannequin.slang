// A mannequin for a humanoid rig: a capsule along each bone, from its joint to the next, and balls for the head and
// the hands. Each part is authored where its bone is in the rest pose and follows that bone; the parts of neighboring
// bones are joined by a smooth union, which hides the joints. C++ binds each Bone to a joint of the rig by name.
// Slot 0 is the suit, slot 1 the skin.
import sdf;

public struct Mannequin : IShape {
    public struct Params {
        public Bone hips;
        public Bone spine;
        public Bone spine1;
        public Bone spine2;
        public Bone neck;
        public Bone head;
        public Bone headTop;

        public Bone leftShoulder;
        public Bone leftArm;
        public Bone leftForeArm;
        public Bone leftHand;
        public Bone leftHandMiddle;
        public Bone leftUpLeg;
        public Bone leftLeg;
        public Bone leftFoot;
        public Bone leftToeBase;
        public Bone leftToeEnd;

        public Bone rightShoulder;
        public Bone rightArm;
        public Bone rightForeArm;
        public Bone rightHand;
        public Bone rightHandMiddle;
        public Bone rightUpLeg;
        public Bone rightLeg;
        public Bone rightFoot;
        public Bone rightToeBase;
        public Bone rightToeEnd;
    }

    // The blend radius at each joint.
    static const float kBlend = 0.04;

    // One arm and one leg.
    struct Side {
        Bone shoulder, arm, foreArm, hand, handMiddle, upLeg, leg, foot, toeBase, toeEnd;
    }
    static Side leftSide(Params prm) {
        Side s = { prm.leftShoulder, prm.leftArm, prm.leftForeArm, prm.leftHand, prm.leftHandMiddle,
                   prm.leftUpLeg, prm.leftLeg, prm.leftFoot, prm.leftToeBase, prm.leftToeEnd };
        return s;
    }
    static Side rightSide(Params prm) {
        Side s = { prm.rightShoulder, prm.rightArm, prm.rightForeArm, prm.rightHand, prm.rightHandMiddle,
                   prm.rightUpLeg, prm.rightLeg, prm.rightFoot, prm.rightToeBase, prm.rightToeEnd };
        return s;
    }

    // A capsule from one joint to another, following the first, joined to r.
    [Differentiable]
    static R limb<R : ISdfValue>(R r, float3 p, Bone from, Bone to, float radius, uint slot) {
        BonePoint b = bonePoint(from, p);
        return R.opSmoothUnion(r, b.apply(sdfCapsule<R>(b.p, from.rest(), to.rest(), radius, slot)), kBlend);
    }
    // A ball between two joints, following the first, joined to r.
    [Differentiable]
    static R ball<R : ISdfValue>(R r, float3 p, Bone from, Bone to, float radius, uint slot) {
        BonePoint b = bonePoint(from, p);
        return R.opSmoothUnion(r, b.apply(sdfSphere<R>(b.p - (from.rest() + to.rest()) * 0.5, radius, slot)), kBlend);
    }
    [Differentiable]
    static R side<R : ISdfValue>(R r, float3 p, Side s) {
        r = limb(r, p, s.shoulder, s.arm, 0.06, 0);
        r = limb(r, p, s.arm, s.foreArm, 0.05, 0);
        r = limb(r, p, s.foreArm, s.hand, 0.04, 0);
        r = ball(r, p, s.hand, s.handMiddle, 0.05, 1);
        r = limb(r, p, s.upLeg, s.leg, 0.08, 0);
        r = limb(r, p, s.leg, s.foot, 0.06, 0);
        r = limb(r, p, s.foot, s.toeBase, 0.045, 0);
        return limb(r, p, s.toeBase, s.toeEnd, 0.04, 0);
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        BonePoint pelvis = bonePoint(prm.hips, p);
        R r = pelvis.apply(sdfEllipsoid<R>(pelvis.p - prm.hips.rest(), float3(0.17, 0.13, 0.12), 0));
        r = limb(r, p, prm.spine, prm.spine1, 0.12, 0);
        r = limb(r, p, prm.spine1, prm.spine2, 0.13, 0);
        r = limb(r, p, prm.spine2, prm.neck, 0.14, 0);
        r = limb(r, p, prm.neck, prm.head, 0.05, 1);
        r = ball(r, p, prm.head, prm.headTop, 0.11, 1);
        r = side(r, p, leftSide(prm));
        return side(r, p, rightSide(prm));
    }

    // The box around a part in the pose: both of its joints' rest positions, moved by the bone the part follows.
    static Aabb partBox(Aabb box, Bone from, Bone to, float radius) {
        return box.join(Aabb.around(from.apply(from.rest()), from.apply(to.rest()), radius));
    }
    static Aabb sideBox(Aabb box, Side s) {
        box = partBox(box, s.shoulder, s.arm, 0.06);
        box = partBox(box, s.arm, s.foreArm, 0.05);
        box = partBox(box, s.foreArm, s.hand, 0.05);
        box = partBox(box, s.hand, s.handMiddle, 0.05);
        box = partBox(box, s.upLeg, s.leg, 0.08);
        box = partBox(box, s.leg, s.foot, 0.06);
        box = partBox(box, s.foot, s.toeBase, 0.045);
        return partBox(box, s.toeBase, s.toeEnd, 0.04);
    }

    public static Aabb bounds(Params prm) {
        float3 pelvis = prm.hips.apply(prm.hips.rest());
        Aabb box = Aabb.centered(pelvis, float3(0.17));
        box = partBox(box, prm.spine, prm.spine1, 0.12);
        box = partBox(box, prm.spine1, prm.spine2, 0.13);
        box = partBox(box, prm.spine2, prm.neck, 0.14);
        box = partBox(box, prm.neck, prm.head, 0.05);
        box = partBox(box, prm.head, prm.headTop, 0.11);
        box = sideBox(box, leftSide(prm));
        box = sideBox(box, rightSide(prm));
        // The blends bulge a little out of the parts.
        return box.grown(0.02);
    }
}
