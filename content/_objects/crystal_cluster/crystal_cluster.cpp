#include "objects/Objects.h"

namespace Objects {

Object CrystalCluster(Scene& scene) {
    MaterialNames materials = {
        {"rock", scene.AddMaterial(Textured("Rock", "fluted_column/Concrete", 1.0f, 0.85f, 0.6f))},
        {"crystal", scene.AddMaterial(Glowing("Crystal glow", {1.6f, 0.6f, 3.0f}))},
    };
    return Object("CrystalCluster", LoadShape("crystal_cluster"), materials);
}

}  // namespace Objects
