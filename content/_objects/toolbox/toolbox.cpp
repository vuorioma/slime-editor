#include "objects/Objects.h"

namespace Objects {

Object Toolbox(Scene& scene) {
    MaterialNames materials = {
        {"dark", scene.AddMaterial(Plain("Black plastic", {0.03f, 0.03f, 0.03f}, 0.5f))},
        {"red", scene.AddMaterial(Plain("Red paint", {0.7f, 0.05f, 0.04f}, 0.3f, 0.3f))},
        {"steel", scene.AddMaterial(Plain("Tool steel", {0.62f, 0.63f, 0.65f}, 0.3f, 1.0f))},
    };
    return Object("Toolbox", LoadShape("toolbox"), materials);
}

}  // namespace Objects
