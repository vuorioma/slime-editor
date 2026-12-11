#include "objects/Objects.h"

namespace Objects {

Object Tambourine(Scene& scene) {
    MaterialNames materials = {
        {"wood", scene.AddMaterial(Pbr("Hoop wood", {.colorTexture = "dining_table/TableWood_Albedo", .roughness = 0.5f, .scale = 0.3f}))},
        {"skin", scene.AddMaterial(Plain("Drum skin", {0.92f, 0.88f, 0.78f}, 0.7f))},
        {"brass", scene.AddMaterial(Plain("Brass", {0.88f, 0.68f, 0.3f}, 0.2f, 1.0f))},
    };
    return Object("Tambourine", LoadShape("tambourine"), materials);
}

}  // namespace Objects
