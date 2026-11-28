// A bookshelf 2 m tall, 1.6 m wide (along Z) and 0.35 m deep, filled with books. Origin on the floor at the center
// of its footprint; the back panel is on -X, so it stands against a wall facing +X. Slot 0 is the frame, slots 1 to
// 6 the book covers. The seed picks the books' sizes, gaps and covers.
import sdf;

public struct Bookshelf : IShape {
    public struct Params {
        public uint seed;
    }

    static const uint kBookSlots = 6;
    static const uint kBooksPerShelf = 6;

    public static Aabb bounds(Params prm) { return Aabb(float3(-0.175, 0, -0.8), float3(0.175, 2, 0.8)); }

    // A number in 0..1 for the nth draw of a shelf.
    [Differentiable]
    static float draw(uint seed, uint shelf, uint n) {
        uint h = seed * 747796405u + shelf * 2891336453u + n * 1181783497u + 12345u;
        h = (h ^ (h >> 16u)) * 2246822519u;
        h = (h ^ (h >> 13u)) * 3266489917u;
        h ^= h >> 16u;
        return float(h & 16777215u) / 16777216.0;
    }

    // The books standing on the shelf whose top is at shelfTop: up to six, of random widths and heights, with a
    // gap after the third.
    [Differentiable]
    static R books<R : ISdfValue>(float3 p, uint seed, uint shelf, float shelfTop) {
        R r = sdfNone<R>();
        float z = -0.74 + draw(seed, shelf, 0) * 0.2;
        for (uint i = 0; i < kBooksPerShelf; ++i) {
            float width = 0.04 + draw(seed, shelf, 3 * i + 1) * 0.04;
            float height = 0.24 + draw(seed, shelf, 3 * i + 2) * 0.14;
            if (z + width > 0.74) break;
            uint cover = 1 + min(uint(draw(seed, shelf, 3 * i + 3) * float(kBookSlots)), kBookSlots - 1);
            float3 center = float3(0.02, shelfTop + height * 0.5, z + width * 0.5);
            r = R.opUnion(r, sdfBox<R>(p - center, float3(0.11, height * 0.5, width * 0.5), 0.004, cover));
            z += width + 0.005 + (i == 2 ? 0.3 : 0.0);
        }
        return r;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        R r = sdfBox<R>(p - float3(-0.15, 1, 0), float3(0.025, 1, 0.8), 0, 0);
        Frame ends = mirrored(p, false, false, true);
        r = R.opUnion(r, ends.apply(sdfBox<R>(ends.p - float3(0, 1, 0.78), float3(0.175, 1, 0.02), 0.005, 0)));
        // Five shelves, 0.49 m apart, from 0.02 to 1.98 m.
        float3 q = repeated(p - float3(0, 1, 0), float3(0, 0.49, 0), float3(0, 2, 0));
        r = R.opUnion(r, sdfBox<R>(q, float3(0.175, 0.02, 0.76), 0.005, 0));

        // The books of a shelf are only looked at from near that shelf.
        static const float kShelfTops[4] = { 0.04, 0.53, 1.02, 1.51 };
        for (uint shelf = 0; shelf < 4; ++shelf) {
            Aabb row = Aabb(float3(-0.09, kShelfTops[shelf], -0.74), float3(0.13, kShelfTops[shelf] + 0.38, 0.74));
            if (reaches(p, row, r)) r = R.opUnion(r, books<R>(p, prm.seed, shelf, kShelfTops[shelf]));
        }
        return r;
    }
}
