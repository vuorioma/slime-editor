#include "slime/Printer.h"

#include <charconv>
#include <cmath>
#include <format>

namespace slime {

namespace {

std::string Escape(const std::string& text) {
    std::string out = "\"";
    for (char c : text) {
        switch (c) {
            case '"': out += "\\\""; break;
            case '\\': out += "\\\\"; break;
            case '\n': out += "\\n"; break;
            case '\t': out += "\\t"; break;
            default: out += c;
        }
    }
    return out + "\"";
}

bool IsSequence(const Form& f) { return f.kind == FormKind::List || f.kind == FormKind::Vector || f.kind == FormKind::Map; }
const char* Open(const Form& f) { return f.kind == FormKind::List ? "(" : f.kind == FormKind::Map ? "{" : "["; }
const char* Close(const Form& f) { return f.kind == FormKind::List ? ")" : f.kind == FormKind::Map ? "}" : "]"; }

std::string Flat(const Form& f) {
    switch (f.kind) {
        case FormKind::Symbol: return f.text;
        case FormKind::Keyword: return ":" + f.text;
        case FormKind::Slot: return "@" + f.text;
        case FormKind::Int: return std::format("{}", (int64_t)f.number);
        case FormKind::Float: return PrintNumber(f.number);
        case FormKind::String: return Escape(f.text);
        case FormKind::Bool: return f.number != 0.0 ? "true" : "false";
        case FormKind::List:
        case FormKind::Vector:
        case FormKind::Map: {
            std::string out = Open(f);
            for (size_t i = 0; i < f.items.size(); ++i) {
                if (i > 0) out += ' ';
                out += Flat(f.items[i]);
            }
            return out + Close(f);
        }
    }
    return "";
}

void Pretty(const Form& f, size_t indent, size_t width, std::string& out) {
    std::string flat = Flat(f);
    if (!IsSequence(f) || indent + flat.size() <= width) {
        out += flat;
        return;
    }
    // The head and the atoms and vectors after it stay on the first line, with a keyword's value; from the first
    // list on, each item goes on a line of its own.
    out += Open(f);
    size_t i = 0;
    for (; i < f.items.size(); ++i) {
        const Form& item = f.items[i];
        if (item.kind == FormKind::List && !(i > 0 && f.items[i - 1].kind == FormKind::Keyword)) break;
        if (i > 0) out += ' ';
        out += Flat(item);
    }
    for (; i < f.items.size(); ++i) {
        const Form& item = f.items[i];
        if (i > 0 && f.items[i - 1].kind == FormKind::Keyword) {
            out += ' ';
        } else {
            out += '\n';
            out.append(indent + 2, ' ');
        }
        Pretty(item, indent + 2, width, out);
    }
    out += Close(f);
}

}  // namespace

std::string PrintNumber(double value) {
    if (value == std::floor(value) && std::abs(value) < 1e15) return std::format("{}", (int64_t)value);
    // As a float: the engine's precision, so 0.2 * -2 prints as -0.4.
    char buffer[32];
    auto [end, ec] = std::to_chars(buffer, buffer + sizeof(buffer), (float)value);
    return std::string(buffer, end);
}

std::string Print(const Form& form, size_t width) {
    std::string out;
    Pretty(form, 0, width, out);
    return out;
}

std::string PrintShort(const Form& form, size_t maxLength) {
    std::string flat = Flat(form);
    if (flat.size() <= maxLength) return flat;
    // Cut at a space, so a word is not split.
    size_t cut = flat.rfind(' ', maxLength);
    if (cut == std::string::npos || cut == 0) cut = maxLength;
    return flat.substr(0, cut) + " ..." + (IsSequence(form) ? Close(form) : "");
}

}  // namespace slime
