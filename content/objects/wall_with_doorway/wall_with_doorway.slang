// A wall along Z with a doorway through its middle (arched: topped by a half cylinder). Origin on the floor at the
// center of the wall. Slot 0.
import sdf;

public struct WallWithDoorway : IShape {
    public struct Params {
        public float length;
        public float height;
        public float thickness;
        public float doorWidth;
        public float doorHeight;
        public uint arched;  // 1: the doorway is topped by a half cylinder
    }

    public static Aabb bounds(Params prm) {
        return Aabb(float3(-prm.thickness * 0.5, 0, -prm.length * 0.5), float3(prm.thickness * 0.5, prm.height, prm.length * 0.5));
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        R wall = sdfBox<R>(p - float3(0, prm.height * 0.5, 0), float3(prm.thickness, prm.height, prm.length) * 0.5, 0, 0);
        // The cutter is a little thicker than the wall so it cuts cleanly through both faces.
        float depth = prm.thickness + 0.1;
        R opening;
        if (prm.arched != 0) {
            float straight = prm.doorHeight - prm.doorWidth * 0.5;
            opening = sdfBox<R>(p - float3(0, straight * 0.5 - 0.01, 0), float3(depth, straight, prm.doorWidth) * 0.5, 0, 0);
            Frame top = rotatedZ(p - float3(0, straight, 0), 90);
            opening = R.opUnion(opening, top.apply(sdfCylinder<R>(top.p, prm.doorWidth * 0.5, depth * 0.5, 0, 0)));
        } else {
            opening = sdfBox<R>(p - float3(0, prm.doorHeight * 0.5 - 0.01, 0), float3(depth, prm.doorHeight, prm.doorWidth) * 0.5, 0, 0);
        }
        return R.opSubtract(wall, opening);
    }
}
