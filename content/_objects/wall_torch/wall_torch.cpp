#include "objects/Objects.h"

namespace Objects {

Object WallTorch(Scene& scene, float3 flame) {
    uint32_t wood = scene.AddMaterial(Textured("TorchWood", "barrel/CrateWood", 3, 0.85f, 0.55f));
    uint32_t iron = scene.AddMaterial(Plain("Iron", {0.2f, 0.19f, 0.18f}, 0.6f, 1.0f));
    uint32_t fire = scene.AddMaterial(Glowing("Flame", flame));
    Object torch("WallTorch", LoadShape("wall_torch"), MaterialNames{{"wood", wood}, {"iron", iron}, {"flame", fire}});
    torch.sounds = {{.file = "wall_torch/torch_fire.ogg", .volume = 0.7f, .loop = true, .offset = kWallTorchFlame, .reference = 1.5f, .range = 18}};
    return torch;
}

}  // namespace Objects
