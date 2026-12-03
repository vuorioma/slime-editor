#include "objects/Objects.h"

namespace Objects {

Object ChessKing(Scene& scene) {
    MaterialNames materials = {
        {"wood", scene.AddMaterial(Textured("Boxwood", "dining_table/TableWood", 0.2f, 0.35f))},
    };
    return Object("ChessKing", LoadShape("chess_king"), materials);
}

}  // namespace Objects
