#pragma once

// The primitives as shapes for an Object, built into the shader core (slang/sdf/primitives.slang), so a box or a
// sphere needs no file of its own. Each is centered on its origin and painted with slot 0. Sizes are full sizes.

#include "core/Scene.h"

namespace Primitives {

ShapeWithParams Box(float3 size, float rounding = 0);
inline ShapeWithParams Box(float x, float y, float z, float rounding = 0) { return Box(float3{x, y, z}, rounding); }
ShapeWithParams Sphere(float radius);
ShapeWithParams Capsule(float radius, float height);  // along Y; height is the total height, caps included
ShapeWithParams Cylinder(float radius, float height, float rounding = 0);  // along Y
ShapeWithParams Torus(float majorRadius, float minorRadius);  // in the XZ plane
ShapeWithParams Cone(float height, float bottomRadius, float topRadius = 0);  // along Y
ShapeWithParams Ellipsoid(float3 radii);
ShapeWithParams CappedTorus(float majorRadius, float minorRadius, float aperture);  // in the XZ plane, open to aperture degrees around +Z
ShapeWithParams BoxFrame(float3 size, float edge);  // bars edge thick along a box's edges
ShapeWithParams HexPrism(float radius, float height);  // along Y; radius to the middle of a side, corners on X
ShapeWithParams RoundCone(float bottomRadius, float topRadius, float height);  // along Y; height between the spheres' centers
ShapeWithParams Octahedron(float radius);  // radius to each corner, the corners on the axes
ShapeWithParams Pyramid(float base, float height);  // along Y, on a square base base wide

}  // namespace Primitives
