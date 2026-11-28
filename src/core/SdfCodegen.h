#pragma once

// Turns shapes into Slang. Each shape becomes a type built from the generic node structs in
// shaders/sdf/ (Translate<Union<Box, Cylinder>> ...) and a constant of that type holding the
// shape's numbers. The node logic lives in those hand-written Slang files; this file only writes
// types and initializers, and the Slang compiler type-checks and specializes them.

#include "core/Sdf.h"

#include <string>
#include <vector>

struct SdfSlang {
    std::string type;   // a Slang type expression
    std::string value;  // an initializer list for a constant of that type
};

SdfSlang GenerateSdfSlang(const Shape& shape);

// The scene module, `scene`: one type and constant per shape, and
//   float mapDist(uint shape, float3 p);
//   float mapMaterial(uint shape, float3 p, out MaterialSet m, out SurfaceUv uv);  // m holds material slots
// which pick the shape with a switch.
std::string GenerateSceneModule(const std::vector<Shape>& shapes);
