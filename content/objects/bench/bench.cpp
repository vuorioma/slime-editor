#include "objects/Objects.h"

namespace Objects {

Object Bench(Scene& scene) {
    MaterialNames materials = {
        {"wood", scene.AddMaterial(Textured("Crate wood", "bench/CrateWood", 1.0f, 0.7f))},
    };
    return Object("Bench", LoadShape("bench"), materials);
}

}  // namespace Objects
