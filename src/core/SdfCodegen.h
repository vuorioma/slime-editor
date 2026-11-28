#pragma once

// Turns shapes into Slang. Each shape becomes a type built from the generic node structs in
// shaders/sdf/ (Translate<Union<Box, Cylinder>> ...) and a constant of that type holding the
// shape's numbers. The node logic lives in those hand-written Slang files; this file only writes
// types and initializers, and the Slang compiler type-checks and specializes them.

#include "core/LiveParams.h"
#include "core/Sdf.h"

#include <string>
#include <vector>

struct SdfSlang {
    std::string type;          // a Slang type expression
    std::string value;         // an initializer list for a constant of that type
    std::string declarations;  // the typealiases the type names, to go before it; empty without an alias prefix
};

// With an alias prefix, the type of every operation is declared as a typealias (<prefix>0, <prefix>1 ...) and
// named by it from then on, instead of being written out inside its parent's. Slang's front end takes time and
// memory that double with each level of a type written out in full: a smooth union of 22 parts, which nests 21
// deep, took 14 s and 8 GB to load. Through aliases it takes what its length suggests.
// With a live layout (core/LiveParams.h), its numbers are read from the Object's parameters (sdfParam in
// shaders/sdf/core.slang) instead of written in, and the value is then not a constant.
SdfSlang GenerateSdfSlang(const Shape& shape, const std::string& aliasPrefix = {}, const LiveLayout* live = nullptr);

// The scene module, `scene`: one type and constant per shape, and
//   float mapDist(uint shape, float3 p, Pose pose);
//   float mapMaterial(uint shape, float3 p, Pose pose, out MaterialSet m, out SurfaceUv uv, out float3 motion);  // m holds material slots
//   SdfGrad mapGradient(uint shape, float3 p, Pose pose);
// which pick the shape with a switch. pose places the shape's bone parts and holds the Object's live parameters
// (Pose in shaders/sdf/core.slang), and motion is where the surface was last frame, relative to p. live holds the
// live layout of each shape (none for a shape without one, and past its end).
std::string GenerateSceneModule(const std::vector<Shape>& shapes, const std::vector<LiveLayout>& live = {});
