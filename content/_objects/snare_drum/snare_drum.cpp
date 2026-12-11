#include "objects/Objects.h"

namespace Objects {

Object SnareDrum(Scene& scene) {
    MaterialNames materials = {
        {"shell", scene.AddMaterial(Plain("Lacquer red", {0.55f, 0.04f, 0.05f}, 0.15f))},
        {"head", scene.AddMaterial(Plain("Drum head", {0.93f, 0.92f, 0.88f}, 0.6f))},
        {"chrome", scene.AddMaterial(Plain("Chrome", {0.85f, 0.85f, 0.87f}, 0.1f, 1.0f))},
        {"wood", scene.AddMaterial(Pbr("Hickory", {.colorTexture = "dining_table/TableWood_Albedo", .roughness = 0.45f, .scale = 0.3f}))},
    };
    return Object("SnareDrum", LoadShape("snare_drum"), materials);
}

}  // namespace Objects
