#include "objects/Objects.h"

namespace Objects {

Object SpinningTop(Scene& scene) {
    MaterialNames materials = {
        {"red", scene.AddMaterial(Plain("Toy red", {0.8f, 0.08f, 0.06f}, 0.35f))},
        {"blue", scene.AddMaterial(Plain("Toy blue", {0.1f, 0.3f, 0.8f}, 0.35f))},
        {"wood", scene.AddMaterial(Pbr("Toy wood", {.colorTexture = "dining_table/TableWood_Albedo", .roughness = 0.5f, .scale = 0.5f}))},
        {"steel", scene.AddMaterial(Plain("Steel", {0.7f, 0.71f, 0.72f}, 0.25f, 1.0f))},
    };
    return Object("SpinningTop", LoadShape("spinning_top"), materials);
}

}  // namespace Objects
