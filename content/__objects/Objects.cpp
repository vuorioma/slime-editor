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
        {"abacus", Abacus, 0, 0.9f, 0.15f},
        {"alarm_clock", AlarmClock, 0, 0.5f, 0.08f},
        {"anchor", Anchor, 0, 3.0f, 0.6f},
        {"anvil", Anvil, 0, 2.2f, 0.45f},
        {"apple_crate", AppleCrate, 0, 1.4f, 0.15f},
        {"armchair", Armchair, 0, 2.8f, 0.45f},
        {"apple", Apple, 0, 0.35f, 0.05f},
        {"avocado", Avocado, 0, 0.35f, 0.02f},
        {"axe", Axe, 0, 1.2f, 0.0f},
        {"backpack", Backpack, 0, 1.4f, 0.26f},
        {"balcony", Balcony, 0, 7.0f, 2.4f},
        {"banana", Banana, 0, 0.45f, 0.02f},
        {"baseball_bat", BaseballBat, 0, 1.3f, 0.04f},
        {"basketball", Basketball, 0, 0.75f, 0.12f},
        {"bathroom_scale", BathroomScale, 0, 0.9f, 0.0f},
        {"bathtub", Bathtub, 0, 3.4f, 0.45f},
        {"beach_ball", BeachBall, 0, 1.2f, 0.2f},
        {"beach_umbrella", BeachUmbrella, 0, 5.2f, 1.2f},
        {"bed", Bed, 0, 3.6f, 0.35f},
        {"beehive", Beehive, 0, 2.6f, 0.55f},
        {"bell_pepper", BellPepper, 0, 0.35f, 0.05f},
        {"bench", Bench, 0, 2.6f, 0.25f},
    };
    return entries;
}

}  // namespace Objects
