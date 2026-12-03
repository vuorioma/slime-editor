#include "objects/Objects.h"

namespace Objects {

Object Stove(Scene& scene) {
    MaterialNames materials = {
        {"enamel", scene.AddMaterial(Plain("Appliance white", {0.9f, 0.9f, 0.9f}, 0.3f))},
        {"dark", scene.AddMaterial(Plain("Black", {0.03f, 0.03f, 0.035f}, 0.4f))},
        {"glass", scene.AddMaterial(Plain("Dark glass", {0.02f, 0.02f, 0.025f}, 0.05f))},
        {"steel", scene.AddMaterial(Plain("Brushed steel", {0.7f, 0.71f, 0.72f}, 0.3f, 1.0f))},
    };
    return Object("Stove", LoadShape("stove"), materials);
}

}  // namespace Objects
