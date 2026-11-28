#include "objects/Objects.h"

namespace Objects {

Object WallWithDoorway(Scene& scene, float length, float height, float thickness, float doorWidth, float doorHeight, bool arched) {
    uint32_t brick = scene.AddMaterial(Textured("Brick", "wall_with_doorway/Brick", 1.4f, 0.9f));
    ShapeParams params = {{"length", length},       {"height", height},         {"thickness", thickness},
                          {"doorWidth", doorWidth}, {"doorHeight", doorHeight}, {"arched", arched ? 1 : 0}};
    return Object("WallWithDoorway", {LoadShape("wall_with_doorway"), params}, {brick});
}

}  // namespace Objects
