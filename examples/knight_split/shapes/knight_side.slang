// What the knight's parts share: a part of the left half (x >= 0) shown on either side. side is 1 for the left, -1
// for its mirror image on the right.
import sdf;

[Differentiable]
public float3 onSide(float3 p, no_diff float side) { return float3(p.x * side, p.y, p.z); }

public Aabb onSide(Aabb box, float side) {
    return side > 0.0 ? box : Aabb(float3(-box.hi.x, box.lo.y, box.lo.z), float3(-box.lo.x, box.hi.y, box.hi.z));
}
