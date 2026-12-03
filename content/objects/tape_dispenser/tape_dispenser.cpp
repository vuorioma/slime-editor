#include "objects/Objects.h"

namespace Objects {

Object TapeDispenser(Scene& scene) {
    MaterialNames materials = {
        {"body", scene.AddMaterial(Plain("Black plastic", {0.04f, 0.04f, 0.045f}, 0.35f))},
        {"tape", scene.AddMaterial(Plain("Tape", {0.85f, 0.82f, 0.7f}, 0.1f))},
        {"steel", scene.AddMaterial(Plain("Chrome", {0.8f, 0.8f, 0.82f}, 0.15f, 1.0f))},
    };
    return Object("TapeDispenser", LoadShape("tape_dispenser"), materials);
}

}  // namespace Objects
