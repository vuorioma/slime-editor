#include "objects/Objects.h"

namespace Objects {

Object CorkBoard(Scene& scene) {
    MaterialNames materials = {
        {"wall", scene.AddMaterial(Plain("Plaster", {0.85f, 0.8f, 0.72f}, 0.85f))},
        {"frame", scene.AddMaterial(Pbr("Oak frame", {.colorTexture = "dining_table/TableWood_Albedo", .roughness = 0.5f, .scale = 1.0f}))},
        {"cork", scene.AddMaterial(Plain("Cork", {0.65f, 0.45f, 0.28f}, 0.95f))},
        {"paper", scene.AddMaterial(Plain("Paper", {0.93f, 0.93f, 0.9f}, 0.85f))},
        {"yellow", scene.AddMaterial(Plain("Sticky note", {0.98f, 0.9f, 0.35f}, 0.8f))},
        {"photo", scene.AddMaterial(Plain("Photo", {0.3f, 0.45f, 0.6f}, 0.2f))},
        {"pin", scene.AddMaterial(Plain("Pin red", {0.85f, 0.1f, 0.1f}, 0.25f))},
    };
    return Object("CorkBoard", LoadShape("cork_board"), materials);
}

}  // namespace Objects
