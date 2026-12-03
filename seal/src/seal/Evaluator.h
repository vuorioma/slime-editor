#pragma once

// The evaluator: a SEAL file (seal/docs/seal.txt) to its output, the main shape as a plain tree of built-in nodes,
// which the Slang generator (SlangShape.h) reads:
//
//     (shape "crate" (params (size [1 1 1])) body (proxy body))
//
// Every def, let, for and helper call is gone; constants are folded; every optional argument is written out; an
// operation that takes one thing has one child, a union of several where the source gave more. Only what depends on a
// run-time parameter stays an expression. Errors are found here, all of them (Error).

#include "seal/Error.h"
#include "seal/Form.h"

#include <functional>
#include <map>
#include <string>
#include <vector>

namespace seal {

// Reads a file's text: from disk (ReadFile), or from memory in tests. Throws Error (file) when it cannot.
using FileReader = std::function<std::string(const std::string& path)>;
std::string ReadFile(const std::string& path);

// Values for a file's defconsts, by name, in place of their defaults: a number, a vector of numbers or a bool. An
// int defconst takes an int; a bool defconst takes a bool, or an int 0 or 1.
using Constants = std::map<std::string, Form, std::less<>>;

// The output of the file at path, whose main shape is the defshape named like the file, a '_' in the file's name
// read as '-' (desk_lamp.seal defines desk-lamp); read reads it. A file is all its shape: it has no imports.
// constants sets its defconsts; those whose value is not their default's are listed at the end of the output,
// (constants (name value) ...). warnings, when given, gets what compiles but may not do what it seems to.
Form Evaluate(const std::string& path, const FileReader& read = ReadFile, const Constants& constants = {},
              std::vector<Warning>* warnings = nullptr);

}  // namespace seal
