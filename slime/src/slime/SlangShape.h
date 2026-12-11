#pragma once

// The engine's side of Slime: an evaluated output (Evaluate) as a Slang shape file, which the engine compiles like
// a hand-written one (slang/sdf/core.slang). The output's nodes become calls of the shape library; its bounds are
// worked out node by node from the same tree, so the author never writes them.
//
// Slot 0 is the fallback material, "default", which a shape inside no materialize is painted with; the names the
// output's materialize and paint give become slots 1 on, in the order the output first names them, and the scene binds
// each to a material, which is a file of its own (GenerateMaterialSlang): a shape holds no material code. A main shape's
// parameter becomes a field of Params, its '-' an '_' (lid-open is lid_open): a float, an int, a float2 to float4, or a
// uint for a bool.
//
// A shape whose unions join several shapes comes in parts (IShapeParts), one per shape they join, so that the renderer
// culls each by its own box and a hit evaluates only its own: the parts are found through unions, and through each
// materialize, translate, rotate and scale over one, which every part under it takes; anything else is one part with
// everything in it. Past 32 parts, neighbouring ones, in the order the output lists them, are joined.

#include "slime/Form.h"

#include <string>
#include <vector>

namespace slime {

struct SlangShape {
    std::string type;                    // the struct, SlimeChair for chair
    std::string source;                  // the module's text
    std::vector<std::string> materials;  // the name of each material slot: "default" first
    bool fallback = false;               // whether anything is painted with slot 0
    // Each parameter's default, by its field's name, as numbers (a bool as 0 or 1): what an Object that gives the
    // parameter no value gets.
    std::vector<std::pair<std::string, std::vector<double>>> defaults;
    // Each parameter's Slang type, by its field's name, in the order Params lists them: float, int, float2 to float4, or
    // uint for a bool.
    std::vector<std::pair<std::string, std::string>> types;
    // How many parts it comes in (IShapeParts), the shapes its unions join; 0 for a shape that is one (IShape).
    uint32_t parts = 0;
    // Each part as a module of its own, one for a shape that is one: struct PartShape with the shape's Params, bounds and
    // eval (IShape). The text depends only on the part and the Params, so the renderer compiles a part apart and keeps
    // the code of a part an edit leaves as it was.
    std::vector<std::string> partSources;
    // The volumes its displaces read, by name ('-' as '_'): fields of Params after the parameters, a Volume named
    // volume_<name> each (slang/sdf/volume.slang), which the engine binds to the volume of that name.
    std::vector<std::string> volumes;
};

// The shape of output, (shape name (params ...) body). source names the file it came from, for the generated module's
// first comment.
SlangShape GenerateSlang(const Form& output, const std::string& source);

// A material file's material (EvaluateMaterial): its values, {:color [0.8 0.2 0.1] :roughness 0.4}, by key, in the order
// MaterialKeys lists them, each a number, a vector, or a texture's path relative to the file, a string.
//
// A material with a value that depends on the point or on a parameter, (mix :factor (cavity) a b), is procedural: its
// values are code, a module of its own (source) whose struct MaterialSurface has the material's Params and
// surface(SurfaceInput, Params), which gives its SurfaceValues (slang/sdf/surface.slang); values holds only its
// constant ones (:alpha).
struct SlangMaterial {
    std::string name;  // the main function's
    std::vector<std::pair<std::string, Form>> values;
    bool procedural = false;
    // A procedural one's: its module; the textures its code reads, by path relative to the file, in the order it
    // numbers them; the volumes it reads, by name ('-' as '_'), numbered after the textures; and the radius its (cavity)
    // and its (edge) read at, 0 for one it does not read.
    std::string source;
    std::vector<std::string> textures;
    std::vector<std::string> volumes;
    double cavity = 0.0;
    double edge = 0.0;
    // Each parameter's default and Slang type, by its field's name, in the order Params lists them, as a shape's.
    std::vector<std::pair<std::string, std::vector<double>>> defaults;
    std::vector<std::pair<std::string, std::string>> types;
};

// The material of output, (material name (params ...) {:key value ...}). source names the file, for the module's first
// comment.
SlangMaterial GenerateMaterialSlang(const Form& output, const std::string& source);

}  // namespace slime
