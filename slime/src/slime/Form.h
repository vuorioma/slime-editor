#pragma once

// Forms: what a Slime file reads as (slime/docs/SKILL.md, Syntax), and what its evaluated output is written in. Both
// are S-expressions, so one tree serves for both: the reader makes forms from text, the evaluator makes the
// output from forms, and the printer writes either back as text.

#include <cstdint>
#include <string>
#include <vector>

namespace slime {

// Where a form starts in its file: line and column from 1.
struct Location {
    std::string file;
    uint32_t line = 0;
    uint32_t column = 0;
};

enum class FormKind {
    List,     // (a b c)
    Vector,   // [a b c]
    Map,      // {:a 1 :b 2}: keys and values, one after the other
    Symbol,   // name
    Keyword,  // :name; text holds the name without the colon
    Slot,     // @name, a material slot; text holds the name without the @
    Int,      // 3
    Float,    // 0.5
    String,   // "steel"; text holds the contents, unescaped
    Bool,     // true, false
};

struct Form {
    FormKind kind = FormKind::List;
    std::string text;         // a symbol's or keyword's name, a string's contents
    double number = 0.0;      // an int's, float's or bool's value
    std::vector<Form> items;  // a list's or vector's elements
    Location at;

    static Form List(std::vector<Form> items, Location at = {});
    static Form Vector(std::vector<Form> items, Location at = {});
    static Form Map(std::vector<Form> items, Location at = {});
    static Form Symbol(std::string name, Location at = {});
    static Form Keyword(std::string name, Location at = {});
    static Form Slot(std::string name, Location at = {});
    static Form Int(int64_t value, Location at = {});
    static Form Float(double value, Location at = {});
    static Form String(std::string text, Location at = {});
    static Form Bool(bool value, Location at = {});

    bool IsList() const { return kind == FormKind::List; }
    bool IsVector() const { return kind == FormKind::Vector; }
    bool IsMap() const { return kind == FormKind::Map; }
    bool IsSymbol() const { return kind == FormKind::Symbol; }
    bool IsSymbol(const std::string& name) const { return kind == FormKind::Symbol && text == name; }
    bool IsKeyword() const { return kind == FormKind::Keyword; }
    bool IsSlot() const { return kind == FormKind::Slot; }
    bool IsNumber() const { return kind == FormKind::Int || kind == FormKind::Float; }
    // The name a list starts with, or empty when its head is not a symbol (or it is empty).
    const std::string& Head() const;
};

}  // namespace slime
