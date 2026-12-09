#pragma once

// Slime's errors: every one is found when a file compiles, and names its kind, the file and line, the function it is
// in and the form:
//
//     crate.slime:12: argument error in crate, (cylinder 0.1 0.5 :round ...): :round given twice

#include "slime/Form.h"

#include <stdexcept>
#include <string>

namespace slime {

enum class ErrorKind {
    Syntax,      // the text does not read as forms
    Name,        // a name not defined, or defined twice; no main shape
    Argument,    // an argument missing, extra, repeated or out of place
    Type,        // a value of the wrong type
    Limit,       // a constant outside its limits
    Constant,    // a run-time value where a constant is required
    Definition,  // a definition or function that refers to itself; a main shape that is not a function
    File,        // a file that cannot be read
};

const char* ErrorKindName(ErrorKind kind);

class Error : public std::runtime_error {
public:
    // shape: the named function the error is in, or empty; form: the form, as printed (shortened), or empty.
    Error(ErrorKind kind, Location at, std::string message, std::string shape = {}, std::string form = {});

    ErrorKind Kind() const { return m_kind; }
    const Location& At() const { return m_at; }
    const std::string& Message() const { return m_message; }

private:
    ErrorKind m_kind;
    Location m_at;
    std::string m_message;
};

// A warning: a file that compiles but may not do what it seems to. Named like an error:
//
//     crate.slime:12: warning in crate, (repeat ...): a copy reaches 0.3 along x from its cell's middle, ...
struct Warning {
    Location at;
    std::string message;
    std::string shape;  // the function it is in, or empty
    std::string form;   // the form, as printed (shortened)

    std::string Text() const;
};

}  // namespace slime
