#pragma once

// Object files: a shape written as an S-expression, so it can be edited (or generated) without a C++ build.
//
// A file holds any number of (def name expr) and then one expression, the shape. Each form calls the Shape
// API of core/Sdf.h with the same arguments in the same order (full sizes, degrees), numbers first and the
// shapes they apply to last:
//
//   ; a table, with its origin on the floor
//   (def leg (cylinder 0.04 0.72))
//   (union
//     (slot 0 (move 0 0.74 0 (box 1.2 0.04 0.8 0.01)))
//     (slot 1 (mirror 1 0 1 (move 0.55 0.36 0.35 leg))))
//
// A vector is written as its separate numbers. A number can be a parameter, $name, whose value the program
// gives when it builds the shape (ShapeFile::Build). Slots paint by material slot; the Object maps slots to
// materials, as for a shape built in C++.
//
// The forms (S a shape, P a profile, [x] optional):
//   sphere r | box x y z [rounding] | capsule r height | cylinder r height [rounding] | torus major minor
//   cone height bottom [top] | ellipsoid x y z | plane nx ny nz [height]
//   circle r | rectangle x y [rounding] | segment ax ay bx by | triangle ax ay bx by cx cy | arc r aperture width
//   extrude height P | revolve [offset] P
//   move x y z S | move x y P | rotate ax ay az degrees S | rotate degrees P | rotate-x/rotate-y/rotate-z degrees S
//   scale k S|P | place x y z yaw S | repeat sx sy sz cx cy cz S | repeat-polar n S | mirror x y z S
//   twist degrees S | bend degrees S | displace amplitude frequency S | noise amplitude frequency [octaves] S
//   round r S|P | onion thickness S|P | slot index S | bone index S
//   union S... | smooth-union k S... | subtract S cutter... | smooth-subtract k S cutter | intersect S...
//   smooth-intersect k S S (each also takes profiles in place of shapes)

#include "core/Sdf.h"

#include <cstdint>
#include <map>
#include <memory>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

// A problem in an object file, at a line and column (both from 1; 0 when it concerns the whole file).
class ShapeFileError : public std::runtime_error {
public:
    ShapeFileError(std::string file, uint32_t line, uint32_t column, const std::string& message);

    std::string file;
    uint32_t line;
    uint32_t column;
};

// The values of a file's parameters, by name without the $.
using ShapeParams = std::map<std::string, float, std::less<>>;

class ShapeFile {
public:
    // name is what errors call the file. Both throw ShapeFileError for text that is not a valid file.
    static ShapeFile Parse(std::string_view text, std::string name = "<text>");
    static ShapeFile Load(const std::string& path);

    const std::string& Name() const;
    // The parameters the file uses, in the order they first appear.
    const std::vector<std::string>& Params() const;

    // The shape, with every parameter at its value in params. Throws ShapeFileError for a parameter without a
    // value, a value for a parameter the file does not have, or arguments the forms do not take.
    Shape Build(const ShapeParams& params = {}) const;

    struct Expr;

private:
    std::shared_ptr<const std::vector<Expr>> m_forms;  // the top-level forms; shared by copies
    std::string m_name;
    std::vector<std::string> m_params;
};
