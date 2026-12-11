// The scene's shapes, as the march and bounds passes call them: each part of each shape is a callable shader of its
// own (src/ShapeCalls.h), compiled apart from these passes and from every other part, so that an edit to a shape
// compiles only the parts it changed. An Object's entry names its part's slot (GpuObject.callable), which is the
// part's record in the callable shader table.
//
// A part's callable answers every kind of call below, picked by ShapeCall.kind, so that its code goes through Slang,
// DXC and the driver once. It binds the pose, reads the Object's Params from it and runs the part's code
// (ShapeCalls.cpp writes it).

import sdf;

public static const uint kCallDistance = 0;  // d
public static const uint kCallMaterial = 1;  // d, m, uv, motion, displacement
public static const uint kCallBounds = 2;    // the box from p to motion
public static const uint kCallGradient = 3;  // the gradient in motion and the distance in d; analytic normals only
// The values of a procedural material at the surface (slang/sdf/surface.slang): a material's callable answers it, its
// own, with the Params of the slot's block of the Object's values (the pose's paramsOffset).
public static const uint kCallSurface = 4;

public struct ShapeCall {
    public float3 p;
    public uint kind;
    public Pose pose;
    public float d;
    public float3 motion;
    public MaterialSet m;
    public SurfaceUv uv;
    public float displacement;
    public SurfaceInput surface;
    public SurfaceValues values;
};

ShapeCall shapeCall(uint kind, float3 p, Pose pose) {
    ShapeCall call;
    call.p = p;
    call.kind = kind;
    call.pose = pose;
    call.d = kSdfFar;
    call.motion = 0;
    call.m = MaterialSet.empty();
    call.uv = SurfaceUv.none();
    call.displacement = 0;
    call.surface = (SurfaceInput)0;
    call.values = (SurfaceValues)0;
    return call;
}

// The distance of the part in slot at a local point, for the pose.
public float mapDist(uint slot, float3 p, Pose pose) {
    ShapeCall call = shapeCall(kCallDistance, p, pose);
    CallShader(slot, call);
    return call.d;
}

// The distance with the material slots, UV, motion and displacement (SdfSample's).
public float mapMaterial(uint slot, float3 p, Pose pose, out MaterialSet m, out SurfaceUv uv, out float3 motion, out float displacement) {
    ShapeCall call = shapeCall(kCallMaterial, p, pose);
    CallShader(slot, call);
    m = call.m;
    uv = call.uv;
    motion = call.motion;
    displacement = call.displacement;
    return call.d;
}

// The analytic gradient (xyz) and the distance (w).
public float4 mapGradient(uint slot, float3 p, Pose pose) {
    ShapeCall call = shapeCall(kCallGradient, p, pose);
    CallShader(slot, call);
    return float4(call.motion, call.d);
}

public Aabb mapBounds(uint slot, Pose pose) {
    ShapeCall call = shapeCall(kCallBounds, 0, pose);
    CallShader(slot, call);
    return Aabb(call.p, call.motion);
}

// The values of the procedural material whose callable is callable at the hit input, its Params read from the pose's
// paramsOffset.
public SurfaceValues mapSurface(uint callable, SurfaceInput input, Pose pose) {
    ShapeCall call = shapeCall(kCallSurface, input.p, pose);
    call.surface = input;
    CallShader(callable, call);
    return call.values;
}
