#include "objects/Objects.h"

namespace Objects {

Object ClothesRack(Scene& scene) {
    MaterialNames materials = {
        {"chrome", scene.AddMaterial(Plain("Wire", {0.75f, 0.76f, 0.78f}, 0.25f, 1.0f))},
        {"rubber", scene.AddMaterial(Plain("Black", {0.03f, 0.03f, 0.03f}, 0.45f))},
        {"white", scene.AddMaterial(Plain("Shirt white", {0.92f, 0.92f, 0.9f}, 0.85f))},
        {"wire", scene.AddMaterial(Plain("Wire", {0.75f, 0.76f, 0.78f}, 0.25f, 1.0f))},
        {"blue", scene.AddMaterial(Plain("Shirt blue", {0.2f, 0.35f, 0.65f}, 0.85f))},
        {"red", scene.AddMaterial(Plain("Shirt red", {0.65f, 0.1f, 0.1f}, 0.85f))},
        {"green", scene.AddMaterial(Plain("Shirt green", {0.2f, 0.5f, 0.3f}, 0.85f))},
        {"yellow", scene.AddMaterial(Plain("Shirt yellow", {0.9f, 0.75f, 0.2f}, 0.85f))},
    };
    return Object("ClothesRack", LoadShape("clothes_rack"), materials);
}

}  // namespace Objects
