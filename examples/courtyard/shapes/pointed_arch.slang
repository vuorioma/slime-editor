// A gothic pointed arch, for cutting doorways and windows, as a part for other files: width wide along X, straight
// sides up to springHeight, then two arcs of radius width meeting in a point width * sqrt(3) / 2 higher, and depth
// thick along Z. Origin at the middle of its bottom edge.
import sdf;

// A cylinder of the given radius along Z, depth long, centered on the origin.
[Differentiable]
R cylinderAlongZ<R : ISdfValue>(float3 p, float radius, float depth, uint slot) {
    Frame f = rotatedX(p, 90);
    return f.apply(sdfCylinder<R>(f.p, radius, depth * 0.5, 0, slot));
}

[Differentiable]
public R pointedArch<R : ISdfValue>(float3 p, float width, float springHeight, float depth, uint slot) {
    float rise = width * 0.8660254;
    // Each arc is centered on the opposite side's springing point. The point reaches down into the straight part:
    // parts that only meet along a face leave a false surface there when cut out.
    float pointBottom = max(0.0, springHeight - rise);
    float pointHeight = springHeight + rise - pointBottom;
    R point = R.opIntersect(cylinderAlongZ<R>(p - float3(width * 0.5, springHeight, 0), width, depth, slot),
                            cylinderAlongZ<R>(p - float3(-width * 0.5, springHeight, 0), width, depth, slot));
    point = R.opIntersect(point, sdfBox<R>(p - float3(0, pointBottom + pointHeight * 0.5, 0), float3(width, pointHeight, depth) * 0.5, 0, slot));
    R straight = sdfBox<R>(p - float3(0, springHeight * 0.5, 0), float3(width, springHeight, depth) * 0.5, 0, slot);
    return R.opUnion(straight, point);
}
