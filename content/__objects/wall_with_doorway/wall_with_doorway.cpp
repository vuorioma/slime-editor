#include "objects/Objects.h"

namespace Objects {

Object WallWithDoorway(Scene& scene, float length, float height, float thickness, float doorWidth, float doorHeight, bool arched) {
    uint32_t brick = scene.AddMaterial(Pbr("Brick", {.colorTexture = "wall_with_doorway/Brick_Albedo", .roughness = 0.9f, .scale = 1.4f}));
    ShapeParams params = {{"length", length}, {"height", height}, {"thickness", thickness}, {"door_width", doorWidth}, {"door_height", doorHeight},
                          {"arched", arched ? 1 : 0}};
    return Object("WallWithDoorway", LoadShape("wall_with_doorway"), params, MaterialNames{{"brick", brick}});
}

}  // namespace Objects
