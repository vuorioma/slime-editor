#include "objects/Objects.h"

namespace Objects {

Object Refrigerator(Scene& scene) {
    MaterialNames materials = {
        {"dark", scene.AddMaterial(Plain("Black", {0.03f, 0.03f, 0.035f}, 0.4f))},
        {"white", scene.AddMaterial(Plain("Appliance white", {0.9f, 0.9f, 0.9f}, 0.3f))},
        {"steel", scene.AddMaterial(Plain("Brushed steel", {0.7f, 0.71f, 0.72f}, 0.3f, 1.0f))},
    };
    return Object("Refrigerator", LoadShape("refrigerator"), materials);
}

}  // namespace Objects
