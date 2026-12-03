#include "objects/Objects.h"

namespace Objects {

Object MilkChurn(Scene& scene) {
    MaterialNames materials = {
        {"steel", scene.AddMaterial(Plain("Churn steel", {0.7f, 0.71f, 0.72f}, 0.35f, 1.0f))},
    };
    return Object("MilkChurn", LoadShape("milk_churn"), materials);
}

}  // namespace Objects
