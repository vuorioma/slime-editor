#include "objects/Objects.h"

namespace Objects {

Object HockeyStick(Scene& scene) {
    MaterialNames materials = {
        {"shaft", scene.AddMaterial(Plain("Shaft red", {0.7f, 0.12f, 0.1f}, 0.35f))},
        {"tape", scene.AddMaterial(Plain("Tape white", {0.9f, 0.9f, 0.88f}, 0.8f))},
        {"puck", scene.AddMaterial(Plain("Black rubber", {0.03f, 0.03f, 0.03f}, 0.6f))},
    };
    return Object("HockeyStick", LoadShape("hockey_stick"), materials);
}

}  // namespace Objects
