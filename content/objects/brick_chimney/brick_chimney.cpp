#include "objects/Objects.h"

namespace Objects {

Object BrickChimney(Scene& scene) {
    MaterialNames materials = {
        {"brick", scene.AddMaterial(Textured("Brick", "wall_with_doorway/Brick", 1.0f, 0.85f))},
        {"stone", scene.AddMaterial(Textured("Stone", "fluted_column/Concrete", 1.0f, 0.85f))},
        {"clay", scene.AddMaterial(Plain("Terracotta", {0.65f, 0.32f, 0.18f}, 0.8f))},
    };
    return Object("BrickChimney", LoadShape("brick_chimney"), materials);
}

}  // namespace Objects
