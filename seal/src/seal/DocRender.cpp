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

// A built-in's arguments as lines of a cell: `:r` float, > 0, default 0.5: the radius; then what it works on. Each
// form after the first starts with its caption.
std::string ArgsText(const std::vector<DocArgs>& tables) {
    std::string out;
    auto line = [&](const std::string& text) { out += (out.empty() ? "" : "\n") + text; };
    for (const DocArgs& t : tables) {
        if (!t.caption.empty()) line(std::string(1, (char)std::tolower((unsigned char)t.caption[0])) + t.caption.substr(1) + ":");
        for (size_t r = 1; r < t.rows.size(); ++r) {
            const std::vector<std::string>& row = t.rows[r];
            if (row[0] == "*then*") {
                line("then " + row[1]);
                continue;
            }
            std::string fallback = row[3];
            if (fallback.size() > 1 && fallback.front() == '`' && fallback.back() == '`') fallback = fallback.substr(1, fallback.size() - 2);
            line(std::format("{} {}{}, default {}: {}", row[0], row[1], row[2].empty() ? "" : ", " + row[2], fallback, row[4]));
        }
        if (!t.also.empty()) line("also " + t.also);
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

// A table row of cells, each th or td.
std::string HtmlRow(const std::vector<std::string>& cells, const char* tag) {
    std::string out = "<tr>";
    for (const std::string& cell : cells) out += std::format("<{0}>{1}</{0}>", tag, HtmlCell(cell));
    return out + "</tr>";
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
.entry { margin: 2.2rem 0; }
.entry .head { display: flex; flex-wrap: wrap; align-items: baseline; column-gap: 1rem; margin-bottom: 0.6rem; }
.entry .form { white-space: nowrap; line-height: 2; }
.entry .form code { font-weight: 600; font-size: 0.95em; }
.entry .head p { flex: 1 1 22rem; margin: 0; }
.args { overflow-x: auto; border-left: 3px solid var(--line); margin-top: 0.4rem; }
.args table { display: table; table-layout: fixed; width: 100%; min-width: 34rem; margin: 0; font-size: 0.88em; }
.args th:nth-child(1), .args th:nth-child(2), .args th:nth-child(4) { width: 18%; }
.args th:nth-child(3) { width: 10%; }
.args th, .args td { padding: 0.2rem 0.6rem; border-bottom: 1px solid var(--line); overflow-wrap: anywhere; }
.args td:first-child { white-space: normal; }
.args tr:last-child td { border-bottom: none; }
.args th { font-weight: 600; font-size: 0.92em; }
.args td:nth-child(2) { color: var(--accent); }
.args p.also { margin: 0.2rem 0.6rem 0.1rem; font-size: 0.85em; color: var(--muted); }
.args caption { caption-side: top; text-align: left; color: var(--muted); font-weight: 600; padding: 0.3rem 0.6rem 0.1rem; }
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
            case DocBlock::Kind::Table: {
                if (b.args.empty()) {
                    out += TextTable(b.rows, width);
                    break;
                }
                // A table of built-ins: each row's arguments a cell of their own, a line apiece.
                std::vector<std::vector<std::string>> rows = b.rows;
                rows[0].push_back("Arguments");
                for (size_t r = 1; r < rows.size(); ++r) rows[r].push_back(ArgsText(b.args[r]));
                out += TextTable(rows, width);
                break;
            }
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
                if (b.args.empty()) {
                    body += "<table><thead>" + HtmlRow(b.rows[0], "th") + "</thead><tbody>";
                    for (size_t r = 1; r < b.rows.size(); ++r) body += HtmlRow(b.rows[r], "td");
                    body += "</tbody></table>\n";
                    break;
                }
                // A table of built-ins: each one its form, what it is, and a table of what it takes.
                for (size_t r = 1; r < b.rows.size(); ++r) {
                    body += "<section class=\"entry\"><div class=\"head\"><div class=\"form\">" + HtmlCell(b.rows[r][0]) + "</div>";
                    body += "<p>" + HtmlCell(b.rows[r][1]) + "</p></div>";
                    for (const DocArgs& t : b.args[r]) {
                        body += "<div class=\"args\"><table>";
                        if (!t.caption.empty()) body += "<caption>" + HtmlInline(t.caption) + "</caption>";
                        body += "<thead>" + HtmlRow(t.rows[0], "th") + "</thead><tbody>";
                        for (size_t k = 1; k < t.rows.size(); ++k) body += HtmlRow(t.rows[k], "td");
                        body += "</tbody></table>";
                        if (!t.also.empty()) body += "<p class=\"also\">Also " + HtmlInline(t.also) + "</p>";
                        body += "</div>";
                    }
                    body += "</section>\n";
                }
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
