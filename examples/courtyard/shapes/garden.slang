// Parts and measures the courtyard's garden files share. The garden is modeled in the courtyard's coordinates:
// its center is the origin, and a lawn is on the side of X that its side (1 or -1) says, in the +Z half.
import sdf;

// Where a lawn starts from the center (the cross path is twice this wide) and ends (the border is the rest).
public static const float kLawnFrom = 2.0;
public static const float kLawnTo = 17.5;
// The round plaza in the middle, cut out of the lawns' inner corners.
public static const float kPlazaRadius = 7.0;

// The room the gatehouse's stairs take out of a lawn and its hedges: up to 5.6 m off the middle, from 12.4 m out.
[Differentiable]
public R stairsRoom<R : ISdfValue>(float3 p, float side) { return sdfBox<R>(p - float3(side * 2.8, 0, 16.2), float3(2.8, 2, 3.8), 0, 0); }

// What is cut out of a lawn and its hedges: the plaza, height tall, and the stairs' room.
[Differentiable]
public R gardenCuts<R : ISdfValue>(float3 p, float side, float height) {
    return R.opUnion(sdfCylinder<R>(p, kPlazaRadius, height * 0.5, 0, 0), stairsRoom<R>(p, side));
}

// Two shrubs at a tree's foot.
[Differentiable]
public R shrubs<R : ISdfValue>(float3 p, uint slot) {
    return R.opSmoothUnion(sdfSphere<R>(p - float3(1.05, 0.15, 0.4), 0.8, slot), sdfSphere<R>(p - float3(-0.8, 0.1, -0.85), 0.68, slot), 0.25);
}
