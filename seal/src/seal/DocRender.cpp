#include "seal/Docs.h"

#include <algorithm>
#include <cctype>
#include <format>

namespace seal {

namespace {

// --- Inline marks: `code`, **bold**, *italic*

struct Span {
    enum class Kind { Plain, Code, Bold, Italic };
    Kind kind;
    std::string text;
};

std::vector<Span> Spans(const std::string& text) {
    std::vector<Span> spans;
    std::string plain;
    auto flush = [&] {
        if (!plain.empty()) spans.push_back({Span::Kind::Plain, std::move(plain)});
        plain.clear();
    };
    size_t i = 0;
    while (i < text.size()) {
        if (text[i] == '`') {
            size_t end = text.find('`', i + 1);
            if (end != std::string::npos) {
                flush();
                spans.push_back({Span::Kind::Code, text.substr(i + 1, end - i - 1)});
                i = end + 1;
                continue;
            }
        } else if (text.compare(i, 2, "**") == 0) {
            size_t end = text.find("**", i + 2);
            if (end != std::string::npos) {
                flush();
                spans.push_back({Span::Kind::Bold, text.substr(i + 2, end - i - 2)});
                i = end + 2;
                continue;
            }
        } else if (text[i] == '*' && i + 1 < text.size() && text[i + 1] != ' ') {
            size_t end = text.find('*', i + 1);
            if (end != std::string::npos) {
                flush();
                spans.push_back({Span::Kind::Italic, text.substr(i + 1, end - i - 1)});
                i = end + 1;
                continue;
            }
        }
        plain += text[i++];
    }
    flush();
    return spans;
}

// --- Plain text: code keeps its backticks, which read well in a prompt; bold and italic lose their marks.

std::string PlainInline(const std::string& text) {
    std::string out;
    for (const Span& s : Spans(text)) {
        if (s.kind == Span::Kind::Code) out += "`" + s.text + "`";
        else if (s.kind == Span::Kind::Plain) out += s.text;
        else out += PlainInline(s.text);
    }
    return out;
}

// Words wrapped to width: the first line after first, the others after rest.
std::string Wrap(const std::string& text, size_t width, const std::string& first, const std::string& rest) {
    std::string out = first;
    size_t lineLength = first.size();
    bool lineEmpty = true;
    size_t i = 0;
    while (i < text.size()) {
        size_t end = text.find(' ', i);
        if (end == std::string::npos) end = text.size();
        std::string word = text.substr(i, end - i);
        i = end + 1;
        if (word.empty()) continue;
        if (!lineEmpty && lineLength + 1 + word.size() > width) {
            out += "\n" + rest;
            lineLength = rest.size();
            lineEmpty = true;
        }
        if (!lineEmpty) {
            out += ' ';
            ++lineLength;
        }
        out += word;
        lineLength += word.size();
        lineEmpty = false;
    }
    return out;
}

std::vector<std::string> Lines(const std::string& text) {
    std::vector<std::string> lines;
    size_t start = 0;
    while (true) {
        size_t end = text.find('\n', start);
        lines.push_back(text.substr(start, end == std::string::npos ? std::string::npos : end - start));
        if (end == std::string::npos) return lines;
        start = end + 1;
    }
}

std::string TextTable(const std::vector<std::vector<std::string>>& rows, size_t width) {
    // Aligned columns when every cell is one line and they fit; otherwise each row as its first cell, then the
    // other cells' lines below it, indented.
    std::vector<std::vector<std::string>> plain;
    bool oneLine = true;
    for (const auto& row : rows) {
        std::vector<std::string> cells;
        for (const std::string& cell : row) {
            cells.push_back(PlainInline(cell));
            if (cell.find('\n') != std::string::npos) oneLine = false;
        }
        plain.push_back(std::move(cells));
    }
    std::vector<size_t> widths(plain[0].size(), 0);
    for (const auto& row : plain)
        for (size_t k = 0; k < row.size(); ++k) widths[k] = std::max(widths[k], row[k].size());
    size_t total = 2 * (widths.size() - 1);
    for (size_t w : widths) total += w;
    std::string out;
    if (oneLine && total <= width) {
        for (size_t r = 0; r < plain.size(); ++r) {
            std::string line;
            for (size_t k = 0; k < plain[r].size(); ++k) {
                std::string cell = plain[r][k];
                if (k + 1 < plain[r].size()) cell.resize(widths[k], ' ');
                line += (k ? "  " : "") + cell;
            }
            out += line + "\n";
            if (r == 0) {
                std::string rule;
                for (size_t k = 0; k < widths.size(); ++k) rule += (k ? "  " : "") + std::string(widths[k], '-');
                out += rule + "\n";
            }
        }
        return out;
    }
    for (size_t r = 1; r < plain.size(); ++r) {
        for (const std::string& line : Lines(plain[r][0])) out += line + "\n";
        for (size_t k = 1; k < plain[r].size(); ++k)
            for (const std::string& line : Lines(plain[r][k]))
                if (!line.empty()) out += Wrap(line, width, "    ", "      ") + "\n";
        if (r + 1 < plain.size()) out += "\n";
    }
    return out;
}

// --- HTML

std::string Escape(const std::string& text) {
    std::string out;
    for (char c : text) {
        switch (c) {
            case '&': out += "&amp;"; break;
            case '<': out += "&lt;"; break;
            case '>': out += "&gt;"; break;
            case '"': out += "&quot;"; break;
            default: out += c;
        }
    }
    return out;
}

std::string HtmlInline(const std::string& text) {
    std::string out;
    for (const Span& s : Spans(text)) {
        switch (s.kind) {
            case Span::Kind::Plain: out += Escape(s.text); break;
            case Span::Kind::Code: out += "<code>" + Escape(s.text) + "</code>"; break;
            case Span::Kind::Bold: out += "<strong>" + HtmlInline(s.text) + "</strong>"; break;
            case Span::Kind::Italic: out += "<em>" + HtmlInline(s.text) + "</em>"; break;
        }
    }
    return out;
}

std::string HtmlCell(const std::string& text) {
    std::string out;
    std::vector<std::string> lines = Lines(text);
    for (size_t i = 0; i < lines.size(); ++i) out += (i ? "<br>" : "") + HtmlInline(lines[i]);
    return out;
}

std::string Slug(const std::string& text) {
    std::string out;
    for (char c : PlainInline(text)) {
        if (std::isalnum((unsigned char)c)) out += (char)std::tolower((unsigned char)c);
        else if (!out.empty() && out.back() != '-') out += '-';
    }
    while (!out.empty() && out.back() == '-') out.pop_back();
    return out;
}

constexpr const char* kStyle = R"css(
:root { --bg: #fdfcf9; --fg: #1f2328; --muted: #59636e; --line: #d8dee4; --code: #f0eee8; --accent: #0b6e4f; }
@media (prefers-color-scheme: dark) {
  :root { --bg: #15171a; --fg: #e6e6e3; --muted: #9aa1a8; --line: #30363d; --code: #22262b; --accent: #5cc8a1; }
}
* { box-sizing: border-box; }
body { margin: 0; background: var(--bg); color: var(--fg); font: 16px/1.6 -apple-system, "Segoe UI", system-ui, sans-serif; }
main { max-width: 64rem; margin: 0 auto; padding: 2rem 1rem 4rem; }
h1, h2, h3 { line-height: 1.25; margin: 2rem 0 0.75rem; }
h1 { font-size: 2rem; } h2 { font-size: 1.45rem; border-bottom: 1px solid var(--line); padding-bottom: 0.3rem; }
h3 { font-size: 1.15rem; }
a { color: var(--accent); }
code { font: 0.88em/1.5 ui-monospace, "Cascadia Code", Consolas, monospace; background: var(--code); padding: 0.1em 0.3em; border-radius: 4px; }
pre { background: var(--code); padding: 0.9rem 1rem; border-radius: 6px; overflow-x: auto; }
pre code { background: none; padding: 0; }
table { border-collapse: collapse; width: 100%; margin: 1rem 0; display: block; overflow-x: auto; }
th, td { text-align: left; vertical-align: top; padding: 0.45rem 0.7rem; border-bottom: 1px solid var(--line); }
th { color: var(--muted); font-weight: 600; }
td:first-child { white-space: nowrap; }
nav { border: 1px solid var(--line); border-radius: 6px; padding: 0.6rem 1rem; margin: 1.5rem 0; }
nav ul { margin: 0; padding-left: 1.2rem; } nav li { margin: 0.1rem 0; }
)css";

}  // namespace

std::string RenderText(const std::vector<DocBlock>& doc, size_t width) {
    std::string out;
    for (const DocBlock& b : doc) {
        if (!out.empty()) out += "\n";
        switch (b.kind) {
            case DocBlock::Kind::Heading: {
                std::string title = PlainInline(b.text);
                if (b.level == 1) {
                    std::string upper = title;
                    std::transform(upper.begin(), upper.end(), upper.begin(), [](unsigned char c) { return (char)std::toupper(c); });
                    out += upper + "\n" + std::string(title.size(), '=') + "\n";
                } else if (b.level == 2) {
                    out += title + "\n" + std::string(title.size(), '-') + "\n";
                } else {
                    out += title + "\n";
                }
                break;
            }
            case DocBlock::Kind::Paragraph: out += Wrap(PlainInline(b.text), width, "", "") + "\n"; break;
            case DocBlock::Kind::List:
                for (const std::string& item : b.items) out += Wrap(PlainInline(item), width, "- ", "  ") + "\n";
                break;
            case DocBlock::Kind::Code:
                for (const std::string& line : Lines(b.text)) out += (line.empty() ? "" : "    " + line) + "\n";
                break;
            case DocBlock::Kind::Table: out += TextTable(b.rows, width); break;
        }
    }
    return out;
}

std::string RenderHtml(const std::vector<DocBlock>& doc) {
    std::string body;
    std::string contents;
    std::string title;
    bool contentsPlaced = false;
    for (const DocBlock& b : doc) {
        switch (b.kind) {
            case DocBlock::Kind::Heading:
                if (title.empty()) title = PlainInline(b.text);
                if (b.level == 2) contents += std::format("<li><a href=\"#{}\">{}</a></li>", Slug(b.text), HtmlInline(b.text));
                // The contents go before the first heading after the title.
                if (!contentsPlaced && !body.empty() && b.level <= 2) {
                    body += "@CONTENTS@\n";
                    contentsPlaced = true;
                }
                body += std::format("<h{} id=\"{}\">{}</h{}>\n", b.level, Slug(b.text), HtmlInline(b.text), b.level);
                break;
            case DocBlock::Kind::Paragraph: body += "<p>" + HtmlInline(b.text) + "</p>\n"; break;
            case DocBlock::Kind::List:
                body += "<ul>";
                for (const std::string& item : b.items) body += "<li>" + HtmlInline(item) + "</li>";
                body += "</ul>\n";
                break;
            case DocBlock::Kind::Code: body += "<pre><code>" + Escape(b.text) + "</code></pre>\n"; break;
            case DocBlock::Kind::Table: {
                body += "<table><thead><tr>";
                for (const std::string& cell : b.rows[0]) body += "<th>" + HtmlCell(cell) + "</th>";
                body += "</tr></thead><tbody>";
                for (size_t r = 1; r < b.rows.size(); ++r) {
                    body += "<tr>";
                    for (const std::string& cell : b.rows[r]) body += "<td>" + HtmlCell(cell) + "</td>";
                    body += "</tr>";
                }
                body += "</tbody></table>\n";
                break;
            }
        }
    }
    size_t marker = body.find("@CONTENTS@\n");
    if (marker != std::string::npos) body.replace(marker, 11, "<nav><ul>" + contents + "</ul></nav>\n");
    return std::format("<!doctype html>\n<html lang=\"en\">\n<head>\n<meta charset=\"utf-8\">\n"
                       "<meta name=\"viewport\" content=\"width=device-width, initial-scale=1\">\n<title>{}</title>\n"
                       "<style>{}</style>\n</head>\n<body>\n<main>\n{}</main>\n</body>\n</html>\n",
                       Escape(title), kStyle, body);
}

}  // namespace seal
