#pragma once

// The printer: forms back to text. A list that fits in the width stays on one line; a longer one keeps its head and
// leading atoms and vectors on the first line and puts each list after them on a line of its own, two spaces in.

#include "slime/Form.h"

#include <cstddef>
#include <string>

namespace slime {

std::string Print(const Form& form, size_t width = 100);
// On one line, cut to about maxLength characters with "..." before the closing bracket: for error messages.
std::string PrintShort(const Form& form, size_t maxLength = 48);
// A number as the output writes it: as a float, the shortest text that reads back the same (0.4, 1e-05, 3).
std::string PrintNumber(double value);

}  // namespace slime
