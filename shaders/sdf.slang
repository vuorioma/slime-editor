// The shape library: what a shape file imports (import sdf;). See IShape in sdf/core.slang for what a shape file
// declares, sdf/primitives.slang and sdf/profiles.slang for the leaves (sdfBox<R> and so on), sdf/modifiers.slang
// for what changes a part (rotatedY, mirrored, repeated, bonePoint, reaches and so on), and ISdfValue in
// sdf/core.slang for what combines two (R.opUnion, R.opSmoothUnion and so on).

__exported import sdf.core;
__exported import sdf.primitives;
__exported import sdf.profiles;
__exported import sdf.modifiers;
__exported import sdf.operations;
