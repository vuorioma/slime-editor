// A mannequin for a humanoid rig: a capsule along each bone, from its joint to the next, and balls for the head and
// the hands. Each part is authored where its bone is in the rest pose and follows that bone; the parts of neighboring
// bones are joined by a smooth union, which hides the joints. C++ binds each Bone to a joint of the rig by name.
// Slot 0 is the suit, slot 1 the skin. It is in five parts, each with a box that follows its bones: the body (pelvis,
// spine, neck and head), the left arm and leg, the right arm and leg. An arm blends into the upper spine and a leg
// into the pelvis across parts: see limbPart.
import sdf;

public struct Mannequin : IShapeParts {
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

    public static const uint kParts = 5;
    static const uint kBody = 0;
    static const uint kLeftArm = 1;
    static const uint kLeftLeg = 2;
    static const uint kRightArm = 3;
    static const uint kRightLeg = 4;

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
    // The pelvis, and the upper spine's capsule, which the limbs blend into.
    [Differentiable]
    static R pelvis<R : ISdfValue>(float3 p, Params prm) {
        BonePoint b = bonePoint(prm.hips, p);
        return b.apply(sdfEllipsoid<R>(b.p - prm.hips.rest(), float3(0.17, 0.13, 0.12), 0));
    }
    [Differentiable]
    static R chest<R : ISdfValue>(float3 p, Params prm) {
        BonePoint b = bonePoint(prm.spine2, p);
        return b.apply(sdfCapsule<R>(b.p, prm.spine2.rest(), prm.neck.rest(), 0.14, 0));
    }

    [Differentiable]
    static R body<R : ISdfValue>(float3 p, Params prm) {
        R r = pelvis<R>(p, prm);
        r = limb(r, p, prm.spine, prm.spine1, 0.12, 0);
        r = limb(r, p, prm.spine1, prm.spine2, 0.13, 0);
        r = R.opSmoothUnion(r, chest<R>(p, prm), kBlend);
        r = limb(r, p, prm.neck, prm.head, 0.05, 1);
        return ball(r, p, prm.head, prm.headTop, 0.11, 1);
    }
    [Differentiable]
    static R arm<R : ISdfValue>(float3 p, Side s) {
        BonePoint b = bonePoint(s.shoulder, p);
        R r = b.apply(sdfCapsule<R>(b.p, s.shoulder.rest(), s.arm.rest(), 0.06, 0));
        r = limb(r, p, s.arm, s.foreArm, 0.05, 0);
        r = limb(r, p, s.foreArm, s.hand, 0.04, 0);
        return ball(r, p, s.hand, s.handMiddle, 0.05, 1);
    }
    [Differentiable]
    static R leg<R : ISdfValue>(float3 p, Side s) {
        BonePoint b = bonePoint(s.upLeg, p);
        R r = b.apply(sdfCapsule<R>(b.p, s.upLeg.rest(), s.leg.rest(), 0.08, 0));
        r = limb(r, p, s.leg, s.foot, 0.06, 0);
        r = limb(r, p, s.foot, s.toeBase, 0.045, 0);
        return limb(r, p, s.toeBase, s.toeEnd, 0.04, 0);
    }

    // A limb as a part of its own, blended into the body's piece it joins (neighbor): the blend, cut back to where the
    // limb is less than the blend's reach away. The cut lies inside the neighbor, which the body part holds, so it
    // never shows; and the blend is whole, as if the shape were one.
    [Differentiable]
    static R limbPart<R : ISdfValue>(R limb, R neighbor) {
        return R.opIntersect(R.opSmoothUnion(neighbor, limb, kBlend), limb.withDistance(limb.distance() - kBlend));
    }

    [Differentiable]
    public static R evalPart<R : ISdfValue>(uint part, float3 p, Params prm) {
        if (part == kBody) return body<R>(p, prm);
        Side s = part < kRightArm ? leftSide(prm) : rightSide(prm);
        if (part == kLeftArm || part == kRightArm) return limbPart(arm<R>(p, s), chest<R>(p, prm));
        return limbPart(leg<R>(p, s), pelvis<R>(p, prm));
    }

    // The box around a part in the pose: both of its joints' rest positions, moved by the bone the part follows.
    static Aabb partBox(Aabb box, Bone from, Bone to, float radius) {
        return box.join(Aabb.around(from.apply(from.rest()), from.apply(to.rest()), radius));
    }

    public static Aabb partBounds(uint part, Params prm) {
        if (part == kBody) {
            float3 pelvis = prm.hips.apply(prm.hips.rest());
            Aabb box = Aabb.centered(pelvis, float3(0.17));
            box = partBox(box, prm.spine, prm.spine1, 0.12);
            box = partBox(box, prm.spine1, prm.spine2, 0.13);
            box = partBox(box, prm.spine2, prm.neck, 0.14);
            box = partBox(box, prm.neck, prm.head, 0.05);
            box = partBox(box, prm.head, prm.headTop, 0.11);
            // The blends bulge a little out of the pieces.
            return box.grown(0.02);
        }
        Side s = part < kRightArm ? leftSide(prm) : rightSide(prm);
        Aabb box;
        if (part == kLeftArm || part == kRightArm) {
            box = Aabb.around(s.shoulder.apply(s.shoulder.rest()), s.shoulder.apply(s.arm.rest()), 0.06);
            box = partBox(box, s.arm, s.foreArm, 0.05);
            box = partBox(box, s.foreArm, s.hand, 0.05);
            box = partBox(box, s.hand, s.handMiddle, 0.05);
        } else {
            box = Aabb.around(s.upLeg.apply(s.upLeg.rest()), s.upLeg.apply(s.leg.rest()), 0.08);
            box = partBox(box, s.leg, s.foot, 0.06);
            box = partBox(box, s.foot, s.toeBase, 0.045);
            box = partBox(box, s.toeBase, s.toeEnd, 0.04);
        }
        // The limb's part reaches the blend's reach past its pieces (limbPart).
        return box.grown(kBlend);
    }
}
