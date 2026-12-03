#include "objects/Objects.h"

namespace Objects {

Object RetroRadio(Scene& scene) {
    MaterialNames materials = {
        {"wood", scene.AddMaterial(Textured("Walnut", "chair/DarkWood", 1.0f, 0.5f))},
        {"cloth", scene.AddMaterial(Plain("Grille cloth", {0.75f, 0.65f, 0.45f}, 0.9f))},
        {"fret", scene.AddMaterial(Plain("Fret brass", {0.75f, 0.6f, 0.3f}, 0.35f, 1.0f))},
        {"dial", scene.AddMaterial(Glowing("Dial glow", {2.4f, 1.6f, 0.6f}))},
        {"knob", scene.AddMaterial(Plain("Bakelite", {0.15f, 0.08f, 0.04f}, 0.25f))},
    };
    return Object("RetroRadio", LoadShape("retro_radio"), materials);
}

}  // namespace Objects
