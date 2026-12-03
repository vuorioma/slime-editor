#include "objects/Objects.h"

#include <algorithm>
#include <vector>

namespace Objects {

Object Bookshelf(Scene& scene, uint32_t seed) {
    // The seed picks the books, which decide the covers there are.
    ShapeConstants constants = {{"seed", seed}};
    Shape shape = LoadShape("bookshelf", constants);
    // The frame, then a cover per color the books of this seed have.
    MaterialNames materials = {{"wood", scene.AddMaterial(Textured("ShelfWood", "bookshelf/DarkWood", 1.5f, 0.6f, 0.85f))}};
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
    Object shelf("Bookshelf", shape, materials);
    shelf.constants = constants;
    return shelf;
}

}  // namespace Objects
