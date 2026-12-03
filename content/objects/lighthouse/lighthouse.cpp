#include "objects/Objects.h"

namespace Objects {

Object Lighthouse(Scene& scene) {
    MaterialNames materials = {
        {"rock", scene.AddMaterial(Textured("Rock", "fluted_column/Concrete", 2.0f, 0.85f, 0.6f))},
        {"white", scene.AddMaterial(Plain("Beach white", {0.94f, 0.94f, 0.92f}, 0.4f))},
        {"red", scene.AddMaterial(Plain("Beach red", {0.8f, 0.08f, 0.06f}, 0.4f))},
        {"dark", scene.AddMaterial(Plain("Lantern black", {0.05f, 0.05f, 0.05f}, 0.4f, 0.6f))},
        {"glass", scene.AddMaterial(Glass("Lantern glass", {0.95f, 0.97f, 0.95f}, 0.5f))},
        {"lamp", scene.AddMaterial(Glowing("Lighthouse lamp", {12.0f, 10.0f, 6.0f}))},
    };
    return Object("Lighthouse", LoadShape("lighthouse"), materials);
}

}  // namespace Objects
