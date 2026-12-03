#include "objects/Objects.h"

namespace Objects {

Object EggCarton(Scene& scene) {
    MaterialNames materials = {
        {"card", scene.AddMaterial(Plain("Cardboard grey", {0.65f, 0.62f, 0.55f}, 0.95f))},
        {"egg", scene.AddMaterial(Plain("Brown egg", {0.75f, 0.5f, 0.32f}, 0.5f))},
    };
    return Object("EggCarton", LoadShape("egg_carton"), materials);
}

}  // namespace Objects
