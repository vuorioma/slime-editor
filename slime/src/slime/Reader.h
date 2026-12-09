#pragma once

// The reader: Slime text to forms (slime/docs/SKILL.md, Syntax). `;` starts a comment to the end of the line; commas
// count as spaces, as in EDN.

#include "slime/Form.h"

#include <string>
#include <string_view>
#include <vector>

namespace slime {

// The forms of a file's text, in order. file is what locations and errors call it. Throws Error (syntax) on an
// unclosed list, vector or string, a stray closing bracket, or a malformed number.
std::vector<Form> Read(std::string_view text, const std::string& file);

}  // namespace slime
