#include "objects/Objects.h"

namespace Objects {

Object NewspaperStand(Scene& scene) {
    MaterialNames materials = {
        {"paint", scene.AddMaterial(Plain("Box blue", {0.08f, 0.25f, 0.6f}, 0.35f, 0.4f))},
        {"steel", scene.AddMaterial(Plain("Galvanized steel", {0.6f, 0.62f, 0.63f}, 0.4f, 1.0f))},
        {"window", scene.AddMaterial(Plain("Window", {0.08f, 0.1f, 0.12f}, 0.05f))},
        {"paper", scene.AddMaterial(Plain("Newsprint", {0.85f, 0.84f, 0.8f}, 0.85f))},
    };
    return Object("NewspaperStand", LoadShape("newspaper_stand"), materials);
}

}  // namespace Objects
