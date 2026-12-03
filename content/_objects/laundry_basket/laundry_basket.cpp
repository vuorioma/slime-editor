#include "objects/Objects.h"

namespace Objects {

Object LaundryBasket(Scene& scene) {
    MaterialNames materials = {
        {"wicker", scene.AddMaterial(Plain("Wicker", {0.7f, 0.55f, 0.32f}, 0.8f))},
    };
    return Object("LaundryBasket", LoadShape("laundry_basket"), materials);
}

}  // namespace Objects
