#include "objects/Objects.h"

namespace Objects {

Object BookStack(Scene& scene) {
    MaterialNames materials = {
        {"red", scene.AddMaterial(Plain("Red cover", {0.5f, 0.06f, 0.05f}, 0.6f))},
        {"pages", scene.AddMaterial(Plain("Pages", {0.9f, 0.87f, 0.78f}, 0.85f))},
        {"green", scene.AddMaterial(Plain("Green cover", {0.08f, 0.3f, 0.15f}, 0.6f))},
        {"blue", scene.AddMaterial(Plain("Blue cover", {0.08f, 0.12f, 0.4f}, 0.6f))},
        {"brown", scene.AddMaterial(Plain("Brown cover", {0.35f, 0.2f, 0.1f}, 0.55f))},
    };
    return Object("BookStack", LoadShape("book_stack"), materials);
}

}  // namespace Objects
