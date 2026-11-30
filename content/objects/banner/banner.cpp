#include "objects/Objects.h"

namespace Objects {

Object Banner(Scene& scene, float3 cloth, float3 emblem) {
    uint32_t wood = scene.AddMaterial(Textured("PoleWood", "barrel/CrateWood", 3, 0.8f, 0.5f));
    uint32_t iron = scene.AddMaterial(Plain("Iron", {0.2f, 0.19f, 0.18f}, 0.45f, 1.0f));
    uint32_t fabric = scene.AddMaterial(Plain("BannerCloth", cloth, 0.95f));
    uint32_t paint = scene.AddMaterial(Plain("BannerEmblem", emblem, 0.8f));
    return Object("Banner", LoadShape("banner"), {wood, iron, fabric, paint});
}

}  // namespace Objects
