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

// The shape in content/objects/<name>/shapes/<name>.slang, for the builders: the .slime file beside it when there is
// one (Shape::Load).
inline Shape LoadShape(const std::string& name) {
    return Shape::Load(ContentPath("content/objects/" + name + "/shapes/" + name + ".slang"));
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
// sizes, gaps and covers: 1, 2, 3 or 8, the seeds bookshelf/books.py wrote bookshelf.slime for; any other is 1's.
Object Bookshelf(Scene& scene, uint32_t seed);

// A concrete classical column: square base and capital, and a shaft with 16 flutes carved around it. Origin on the
// floor at its center; height includes base and capital.
Object FlutedColumn(Scene& scene, float radius, float height);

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

// A child's abacus 30 cm wide and 30 cm tall with ten rows of colored beads, facing +Z, on the floor.
Object Abacus(Scene& scene);

// A red twin-bell wind-up alarm clock 16 cm tall, its face toward +Z, on the floor.
Object AlarmClock(Scene& scene);

// An iron ship's anchor 1.2 m tall standing upright on its crown, its arms along X, on the floor.
Object Anchor(Scene& scene);

// A blacksmith's anvil 60 cm long along X on a wooden stump, 80 cm tall in all, its horn toward +X, on the
// floor.
Object Anvil(Scene& scene);

// A slatted wooden crate 50 cm long along X and 30 cm tall, heaped with red apples, standing on the floor.
Object AppleCrate(Scene& scene);

// An upholstered wing armchair 85 cm wide and 95 cm tall, facing +Z, standing on the floor.
Object Armchair(Scene& scene);

// A red apple 8.4 cm across and 10 cm tall to its stem, with a leaf, standing on the floor.
Object Apple(Scene& scene);

// An avocado cut in half, one half with its stone cut side up and the other skin side up, on the floor.
Object Avocado(Scene& scene);

// A felling axe 75 cm long lying on its side on the floor: its handle along X, its head at +X, its blade
// toward -Z.
Object Axe(Scene& scene);

// A hiking backpack 50 cm tall with a sleeping mat strapped under it, its pocket toward +Z, on the floor.
Object Backpack(Scene& scene);

// A stone balcony 2 m wide jutting 80 cm toward +Z from a section of wall, its floor 2.5 m up, on the floor.
Object Balcony(Scene& scene);

// A ripe banana 21 cm long lying on the floor, curving in the floor's plane, its stem toward +X.
Object Banana(Scene& scene);

// A wooden baseball bat 84 cm long with a taped handle, and a baseball, lying on the floor along X.
Object BaseballBat(Scene& scene);

// An orange basketball 24 cm across with black seams, resting on the floor.
Object Basketball(Scene& scene);

// A glass bathroom scale 30 cm square and 2.5 cm tall, its glowing display toward +Z, on the floor.
Object BathroomScale(Scene& scene);

// A white clawfoot bathtub 1.5 m long along X and 75 cm tall at its rim, on four brass feet, standing on the
// floor.
Object Bathtub(Scene& scene);

// An inflatable beach ball 40 cm across in red, yellow and blue gores, resting on the floor.
Object BeachBall(Scene& scene);

// A red and white striped beach umbrella 1.8 m across and 2.2 m tall in a mound of sand on the floor.
Object BeachUmbrella(Scene& scene);

// A made single bed 1 m wide and 2 m long along Z, its headboard at -Z, standing on the floor.
Object Bed(Scene& scene);

// A white box beehive of three boxes on a stand, 1.05 m tall to its roof, its entrance toward +Z, standing on
// the floor.
Object Beehive(Scene& scene);

// A red bell pepper 9 cm across and 11 cm tall to its stem, standing on the floor.
Object BellPepper(Scene& scene);

// A wooden bench 1.4 m long along X, 35 cm deep and 45 cm tall, standing on the floor.
Object Bench(Scene& scene);

// An object of the library as the viewer (examples/_viewer, out of the build) shows it: a name for the command line, how to build it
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
