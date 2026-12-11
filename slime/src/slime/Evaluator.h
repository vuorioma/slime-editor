#pragma once

// The evaluator: a Slime file (slime/docs/SKILL.md) to its output, the main shape as a plain tree of built-in nodes,
// which the Slang generator (SlangShape.h) reads:
//
//     (shape "crate" (params (size [1 1 1])) body)
//
// Every def, let, for and function call is gone; constants are folded; every optional argument is written out; an
// operation that takes one thing has one child, a union of several where the source gave more. Only what depends on a
// run-time parameter stays an expression. Errors are found here, all of them (Error).

#include "slime/Error.h"
#include "slime/Form.h"

#include <functional>
#include <string>
#include <vector>

namespace slime {

// Reads a file's text: from disk (ReadFile), or from memory in tests. Throws Error (file) when it cannot.
using FileReader = std::function<std::string(const std::string& path)>;
std::string ReadFile(const std::string& path);

// The output of the file at path, whose main shape is the function named like the file, a '_' in the file's name
// read as '-' (desk_lamp.slime defines desk-lamp); read reads it. A file is all its shape: it has no imports.
// warnings, when given, gets what compiles but may not do what it seems to.
Form Evaluate(const std::string& path, const FileReader& read = ReadFile, std::vector<Warning>* warnings = nullptr);

// The output of a material file: its main function, named like the file, gives a dictionary, and its parameters are
// the material's Params, each with its default:
//
//     (material "rusty-iron" (params (rust 0.2)) {:color ... :roughness ... :metallic ... :alpha 1 :scale 1})
//
// every key a material knows, at its default where the dictionary leaves it out; a key whose value depends on a
// parameter or on the surface point is an expression, and a texture of such a material is (surface-texture path scale).
Form EvaluateMaterial(const std::string& path, const FileReader& read = ReadFile, std::vector<Warning>* warnings = nullptr);

// The name of a file's main function: its stem, a '_' read as '-' (desk_lamp.slime: desk-lamp).
std::string MainName(const std::string& path);

// Whether path is a material file, whose output is EvaluateMaterial's: a .slime file in a folder named materials, or in
// a folder inside one.
bool IsMaterialFile(const std::string& path);

// The stem of the material file a slot finds: its name before the variant, a '-' as '_' (@rusty-iron/lid: rusty_iron).
std::string MaterialFileStem(const std::string& slot);

}  // namespace slime
