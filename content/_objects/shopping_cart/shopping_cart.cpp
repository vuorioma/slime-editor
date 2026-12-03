#include "objects/Objects.h"

namespace Objects {

Object ShoppingCart(Scene& scene) {
    MaterialNames materials = {
        {"wire", scene.AddMaterial(Plain("Chrome wire", {0.82f, 0.83f, 0.85f}, 0.2f, 1.0f))},
        {"steel", scene.AddMaterial(Plain("Steel", {0.7f, 0.71f, 0.72f}, 0.3f, 1.0f))},
        {"rubber", scene.AddMaterial(Plain("Black rubber", {0.03f, 0.03f, 0.03f}, 0.7f))},
        {"red", scene.AddMaterial(Plain("Red", {0.7f, 0.06f, 0.05f}, 0.35f))},
    };
    return Object("ShoppingCart", LoadShape("shopping_cart"), materials);
}

}  // namespace Objects
