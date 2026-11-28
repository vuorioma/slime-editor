// A triangular prism, for gable roofs, as a part for other files: width across its base along X, height to the
// ridge, and length along Z, the ridge's direction. Origin at the center of its bounding box.
import sdf;

[Differentiable]
public R prism<R : ISdfValue>(float3 p, float width, float height, float length, uint slot) {
    // The two sloping sides, as one plane through the ridge mirrored across X.
    float3 normal = normalize(float3(height, width * 0.5, 0));
    Frame side = mirrored(p, true, false, false);
    R sides = side.apply(sdfPlane<R>(side.p, normal, normal.y * height * 0.5, slot));
    return R.opIntersect(sdfBox<R>(p, float3(width, height, length) * 0.5, 0, slot), sides);
}
