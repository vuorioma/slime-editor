#include "objects/Objects.h"

namespace Objects {

Object SandPail(Scene& scene) {
    MaterialNames materials = {
        {"pail", scene.AddMaterial(Plain("Pail yellow", {0.95f, 0.75f, 0.1f}, 0.35f))},
        {"sand", scene.AddMaterial(Plain("Sand", {0.85f, 0.72f, 0.5f}, 0.9f))},
        {"spade", scene.AddMaterial(Plain("Beach red", {0.8f, 0.08f, 0.06f}, 0.4f))},
    };
    return Object("SandPail", LoadShape("sand_pail"), materials);
}

}  // namespace Objects
