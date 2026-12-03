#include "objects/Objects.h"

namespace Objects {

Object BeachUmbrella(Scene& scene) {
    MaterialNames materials = {
        {"sand", scene.AddMaterial(Plain("Sand", {0.85f, 0.72f, 0.5f}, 0.9f))},
        {"pole", scene.AddMaterial(Plain("Pole", {0.85f, 0.85f, 0.87f}, 0.3f, 1.0f))},
        {"white", scene.AddMaterial(Plain("Beach white", {0.94f, 0.94f, 0.92f}, 0.4f))},
        {"red", scene.AddMaterial(Plain("Beach red", {0.8f, 0.08f, 0.06f}, 0.4f))},
    };
    return Object("BeachUmbrella", LoadShape("beach_umbrella"), materials);
}

}  // namespace Objects
