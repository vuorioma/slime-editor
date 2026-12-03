#include "objects/Objects.h"

namespace Objects {

Object AlarmClock(Scene& scene) {
    MaterialNames materials = {
        {"metal", scene.AddMaterial(Plain("Clock red", {0.75f, 0.08f, 0.06f}, 0.25f, 0.6f))},
        {"dial", scene.AddMaterial(Plain("Dial white", {0.95f, 0.94f, 0.9f}, 0.4f))},
        {"mark", scene.AddMaterial(Plain("Mark black", {0.03f, 0.03f, 0.03f}, 0.4f))},
        {"hand", scene.AddMaterial(Plain("Hand black", {0.03f, 0.03f, 0.03f}, 0.3f))},
    };
    return Object("AlarmClock", LoadShape("alarm_clock"), materials);
}

}  // namespace Objects
