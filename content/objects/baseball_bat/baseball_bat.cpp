#include "objects/Objects.h"

namespace Objects {

Object BaseballBat(Scene& scene) {
    MaterialNames materials = {
        {"wood", scene.AddMaterial(Textured("Bat ash", "baseball_bat/TableWood", 1.0f, 0.35f))},
        {"tape", scene.AddMaterial(Plain("Black rubber", {0.03f, 0.03f, 0.03f}, 0.6f))},
        {"ball", scene.AddMaterial(Plain("White leather", {0.92f, 0.92f, 0.9f}, 0.45f))},
        {"stitch", scene.AddMaterial(Plain("Red", {0.75f, 0.05f, 0.05f}, 0.4f))},
    };
    return Object("BaseballBat", LoadShape("baseball_bat"), materials);
}

}  // namespace Objects
