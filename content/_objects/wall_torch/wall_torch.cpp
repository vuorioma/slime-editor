#include "objects/Objects.h"

namespace Objects {

Object WallTorch(Scene& scene, float3 flame) {
    uint32_t wood = scene.AddMaterial(Pbr("TorchWood", {.color = {0.55f, 0.55f, 0.55f}, .colorTexture = "barrel/CrateWood_Albedo", .roughness = 0.85f, .scale = 3}));
    uint32_t iron = scene.AddMaterial(Plain("Iron", {0.2f, 0.19f, 0.18f}, 0.6f, 1.0f));
    uint32_t fire = scene.AddMaterial(Pbr("Flame", {.color = {}, .emission = flame}));
    Object torch("WallTorch", LoadShape("wall_torch"), MaterialNames{{"wood", wood}, {"iron", iron}, {"flame", fire}});
    torch.sounds = {{.file = "wall_torch/torch_fire.ogg", .volume = 0.7f, .loop = true, .offset = kWallTorchFlame, .reference = 1.5f, .range = 18}};
    return torch;
}

}  // namespace Objects
