// surf_ramp.slang: one surf ramp on a side of the tunnel, laid along a stretch of the path (cave_path.slang) from
// along from to to: a wooden slab kThickness thick, sloping slope degrees from its low edge, across meters to the
// path's side at from and drifting drift meters across per meter along, up and out toward side (+1 the path's +X side,
// -1 the other) to its high edge, run meters farther out and rise above the path. An iron frame runs around its
// outline. Under it, every kTrestlePitch, an iron trestle: a rib under the slab, a leg from each edge down legDepth
// below the high edge into the cave's floor, and a strut from the high edge out to wall meters across from the low
// edge, into the cave's wall. Origin where the stretch starts. Slot 0 the wood, slot 1 the iron.
import sdf;
import cave_path;

public struct SurfRamp : IShape {
    public struct Params {
        public float yaw;
        public float length;
        public float turn;
        public float grade;
        public float from;
        public float to;
        public float across;
        public float drift;
        public float side;
        public float run;
        public float rise;
        public float slope;
        public float legDepth;
        public float wall;
    }

    static const float kThickness = 0.1;
    static const float kFrame = 0.11;        // half the side of the iron frame's bars
    static const float kTrestlePitch = 9.0;
    static const float kLeg = 0.2;           // half the side of a trestle's leg

    static Stretch stretch(Params prm) { return Stretch(float3(0), prm.yaw, prm.length, prm.turn, prm.grade); }
    static float height(Params prm) { return prm.run * tan(radians(prm.slope)); }
    static float reach(Params prm) {
        float far = max(abs(prm.across), abs(prm.across + prm.drift * (prm.to - prm.from)));
        return far + prm.wall + 0.5;
    }

    public static Aabb bounds(Params prm) {
        float a0 = prm.across;
        float a1 = prm.across + prm.drift * (prm.to - prm.from);
        float inner = prm.side > 0.0 ? min(a0, a1) - 0.5 : min(a0, a1) - prm.wall - 0.3;
        float outer = prm.side > 0.0 ? max(a0, a1) + prm.wall + 0.3 : max(a0, a1) + 0.5;
        float3 lo = float3(inner, prm.rise - prm.legDepth, prm.from);
        float3 hi = float3(outer, prm.rise + 0.3, prm.to);
        return stretch(prm).bounds(lo, hi);
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        Stretch st = stretch(prm);
        float3 a = locate(st, p);
        float halfLength = (prm.to - prm.from) * 0.5;
        float h = no_diff(height(prm));
        // The ramp's frame: x out from the low edge toward the wall, y up from the high edge, z along from the middle.
        float3 q = float3(prm.side * (a.x - prm.across - prm.drift * (a.z - prm.from)), a.y - prm.rise,
                          a.z - prm.from - halfLength);

        // The slab's own frame: s up its slope from the low edge, t out of its top face, z along.
        float sn, cs;
        sincos(radians(prm.slope), sn, cs);
        float2 fromLow = float2(q.x, q.y + h);
        float faceLength = prm.run / cs;
        float3 slab = float3(dot(fromLow, float2(cs, sn)) - faceLength * 0.5, dot(fromLow, float2(-sn, cs)) + kThickness * 0.5, q.z);
        float3 halfSlab = float3(faceLength * 0.5, kThickness * 0.5, halfLength);
        R wood = sdfBox<R>(slab, halfSlab, 0, 0);
        R frame = sdfBoxFrame<R>(slab, halfSlab + float3(kFrame * 0.5, 0, kFrame * 0.5), kFrame, 1);
        R ramp = R.opUnion(wood, frame);

        // The trestles.
        float count = max(floor((halfLength - 1.0) / kTrestlePitch), 0.0);
        float3 t = repeated(q, float3(0, 0, kTrestlePitch), float3(0, 0, count));
        float3 ts = repeated(slab, float3(0, 0, kTrestlePitch), float3(0, 0, count));
        R rib = sdfBox<R>(ts - float3(0, -kThickness * 0.5 - 0.15, 0), float3(faceLength * 0.5, 0.15, 0.1), 0.02, 1);
        // The low leg under the slab's low edge, the high one just outside its high edge, clear of the wood.
        float lowLeg = (prm.legDepth - h) * 0.5;
        float highLeg = (prm.legDepth - 0.1) * 0.5;
        R legs = R.opUnion(sdfBox<R>(t - float3(0.25, -h - lowLeg, 0), float3(kLeg, lowLeg, kLeg), 0.02, 1),
                           sdfBox<R>(t - float3(prm.run + kLeg + 0.05, -0.1 - highLeg, 0), float3(kLeg, highLeg, kLeg), 0.02, 1));
        float strut = (prm.wall - prm.run) * 0.5;
        R struts = sdfBox<R>(t - float3(prm.run + strut, -0.3, 0), float3(strut, 0.14, 0.14), 0.02, 1);
        R brace = sdfCapsule<R>(t, float3(0.25, -h - 0.4, 0), float3(prm.run + kLeg, -prm.legDepth + 1.0, 0), 0.08, 1);
        ramp = R.opUnion(ramp, R.opUnion(R.opUnion(rib, legs), R.opUnion(struts, brace)));

        return ramp.withDistance(ramp.distance() * no_diff(st.factor(reach(prm))) / sqrt(1.0 + prm.drift * prm.drift));
    }
}
