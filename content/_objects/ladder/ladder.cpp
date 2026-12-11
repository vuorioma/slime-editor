#include "objects/Objects.h"

namespace Objects {

Object Ladder(Scene& scene) {
    MaterialNames materials = {
        {"wood", scene.AddMaterial(Pbr("Ladder wood", {.colorTexture = "dining_table/TableWood_Albedo", .roughness = 0.6f, .scale = 1.0f}))},
    };
    return Object("Ladder", LoadShape("ladder"), materials);
}

}  // namespace Objects
