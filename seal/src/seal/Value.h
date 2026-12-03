#pragma once

// Values: what evaluating a form gives (seal/docs/seal.txt, Data types). A number, bool or vector is a constant, held
// as numbers, or depends on a run-time parameter, held as the output expression that computes it. A shape or a profile
// is its output tree; a bone is its parameter's name. Copies are what a for gives: its body once per value, which an
// operation takes as separate arguments.

#include "seal/Form.h"

#include <cstdint>
#include <string>
#include <vector>

namespace seal {

enum class Type { Int, Float, Bool, Vec2, Vec3, Vec4, String, Shape, Profile, Curve2, Curve3, Bone, Copies };

const char* TypeName(Type type);
bool IsNumeric(Type type);  // int, float or a vector
bool IsVector(Type type);
bool IsGeometry(Type type);  // shape, profile or curve
bool IsCurve(Type type);     // a 2D or a 3D curve
// Components of a number, bool or vector: 1 for a scalar, 2 to 4 for a vector.
uint32_t Components(Type type);
Type VectorType(uint32_t components);  // Float for 1

struct Value {
    Type type = Type::Float;
    bool runtime = false;      // a number, bool or vector that depends on a run-time parameter
    double v[4] = {};          // a constant's components
    std::string text;          // a string's contents
    Form node;                 // a shape's or profile's tree, a run-time value's expression, a bone's name
    std::vector<Value> copies; // the copies of a for
    Location at;               // where the form that made it starts

    static Value Number(Type type, const double* components, Location at = {});
    static Value Scalar(Type type, double value, Location at = {});
    static Value Runtime(Type type, Form expression);
    static Value Geometry(Type type, Form tree);

    bool IsConstant() const { return !runtime && (IsNumeric(type) || type == Type::Bool); }
    // The value as output writes it: a number, a vector of floats, a bool, a string, or its expression or tree.
    Form ToForm() const;
};

}  // namespace seal
