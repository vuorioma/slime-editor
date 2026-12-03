#include "objects/Objects.h"

namespace Objects {

Object RemoteControl(Scene& scene) {
    MaterialNames materials = {
        {"body", scene.AddMaterial(Plain("Black plastic", {0.03f, 0.03f, 0.035f}, 0.35f))},
        {"power", scene.AddMaterial(Plain("Power red", {0.8f, 0.08f, 0.06f}, 0.3f))},
        {"key", scene.AddMaterial(Plain("Key grey", {0.4f, 0.4f, 0.42f}, 0.5f))},
    };
    return Object("RemoteControl", LoadShape("remote_control"), materials);
}

}  // namespace Objects
