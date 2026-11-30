#pragma once

#include "core/Scene.h"

// A curtain wall 200 m long along X on open grassland in the sun, built to load the engine with Objects: five 28 m
// stretches of wall between six square towers 40 m apart, a walkway 6 m wide on top at y = 15 running through arched
// passages in the towers (blind chambers in the two at the ends), the outer side (-Z) crenellated. On the walkway:
// torches on the outer parapet and in the passages, each lit by a point light, sentries at the crenels, and against
// the inner parapet banners, weapon racks, barrels and crates. More sentries and a banner on each tower's roof. The
// camera starts on the walkway, looking west.
Scene BuildWall();

// The walkway's surface, its half width, and how far along X it runs each way: to the end walls of the chambers in the
// end towers, less the half depth of a knight.
constexpr float kWalkwayHeight = 15;
constexpr float kWalkwayHalfWidth = 3;
constexpr float kWalkwayEnd = 103.6f;
