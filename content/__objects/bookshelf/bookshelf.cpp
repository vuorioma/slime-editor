#include "objects/Objects.h"

#include <algorithm>
#include <vector>

namespace Objects {

Object Bookshelf(Scene& scene, uint32_t seed) {
    // The seed picks the books as the shelf runs, so the shape paints the covers of every seed's books.
    Shape shape = LoadShape("bookshelf");
    // The frame, then a cover per color the books have.
    MaterialNames materials = {{"wood", scene.AddMaterial(Pbr("ShelfWood", {.color = {0.85f, 0.85f, 0.85f}, .colorTexture = "bookshelf/DarkWood_Albedo", .roughness = 0.6f, .scale = 1.5f}))}};
    const std::vector<std::string>& slots = shape.MaterialSlots();
    auto book = [&](const char* slot, const char* name, float3 color) {
        if (std::find(slots.begin(), slots.end(), slot) != slots.end()) materials.byName[slot] = scene.AddMaterial(Plain(name, color, 0.7f));
    };
    book("book-red", "BookRed", {0.55f, 0.12f, 0.1f});
    book("book-blue", "BookBlue", {0.12f, 0.25f, 0.5f});
    book("book-green", "BookGreen", {0.15f, 0.4f, 0.2f});
    book("book-tan", "BookTan", {0.7f, 0.6f, 0.35f});
    book("book-purple", "BookPurple", {0.35f, 0.2f, 0.4f});
    book("book-white", "BookWhite", {0.75f, 0.75f, 0.7f});
    return Object("Bookshelf", shape, {{"seed", seed}}, materials);
}

}  // namespace Objects
