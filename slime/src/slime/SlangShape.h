#pragma once

// The engine's side of Slime: an evaluated output (Evaluate) as a Slang shape file, which the engine compiles like
// a hand-written one (slang/sdf/core.slang). The output's nodes become calls of the shape library; its bounds are
// worked out node by node from the same tree, so the author never writes them.
//
// Slot 0 is the fallback material, "default", which a shape inside no materialize is painted with; the names the
// output's materialize and paint give become slots 1 on, in the order the output first names them. A material the
// file defines comes with its values (definitions); the scene gives each other name its material. A main shape's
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

// A material the file defines, {:color [0.8 0.2 0.1] :orm [1 0.4 0]}: its values, by key, in the order MaterialKeys
// lists them, each a number, a vector, or a texture's path relative to the file, a string.
//
// A material with a value that depends on the point or on a parameter, (mix :factor (cavity) a b), is procedural: its
// values are code, the surface function of each part it paints (SlangShape::partSources), and values holds only its
// constant ones (:alpha).
struct MaterialDefinition {
    std::string name;  // its slot's
    std::vector<std::pair<std::string, Form>> values;
    bool procedural = false;
    // A procedural one's: the textures its code reads, by path relative to the file, in the order it numbers them; the
    // radius its (cavity) and its (edge) read at, 0 for one it does not read; and its code, which tells two apart.
    std::vector<std::string> textures;
    double cavity = 0.0;
    double edge = 0.0;
    std::string code;
    std::string height;  // the body of its :height's function, of s and prm; empty for none
    std::string helpers;  // the functions its blur and grow call, which read a value again around the point
};

struct SlangShape {
    std::string type;                    // the struct, SlimeChair for chair
    std::string source;                  // the module's text
    std::vector<std::string> materials;  // the name of each material slot: "default" first
    std::vector<MaterialDefinition> definitions;  // the materials the file defines, by their slots' names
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
};

// The shape of output, whose first form is (shape name (params ...) body (materials (slot {:key value ...}) ...)?), the
// materials there if the file defines any. source names the file it came from, for the generated module's first comment.
SlangShape GenerateSlang(const Form& output, const std::string& source);

}  // namespace slime
