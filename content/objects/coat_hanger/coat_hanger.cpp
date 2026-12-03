#include "objects/Objects.h"

namespace Objects {

Object CoatHanger(Scene& scene) {
    MaterialNames materials = {
        {"wire", scene.AddMaterial(Plain("Wire", {0.75f, 0.76f, 0.78f}, 0.25f, 1.0f))},
    };
    return Object("CoatHanger", LoadShape("coat_hanger"), materials);
}

}  // namespace Objects
