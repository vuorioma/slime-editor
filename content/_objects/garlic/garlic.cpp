#include "objects/Objects.h"

namespace Objects {

Object Garlic(Scene& scene) {
    MaterialNames materials = {
        {"skin", scene.AddMaterial(Plain("Garlic skin", {0.92f, 0.88f, 0.8f}, 0.6f))},
        {"root", scene.AddMaterial(Plain("Garlic root", {0.75f, 0.7f, 0.6f}, 0.8f))},
    };
    return Object("Garlic", LoadShape("garlic"), materials);
}

}  // namespace Objects
