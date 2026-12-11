#include "objects/Objects.h"

namespace Objects {

Object Mailbox(Scene& scene) {
    MaterialNames materials = {
        {"wood", scene.AddMaterial(Pbr("Weathered wood", {.colorTexture = "crate/CrateWood_Albedo", .roughness = 0.75f, .scale = 1.0f}))},
        {"steel", scene.AddMaterial(Plain("Mailbox steel", {0.55f, 0.56f, 0.58f}, 0.35f, 1.0f))},
        {"flag", scene.AddMaterial(Plain("Flag red", {0.75f, 0.05f, 0.04f}, 0.4f))},
    };
    return Object("Mailbox", LoadShape("mailbox"), materials);
}

}  // namespace Objects
