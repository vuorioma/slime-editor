#include "objects/Objects.h"

namespace Objects {

Object Balcony(Scene& scene) {
    MaterialNames materials = {
        {"wall", scene.AddMaterial(Plain("Plaster", {0.85f, 0.8f, 0.72f}, 0.85f))},
        {"stone", scene.AddMaterial(Textured("Stone", "fluted_column/Concrete", 1.0f, 0.85f))},
    };
    return Object("Balcony", LoadShape("balcony"), materials);
}

}  // namespace Objects
