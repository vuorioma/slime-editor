#include "objects/Objects.h"

namespace Objects {

Object Trophy(Scene& scene) {
    MaterialNames materials = {
        {"black", scene.AddMaterial(Plain("Black", {0.03f, 0.03f, 0.03f}, 0.45f))},
        {"gold", scene.AddMaterial(Plain("Gold", {1.0f, 0.77f, 0.34f}, 0.22f, 1.0f))},
    };
    return Object("Trophy", LoadShape("trophy"), materials);
}

}  // namespace Objects
