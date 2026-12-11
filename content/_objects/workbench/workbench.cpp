#include "objects/Objects.h"

namespace Objects {

Object Workbench(Scene& scene) {
    MaterialNames materials = {
        {"wood", scene.AddMaterial(Pbr("Bench wood", {.colorTexture = "dining_table/TableWood_Albedo", .roughness = 0.6f, .scale = 1.0f}))},
        {"board", scene.AddMaterial(Plain("Pegboard", {0.6f, 0.48f, 0.32f}, 0.85f))},
        {"steel", scene.AddMaterial(Plain("Steel", {0.62f, 0.63f, 0.65f}, 0.3f, 1.0f))},
        {"red", scene.AddMaterial(Plain("Red", {0.7f, 0.06f, 0.05f}, 0.4f))},
    };
    return Object("Workbench", LoadShape("workbench"), materials);
}

}  // namespace Objects
