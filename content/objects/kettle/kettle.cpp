#include "objects/Objects.h"

namespace Objects {

Object Kettle(Scene& scene) {
    MaterialNames materials = {
        {"enamel", scene.AddMaterial(Plain("Red enamel", {0.7f, 0.08f, 0.06f}, 0.3f))},
        {"black", scene.AddMaterial(Plain("Black handle", {0.03f, 0.03f, 0.03f}, 0.4f))},
    };
    return Object("Kettle", LoadShape("kettle"), materials);
}

}  // namespace Objects
