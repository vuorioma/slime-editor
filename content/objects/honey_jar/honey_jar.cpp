#include "objects/Objects.h"

namespace Objects {

Object HoneyJar(Scene& scene) {
    MaterialNames materials = {
        {"glass", scene.AddMaterial(Glass("Glass", {0.95f, 0.97f, 0.97f}, 0.3f))},
        {"honey", scene.AddMaterial(Plain("Honey", {0.85f, 0.5f, 0.06f}, 0.05f))},
        {"cloth", scene.AddMaterial(Plain("Gingham", {0.8f, 0.2f, 0.2f}, 0.9f))},
        {"string", scene.AddMaterial(Plain("String", {0.85f, 0.8f, 0.65f}, 0.9f))},
        {"wood", scene.AddMaterial(Textured("Dipper wood", "dining_table/TableWood", 0.2f, 0.5f))},
    };
    return Object("HoneyJar", LoadShape("honey_jar"), materials);
}

}  // namespace Objects
