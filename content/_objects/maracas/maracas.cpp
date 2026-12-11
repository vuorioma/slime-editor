#include "objects/Objects.h"

namespace Objects {

Object Maracas(Scene& scene) {
    MaterialNames materials = {
        {"band", scene.AddMaterial(Plain("Band yellow", {0.95f, 0.8f, 0.15f}, 0.4f))},
        {"red", scene.AddMaterial(Plain("Maraca red", {0.75f, 0.1f, 0.08f}, 0.35f))},
        {"wood", scene.AddMaterial(Pbr("Handle wood", {.colorTexture = "dining_table/TableWood_Albedo", .roughness = 0.5f, .scale = 0.3f}))},
        {"green", scene.AddMaterial(Plain("Maraca green", {0.15f, 0.55f, 0.25f}, 0.35f))},
    };
    return Object("Maracas", LoadShape("maracas"), materials);
}

}  // namespace Objects
