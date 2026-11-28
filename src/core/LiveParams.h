#pragma once

// Live parameters: the numbers of a shape that follow its object file's $parameters, read from a buffer while the
// program runs (see GenerateSceneModule), so changing a value needs no compile.
//
// A parameter is live where every number it reaches is linear in it: sizes, positions, scale, blend radii. One
// that reaches anything else (an angle, a count, a slot, a twist's or bend's rate, the bounds a warp's distance
// factor comes from, or the sign that picks a smooth operation over a hard one) is compiled in instead: changing it
// compiles the shape again. The split is found by building the shape at nearby values and comparing.

#include "core/ShapeFile.h"

#include <cstdint>
#include <string>
#include <vector>

// One number of a flattened shape that live parameters move: constant + sum of scale * parameter value.
struct LiveField {
    struct Term {
        uint32_t param;  // index into LiveLayout::params
        float scale;
    };
    uint32_t node;   // index into Shape::Nodes()
    uint32_t field;  // which number of the node (NodeFloats)
    float constant;
    std::vector<Term> terms;
};

struct LiveLayout {
    std::vector<std::string> params;  // the live parameters, in the order an Object's values are laid out
    std::vector<std::string> baked;   // the parameters compiled in
    std::vector<LiveField> fields;    // by node, then field
    std::vector<bool> nodeLive;       // per node: a live number is at or below it, so its bounds are not fixed

    bool Empty() const { return params.empty(); }
    const LiveField* Find(uint32_t node, uint32_t field) const;
};

// The live layout of file's shape as built with values (Shape::Nodes order).
LiveLayout AnalyzeParams(const ShapeFile& file, const ShapeParams& values);

// The numbers of a node, in a fixed order per kind: each vector's components in turn, then the scalars, as the
// node's struct declares them (core/Sdf.h). Counts, flags, slots and bones are not among them.
std::vector<float> NodeFloats(const SdfNodeData& data);
