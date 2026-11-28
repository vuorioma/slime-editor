#include "core/Primitives.h"

namespace Primitives {

ShapeComponent Box(float3 size, float rounding) { return {Shape::Builtin("BoxShape"), {{"size", size}, {"rounding", rounding}}}; }
ShapeComponent Sphere(float radius) { return {Shape::Builtin("SphereShape"), {{"radius", radius}}}; }
ShapeComponent Capsule(float radius, float height) { return {Shape::Builtin("CapsuleShape"), {{"radius", radius}, {"height", height}}}; }
ShapeComponent Cylinder(float radius, float height, float rounding) {
    return {Shape::Builtin("CylinderShape"), {{"radius", radius}, {"height", height}, {"rounding", rounding}}};
}
ShapeComponent Torus(float majorRadius, float minorRadius) {
    return {Shape::Builtin("TorusShape"), {{"majorRadius", majorRadius}, {"minorRadius", minorRadius}}};
}
ShapeComponent Cone(float height, float bottomRadius, float topRadius) {
    return {Shape::Builtin("ConeShape"), {{"height", height}, {"bottomRadius", bottomRadius}, {"topRadius", topRadius}}};
}
ShapeComponent Ellipsoid(float3 radii) { return {Shape::Builtin("EllipsoidShape"), {{"radii", radii}}}; }

}  // namespace Primitives
