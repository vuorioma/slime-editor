#pragma once

// The evaluator: a SEAL file (SEAL.md) to its output (SEAL-OUTPUT.md), the main shape as a plain tree of built-in
// nodes:
//
//     (shape "crate" (params (size [1 1 1])) body (proxy body))
//
// Every def, let, for, helper call and import is gone; constants are folded; every optional argument is written
// out; a modifier has one child, a union of several where the source gave more. Only what depends on a run-time
// parameter stays an expression. Errors are found here, all of them (Error).

#include "seal/Form.h"

#include <functional>
#include <string>

namespace seal {

// Reads a file's text: from disk (ReadFile), or from memory in tests. Throws Error (file) when it cannot.
using FileReader = std::function<std::string(const std::string& path)>;
std::string ReadFile(const std::string& path);

// The output of the file at path, whose main shape is the defshape named like the file, a '_' in the file's name
// read as '-' (desk_lamp.seal defines desk-lamp). Imports are read with read, relative to the importing file, with
// .seal added when the name has no extension.
Form Evaluate(const std::string& path, const FileReader& read = ReadFile);

}  // namespace seal
