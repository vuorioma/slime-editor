#include "objects/Objects.h"

#include <vector>

namespace Objects {

Object Bookshelf(Scene& scene, uint32_t seed) {
    // The frame, then a cover per book slot.
    auto book = [&](const char* name, float3 color) { return scene.AddMaterial(Plain(name, color, 0.7f)); };
    std::vector<uint32_t> materials = {
        scene.AddMaterial(Textured("ShelfWood", "bookshelf/DarkWood", 1.5f, 0.6f, 0.85f)),
        book("BookRed", {0.55f, 0.12f, 0.1f}),
        book("BookBlue", {0.12f, 0.25f, 0.5f}),
        book("BookGreen", {0.15f, 0.4f, 0.2f}),
        book("BookTan", {0.7f, 0.6f, 0.35f}),
        book("BookPurple", {0.35f, 0.2f, 0.4f}),
        book("BookWhite", {0.75f, 0.75f, 0.7f}),
    };
    return Object("Bookshelf", {LoadShape("bookshelf"), {{"seed", seed}}}, materials);
}

}  // namespace Objects
