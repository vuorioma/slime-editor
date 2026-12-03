#include "objects/Objects.h"

namespace Objects {

Object Lifebuoy(Scene& scene) {
    MaterialNames materials = {
        {"white", scene.AddMaterial(Plain("Beach white", {0.94f, 0.94f, 0.92f}, 0.4f))},
        {"red", scene.AddMaterial(Plain("Beach red", {0.8f, 0.08f, 0.06f}, 0.4f))},
        {"rope", scene.AddMaterial(Plain("Rope", {0.85f, 0.78f, 0.6f}, 0.9f))},
    };
    return Object("Lifebuoy", LoadShape("lifebuoy"), materials);
}

}  // namespace Objects
