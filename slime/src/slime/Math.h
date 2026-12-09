#pragma once

// The math functions (slime/docs/SKILL.md, Math): on numbers and vectors, per component, as in GLSL. On constants they
// give the result; on run-time values, the expression that computes it, with the constants among the arguments of + and
// * folded into one.

#include "slime/Error.h"
#include "slime/Value.h"

#include <string>
#include <string_view>
#include <vector>

namespace slime {

// What went wrong in a step that has no form at hand: the evaluator gives it the place and the form.
struct Failure {
    ErrorKind kind;
    std::string message;
};

bool IsMathFunction(std::string_view name);
// The names, for suggesting a name.
const std::vector<std::string>& MathFunctionNames();

// The functions in groups, for the docs: each function is in one.
struct MathGroup {
    std::string name;
    std::vector<std::string> functions;
    std::string note;
};
const std::vector<MathGroup>& MathGroups();

// Throws Failure: a wrong number of arguments (argument), arguments of the wrong type or vectors of different
// sizes (type), or an int divided by zero (limit).
Value ApplyMath(const std::string& name, const std::vector<Value>& args, const Location& at);

}  // namespace slime
