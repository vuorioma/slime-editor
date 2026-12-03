#include "objects/Objects.h"

namespace Objects {

Object BellPepper(Scene& scene) {
    MaterialNames materials = {
        {"skin", scene.AddMaterial(Plain("Pepper red", {0.75f, 0.06f, 0.04f}, 0.12f))},
        {"stem", scene.AddMaterial(Plain("Pepper stem", {0.2f, 0.4f, 0.12f}, 0.5f))},
    };
    return Object("BellPepper", LoadShape("bell_pepper"), materials);
}

}  // namespace Objects
