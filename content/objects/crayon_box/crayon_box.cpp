#include "objects/Objects.h"

namespace Objects {

Object CrayonBox(Scene& scene) {
    MaterialNames materials = {
        {"carton", scene.AddMaterial(Plain("Carton yellow", {0.95f, 0.8f, 0.15f}, 0.7f))},
        {"red", scene.AddMaterial(Plain("Toy red", {0.8f, 0.08f, 0.06f}, 0.35f))},
        {"paper", scene.AddMaterial(Plain("Wrapper", {0.92f, 0.9f, 0.85f}, 0.8f))},
        {"orange", scene.AddMaterial(Plain("Toy orange", {0.95f, 0.45f, 0.05f}, 0.35f))},
        {"yellow", scene.AddMaterial(Plain("Toy yellow", {0.95f, 0.8f, 0.1f}, 0.35f))},
        {"green", scene.AddMaterial(Plain("Toy green", {0.15f, 0.6f, 0.2f}, 0.35f))},
        {"blue", scene.AddMaterial(Plain("Toy blue", {0.1f, 0.3f, 0.8f}, 0.35f))},
        {"violet", scene.AddMaterial(Plain("Toy violet", {0.5f, 0.2f, 0.7f}, 0.35f))},
        {"brown", scene.AddMaterial(Plain("Toy brown", {0.4f, 0.22f, 0.1f}, 0.5f))},
        {"black", scene.AddMaterial(Plain("Toy black", {0.04f, 0.04f, 0.04f}, 0.5f))},
    };
    return Object("CrayonBox", LoadShape("crayon_box"), materials);
}

}  // namespace Objects
