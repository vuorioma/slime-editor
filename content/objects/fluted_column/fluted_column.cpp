#include "objects/Objects.h"

namespace Objects {

Object FlutedColumn(Scene& scene, float radius, float height, uint32_t flutes) {
    uint32_t concrete = scene.AddMaterial(Textured("Column concrete", "fluted_column/Concrete", 2, 0.85f));
    return Object("FlutedColumn", {LoadShape("fluted_column"), {{"radius", radius}, {"height", height}, {"flutes", flutes}}}, {concrete});
}

}  // namespace Objects
