#pragma once

// The object library: ready-made Objects, each built by a function in content/objects/<name>/<name>.cpp from its
// shape (shapes/<name>.slang beside it) and its materials, which the function adds to the scene. Textures are in the
// object's textures/ folder. Build an Object once and place it many times with At; a builder called again adds its
// materials again. Each is built around its own origin, as its comment says.
//
// A shape file anywhere can import an object's shape file by name, for its parts (import fluted_column;). Objects in
// content/_objects are kept out of the library and the build.

#include "core/MaterialBuilders.h"
#include "core/Paths.h"
#include "core/Scene.h"

#include <string>
#include <vector>

namespace Objects {

// The shape in content/objects/<name>/shapes/<name>.slang, for the builders: the .seal file beside it when there is
// one (Shape::Load), with values for its defconsts.
inline Shape LoadShape(const std::string& name, const ShapeConstants& constants = {}) {
    return Shape::Load(ContentPath("content/objects/" + name + "/shapes/" + name + ".slang"), constants);
}

// How bright the bulbs of the lamps glow: warm by default.
constexpr float3 kWarmBulb = {4.0f, 3.4f, 2.4f};
constexpr float3 kCoolBulb = {1.2f, 2.08f, 4.16f};

// A red rounded box with a stone ball of the given radius melted into its top by blend, its origin on the floor.
Object Blob(Scene& scene, float radius = 0.6f, float blend = 0.2f);

// A small table, 1.2 x 0.7 m: a red top on dark metal legs. Origin on the floor under its middle.
Object Table(Scene& scene);

// A 1.6 x 1.0 m wooden dining table, top surface at 0.78 m. Origin on the floor under its center.
Object DiningTable(Scene& scene);

// A wooden dining chair, seat at 0.49 m. Origin on the floor under the seat; the backrest is on +Z.
Object Chair(Scene& scene);

// A bookshelf 2 m tall, 1.6 m wide (along Z) and 0.35 m deep, filled with books. Origin on the floor at the center
// of its footprint; the back panel is on -X, so it stands against a wall facing +X. The seed picks the books'
// sizes, gaps and covers: 1, 2, 3 or 8, the seeds bookshelf/books.py wrote bookshelf.seal for; any other is 1's.
Object Bookshelf(Scene& scene, uint32_t seed);

// A concrete classical column: square base and capital, and a shaft with flutes grooves carved around it. Origin on
// the floor at its center; height includes base and capital.
Object FlutedColumn(Scene& scene, float radius, float height, uint32_t flutes = 16);

// A brick wall along Z with a doorway through its middle (arched: topped by a half cylinder). Origin on the floor
// at the center of the wall.
Object WallWithDoorway(Scene& scene, float length, float height, float thickness, float doorWidth, float doorHeight, bool arched = false);

// A wooden crate size wide, with plank seams grooved into its sides and top, its wood darkened by tint. Origin at
// its center.
Object Crate(Scene& scene, float size = 0.7f, float tint = 1.0f);

// A wooden barrel 0.9 m tall with three iron hoops, its wood darkened by tint. Origin on the floor at its center.
Object Barrel(Scene& scene, float tint = 1.0f);

// A bulb on a cord going straight up cordLength meters. Origin at the bulb's center.
constexpr float kHangingLampBulbRadius = 0.1f;
Object HangingLamp(Scene& scene, float cordLength, float3 bulb = kWarmBulb);

// A 2.6 m metal lamp post with the bulb at (0, kLampPostBulbHeight, 0). Origin on the floor.
constexpr float kLampPostBulbRadius = 0.12f;
constexpr float kLampPostBulbHeight = 2.55f;
Object LampPost(Scene& scene, float3 bulb = kWarmBulb);

// A metal bracket with a bulb, for a wall facing +X. Origin on the wall face; the bulb's center is at
// (kWallLightBulbOffset, 0, 0).
constexpr float kWallLightBulbRadius = 0.08f;
constexpr float kWallLightBulbOffset = 0.26f;
Object WallLight(Scene& scene, float3 bulb = kWarmBulb);

// A knight in steel plate with brass trim and a blue tabard, 1.85 m tall and 0.72 m wide at the pauldrons. Origin on
// the floor between the feet; the knight faces +Z.
Object Knight(Scene& scene);

// The knight rigged, with the knight's materials: dynamic, each Bone of its shape bound to the Mixamo joint it
// follows. Give it a Rig of WalkingKnightRig() to move it; without one it stands as the knight. Origin and facing
// as the knight's.
Object WalkingKnight(Scene& scene);

// A massive old apple tree, 12 m tall with a crown 16 m across, gnarled bonsai-like limbs and apples hanging under
// its clumps of leaves, standing on a grass disc 20 m across whose top is at Y = 0. Origin on the ground at the foot
// of the trunk.
Object AppleTree(Scene& scene);

// A forest of trees x trees apple trees, one in each kAppleForestCell square cell, each moved by up to 2 m and turned
// any way, on a square of grass kAppleForestCell * trees across whose top is at Y = 0: its first Object, then a tree
// per cell. Its origin is at the middle of the square. The trees are one shape, the tree without its grass disc,
// placed as Objects of their own, so that each tree's parts are culled where it stands.
constexpr float kAppleForestCell = 24.0f;
std::vector<Object> AppleForest(Scene& scene, uint32_t trees);

// The walking knight's rig (walking_knight/Armature.glb), scaled to the knight. Its clips, by name (FindClip):
// idle, unarmed_idle, move (a run, its feet pushing back at about 4.5 m/s), light_attack, heavy_attack,
// ranged_attack, catalyst_attack and unarmed_attack. Throws std::runtime_error when the file cannot be read.
RigAsset WalkingKnightRig();

// A step of the walking knight in chainmail (walking_knight/sounds/step_<variant>.ogg, variant 0 to
// kWalkingKnightSteps - 1). Play it at a foot as it lands (Footfalls in core/Rig.h).
constexpr uint32_t kWalkingKnightSteps = 5;
Sound WalkingKnightStep(uint32_t variant);

// An object of the library as the viewer (examples/viewer) shows it: a name for the command line, how to build it
// (with example arguments), where its origin stands (lift: some are built around their center) and how far away the
// camera orbits it, looking at a point look meters up. An entry of several Objects (a forest) builds them with
// buildAll in place of build; the first is the one the viewer animates.
struct LibraryEntry {
    const char* name;
    Object (*build)(Scene& scene);
    float lift;
    float distance;
    float look;
    std::vector<Object> (*buildAll)(Scene& scene) = nullptr;
};

// Every object of the library, in Objects.cpp: a new object adds its entry there.
const std::vector<LibraryEntry>& Library();

}  // namespace Objects
