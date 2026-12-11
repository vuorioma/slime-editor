#include "objects/Objects.h"

namespace Objects {

Object FlutedColumn(Scene& scene, float radius, float height) {
    uint32_t concrete = scene.AddMaterial(Pbr("Column concrete", {.colorTexture = "fluted_column/Concrete_Albedo", .roughness = 0.85f, .scale = 2}));
    return Object("FlutedColumn", LoadShape("fluted_column"), {{"radius", radius}, {"height", height}}, MaterialNames{{"concrete", concrete}});
}

}  // namespace Objects
