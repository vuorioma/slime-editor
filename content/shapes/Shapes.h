#pragma once

// The shape library: the .slang files of this folder, each a shape built around its own origin, and what C++ needs
// to show them: a function per shape that names its file and gives its Params their values, and the measures that
// scenes place lights by. Slot numbers are the material slots an Object fills in. Another shape file can import a
// file of the library by name (import fluted_column;).

#include "core/Scene.h"

namespace Shapes {

// The shape in <name>.slang of this folder, with values for its Params.
ShapeComponent Load(const std::string& name, ShapeParams params = {});

// Primitives, each centered on its origin. Sizes are full sizes.
ShapeComponent Box(float3 size, float rounding = 0);
inline ShapeComponent Box(float x, float y, float z, float rounding = 0) { return Box(float3{x, y, z}, rounding); }
ShapeComponent Sphere(float radius);
ShapeComponent Capsule(float radius, float height);  // total height along Y, caps included
ShapeComponent Cylinder(float radius, float height, float rounding = 0);
ShapeComponent Torus(float majorRadius, float minorRadius);
ShapeComponent Cone(float height, float bottomRadius, float topRadius = 0);
ShapeComponent Ellipsoid(float3 radii);

// A rounded box with a ball of the given radius melted into its top by blend, its origin on the floor. Slot 0 is the
// box, slot 1 the ball.
ShapeComponent Blob(float radius, float blend);

// A small table, 1.2 x 0.7 m. Origin on the floor under its middle. Slot 0 is the top, slot 1 the legs.
ShapeComponent Table();

// A 1.6 x 1.0 m dining table, top surface at 0.78 m. Origin on the floor under its center.
ShapeComponent DiningTable();

// A dining chair, seat at 0.49 m. Origin on the floor under the seat; the backrest is on +Z.
ShapeComponent Chair();

// A bookshelf 2 m tall, 1.6 m wide (along Z) and 0.35 m deep, filled with books. Origin on the
// floor at the center of its footprint; the back panel is on -X, so it stands against a wall
// facing +X. Slot 0 is the frame, slots 1 to kBookSlots the book covers. The seed picks book
// sizes, gaps and covers.
constexpr uint32_t kBookSlots = 6;
ShapeComponent Bookshelf(uint32_t seed);

// A classical column: square base and capital, and a shaft with flutes grooves carved around it.
// Origin on the floor at its center; height includes base and capital.
ShapeComponent FlutedColumn(float radius, float height, uint32_t flutes = 16);

// A wall along Z with a doorway through its middle (arched: topped by a half cylinder). Origin on
// the floor at the center of the wall.
ShapeComponent WallWithDoorway(float length, float height, float thickness, float doorWidth, float doorHeight, bool arched = false);

// A wooden crate size wide, with plank seams grooved into its sides and top. Origin at its center.
ShapeComponent Crate(float size = 0.7f);

// A barrel 0.9 m tall with three hoops. Origin on the floor at its center. Slot 0 wood, slot 1 hoops.
ShapeComponent Barrel();

// A bulb on a cord going straight up cordLength meters. Origin at the bulb's center.
// Slot 0 the cord, slot 1 the bulb.
constexpr float kHangingLampBulbRadius = 0.1f;
ShapeComponent HangingLamp(float cordLength);

// A 2.6 m lamp post with the bulb at (0, kLampPostBulbHeight, 0). Origin on the floor.
// Slot 0 the metal, slot 1 the bulb.
constexpr float kLampPostBulbRadius = 0.12f;
constexpr float kLampPostBulbHeight = 2.55f;
ShapeComponent LampPost();

// A bracket with a bulb, for a wall facing +X. Origin on the wall face; the bulb's center is at
// (kWallLightBulbOffset, 0, 0). Slot 0 the bracket, slot 1 the bulb.
constexpr float kWallLightBulbRadius = 0.08f;
constexpr float kWallLightBulbOffset = 0.26f;
ShapeComponent WallLight();

// A stone urn 0.75 m tall with a bush of flowers rising out of it, 1.25 m tall in all. Origin on the
// floor under its center. Slot 0 is the stone, slot 1 the bush, slot 2 the flowers.
ShapeComponent Urn();

}  // namespace Shapes
