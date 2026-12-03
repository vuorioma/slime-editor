#include "objects/Objects.h"

namespace Objects {

Object Starfish(Scene& scene) {
    MaterialNames materials = {
        {"body", scene.AddMaterial(Plain("Starfish", {0.9f, 0.4f, 0.1f}, 0.6f))},
        {"bump", scene.AddMaterial(Plain("Tubercle", {0.95f, 0.8f, 0.6f}, 0.6f))},
    };
    return Object("Starfish", LoadShape("starfish"), materials);
}

}  // namespace Objects
