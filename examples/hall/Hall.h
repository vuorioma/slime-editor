#pragma once

#include "core/Scene.h"

// The reference scene, ported from sdf-demo/scenes/maps/HallMap.cs: a 24 x 24 m hall at dusk,
// floor top at y = 0, 3.25 m walls and roof beams, split by a brick partition with a doorway at
// x = 0. West: two dining sets with hanging lamps, bookshelves and a wall light. East: fluted
// columns, a statue, crates and barrels, lamp posts, and platforms up to the top of the partition.
// Its camera Object is where the demo spawned the player, at eye height.
Scene BuildHall();
