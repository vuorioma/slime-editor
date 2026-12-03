#include "objects/Objects.h"

namespace Objects {

Object Frog(Scene& scene) {
    MaterialNames materials = {
        {"belly", scene.AddMaterial(Plain("Frog belly", {0.85f, 0.85f, 0.55f}, 0.4f))},
        {"skin", scene.AddMaterial(Plain("Frog green", {0.2f, 0.55f, 0.12f}, 0.25f))},
        {"eye", scene.AddMaterial(Plain("Eye black", {0.02f, 0.02f, 0.02f}, 0.1f))},
        {"mouth", scene.AddMaterial(Plain("Frog mouth", {0.1f, 0.25f, 0.06f}, 0.5f))},
    };
    return Object("Frog", LoadShape("frog"), materials);
}

}  // namespace Objects
