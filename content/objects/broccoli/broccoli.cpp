#include "objects/Objects.h"

namespace Objects {

Object Broccoli(Scene& scene) {
    MaterialNames materials = {
        {"stem", scene.AddMaterial(Plain("Broccoli stem", {0.55f, 0.7f, 0.35f}, 0.6f))},
        {"floret", scene.AddMaterial(Plain("Broccoli floret", {0.12f, 0.35f, 0.12f}, 0.8f))},
    };
    return Object("Broccoli", LoadShape("broccoli"), materials);
}

}  // namespace Objects
