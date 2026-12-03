#include "objects/Objects.h"

namespace Objects {

Object BistroChair(Scene& scene) {
    MaterialNames materials = {
        {"paint", scene.AddMaterial(Plain("Bistro green", {0.1f, 0.3f, 0.2f}, 0.35f, 0.6f))},
    };
    return Object("BistroChair", LoadShape("bistro_chair"), materials);
}

}  // namespace Objects
