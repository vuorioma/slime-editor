#include "objects/Objects.h"

namespace Objects {

const std::vector<LibraryEntry>& Library() {
    static const std::vector<LibraryEntry> entries = {
        {"blob", [](Scene& scene) { return Blob(scene); }, 0, 3.5f, 0.6f},
        {"table", Table, 0, 3, 0.4f},
        {"dining_table", DiningTable, 0, 3.5f, 0.4f},
        {"chair", Chair, 0, 2.5f, 0.5f},
        {"bookshelf", [](Scene& scene) { return Bookshelf(scene, 1); }, 0, 4, 1},
        {"fluted_column", [](Scene& scene) { return FlutedColumn(scene, 0.3f, 3); }, 0, 5, 1.5f},
        {"wall_with_doorway", [](Scene& scene) { return WallWithDoorway(scene, 6, 3.25f, 0.3f, 1.2f, 2.2f); }, 0, 7, 1.6f},
        {"wall_with_arched_doorway", [](Scene& scene) { return WallWithDoorway(scene, 6, 3.25f, 0.3f, 1.2f, 2.2f, true); }, 0, 7, 1.6f},
        {"crate", [](Scene& scene) { return Crate(scene); }, 0.35f, 2.5f, 0.35f},
        {"barrel", [](Scene& scene) { return Barrel(scene); }, 0, 2.5f, 0.45f},
        {"hanging_lamp", [](Scene& scene) { return HangingLamp(scene, 0.75f); }, 1.2f, 2.5f, 1.4f},
        {"lamp_post", [](Scene& scene) { return LampPost(scene); }, 0, 4.5f, 1.3f},
        {"wall_light", [](Scene& scene) { return WallLight(scene); }, 1.5f, 1.5f, 1.5f},
        {"knight", Knight, 0, 3.5f, 1.0f},
        {"walking_knight", WalkingKnight, 0, 3.5f, 1.0f},
        {"apple_tree", AppleTree, 0, 20, 6},
        {"apple_forest", nullptr, 0, 90, 6, [](Scene& scene) { return AppleForest(scene, 5); }},
    };
    return entries;
}

}  // namespace Objects
