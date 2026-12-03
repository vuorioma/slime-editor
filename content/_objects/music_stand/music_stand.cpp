#include "objects/Objects.h"

namespace Objects {

Object MusicStand(Scene& scene) {
    MaterialNames materials = {
        {"black", scene.AddMaterial(Plain("Black", {0.03f, 0.03f, 0.03f}, 0.45f))},
        {"paper", scene.AddMaterial(Plain("Paper", {0.95f, 0.94f, 0.9f}, 0.8f))},
        {"ink", scene.AddMaterial(Plain("Black", {0.03f, 0.03f, 0.03f}, 0.45f))},
    };
    return Object("MusicStand", LoadShape("music_stand"), materials);
}

}  // namespace Objects
