#include "objects/Objects.h"

namespace Objects {

const std::vector<LibraryEntry>& Library() {
    static const std::vector<LibraryEntry> entries = {
        {"blob", [](Scene& scene) { return Blob(scene); }, 0, 3.5f, 0.6f},
        {"slime", [](Scene& scene) { return Slime(scene); }, 0, 7, 1},
        {"slime5", [](Scene& scene) { return Slime5(scene); }, 0, 5, 0.4f},
        {"slime25", [](Scene& scene) { return Slime25(scene); }, 0, 8, 0.3f},
        {"slime125", [](Scene& scene) { return Slime125(scene); }, 0, 13, 0.3f},
        {"table", Table, 0, 3, 0.4f},
        {"dining_table", DiningTable, 0, 3.5f, 0.4f},
        {"chair", Chair, 0, 2.5f, 0.5f},
        {"celestial_sanctuary", CelestialSanctuary, 0, 165, 40},
        {"specimens", Specimens, 0, 6.0f, 0.4f},
        {"mug", Mug, 0, 0.4f, 0.05f},
        {"plate", Plate, 0, 0.55f, 0.0f},
        {"cooking_pot", CookingPot, 0, 0.7f, 0.09f},
        {"frying_pan", FryingPan, 0, 0.9f, 0.03f},
        {"kettle", Kettle, 0, 0.65f, 0.1f},
        {"wine_bottle", WineBottle, 0, 0.75f, 0.15f},
        {"wine_glass", WineGlass, 0, 0.55f, 0.1f},
        {"cutting_board", CuttingBoard, 0, 0.75f, 0.0f},
        {"cutlery", Cutlery, 0, 0.4f, 0.0f},
        {"carrot", Carrot, 0, 0.45f, 0.02f},
        {"pumpkin", Pumpkin, 0, 0.9f, 0.11f},
        {"tomato", Tomato, 0, 0.3f, 0.04f},
        {"eggplant", Eggplant, 0, 0.5f, 0.09f},
        {"onion_bulb", OnionBulb, 0, 0.4f, 0.06f},
        {"mushroom", Mushroom, 0, 0.4f, 0.06f},
        {"potato", Potato, 0, 0.3f, 0.03f},
        {"pear", Pear, 0, 0.45f, 0.07f},
        {"apple", Apple, 0, 0.35f, 0.05f},
        {"banana", Banana, 0, 0.45f, 0.02f},
        {"bookshelf", [](Scene& scene) { return Bookshelf(scene, 1); }, 0, 4, 1},
        {"fluted_column", [](Scene& scene) { return FlutedColumn(scene, 0.3f, 3); }, 0, 5, 1.5f},
        {"wall_with_doorway", [](Scene& scene) { return WallWithDoorway(scene, 6, 3.25f, 0.3f, 1.2f, 2.2f); }, 0, 7, 1.6f},
        {"wall_with_arched_doorway", [](Scene& scene) { return WallWithDoorway(scene, 6, 3.25f, 0.3f, 1.2f, 2.2f, true); }, 0, 7, 1.6f},
        {"crate", [](Scene& scene) { return Crate(scene); }, 0.35f, 2.5f, 0.35f},
        {"barrel", [](Scene& scene) { return Barrel(scene); }, 0, 2.5f, 0.45f},
        {"hanging_lamp", [](Scene& scene) { return HangingLamp(scene, 0.75f); }, 1.2f, 2.5f, 1.4f},
        {"lamp_post", [](Scene& scene) { return LampPost(scene); }, 0, 4.5f, 1.3f},
        {"wall_light", [](Scene& scene) { return WallLight(scene); }, 1.5f, 1.5f, 1.5f},
        {"wall_torch", [](Scene& scene) { return WallTorch(scene); }, 1.5f, 1.5f, 1.65f},
        {"urn", Urn, 0, 3, 0.6f},
        {"yellow_sports_car", YellowSportsCar, 0, 7, 0.6f},
        {"knight", Knight, 0, 3.5f, 1.0f},
        {"walking_knight", WalkingKnight, 0, 3.5f, 1.0f},
        {"weapon_rack", [](Scene& scene) { return WeaponRack(scene); }, 0, 4, 1.1f},
        {"banner", [](Scene& scene) { return Banner(scene); }, 0, 8, 3.2f},
    };
    return entries;
}

}  // namespace Objects
