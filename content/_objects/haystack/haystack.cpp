#include "objects/Objects.h"

namespace Objects {

Object Haystack(Scene& scene) {
    MaterialNames materials = {
        {"straw", scene.AddMaterial(Plain("Straw", {0.78f, 0.65f, 0.3f}, 0.9f))},
        {"wood", scene.AddMaterial(Pbr("Handle wood", {.colorTexture = "dining_table/TableWood_Albedo", .roughness = 0.5f, .scale = 0.3f}))},
        {"steel", scene.AddMaterial(Plain("Steel", {0.62f, 0.63f, 0.65f}, 0.3f, 1.0f))},
    };
    return Object("Haystack", LoadShape("haystack"), materials);
}

}  // namespace Objects
