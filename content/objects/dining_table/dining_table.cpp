#include "objects/Objects.h"

namespace Objects {

Object DiningTable(Scene& scene) {
    uint32_t wood = scene.AddMaterial(Textured("TableWood", "dining_table/TableWood", 0.74f, 0.5f));
    return Object("DiningTable", LoadShape("dining_table"), MaterialNames{{"wood", wood}});
}

}  // namespace Objects
