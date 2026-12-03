// A wooden rack 2 m long and 2.4 m tall at the spear tips: seven spears standing in it, leaning back against its top
// rail, and two round shields propped against its front. Origin on the floor under its middle; the front is +Z, so its
// back goes against a wall facing +Z. Slot 0 the wood, 1 the iron, 2 the shields' paint.
// It is in four parts, each culled by its own box: the frame, the spears, and the shield on +X, then on -X.
import sdf;

public struct WeaponRack : IShapeParts {
    public struct Params {}

    public static const uint kParts = 4;
    static const uint kFrame = 0;
    static const uint kSpears = 1;
    static const uint kShield = 2;  // the shield on +X; the next is its mirror image on -X

    // A spear's butt, in the lower rail, and the top of its shaft, behind the upper rail.
    static const float3 kButt = float3(0, 0.05, 0.04);
    static const float3 kTop = float3(0, 2.1, -0.1);
    // The middle of the shield on +X.
    static const float3 kShieldCenter = float3(0.48, 0.33, 0.22);

    public static Aabb partBounds(uint part, Params prm) {
        if (part == kFrame) return Aabb(float3(-0.98, 0, -0.25), float3(0.98, 1.6, 0.25));
        if (part == kSpears) return Aabb(float3(-0.82, 0.03, -0.14), float3(0.82, 2.39, 0.06));
        Aabb box = Aabb.centered(kShieldCenter, float3(0.34, 0.34, 0.13));
        return part == kShield ? box : Aabb(float3(-box.hi.x, box.lo.y, box.lo.z), float3(-box.lo.x, box.hi.y, box.hi.z));
    }

    [Differentiable]
    public static R evalPart<R : ISdfValue>(uint part, float3 p, Params prm) {
        if (part == kFrame) {
            // A post on a foot at each end, a lower rail the butts stand in and an upper rail they lean on.
            Frame side = mirrored(p, true, false, false);
            R end = R.opUnion(sdfBox<R>(side.p - float3(0.94, 0.8, 0), float3(0.04, 0.8, 0.04), 0.005, 0),
                              sdfBox<R>(side.p - float3(0.94, 0.03, 0), float3(0.04, 0.03, 0.25), 0.005, 0));
            R r = side.apply(end);
            r = R.opUnion(r, sdfBox<R>(p - float3(0, 0.3, 0), float3(0.98, 0.03, 0.05), 0.005, 0));
            return R.opUnion(r, sdfBox<R>(p - float3(0, 1.25, 0), float3(0.98, 0.04, 0.035), 0.005, 0));
        }
        if (part == kSpears) {
            // Seven spears 0.26 m apart: a shaft, an iron collar and a pointed head.
            float3 q = repeated(p, float3(0.26, 0, 0), float3(3, 0, 0));
            float3 dir = normalize(kTop - kButt);
            R r = sdfCapsule<R>(q, kButt, kTop, 0.016, 0);
            r = R.opUnion(r, sdfCylinder<R>(q, kTop - dir * 0.04, kTop + dir * 0.01, 0.022, 0, 1));
            return R.opUnion(r, sdfCone<R>(q, kTop, kTop + dir * 0.28, 0.032, 0.0, 1));
        }
        // A shield: a disc leaning back 12 degrees, with an iron rim and boss; the one on -X the mirror image.
        float3 m = float3(part == kShield ? p.x : -p.x, p.y, p.z);
        Frame shield = rotatedX(m - kShieldCenter, 78);
        R disc = sdfCylinder<R>(shield.p, 0.32, 0.018, 0.008, 2);
        disc = R.opUnion(disc, sdfTorus<R>(shield.p, 0.31, 0.016, 1));
        disc = R.opUnion(disc, sdfSphere<R>(shield.p - float3(0, 0.02, 0), 0.07, 1));
        return shield.apply(disc);
    }
}
