#include "objects/Objects.h"

namespace Objects {

Object LogPile(Scene& scene) {
    MaterialNames materials = {
        {"end", scene.AddMaterial(Plain("Cut wood", {0.75f, 0.6f, 0.4f}, 0.8f))},
        {"bark", scene.AddMaterial(Plain("Bark", {0.22f, 0.15f, 0.1f}, 0.9f))},
    };
    return Object("LogPile", LoadShape("log_pile"), materials);
}

}  // namespace Objects
