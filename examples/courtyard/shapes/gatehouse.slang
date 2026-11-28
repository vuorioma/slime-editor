// A gatehouse 10 m wide and 17 m tall, standing 4 m out of its wing's courtyard face (which is at z = -4; the wing's
// middle is the origin): an open pointed-arch doorway under a tall gothic window (slot 2), a gable roof (slot 1)
// facing the courtyard, and a pinnacle at each front corner. The doorway is 1.2 m up a grand flight of seven steps
// fanning out to 8.1 m wide, flanked at the bottom by two urns of flowers on plinths (urn slot 3, bush slot 4,
// flowers slot 5). Inside, a hall 7.6 x 3.3 m and 7 m high: a landing, then seven steps down to the wing, whose two
// middle arches open into its rooms. Behind its face the gatehouse only rises above the wing's rooms.
import sdf;
import pointed_arch;
import prism;
import urn;

public struct Gatehouse : IShape {
    public struct Params {}

    static const float kHeight = 17.0;
    static const float kFront = -8.0;
    static const float kFace = -4.0;
    static const float kCeiling = 5.3;  // of the wing's rooms
    static const float kWall = 0.8;
    // The doorway's floor, and the steps up to it and down from it.
    static const float kThreshold = 1.2;
    static const float kRise = 0.15;
    static const int kSteps = 7;
    static const float kTread = 0.45;
    static const float kInnerTread = 0.25;
    static const float kBottom = kFront - kSteps * kTread;

    public static Aabb bounds(Params prm) { return Aabb(float3(-5.5, 0, kBottom), float3(5.5, 22, 0)); }

    // How wide the ith step down from the doorway is (1 the top one): they fan out.
    [Differentiable]
    static float stepWidth(int i) { return 6.0 + 0.3 * float(i); }

    // Outside, each step runs back under the ones above it; inside, a landing and seven steps down.
    [Differentiable]
    static R stairs<R : ISdfValue>(float3 p) {
        R r = sdfBox<R>(p - float3(0, kThreshold * 0.5, kFront + 1), float3(3.8, kThreshold * 0.5, 1), 0, 0);
        for (int i = 1; i <= kSteps; ++i) {
            float height = kThreshold - float(i) * kRise;
            float run = float(i) * kTread;
            r = R.opUnion(r, sdfBox<R>(p - float3(0, height * 0.5, kFront - run * 0.5), float3(stepWidth(i), height, run) * 0.5, 0, 0));
            float3 inner = float3(0, height * 0.5, kFront + 2 + (float(i) - 0.5) * kInnerTread);
            r = R.opUnion(r, sdfBox<R>(p - inner, float3(7.6, height, kInnerTread) * 0.5, 0, 0));
        }
        return r;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        R body = sdfBox<R>(p - float3(0, kHeight * 0.5, kFront + 2), float3(5, kHeight * 0.5, 2), 0, 0);
        body = R.opUnion(body, sdfBox<R>(p - float3(0, (kHeight + kCeiling) * 0.5, kFace + 2), float3(5, (kHeight - kCeiling) * 0.5, 2), 0, 0));
        R hollow = sdfBox<R>(p - float3(0, 3.5, kFront + kWall + 1.65), float3(3.8, 3.5, 1.65), 0, 0);
        hollow = R.opUnion(hollow, pointedArch<R>(p - float3(0, 0, kFront), 3.6, 3.4, 3, 0));
        hollow = R.opUnion(hollow, pointedArch<R>(p - float3(0, 8, kFront), 2.4, 3.2, 1, 0));
        R r = R.opSubtract(body, hollow);
        r = R.opUnion(r, pointedArch<R>(p - float3(0, 8, kFront + 0.45), 2.4, 3.2, 0.1, 2));

        if (reaches(p, Aabb(float3(-5.5, kHeight - 0.1, kFront - 0.5), float3(5.5, 22, kFront + 4.3)), r))
            r = R.opUnion(r, prism<R>(p - float3(0, kHeight + 2.5, kFront + 2), 10.6, 5, 4.6, 1));

        // A pinnacle at each front corner, and an urn on a plinth at each side of the bottom step.
        Frame half = mirrored(p, true, false, false);
        float3 corner = half.p - float3(5, 0, kFront);
        R sides = sdfBox<R>(corner - float3(0, (kHeight + 1.5) * 0.5, 0), float3(0.45, (kHeight + 1.5) * 0.5, 0.45), 0, 0);
        sides = R.opUnion(sides, sdfCone<R>(corner - float3(0, kHeight + 2.75, 0), 1.25, 0.5, 0, 0));
        float3 foot = half.p - float3(stepWidth(kSteps) * 0.5 + 0.6, 0, kBottom + 0.5);
        if (reaches(half.p, Aabb(float3(-0.5, 0, -0.5), float3(0.5, 1.7, 0.5)).moved(half.p - foot), sides)) {
            sides = R.opUnion(sides, sdfBox<R>(foot - float3(0, 0.3, 0), float3(0.5, 0.3, 0.5), 0.04, 3));
            Frame small = scaled(foot - float3(0, 0.6, 0), 0.8);
            sides = R.opUnion(sides, small.apply(urn<R>(small.p, 3)));
        }
        r = R.opUnion(r, half.apply(sides));

        if (reaches(p, Aabb(float3(-4.1, 0, kBottom), float3(4.1, kThreshold, kFront + 3.8)), r)) r = R.opUnion(r, stairs<R>(p));
        return r;
    }
}
