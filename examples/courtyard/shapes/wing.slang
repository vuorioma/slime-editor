// A wing of the castle, 48 m long (corner tower center to corner tower center), modeled along X with its courtyard
// face toward -Z: stone (slot 0) with an arcade of eight pointed arches on the ground floor and a row of gothic
// windows (glass, slot 2) above them, a cornice, a gable roof (slot 1) and two chimneys. Behind the arcade, the
// ground floor is three rooms, 5.3 m high and 6.4 m deep, out to 19 m: two partitions with pointed doorways divide
// them. The building stands on a 0.5 m slab, their floor. Four dormers stand in the roof's courtyard side. With
// gallery, the upper floor has a corridor behind the windows, which are open into it.
import sdf;
import pointed_arch;
import prism;

public struct Wing : IShapeParts {
    public struct Params {
        public uint gallery;
    }

    static const float kLength = 48.0;
    static const float kDepth = 8.0;
    static const float kEaves = 12.0;
    static const float kFace = -kDepth * 0.5;
    // How high the ground-floor rooms are inside, where they end along the wing (both ways) and where the two
    // partitions stand, between the arcade's second and third bays. The walls' thickness.
    static const float kCeiling = 5.3;
    static const float kRoomsEnd = 19.0;
    static const float kPartition = 10.0;
    static const float kWall = 0.8;
    // The upper corridor behind the open windows: its floor, its ceiling, and how deep it is.
    static const float kGalleryFloor = 5.85;
    static const float kGalleryTop = 11.3;
    static const float kGalleryDepth = 2.4;
    static const float kSill = 6.9;

    // In two parts, each culled by its own box: the walls, and the roof from the eaves up.
    public static const uint kParts = 2;

    public static Aabb partBounds(uint part, Params prm) {
        if (part == 0) return Aabb(float3(-24, -0.5, -4.5), float3(24, kEaves, 4.5));
        return Aabb(float3(-24, kEaves - 0.5, -4.5), float3(24, 17.3, 4.5));
    }

    // Eight bays 5 m apart across the courtyard face, 2.5 m off the middle, so none is half hidden: the point in
    // the nearest bay's own frame, where the bay is at x = 0.
    [Differentiable]
    static Frame bay(float3 p) {
        Frame half = mirrored(p, true, false, false);
        float x = half.p.x - 2.5;
        half.p.x = x - 5.0 * clamp(floor(x / 5.0 + 0.5), 0.0, 3.0);
        return half;
    }

    // What is carved out of the body: the rooms, the arcade, the windows and, with gallery, the corridor.
    [Differentiable]
    static R cuts<R : ISdfValue>(float3 p, bool gallery) {
        R r = sdfBox<R>(p - float3(0, kCeiling * 0.5, 0), float3(kRoomsEnd, kCeiling * 0.5, kDepth * 0.5 - kWall), 0, 0);
        Frame b = bay(p);
        // The arches reach 2.6 + 2.6 = 5.2 m; the windows (2.45 m tall) sit a little below the middle of the upper
        // floor. With a gallery they go through the wall into it, unglazed, and reach well into it: cuts that only
        // just meet leave a false surface along their seam.
        R openings = pointedArch<R>(b.p - float3(0, 0, kFace), 3, 2.6, 3, 0);
        openings = R.opUnion(openings, pointedArch<R>(b.p - float3(0, kSill, kFace), 1.1, 1.5, gallery ? 2 * kWall + 1 : 0.8, 0));
        r = R.opUnion(r, b.apply(openings));
        if (gallery) {
            float3 center = float3(0, (kGalleryTop + kGalleryFloor) * 0.5, kFace + kWall + kGalleryDepth * 0.5);
            r = R.opUnion(r, sdfBox<R>(p - center, float3(kRoomsEnd, (kGalleryTop - kGalleryFloor) * 0.5, kGalleryDepth * 0.5), 0, 0));
        }
        return r;
    }

    // Above the eaves: the cornice, the roof, the chimneys and the dormers.
    [Differentiable]
    static R top<R : ISdfValue>(float3 p) {
        R r = sdfBox<R>(p - float3(0, kEaves - 0.2, 0), float3(kLength * 0.5, 0.225, kDepth * 0.5 + 0.3), 0, 0);
        Frame ridge = rotatedY(p - float3(0, kEaves + 2.5, 0), 90);
        r = R.opUnion(r, ridge.apply(prism<R>(ridge.p, kDepth + 1, 5, kLength, 1)));

        Frame half = mirrored(p, true, false, false);
        R halves = sdfBox<R>(half.p - float3(12, kEaves + 3.5, 1.5), float3(0.5, 1.75, 0.6), 0, 0);
        // Four gabled dormers on the courtyard side of the roof, each with a small pointed window.
        float3 d = half.p - float3(half.p.x < 12.5 ? 7.5 : 17.5, 0, 0);
        R dormer = R.opSubtract(sdfBox<R>(d - float3(0, 13.9, -2.2), float3(0.8, 0.9, 1.2), 0, 0), pointedArch<R>(d - float3(0, 13.2, -3.4), 0.8, 0.7, 0.6, 0));
        dormer = R.opUnion(dormer, pointedArch<R>(d - float3(0, 13.2, -3.25), 0.8, 0.7, 0.05, 2));
        dormer = R.opUnion(dormer, prism<R>(d - float3(0, 15.2, -2.2), 1.9, 0.8, 2.6, 1));
        r = R.opUnion(r, half.apply(R.opUnion(halves, dormer)));

        return r;
    }

    [Differentiable]
    public static R evalPart<R : ISdfValue>(uint part, float3 p, Params prm) {
        if (part == 1) return top<R>(p);
        bool gallery = prm.gallery != 0;
        R body = sdfBox<R>(p - float3(0, (kEaves - 0.5) * 0.5, 0), float3(kLength * 0.5, (kEaves + 0.5) * 0.5, kDepth * 0.5), 0, 0);
        R r = R.opSubtract(body, cuts<R>(p, gallery));

        // The partitions, each with a pointed doorway through it.
        Frame half = mirrored(p, true, false, false);
        R partition = sdfBox<R>(half.p - float3(kPartition, kCeiling * 0.5, 0), float3(0.3, kCeiling * 0.5, kDepth * 0.5 - kWall), 0, 0);
        Frame door = rotatedY(half.p - float3(kPartition, 0, 0), 90);
        partition = R.opSubtract(partition, door.apply(pointedArch<R>(door.p, 1.6, 2, 1, 0)));
        r = R.opUnion(r, half.apply(partition));

        if (!gallery) {
            Frame b = bay(p);
            r = R.opUnion(r, b.apply(pointedArch<R>(b.p - float3(0, kSill, kFace + 0.35), 1.1, 1.5, 0.1, 2)));
        }
        return r;
    }
}
