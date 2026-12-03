#include "objects/Objects.h"

namespace Objects {

Object Cat(Scene& scene) {
    MaterialNames materials = {
        {"fur", scene.AddMaterial(Plain("Ginger fur", {0.85f, 0.45f, 0.15f}, 0.8f))},
        {"eye", scene.AddMaterial(Plain("Cat eye", {0.3f, 0.7f, 0.15f}, 0.1f))},
        {"nose", scene.AddMaterial(Plain("Nose pink", {0.85f, 0.5f, 0.55f}, 0.5f))},
    };
    return Object("Cat", LoadShape("cat"), materials);
}

}  // namespace Objects
