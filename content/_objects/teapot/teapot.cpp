#include "objects/Objects.h"

namespace Objects {

Object Teapot(Scene& scene) {
    MaterialNames materials = {
        {"glaze", scene.AddMaterial(Plain("Blue glaze", {0.12f, 0.25f, 0.6f}, 0.15f))},
        {"porcelain", scene.AddMaterial(Plain("Porcelain", {0.94f, 0.94f, 0.92f}, 0.15f))},
    };
    return Object("Teapot", LoadShape("teapot"), materials);
}

}  // namespace Objects
