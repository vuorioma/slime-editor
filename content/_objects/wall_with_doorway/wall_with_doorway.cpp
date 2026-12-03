#include "objects/Objects.h"

namespace Objects {

Object WallWithDoorway(Scene& scene, float length, float height, float thickness, float doorWidth, float doorHeight, bool arched) {
    uint32_t brick = scene.AddMaterial(Textured("Brick", "wall_with_doorway/Brick", 1.4f, 0.9f));
    ShapeParams params = {{"length", length}, {"height", height}, {"thickness", thickness}, {"door_width", doorWidth}, {"door_height", doorHeight}};
    Object wall("WallWithDoorway", LoadShape("wall_with_doorway"), params, MaterialNames{{"brick", brick}});
    wall.constants = {{"arched", arched ? 1 : 0}};
    return wall;
}

}  // namespace Objects
