#pragma once

#include "core/Scene.h"

// A castle courtyard on a sunny day, ported from CourtyardMap.cs here, without what moved there
// (figures, birds, flags, swaying trees, rippling water) or played (the portal, colliders): a
// 40 x 40 m garden closed in by four sandstone wings, 12 m to the eaves under clay-tile gable roofs,
// with a pointed-arch arcade on the ground floor and gothic windows above. A gatehouse up a flight
// of steps stands in the middle of the north and south wings, a round tower at each corner. Inside:
// four lawns edged by hedges, with trees and shrubs, around a two-tier marble fountain on a round
// plaza. Floor top at y = 0; the camera stands on the plaza, facing the north gatehouse.
Scene BuildCourtyard();
