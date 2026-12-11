#include "objects/Objects.h"

namespace Objects {

Object Pitchfork(Scene& scene) {
    MaterialNames materials = {
        {"wood", scene.AddMaterial(Pbr("Ash handle", {.colorTexture = "dining_table/TableWood_Albedo", .roughness = 0.5f, .scale = 1.0f}))},
        {"steel", scene.AddMaterial(Plain("Tool steel", {0.45f, 0.46f, 0.48f}, 0.35f, 1.0f))},
    };
    return Object("Pitchfork", LoadShape("pitchfork"), materials);
}

}  // namespace Objects
