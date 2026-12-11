#include "objects/Objects.h"

namespace Objects {

Object Knight(Scene& scene) {
    // Only partly metallic: fully, it mirrors the sky and reads dark blue rather than the grey of polished plate.
    Material steelMaterial = Pbr("Knight steel", {.color = {1.5f, 1.5f, 1.5f}, .colorTexture = "knight/Steel_Albedo", .roughness = 0.4f, .scale = 0.6f});
    steelMaterial.metallic = 0.35f;
    uint32_t steel = scene.AddMaterial(steelMaterial);
    uint32_t trim = scene.AddMaterial(Plain("Knight brass", {0.78f, 0.58f, 0.28f}, 0.3f, 1.0f));
    uint32_t cloth = scene.AddMaterial(Pbr("Tabard cloth", {.color = {0.45f, 0.5f, 0.7f}, .colorTexture = "knight/Cloth_Albedo", .roughness = 0.9f, .scale = 0.3f}));
    uint32_t leather = scene.AddMaterial(Pbr("Knight leather", {.color = {0.8f, 0.5f, 0.32f}, .colorTexture = "knight/Leather_Albedo", .roughness = 0.6f, .scale = 0.3f}));
    uint32_t padding = scene.AddMaterial(Plain("Padding", {0.06f, 0.06f, 0.07f}, 0.9f));
    uint32_t dark = scene.AddMaterial(Plain("Helm shadow", {0.01f, 0.01f, 0.01f}, 0.9f));
    // The tabard's painted parts, made by textures/make_tabard.py with the cloth's tint in them: the chest and back
    // each 0.6 m across, two repeats of the cloth, and a panel's texture stretched once over it.
    uint32_t chest = scene.AddMaterial(Pbr("Tabard chest", {.colorTexture = "knight/TabardFront_Albedo", .roughness = 0.9f, .scale = 0.6f}));
    uint32_t back = scene.AddMaterial(Pbr("Tabard back", {.colorTexture = "knight/TabardBack_Albedo", .roughness = 0.9f, .scale = 0.6f}));
    uint32_t panel = scene.AddMaterial(Pbr("Tabard panel", {.colorTexture = "knight/TabardPanel_Albedo", .roughness = 0.9f, .scale = 0.65f}));
    return Object("Knight", LoadShape("knight"), {steel, trim, cloth, leather, padding, chest, dark, back, panel});
}

}  // namespace Objects
