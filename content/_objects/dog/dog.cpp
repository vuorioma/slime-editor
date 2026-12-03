#include "objects/Objects.h"

namespace Objects {

Object Dog(Scene& scene) {
    MaterialNames materials = {
        {"fur", scene.AddMaterial(Plain("Dog fur", {0.6f, 0.4f, 0.22f}, 0.8f))},
        {"ear", scene.AddMaterial(Plain("Dog ear", {0.3f, 0.18f, 0.1f}, 0.8f))},
        {"nose", scene.AddMaterial(Plain("Eye black", {0.02f, 0.02f, 0.02f}, 0.1f))},
        {"collar", scene.AddMaterial(Plain("Collar red", {0.75f, 0.08f, 0.08f}, 0.5f))},
    };
    return Object("Dog", LoadShape("dog"), materials);
}

}  // namespace Objects
