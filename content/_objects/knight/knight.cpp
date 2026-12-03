#include "objects/Objects.h"

namespace Objects {

Object Knight(Scene& scene) {
    // Only partly metallic: fully, it mirrors the sky and reads dark blue rather than the grey of polished plate.
    Material steelMaterial = Textured("Knight steel", "knight/Steel", 0.6f, 0.4f, 1.5f);
    steelMaterial.metallic = 0.35f;
    uint32_t steel = scene.AddMaterial(steelMaterial);
    uint32_t trim = scene.AddMaterial(Plain("Knight brass", {0.78f, 0.58f, 0.28f}, 0.3f, 1.0f));
    uint32_t cloth = scene.AddMaterial(Tinted("Tabard cloth", {0.45f, 0.5f, 0.7f}, "knight/Cloth", 0.3f, 0.9f));
    uint32_t leather = scene.AddMaterial(Tinted("Knight leather", {0.8f, 0.5f, 0.32f}, "knight/Leather", 0.3f, 0.6f));
    uint32_t padding = scene.AddMaterial(Plain("Padding", {0.06f, 0.06f, 0.07f}, 0.9f));
    uint32_t dark = scene.AddMaterial(Plain("Helm shadow", {0.01f, 0.01f, 0.01f}, 0.9f));
    // The tabard's painted parts, made by textures/make_tabard.py with the cloth's tint in them: the chest and back
    // each 0.6 m across, two repeats of the cloth, and a panel's texture stretched once over it.
    uint32_t chest = scene.AddMaterial(Textured("Tabard chest", "knight/TabardFront", 0.6f, 0.9f));
    uint32_t back = scene.AddMaterial(Textured("Tabard back", "knight/TabardBack", 0.6f, 0.9f));
    uint32_t panel = scene.AddMaterial(Textured("Tabard panel", "knight/TabardPanel", 0.65f, 0.9f));
    return Object("Knight", LoadShape("knight"), {steel, trim, cloth, leather, padding, chest, dark, back, panel});
}

}  // namespace Objects
