#include "objects/Objects.h"

namespace Objects {

Object Blender(Scene& scene) {
    MaterialNames materials = {
        {"body", scene.AddMaterial(Plain("Blender red", {0.65f, 0.08f, 0.06f}, 0.3f))},
        {"dark", scene.AddMaterial(Plain("Black", {0.03f, 0.03f, 0.035f}, 0.4f))},
        {"glass", scene.AddMaterial(Glass("Glass", {0.95f, 0.97f, 0.97f}, 0.3f))},
        {"smoothie", scene.AddMaterial(Plain("Smoothie", {0.85f, 0.3f, 0.4f}, 0.4f))},
        {"steel", scene.AddMaterial(Plain("Brushed steel", {0.7f, 0.71f, 0.72f}, 0.3f, 1.0f))},
    };
    return Object("Blender", LoadShape("blender"), materials);
}

}  // namespace Objects
