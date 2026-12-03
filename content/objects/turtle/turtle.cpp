#include "objects/Objects.h"

namespace Objects {

Object Turtle(Scene& scene) {
    MaterialNames materials = {
        {"scute", scene.AddMaterial(Plain("Scute line", {0.2f, 0.14f, 0.06f}, 0.5f))},
        {"shell", scene.AddMaterial(Plain("Tortoise shell", {0.5f, 0.38f, 0.15f}, 0.45f))},
        {"rim", scene.AddMaterial(Plain("Shell rim", {0.35f, 0.26f, 0.12f}, 0.5f))},
        {"skin", scene.AddMaterial(Plain("Tortoise skin", {0.45f, 0.45f, 0.32f}, 0.75f))},
        {"eye", scene.AddMaterial(Plain("Eye black", {0.02f, 0.02f, 0.02f}, 0.1f))},
    };
    return Object("Turtle", LoadShape("turtle"), materials);
}

}  // namespace Objects
