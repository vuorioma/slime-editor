#include "objects/Objects.h"

namespace Objects {

Object Bathtub(Scene& scene) {
    MaterialNames materials = {
        {"enamel", scene.AddMaterial(Plain("Porcelain", {0.94f, 0.94f, 0.92f}, 0.15f))},
        {"brass", scene.AddMaterial(Plain("Brass", {0.85f, 0.65f, 0.3f}, 0.25f, 1.0f))},
    };
    return Object("Bathtub", LoadShape("bathtub"), materials);
}

}  // namespace Objects
