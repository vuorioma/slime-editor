#include "objects/Objects.h"

namespace Objects {

Object Scroll(Scene& scene) {
    MaterialNames materials = {
        {"parchment", scene.AddMaterial(Plain("Parchment", {0.85f, 0.75f, 0.55f}, 0.8f))},
        {"ink", scene.AddMaterial(Plain("Ink", {0.1f, 0.06f, 0.04f}, 0.6f))},
        {"wood", scene.AddMaterial(Pbr("Wood", {.colorTexture = "dining_table/TableWood_Albedo", .roughness = 0.55f, .scale = 0.5f}))},
        {"wax", scene.AddMaterial(Plain("Wax red", {0.6f, 0.05f, 0.05f}, 0.3f))},
    };
    return Object("Scroll", LoadShape("scroll"), materials);
}

}  // namespace Objects
