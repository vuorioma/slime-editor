// Operations beyond ISdfValue's own (core.slang): more ways to combine two parts' values. Each takes the material, UV
// and motion of one of the two, as a union does of the nearer: a chamfer's flat is painted as the nearer part.

import sdf.core;

// A union whose joint is filled with a flat 45-degree chamfer, size meters across where the parts meet. Mercury's
// hg_sdf fOpUnionChamfer.
[Differentiable]
public R chamferUnion<R : ISdfValue>(R a, R b, float size) {
    float d = min(min(a.distance(), b.distance()), (a.distance() + b.distance() - size) * 0.70710678);
    return (a.distance() <= b.distance() ? a : b).withDistance(d);
}

// An intersection whose edge is cut by a flat 45-degree chamfer, size meters across.
[Differentiable]
public R chamferIntersect<R : ISdfValue>(R a, R b, float size) {
    float d = max(max(a.distance(), b.distance()), (a.distance() + b.distance() + size) * 0.70710678);
    return (a.distance() >= b.distance() ? a : b).withDistance(d);
}

// a minus b, the cut's edge chamfered flat, size meters across. The cut keeps a's material, as opSubtract's does.
[Differentiable]
public R chamferSubtract<R : ISdfValue>(R a, R b, float size) {
    float d = max(max(a.distance(), -b.distance()), (a.distance() - b.distance() + size) * 0.70710678);
    return a.withDistance(d);
}

// A union whose joint is filled with steps: count of them across size meters where the parts meet, like a stepped
// moulding. Mercury's hg_sdf fOpUnionStairs. Painted as the nearer.
[Differentiable]
public R steppedUnion<R : ISdfValue>(R a, R b, float size, float count) {
    float step = size / count;
    float u = b.distance() - size;
    float x = u - a.distance() + step;
    float wrapped = x - 2.0 * step * floor(x / (2.0 * step));
    float d = min(min(a.distance(), b.distance()), 0.5 * (u + a.distance() + abs(wrapped - step)));
    return (a.distance() <= b.distance() ? a : b).withDistance(d);
}

// Inside one of the two but not both. Painted as the nearer.
[Differentiable]
public R exclusiveUnion<R : ISdfValue>(R a, R b) {
    float d = max(min(a.distance(), b.distance()), -max(a.distance(), b.distance()));
    return (abs(a.distance()) <= abs(b.distance()) ? a : b).withDistance(d);
}

// Partway from a (t = 0) to b (t = 1): the distances mixed, painted as a until halfway and as b after.
[Differentiable]
public R morph<R : ISdfValue>(R a, R b, float t) {
    float d = lerp(a.distance(), b.distance(), t);
    return (t < 0.5 ? a : b).withDistance(d);
}
