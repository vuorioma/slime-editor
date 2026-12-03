#include "objects/Objects.h"

namespace Objects {

Object ChessPawn(Scene& scene) {
    MaterialNames materials = {
        {"wood", scene.AddMaterial(Textured("Boxwood", "dining_table/TableWood", 0.2f, 0.35f))},
    };
    return Object("ChessPawn", LoadShape("chess_pawn"), materials);
}

}  // namespace Objects
