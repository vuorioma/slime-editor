#include "objects/Objects.h"

namespace Objects {

Object Calculator(Scene& scene) {
    MaterialNames materials = {
        {"body", scene.AddMaterial(Plain("Calculator grey", {0.3f, 0.3f, 0.32f}, 0.5f))},
        {"display", scene.AddMaterial(Plain("LCD", {0.55f, 0.65f, 0.5f}, 0.2f))},
        {"solar", scene.AddMaterial(Plain("Solar cell", {0.1f, 0.08f, 0.12f}, 0.15f))},
        {"key", scene.AddMaterial(Plain("Key dark", {0.12f, 0.12f, 0.13f}, 0.45f))},
        {"orange", scene.AddMaterial(Plain("Key orange", {0.9f, 0.45f, 0.1f}, 0.4f))},
    };
    return Object("Calculator", LoadShape("calculator"), materials);
}

}  // namespace Objects
