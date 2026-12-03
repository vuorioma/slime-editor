#include "objects/Objects.h"

namespace Objects {

Object ChocolateBox(Scene& scene) {
    MaterialNames materials = {
        {"red", scene.AddMaterial(Plain("Box red", {0.6f, 0.04f, 0.06f}, 0.35f))},
        {"chocolate", scene.AddMaterial(Plain("Chocolate", {0.22f, 0.11f, 0.05f}, 0.35f))},
        {"gold", scene.AddMaterial(Plain("Gold", {1.0f, 0.77f, 0.34f}, 0.22f, 1.0f))},
    };
    return Object("ChocolateBox", LoadShape("chocolate_box"), materials);
}

}  // namespace Objects
