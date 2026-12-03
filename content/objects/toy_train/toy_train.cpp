#include "objects/Objects.h"

namespace Objects {

Object ToyTrain(Scene& scene) {
    MaterialNames materials = {
        {"green", scene.AddMaterial(Plain("Toy green", {0.15f, 0.6f, 0.2f}, 0.35f))},
        {"yellow", scene.AddMaterial(Plain("Toy yellow", {0.95f, 0.8f, 0.1f}, 0.35f))},
        {"red", scene.AddMaterial(Plain("Toy red", {0.8f, 0.08f, 0.06f}, 0.35f))},
        {"blue", scene.AddMaterial(Plain("Toy blue", {0.1f, 0.3f, 0.8f}, 0.35f))},
        {"log", scene.AddMaterial(Plain("Log", {0.45f, 0.28f, 0.15f}, 0.8f))},
        {"white", scene.AddMaterial(Plain("Toy white", {0.93f, 0.93f, 0.9f}, 0.4f))},
    };
    return Object("ToyTrain", LoadShape("toy_train"), materials);
}

}  // namespace Objects
