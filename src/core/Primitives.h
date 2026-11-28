#pragma once

// The primitives as shapes for an Object, built into the shader core (shaders/sdf/shapes.slang), so a box or a
// sphere needs no file of its own. Each is centered on its origin and painted with slot 0. Sizes are full sizes.

#include "core/Scene.h"

namespace Primitives {

ShapeComponent Box(float3 size, float rounding = 0);
inline ShapeComponent Box(float x, float y, float z, float rounding = 0) { return Box(float3{x, y, z}, rounding); }
ShapeComponent Sphere(float radius);
ShapeComponent Capsule(float radius, float height);  // along Y; height is the total height, caps included
ShapeComponent Cylinder(float radius, float height, float rounding = 0);  // along Y
ShapeComponent Torus(float majorRadius, float minorRadius);  // in the XZ plane
ShapeComponent Cone(float height, float bottomRadius, float topRadius = 0);  // along Y
ShapeComponent Ellipsoid(float3 radii);

}  // namespace Primitives
