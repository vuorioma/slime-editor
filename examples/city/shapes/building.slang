// A box building of width side and height, its base at y = 0 and centered on x and z. Either it has windows and
// doorways cut into all four faces, with thin metal frames around them and glass panes (slot 1) and doors (slot 2) set
// in them; or, as a curtain-wall tower, its glass is the body (slot 0) and only the mullions show. Every building
// has a tiled foundation (slot 4), and a dark metal cornice, corner pilasters and a string course between the floors
// (slot 3).
import sdf;

public struct Building : IShape {
    public struct Params {
        public float side;
        public float height;
        public uint curtainWall;
    }

    static const float kFloor = 3.5;        // floor height
    static const float kGroundFloor = 3.5;  // the ground floor has doorways, no windows
    static const float kWindowWidth = 1.4;
    static const float kWindowHeight = 1.9;
    static const float kWindowPitch = 2.2;  // along a face, from one window's center to the next
    static const float kRecess = 0.4;       // how deep windows and doorways are set into the wall
    static const float kFrame = 0.06;       // how wide the metal frames around windows and doors are

    public static Aabb bounds(Params prm) {
        float half = prm.side * 0.5 + 0.4;
        return Aabb(float3(-half, 0, -half), float3(half, prm.height, half));
    }

    // The four faces are one face, facing +Z, turned a quarter at a time: the point in the nearest face's frame.
    struct Face : IDifferentiable {
        float3 p;
        Frame quarter;
        Frame turn;
        [Differentiable]
        R apply<R : ISdfValue>(R r) { return quarter.apply(turn.apply(r)); }
    }
    [Differentiable]
    static Face nearestFace(float3 p) {
        Face face;
        face.quarter = repeatedPolar(p, 4);
        face.turn = rotatedY(face.quarter.p, 90);
        face.p = face.turn.p;
        return face;
    }

    // Floors with windows, counted from the first floor up and clear of the roof.
    [Differentiable]
    static float windowRows(float height) { return floor((height - kGroundFloor - 1) / kFloor); }

    // The windows of the face at +Z are copies centered on it: an odd number of columns and of rows. The point in
    // the nearest window's frame, the window's center on the face being the origin.
    [Differentiable]
    static float3 windowPoint(float3 p, float side, float height) {
        float halfColumns = max(0.0, floor(((side - 1) / kWindowPitch - 1) * 0.5));
        float halfRows = max(0.0, floor((windowRows(height) - 1) * 0.5));
        float middleRow = kGroundFloor + kFloor * 0.5 + halfRows * kFloor;
        return repeated(p - float3(0, middleRow, side * 0.5), float3(kWindowPitch, kFloor, 0), float3(halfColumns, halfRows, 0));
    }

    // What is cut out of the face at +Z: the windows and the doorway.
    [Differentiable]
    static R faceCuts<R : ISdfValue>(float3 p, float side, float height) {
        R windows = sdfBox<R>(windowPoint(p, side, height), float3(kWindowWidth, kWindowHeight, 2 * kRecess) * 0.5, 0, 0);
        return R.opUnion(windows, sdfBox<R>(p - float3(0, 1.3, side * 0.5), float3(1.6, 2.6, 2 * kRecess) * 0.5, 0, 0));
    }

    // What is set in them: the panes, the door and the frames.
    [Differentiable]
    static R faceFills<R : ISdfValue>(float3 p, float side, float height) {
        float3 w = windowPoint(p, side, height);
        R r = sdfBox<R>(w - float3(0, 0, -kRecess + 0.05), float3(kWindowWidth * 0.9, kWindowHeight * 0.9, 0.1) * 0.5, 0, 1);
        R frame = R.opSubtract(sdfBox<R>(w, float3(kWindowWidth + 2 * kFrame, kWindowHeight + 2 * kFrame, 0.12) * 0.5, 0, 3),
                               sdfBox<R>(w, float3(kWindowWidth, kWindowHeight, 2 * kRecess) * 0.5, 0, 3));
        r = R.opUnion(r, frame);
        r = R.opUnion(r, sdfBox<R>(p - float3(0, 1.15, side * 0.5 - kRecess + 0.05), float3(1.3, 2.3, 0.1) * 0.5, 0, 2));
        float3 d = p - float3(0, 1.3, side * 0.5);
        R doorFrame = R.opSubtract(sdfBox<R>(d - float3(0, kFrame * 0.5, 0), float3(1.6 + 2 * kFrame, 2.6 + kFrame, 0.12) * 0.5, 0, 3),
                                   sdfBox<R>(d, float3(1.6, 2.6, 2 * kRecess) * 0.5, 0, 3));
        return R.opUnion(r, doorFrame);
    }

    // The mullions of a glass curtain wall on the face at +Z: vertical metal bars across it, at the window spacing.
    [Differentiable]
    static R mullions<R : ISdfValue>(float3 p, float side, float height) {
        float halfBars = floor(side * 0.5 / kWindowPitch);
        float3 q = repeated(p - float3(0, height * 0.5, side * 0.5), float3(kWindowPitch, 0, 0), float3(halfBars, 0, 0));
        return sdfBox<R>(q, float3(0.12, height, 0.3) * 0.5, 0, 3);
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float side = prm.side, height = prm.height;
        bool curtainWall = prm.curtainWall != 0;
        Face face = nearestFace(p);

        R r = sdfBox<R>(p - float3(0, height * 0.5, 0), float3(side, height, side) * 0.5, 0, 0);
        if (curtainWall) {
            r = R.opUnion(r, face.apply(mullions<R>(face.p, side, height)));
        } else {
            r = R.opSubtract(r, face.apply(faceCuts<R>(face.p, side, height)));
            r = R.opUnion(r, face.apply(faceFills<R>(face.p, side, height)));
        }

        // The foundation, the cornice, the four corner pilasters and the string courses.
        r = R.opUnion(r, sdfBox<R>(p - float3(0, 0.6, 0), float3(side + 0.6, 1.2, side + 0.6) * 0.5, 0, 4));
        r = R.opUnion(r, sdfBox<R>(p - float3(0, height - 0.5, 0), float3(side + 0.8, 1.0, side + 0.8) * 0.5, 0, 3));
        Frame corner = mirrored(p, true, false, true);
        r = R.opUnion(r, corner.apply(sdfBox<R>(corner.p - float3(side * 0.5, height * 0.5, side * 0.5), float3(0.6, height, 0.6) * 0.5, 0, 3)));
        float halfBands = max(0.0, floor(windowRows(height) * 0.5));
        float3 band = repeated(p - float3(0, kGroundFloor + halfBands * kFloor, 0), float3(0, kFloor, 0), float3(0, halfBands, 0));
        return R.opUnion(r, sdfBox<R>(band, float3(side + 0.3, 0.25, side + 0.3) * 0.5, 0, 3));
    }
}
