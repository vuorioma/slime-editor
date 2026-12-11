#include "slime/Error.h"
#include "slime/Form.h"

#include <format>

namespace slime {

Form Form::List(std::vector<Form> items, Location at) {
    Form f;
    f.kind = FormKind::List;
    f.items = std::move(items);
    f.at = std::move(at);
    return f;
}

Form Form::Vector(std::vector<Form> items, Location at) {
    Form f = List(std::move(items), std::move(at));
    f.kind = FormKind::Vector;
    return f;
}

Form Form::Map(std::vector<Form> items, Location at) {
    Form f = List(std::move(items), std::move(at));
    f.kind = FormKind::Map;
    return f;
}

Form Form::Symbol(std::string name, Location at) {
    Form f;
    f.kind = FormKind::Symbol;
    f.text = std::move(name);
    f.at = std::move(at);
    return f;
}

Form Form::Keyword(std::string name, Location at) {
    Form f = Symbol(std::move(name), std::move(at));
    f.kind = FormKind::Keyword;
    return f;
}

Form Form::Slot(std::string name, Location at) {
    Form f = Symbol(std::move(name), std::move(at));
    f.kind = FormKind::Slot;
    return f;
}

Form Form::Int(int64_t value, Location at) {
    Form f;
    f.kind = FormKind::Int;
    f.number = (double)value;
    f.at = std::move(at);
    return f;
}

Form Form::Float(double value, Location at) {
    Form f;
    f.kind = FormKind::Float;
    f.number = value;
    f.at = std::move(at);
    return f;
}

Form Form::String(std::string text, Location at) {
    Form f = Symbol(std::move(text), std::move(at));
    f.kind = FormKind::String;
    return f;
}

Form Form::Bool(bool value, Location at) {
    Form f;
    f.kind = FormKind::Bool;
    f.number = value ? 1.0 : 0.0;
    f.at = std::move(at);
    return f;
}

const std::string& Form::Head() const {
    static const std::string none;
    if (kind != FormKind::List || items.empty() || items[0].kind != FormKind::Symbol) return none;
    return items[0].text;
}

const char* ErrorKindName(ErrorKind kind) {
    switch (kind) {
        case ErrorKind::Syntax: return "syntax";
        case ErrorKind::Name: return "name";
        case ErrorKind::Argument: return "argument";
        case ErrorKind::Type: return "type";
        case ErrorKind::Limit: return "limit";
        case ErrorKind::Constant: return "constant";
        case ErrorKind::Definition: return "definition";
        case ErrorKind::File: return "file";
    }
    return "";
}

namespace {

std::string Describe(ErrorKind kind, const Location& at, const std::string& message, const std::string& shape, const std::string& form) {
    std::string text = at.file;
    if (at.line > 0) text += std::format(":{}", at.line);
    text += std::format(": {} error", ErrorKindName(kind));
    if (!shape.empty()) text += " in " + shape;
    if (!form.empty()) text += ", " + form;
    return text + ": " + message;
}

}  // namespace

std::string Warning::Text() const {
    std::string text = at.file;
    if (at.line > 0) text += std::format(":{}", at.line);
    text += ": warning";
    if (!shape.empty()) text += " in " + shape;
    if (!form.empty()) text += ", " + form;
    return text + ": " + message;
}

Error::Error(ErrorKind kind, Location at, std::string message, std::string shape, std::string form)
    : std::runtime_error(Describe(kind, at, message, shape, form)), m_kind(kind), m_at(std::move(at)), m_message(std::move(message)) {}

}  // namespace slime
