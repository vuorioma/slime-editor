#include "objects/Objects.h"

namespace Objects {

Object Beehive(Scene& scene) {
    MaterialNames materials = {
        {"wood", scene.AddMaterial(Textured("Crate wood", "beehive/CrateWood", 1.0f, 0.75f))},
        {"painted", scene.AddMaterial(Plain("Hive white", {0.9f, 0.9f, 0.86f}, 0.6f))},
        {"dark", scene.AddMaterial(Plain("Dark", {0.04f, 0.04f, 0.04f}, 0.6f))},
        {"roof", scene.AddMaterial(Plain("Roof metal", {0.6f, 0.6f, 0.62f}, 0.4f, 1.0f))},
    };
    return Object("Beehive", LoadShape("beehive"), materials);
}

}  // namespace Objects
