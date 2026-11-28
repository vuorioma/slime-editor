#include "shapes/Shapes.h"

namespace Shapes {

ShapeComponent Load(const std::string& name, ShapeParams params) {
    return {Shape::Load(ShapeLibraryFolder() + "/" + name + ".slang"), std::move(params)};
}

ShapeComponent Box(float3 size, float rounding) { return Load("box", {{"size", size}, {"rounding", rounding}}); }
ShapeComponent Sphere(float radius) { return Load("sphere", {{"radius", radius}}); }
ShapeComponent Capsule(float radius, float height) { return Load("capsule", {{"radius", radius}, {"height", height}}); }
ShapeComponent Cylinder(float radius, float height, float rounding) {
    return Load("cylinder", {{"radius", radius}, {"height", height}, {"rounding", rounding}});
}
ShapeComponent Torus(float majorRadius, float minorRadius) { return Load("torus", {{"majorRadius", majorRadius}, {"minorRadius", minorRadius}}); }
ShapeComponent Cone(float height, float bottomRadius, float topRadius) {
    return Load("cone", {{"height", height}, {"bottomRadius", bottomRadius}, {"topRadius", topRadius}});
}
ShapeComponent Ellipsoid(float3 radii) { return Load("ellipsoid", {{"radii", radii}}); }

ShapeComponent Blob(float radius, float blend) { return Load("blob", {{"radius", radius}, {"blend", blend}}); }
ShapeComponent Table() { return Load("table"); }
ShapeComponent DiningTable() { return Load("dining_table"); }
ShapeComponent Chair() { return Load("chair"); }
ShapeComponent Bookshelf(uint32_t seed) { return Load("bookshelf", {{"seed", seed}}); }
ShapeComponent FlutedColumn(float radius, float height, uint32_t flutes) {
    return Load("fluted_column", {{"radius", radius}, {"height", height}, {"flutes", flutes}});
}
ShapeComponent WallWithDoorway(float length, float height, float thickness, float doorWidth, float doorHeight, bool arched) {
    return Load("wall_with_doorway", {{"length", length}, {"height", height}, {"thickness", thickness}, {"doorWidth", doorWidth},
                                      {"doorHeight", doorHeight}, {"arched", arched ? 1 : 0}});
}
ShapeComponent Crate(float size) { return Load("crate", {{"size", size}}); }
ShapeComponent Barrel() { return Load("barrel"); }
ShapeComponent HangingLamp(float cordLength) { return Load("hanging_lamp", {{"cordLength", cordLength}}); }
ShapeComponent LampPost() { return Load("lamp_post"); }
ShapeComponent WallLight() { return Load("wall_light"); }
ShapeComponent Urn() { return Load("urn"); }

}  // namespace Shapes
