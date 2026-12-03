#pragma once

// The engine's side of SEAL: an evaluated output (Evaluate) as a Slang shape file, which the engine compiles like
// a hand-written one (slang/sdf/core.slang). The output's nodes become calls of the shape library; its bounds are
// worked out node by node from the same tree, so the author never writes them; a split becomes parts
// (IShapeParts), and a proxy a shadow shape (IShadowShape).
//
// Slot 0 is the fallback material, "default", which a shape inside no materialize is painted with; the names the
// output's materialize and paint give become slots 1 on, in the order the output first names them. The scene gives
// each name its material. A main shape's parameter becomes a field of Params, its '-' an '_' (lid-open is
// lid_open): a float, an int, a float2 to float4, a uint for a bool, or a Bone.

#include "seal/Form.h"

#include <string>
#include <vector>

namespace seal {

struct SlangShape {
    std::string type;                    // the struct, SealChair for chair
    std::string source;                  // the module's text
    std::vector<std::string> materials;  // the name of each material slot: "default" first
    bool fallback = false;               // whether anything is painted with slot 0
    uint32_t parts = 0;                  // 0 for a shape that is one, IShape; else IShapeParts with this many
};

// The shape of output, whose first form is (shape name (params ...) body (proxy body)?). source names the file it
// came from, for the generated module's first comment.
SlangShape GenerateSlang(const Form& output, const std::string& source);

}  // namespace seal
