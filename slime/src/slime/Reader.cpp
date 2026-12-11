#include "slime/Reader.h"

#include "slime/Error.h"

#include <charconv>
#include <format>

namespace slime {

namespace {

bool IsSpace(char c) { return c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == ','; }
bool IsDelimiter(char c) { return IsSpace(c) || c == '(' || c == ')' || c == '[' || c == ']' || c == '{' || c == '}' || c == '"' || c == ';'; }
bool IsClose(char c) { return c == ')' || c == ']' || c == '}'; }
bool IsDigit(char c) { return c >= '0' && c <= '9'; }

class Reader {
public:
    Reader(std::string_view text, const std::string& file) : m_text(text), m_file(file) {}

    std::vector<Form> ReadAll() {
        std::vector<Form> forms;
        while (true) {
            SkipSpace();
            if (AtEnd()) return forms;
            char c = Peek();
            if (IsClose(c)) throw Error(ErrorKind::Syntax, Here(), std::format("a stray '{}'", c));
            forms.push_back(ReadForm());
        }
    }

private:
    std::string_view m_text;
    const std::string& m_file;
    size_t m_pos = 0;
    uint32_t m_line = 1;
    uint32_t m_column = 1;

    bool AtEnd() const { return m_pos >= m_text.size(); }
    char Peek() const { return m_text[m_pos]; }
    Location Here() const { return {m_file, m_line, m_column}; }

    char Next() {
        char c = m_text[m_pos++];
        if (c == '\n') {
            ++m_line;
            m_column = 1;
        } else {
            ++m_column;
        }
        return c;
    }

    void SkipSpace() {
        while (!AtEnd()) {
            char c = Peek();
            if (IsSpace(c)) {
                Next();
            } else if (c == ';') {
                while (!AtEnd() && Peek() != '\n') Next();
            } else {
                return;
            }
        }
    }

    Form ReadForm() {
        Location at = Here();
        char c = Peek();
        if (c == '(') return ReadSequence(')', at, FormKind::List);
        if (c == '[') return ReadSequence(']', at, FormKind::Vector);
        if (c == '{') return ReadSequence('}', at, FormKind::Map);
        if (c == '"') return ReadString(at);
        return ReadAtom(at);
    }

    // A list, a vector or a map.
    Form ReadSequence(char close, const Location& at, FormKind kind) {
        const char* what = kind == FormKind::Vector ? "vector" : kind == FormKind::Map ? "map" : "list";
        char open = kind == FormKind::Vector ? '[' : kind == FormKind::Map ? '{' : '(';
        Next();
        std::vector<Form> items;
        while (true) {
            SkipSpace();
            if (AtEnd()) throw Error(ErrorKind::Syntax, at, std::format("'{}' opened here is never closed", open));
            char c = Peek();
            if (IsClose(c)) {
                if (c != close)
                    throw Error(ErrorKind::Syntax, Here(), std::format("'{}' where '{}' closes the {} at line {}", c, close, what, at.line));
                Next();
                if (kind == FormKind::Map) return Form::Map(std::move(items), at);
                return kind == FormKind::Vector ? Form::Vector(std::move(items), at) : Form::List(std::move(items), at);
            }
            items.push_back(ReadForm());
        }
    }

    Form ReadString(const Location& at) {
        Next();
        std::string text;
        while (true) {
            if (AtEnd()) throw Error(ErrorKind::Syntax, at, "a string that is never closed");
            char c = Next();
            if (c == '"') return Form::String(std::move(text), at);
            if (c == '\\') {
                if (AtEnd()) throw Error(ErrorKind::Syntax, at, "a string that is never closed");
                char e = Next();
                switch (e) {
                    case 'n': text += '\n'; break;
                    case 't': text += '\t'; break;
                    case '"': text += '"'; break;
                    case '\\': text += '\\'; break;
                    default: throw Error(ErrorKind::Syntax, at, std::format("an unknown escape '\\{}' in a string", e));
                }
                continue;
            }
            text += c;
        }
    }

    Form ReadAtom(const Location& at) {
        size_t start = m_pos;
        while (!AtEnd() && !IsDelimiter(Peek())) Next();
        std::string_view token = m_text.substr(start, m_pos - start);

        if (token[0] == ':') {
            if (token.size() == 1) throw Error(ErrorKind::Syntax, at, "a ':' without a name");
            return Form::Keyword(std::string(token.substr(1)), at);
        }
        if (token[0] == '@') {
            if (token.size() == 1) throw Error(ErrorKind::Syntax, at, "an '@' without a slot's name");
            return Form::Slot(std::string(token.substr(1)), at);
        }
        if (token == "true") return Form::Bool(true, at);
        if (token == "false") return Form::Bool(false, at);
        // A number starts with a digit, or a sign or a point followed by one: 3, -1, .5, -.5, 1e3. A lone + or -
        // is a symbol.
        size_t first = (token[0] == '+' || token[0] == '-') ? 1 : 0;
        bool number = first < token.size() &&
                      (IsDigit(token[first]) || (token[first] == '.' && first + 1 < token.size() && IsDigit(token[first + 1])));
        if (number) return ReadNumber(token, at);
        return Form::Symbol(std::string(token), at);
    }

    static Form ReadNumber(std::string_view token, const Location& at) {
        std::string_view digits = token[0] == '+' ? token.substr(1) : token;
        bool isFloat = digits.find_first_of(".eE") != std::string_view::npos;
        const char* begin = digits.data();
        const char* end = digits.data() + digits.size();
        if (!isFloat) {
            int64_t value = 0;
            auto [ptr, ec] = std::from_chars(begin, end, value);
            if (ec == std::errc() && ptr == end) return Form::Int(value, at);
        } else {
            // from_chars takes no trailing point ("1."), so the point is given a zero after it.
            std::string text(digits);
            if (text.back() == '.') text += '0';
            double value = 0;
            auto [ptr, ec] = std::from_chars(text.data(), text.data() + text.size(), value);
            if (ec == std::errc() && ptr == text.data() + text.size()) return Form::Float(value, at);
        }
        throw Error(ErrorKind::Syntax, at, std::format("'{}' is not a number", token));
    }
};

}  // namespace

std::vector<Form> Read(std::string_view text, const std::string& file) { return Reader(text, file).ReadAll(); }

}  // namespace slime
