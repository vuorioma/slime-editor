#include "objects/Objects.h"

namespace Objects {

Object DeckChair(Scene& scene) {
    MaterialNames materials = {
        {"wood", scene.AddMaterial(Pbr("Wood", {.colorTexture = "dining_table/TableWood_Albedo", .roughness = 0.55f, .scale = 0.5f}))},
        {"white", scene.AddMaterial(Plain("Beach white", {0.94f, 0.94f, 0.92f}, 0.4f))},
        {"canvas", scene.AddMaterial(Plain("Canvas blue", {0.1f, 0.3f, 0.65f}, 0.85f))},
    };
    return Object("DeckChair", LoadShape("deck_chair"), materials);
}

}  // namespace Objects
