#include "core/Primitives.h"

namespace Primitives {

ShapeWithParams Box(float3 size, float rounding) { return {Shape::Builtin("Box"), {{"size", size}, {"rounding", rounding}}}; }
ShapeWithParams Sphere(float radius) { return {Shape::Builtin("Sphere"), {{"radius", radius}}}; }
ShapeWithParams Capsule(float radius, float height) { return {Shape::Builtin("Capsule"), {{"radius", radius}, {"height", height}}}; }
ShapeWithParams Cylinder(float radius, float height, float rounding) {
    return {Shape::Builtin("Cylinder"), {{"radius", radius}, {"height", height}, {"rounding", rounding}}};
}
ShapeWithParams Torus(float majorRadius, float minorRadius) {
    return {Shape::Builtin("Torus"), {{"majorRadius", majorRadius}, {"minorRadius", minorRadius}}};
}
ShapeWithParams Cone(float height, float bottomRadius, float topRadius) {
    return {Shape::Builtin("Cone"), {{"height", height}, {"bottomRadius", bottomRadius}, {"topRadius", topRadius}}};
}
ShapeWithParams Ellipsoid(float3 radii) { return {Shape::Builtin("Ellipsoid"), {{"radii", radii}}}; }
ShapeWithParams CappedTorus(float majorRadius, float minorRadius, float aperture) {
    return {Shape::Builtin("CappedTorus"), {{"majorRadius", majorRadius}, {"minorRadius", minorRadius}, {"aperture", aperture}}};
}
ShapeWithParams BoxFrame(float3 size, float edge) { return {Shape::Builtin("BoxFrame"), {{"size", size}, {"edge", edge}}}; }
ShapeWithParams HexPrism(float radius, float height) { return {Shape::Builtin("HexPrism"), {{"radius", radius}, {"height", height}}}; }
ShapeWithParams RoundCone(float bottomRadius, float topRadius, float height) {
    return {Shape::Builtin("RoundCone"), {{"bottomRadius", bottomRadius}, {"topRadius", topRadius}, {"height", height}}};
}
ShapeWithParams Octahedron(float radius) { return {Shape::Builtin("Octahedron"), {{"radius", radius}}}; }
ShapeWithParams Pyramid(float base, float height) { return {Shape::Builtin("Pyramid"), {{"base", base}, {"height", height}}}; }

}  // namespace Primitives
