#include "objects/Objects.h"

namespace Objects {

Object StoneArch(Scene& scene) {
    MaterialNames materials = {
        {"stone", scene.AddMaterial(Textured("Stone", "fluted_column/Concrete", 1.0f, 0.85f))},
    };
    return Object("StoneArch", LoadShape("stone_arch"), materials);
}

}  // namespace Objects
