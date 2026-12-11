// The shape library: what a shape file imports (import sdf;). See IShape in sdf/core.slang for what a shape file
// declares, sdf/primitives.slang and sdf/profiles.slang for the leaves (sdfBox<R> and so on), sdf/modifiers.slang
// for what changes a part (rotatedY, mirrored, repeated, bonePoint, reaches and so on), and ISdfValue in
// sdf/core.slang for what combines two: R.opUnion(a, b), R.opSmoothUnion(a, b, k), R.opSubtract(a, b),
// R.opSmoothSubtract(a, b, k), R.opIntersect(a, b) and R.opSmoothIntersect(a, b, k); sdf/operations.slang for the
// rest (chamferUnion, exclusiveUnion, morph and so on); sdf/volume.slang for displacing by a volume.

__exported import sdf.core;
__exported import sdf.primitives;
__exported import sdf.profiles;
__exported import sdf.modifiers;
__exported import sdf.operations;
__exported import sdf.curves;
__exported import sdf.surface;
__exported import sdf.volume;
