#include "objects/Objects.h"

namespace Objects {

Object FirstAidKit(Scene& scene) {
    MaterialNames materials = {
        {"dark", scene.AddMaterial(Plain("Black", {0.03f, 0.03f, 0.03f}, 0.45f))},
        {"green", scene.AddMaterial(Plain("Kit green", {0.1f, 0.45f, 0.2f}, 0.4f))},
        {"white", scene.AddMaterial(Plain("White", {0.95f, 0.95f, 0.95f}, 0.4f))},
    };
    return Object("FirstAidKit", LoadShape("first_aid_kit"), materials);
}

}  // namespace Objects
