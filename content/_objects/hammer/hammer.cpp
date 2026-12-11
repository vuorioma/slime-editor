#include "objects/Objects.h"

namespace Objects {

Object Hammer(Scene& scene) {
    MaterialNames materials = {
        {"wood", scene.AddMaterial(Pbr("Tool handle", {.colorTexture = "dining_table/TableWood_Albedo", .roughness = 0.55f, .scale = 0.3f}))},
        {"steel", scene.AddMaterial(Plain("Tool steel", {0.62f, 0.63f, 0.65f}, 0.3f, 1.0f))},
    };
    return Object("Hammer", LoadShape("hammer"), materials);
}

}  // namespace Objects
