#include "objects/Objects.h"

namespace Objects {

Object WatermelonSlice(Scene& scene) {
    MaterialNames materials = {
        {"rind", scene.AddMaterial(Plain("Rind green", {0.12f, 0.35f, 0.1f}, 0.4f))},
        {"pith", scene.AddMaterial(Plain("Pith", {0.85f, 0.9f, 0.7f}, 0.6f))},
        {"flesh", scene.AddMaterial(Plain("Melon red", {0.85f, 0.15f, 0.2f}, 0.4f))},
        {"seed", scene.AddMaterial(Plain("Seed", {0.03f, 0.03f, 0.03f}, 0.3f))},
    };
    return Object("WatermelonSlice", LoadShape("watermelon_slice"), materials);
}

}  // namespace Objects
