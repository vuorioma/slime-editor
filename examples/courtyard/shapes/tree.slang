// The garden's two kinds of tree, each on its own origin on the ground. Bark slot 0, leaves slot 1. Where a tree
// stands, how it leans and turns and how big it is are its Object's own.
//   0  a small tree: a tapering trunk with two twigs under a lumpy crown of five blended clumps
//   1  a big tree, about 7.5 m tall: the trunk forks into two great limbs, with a third lower down, each carrying
//      its own clump of leaves, so the limbs show between them
import sdf;
import garden;

public struct Tree : IShape {
    public struct Params {
        public uint kind;
    }

    public static Aabb bounds(Params prm) {
        if (prm.kind == 0) return Aabb(float3(-2.0, -0.9, -2.0), float3(2.1, 5.2, 1.9));
        return Aabb(float3(-3.5, -0.9, -3.0), float3(3.8, 8.1, 1.9));
    }

    // A capped cone standing at base (its middle), turned by rotation.
    [Differentiable]
    static R limb<R : ISdfValue>(float3 p, float3 middle, float3x3 rotation, float height, float bottomRadius, float topRadius) {
        Frame f = rotated(p - middle, rotation);
        return f.apply(sdfCone<R>(f.p, height * 0.5, bottomRadius, topRadius, 0));
    }

    [Differentiable]
    static R ball<R : ISdfValue>(float3 p, float3 center, float radius) { return sdfSphere<R>(p - center, radius, 1); }

    [Differentiable]
    static R smallTree<R : ISdfValue>(float3 p) {
        R trunk = sdfCone<R>(p - float3(0, 1.4, 0), 1.4, 0.24, 0.13, 0);
        trunk = R.opUnion(trunk, sdfCone<R>(p - float3(0, 0.2, 0), 0.2, 0.4, 0.22, 0));
        if (reaches(p, Aabb(float3(-0.2, 1.5, -0.2), float3(1.1, 2.9, 0.9)), trunk)) {
            trunk = R.opUnion(trunk, limb<R>(p, float3(0.45, 2.3, 0), rotationAbout(float3(0, 0, 1), -45), 1.3, 0.09, 0.04));
            trunk = R.opUnion(trunk, limb<R>(p, float3(0, 2.1, 0.35), rotationAbout(float3(1, 0, 0), 40), 1.1, 0.08, 0.04));
        }

        R leaves = ball<R>(p, float3(0, 3.4, 0), 1.3);
        leaves = R.opSmoothUnion(leaves, ball<R>(p, float3(0.95, 3.0, 0.4), 0.85), 0.4);
        leaves = R.opSmoothUnion(leaves, ball<R>(p, float3(-0.8, 3.15, 0.65), 0.8), 0.4);
        leaves = R.opSmoothUnion(leaves, ball<R>(p, float3(-0.25, 3.6, -0.85), 0.85), 0.4);
        leaves = R.opSmoothUnion(leaves, ball<R>(p, float3(0.3, 4.25, 0.2), 0.72), 0.4);
        leaves = R.opUnion(leaves, shrubs<R>(p, 1));
        return R.opUnion(trunk, displaced(leaves, p, 0.07, 7));
    }

    [Differentiable]
    static R bigTree<R : ISdfValue>(float3 p) {
        // The limbs are cones turned off the vertical, their bases on the trunk; each ends in a clump.
        R trunk = sdfCone<R>(p - float3(0, 1.7, 0), 1.7, 0.34, 0.2, 0);
        trunk = R.opUnion(trunk, sdfCone<R>(p - float3(0, 0.25, 0), 0.25, 0.55, 0.3, 0));
        if (reaches(p, Aabb(float3(-1.6, 2.2, -1.4), float3(1.8, 5.5, 0.3)), trunk)) {
            trunk = R.opUnion(trunk, limb<R>(p, float3(0.8, 4.3, 0), rotationAbout(float3(0, 0, 1), -38), 2.6, 0.17, 0.07));
            trunk = R.opUnion(trunk, limb<R>(p, float3(-0.67, 4.2, 0), rotationAbout(float3(0, 0, 1), 34), 2.4, 0.16, 0.07));
            trunk = R.opUnion(trunk, limb<R>(p, float3(0, 2.91, -0.61), rotationAbout(float3(1, 0, 0), -50), 1.6, 0.1, 0.04));
        }

        R east = ball<R>(p, float3(1.9, 5.9, 0.2), 1.3);
        east = R.opSmoothUnion(east, ball<R>(p, float3(2.6, 5.4, -0.6), 0.9), 0.35);
        east = R.opSmoothUnion(east, ball<R>(p, float3(1.3, 6.6, -0.3), 0.85), 0.35);
        R west = ball<R>(p, float3(-1.6, 5.8, 0.1), 1.2);
        west = R.opSmoothUnion(west, ball<R>(p, float3(-2.3, 5.3, 0.7), 0.9), 0.35);
        west = R.opSmoothUnion(west, ball<R>(p, float3(-1, 6.5, 0.5), 0.8), 0.35);
        R back = R.opSmoothUnion(ball<R>(p, float3(0.1, 3.8, -1.6), 0.8), ball<R>(p, float3(0.5, 4.1, -2.1), 0.6), 0.3);
        R leaves = R.opUnion(R.opUnion(east, west), R.opUnion(back, ball<R>(p, float3(0.2, 6.8, 0), 1.0)));
        leaves = R.opUnion(leaves, shrubs<R>(p, 1));
        return R.opUnion(trunk, displaced(leaves, p, 0.08, 6));
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        if (prm.kind == 0) return smallTree<R>(p);
        return bigTree<R>(p);
    }
}
