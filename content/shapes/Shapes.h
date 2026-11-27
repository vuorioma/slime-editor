#pragma once

// The shape library, ported from sdf-demo/sdf/shapes/. Each shape is built around its own origin;
// Objects place it. Slot numbers are the material slots an Object fills in.

#include "core/Sdf.h"

namespace Shapes {

// A 1.6 x 1.0 m table, top surface at 0.78 m. Origin on the floor under its center.
Shape Table();

// A dining chair, seat at 0.49 m. Origin on the floor under the seat; the backrest is on +Z.
Shape Chair();

// A bookshelf 2 m tall, 1.6 m wide (along Z) and 0.35 m deep, filled with books. Origin on the
// floor at the center of its footprint; the back panel is on -X, so it stands against a wall
// facing +X. Slot 0 is the frame, slots 1 to kBookSlots the book covers. The seed picks book
// sizes, gaps and covers.
constexpr uint32_t kBookSlots = 6;
Shape Bookshelf(uint32_t seed);

// A classical column: square base and capital, and a shaft with flutes grooves carved around it.
// Origin on the floor at its center; height includes base and capital.
Shape FlutedColumn(float radius, float height, uint32_t flutes = 16);

// A wall along Z with a doorway through its middle (arched: topped by a half cylinder). Origin on
// the floor at the center of the wall.
Shape WallWithDoorway(float length, float height, float thickness, float doorWidth, float doorHeight, bool arched = false);

// A wooden crate size wide, with plank seams grooved into its sides and top. Origin at its center.
Shape Crate(float size = 0.7f);

// A barrel 0.9 m tall with three hoops. Origin on the floor at its center. Slot 0 wood, slot 1 hoops.
Shape Barrel();

// A bulb on a cord going straight up cordLength meters. Origin at the bulb's center.
// Slot 0 the cord, slot 1 the bulb.
constexpr float kHangingLampBulbRadius = 0.1f;
Shape HangingLamp(float cordLength);

// A 2.6 m lamp post with the bulb at (0, kLampPostBulbHeight, 0). Origin on the floor.
// Slot 0 the metal, slot 1 the bulb.
constexpr float kLampPostBulbRadius = 0.12f;
constexpr float kLampPostBulbHeight = 2.55f;
Shape LampPost();

// A bracket with a bulb, for a wall facing +X. Origin on the wall face; the bulb's center is at
// (kWallLightBulbOffset, 0, 0). Slot 0 the bracket, slot 1 the bulb.
constexpr float kWallLightBulbRadius = 0.08f;
constexpr float kWallLightBulbOffset = 0.26f;
Shape WallLight();

// A triangular prism, for gable roofs: width across its base along X, height to the ridge, and
// length along Z, the ridge's direction. Origin at the center of its bounding box.
Shape Prism(float width, float height, float length);

// A gothic pointed arch, for cutting doorways and windows: width wide along X, straight sides up to
// springHeight, then two arcs of radius width meeting in a point width * sqrt(3) / 2 higher, and
// depth thick along Z. Origin at the middle of its bottom edge.
Shape PointedArch(float width, float springHeight, float depth);

// A stone urn 0.75 m tall with a bush of flowers rising out of it, 1.25 m tall in all. Origin on the
// floor under its center. Slot firstSlot is the stone, the next one the bush, the one after the flowers.
Shape Urn(uint32_t firstSlot = 0);

}  // namespace Shapes
