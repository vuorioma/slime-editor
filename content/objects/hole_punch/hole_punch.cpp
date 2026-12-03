#include "objects/Objects.h"

namespace Objects {

Object HolePunch(Scene& scene) {
    MaterialNames materials = {
        {"steel", scene.AddMaterial(Plain("Punch grey", {0.55f, 0.56f, 0.58f}, 0.35f, 0.8f))},
        {"lever", scene.AddMaterial(Plain("Chrome", {0.8f, 0.8f, 0.82f}, 0.15f, 1.0f))},
        {"grip", scene.AddMaterial(Plain("Black plastic", {0.04f, 0.04f, 0.045f}, 0.35f))},
        {"guide", scene.AddMaterial(Plain("Guide red", {0.75f, 0.1f, 0.08f}, 0.4f))},
    };
    return Object("HolePunch", LoadShape("hole_punch"), materials);
}

}  // namespace Objects
