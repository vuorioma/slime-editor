#include "objects/Objects.h"

namespace Objects {

Object ChessKing(Scene& scene) {
    MaterialNames materials = {
        {"wood", scene.AddMaterial(Pbr("Boxwood", {.colorTexture = "dining_table/TableWood_Albedo", .roughness = 0.35f, .scale = 0.2f}))},
    };
    return Object("ChessKing", LoadShape("chess_king"), materials);
}

}  // namespace Objects
