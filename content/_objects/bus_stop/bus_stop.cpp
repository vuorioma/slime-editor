#include "objects/Objects.h"

namespace Objects {

Object BusStop(Scene& scene) {
    MaterialNames materials = {
        {"steel", scene.AddMaterial(Plain("Galvanized steel", {0.6f, 0.62f, 0.63f}, 0.4f, 1.0f))},
        {"glass", scene.AddMaterial(Pbr("Shelter glass", {.color = {0.85f, 0.95f, 0.95f}, .roughness = 0.02f, .alpha = 0.0f}))},
        {"wood", scene.AddMaterial(Pbr("Bench wood", {.colorTexture = "dining_table/TableWood_Albedo", .roughness = 0.55f, .scale = 1.0f}))},
        {"sign", scene.AddMaterial(Plain("Bus sign blue", {0.05f, 0.25f, 0.65f}, 0.35f))},
    };
    return Object("BusStop", LoadShape("bus_stop"), materials);
}

}  // namespace Objects
