#include "objects/Objects.h"

namespace Objects {

Object CornCob(Scene& scene) {
    MaterialNames materials = {
        {"kernel", scene.AddMaterial(Plain("Corn yellow", {0.95f, 0.75f, 0.15f}, 0.4f))},
        {"husk", scene.AddMaterial(Plain("Husk green", {0.55f, 0.65f, 0.3f}, 0.7f))},
    };
    return Object("CornCob", LoadShape("corn_cob"), materials);
}

}  // namespace Objects
