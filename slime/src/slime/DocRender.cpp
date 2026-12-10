#include "slime/Docs.h"

#include "slime/Builtins.h"
#include "slime/Math.h"

#include <algorithm>
#include <cctype>
#include <format>
#include <map>
#include <set>

namespace slime {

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

// --- Plain text, for a prompt: as few tokens as it can, so markdown headings and code fences, no wrapping, a line per
// table row and a signature per built-in. Code keeps its backticks in prose; bold and italic lose their marks.

std::string PlainInline(const std::string& text) {
    std::string out;
    for (const Span& s : Spans(text)) {
        if (s.kind == Span::Kind::Code) out += "`" + s.text + "`";
        else if (s.kind == Span::Kind::Plain) out += s.text;
        else out += PlainInline(s.text);
    }
    return out;
}

// The text with every mark dropped, backticks too: for signatures and argument lines, which are all code.
std::string Bare(const std::string& text) {
    std::string out;
    for (const Span& s : Spans(text)) out += s.kind == Span::Kind::Plain || s.kind == Span::Kind::Code ? s.text : Bare(s.text);
    return out;
}

std::vector<std::string> Words(const std::string& text) {
    std::vector<std::string> words;
    for (size_t at = 0; at < text.size();) {
        size_t end = text.find(' ', at);
        if (end == std::string::npos) end = text.size();
        if (end > at) words.push_back(text.substr(at, end - at));
        at = end + 1;
    }
    return words;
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

// A table as a line per row, its cells separated by " | ", the header first. The shared arguments' "Taken by" column
// is left out: each built-in lists the shared arguments it takes.
std::string TextTable(const std::vector<std::vector<std::string>>& rows) {
    std::vector<bool> keep;
    for (const std::string& header : rows[0]) keep.push_back(header != "Taken by");
    std::string out;
    for (const auto& row : rows) {
        std::string line;
        for (size_t k = 0; k < row.size(); ++k) {
            if (!keep[k]) continue;
            std::string cell;
            for (const std::string& part : Lines(row[k]))
                if (!part.empty()) cell += (cell.empty() ? "" : "; ") + PlainInline(part);
            line += (line.empty() ? "" : " | ") + cell;
        }
        out += line + "\n";
    }
    return out;
}

// How the built-ins are listed, told once before the first of them.
constexpr const char* kSignatureKey =
    "Built-ins are listed as `(name :key default ... then)`: each keyword with its default if it has one, then what "
    "it takes with no keyword, required. `also` names the shared arguments it takes. Indented lines add what the "
    "default does not show: a type other than float, vec2, vec3 or bool; `constant`; a limit other than > 0 (`>= 0`, "
    "or `any sign`); and the meaning, told once for an argument many built-ins share.\n";

bool IsNumeric(const std::string& type) {
    if (type.find("direction") != std::string::npos) return false;
    return type == "float" || type == "int" || type == "vec2" || type == "vec3" || type.starts_with("float or") ||
           type == "vec2 or vec3" || type.find("list of them") != std::string::npos;
}

// What an argument's line notes beyond its signature: its type, unless the default shows it, and its limits.
std::string ArgNotes(const std::vector<std::string>& row) {
    std::string type = row[1];
    const std::string& limits = row[2];
    std::vector<std::string> notes;
    size_t list = type.find(", or a list of them");
    if (list != std::string::npos) {
        size_t start = type.starts_with("a ") ? 2 : 0;
        notes.push_back(type.substr(start, list - start) + " or a list of them");
    } else if (type != "float" && type != "vec2" && type != "vec3" && type != "bool" && type != Bare(row[0])) {
        notes.push_back(type);
    }
    if (limits.find(">= 0") != std::string::npos) notes.push_back(">= 0");
    else if (limits.find("> 0") == std::string::npos && IsNumeric(type)) notes.push_back("any sign");
    if (limits.find("constant") != std::string::npos) notes.push_back("constant");
    std::string out;
    for (size_t i = 0; i < notes.size(); ++i) out += (i ? ", " : " ") + notes[i];
    return out;
}

// What an argument means, or empty when it only names the argument, "the tube's thickness", or a convention says it.
std::string ArgMeaning(const std::vector<std::string>& row) {
    std::string meaning = Bare(row[4]);
    std::vector<std::string> words = Words(meaning);
    bool names = words.size() <= 3 && !words.empty() && (words[0] == "the" || words[0] == "a" || words[0] == "an");
    return names || meaning == "bottom to top" ? "" : meaning;
}

// A built-in's signature from its usage: each keyword followed by its default, the rest as the usage has it, a bare
// `...` named after what it takes; then the shared arguments it also takes.
std::string Signature(const std::string& usage, const DocArgs& t) {
    std::string bare = Bare(usage);
    std::vector<std::string> words = Words(bare.substr(1, bare.size() - 2));
    std::string out = "(" + words[0];
    std::string then;
    for (size_t r = 1; r < t.rows.size(); ++r) {
        const std::vector<std::string>& row = t.rows[r];
        if (row[0] == "*then*") {
            then = row[1];
            continue;
        }
        if (row[3] == "required") continue;
        out += " " + Bare(row[0]) + (row[3] == "none" ? "" : " " + Bare(row[3]));
    }
    std::vector<std::string> rest;
    for (size_t i = 1; i < words.size(); ++i)
        if (!words[i].starts_with(":")) rest.push_back(words[i]);
    if (rest.size() == 1 && rest[0] == "..." && !then.empty() && then.find(' ') == std::string::npos) rest[0] = then + "...";
    for (const std::string& word : rest) out += " " + word;
    out += ")";
    if (!t.also.empty()) {
        std::string also = Bare(t.also);
        for (const char* separator : {", ", " and "})
            for (size_t at; (at = also.find(separator)) != std::string::npos;) also.replace(at, std::string(separator).size(), " ");
        out += " also " + also;
    }
    return out;
}

// A built-in: its signatures, one per form, its description, then a line per argument the signature does not say all
// of: `:count int, constant: how many`. A second form's lines are only those that differ from the first's. A meaning
// told already, on an argument shared by many built-ins, is in seen, and not told again.
std::string BuiltinText(const std::vector<std::string>& row, const std::vector<DocArgs>& forms, std::set<std::string>& seen) {
    std::vector<std::string> usages = Lines(row[0]);
    std::string out;
    for (size_t f = 0; f < forms.size(); ++f) out += Signature(usages[f], forms[f]) + "\n";
    out += PlainInline(row[1]) + "\n";
    std::map<std::string, std::string> first;
    for (size_t f = 0; f < forms.size(); ++f) {
        for (size_t r = 1; r < forms[f].rows.size(); ++r) {
            const std::vector<std::string>& arg = forms[f].rows[r];
            if (arg[0] == "*then*") continue;
            std::string name = Bare(arg[0]), notes = ArgNotes(arg), meaning = ArgMeaning(arg);
            if (f == 0) first[name] = notes + meaning;
            else if (first[name] == notes + meaning) continue;
            if (!meaning.empty() && !seen.insert(name + notes + meaning).second) meaning.clear();
            if (notes.empty() && meaning.empty()) continue;
            out += "  " + std::string(f == 0 ? "" : "on a profile, ") + name + notes + (meaning.empty() ? "" : ": " + meaning) + "\n";
        }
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

bool IsNumber(const std::string& word) {
    size_t i = word[0] == '-' || word[0] == '+' ? 1 : 0;
    if (i < word.size() && word[i] == '.') ++i;
    return i < word.size() && std::isdigit((unsigned char)word[i]);
}

// Slime as HTML, each token marked for its color: comments, strings, keywords, numbers, and what a call calls, a
// special form, a built-in or a math function; brackets muted.
std::string Highlight(const std::string& code) {
    std::string out;
    auto span = [&](const char* kind, const std::string& text) { out += std::format("<span class=\"{}\">{}</span>", kind, Escape(text)); };
    auto delimiter = [](char c) { return std::isspace((unsigned char)c) || std::string_view("()[]{}\";").find(c) != std::string_view::npos; };
    bool head = false;  // the next word is what a call calls
    for (size_t i = 0; i < code.size();) {
        char c = code[i];
        if (c == ';') {
            size_t end = std::min(code.find('\n', i), code.size());
            span("c", code.substr(i, end - i));
            i = end;
        } else if (c == '"') {
            size_t end = std::min(code.find('"', i + 1), code.size() - 1) + 1;
            span("s", code.substr(i, end - i));
            i = end;
            head = false;
        } else if (std::string_view("()[]{}").find(c) != std::string_view::npos) {
            span("p", std::string(1, c));
            head = c == '(';
            ++i;
        } else if (std::isspace((unsigned char)c)) {
            out += c;
            ++i;
        } else {
            size_t end = i;
            while (end < code.size() && !delimiter(code[end])) ++end;
            std::string word = code.substr(i, end - i);
            const char* kind = nullptr;
            if (word[0] == ':') kind = "k";
            else if (IsNumber(word) || word == "true" || word == "false" || word == "pi") kind = "n";
            else if (head && (word == "def" || word == "defn" || word == "fn" || word == "let" || word == "for" || word == "if" ||
                              word == "pick" || word == "range" || word == "->" || word == "->>" || word == "get" || word == "merge"))
                kind = "f";
            else if (head && !FindNodes(word).empty()) kind = "b";
            else if (head && IsMathFunction(word)) kind = "m";
            if (kind) span(kind, word);
            else out += Escape(word);
            head = false;
            i = end;
        }
    }
    return out;
}

std::string HtmlInline(const std::string& text);

std::string HtmlSpan(const Span& s) {
    switch (s.kind) {
        // Short code never breaks across lines: round-cone, (- x).
        case Span::Kind::Code:
            return std::string(s.text.size() <= 16 ? "<code class=\"w\">" : "<code>") + Highlight(s.text) + "</code>";
        case Span::Kind::Bold: return "<strong>" + HtmlInline(s.text) + "</strong>";
        case Span::Kind::Italic: return "<em>" + HtmlInline(s.text) + "</em>";
        default: return Escape(s.text);
    }
}

std::string HtmlInline(const std::string& text) {
    std::string out;
    for (const Span& s : Spans(text)) out += HtmlSpan(s);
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
:root {
  --bg: #f7f6f2; --surface: #ffffff; --fg: #1c2023; --muted: #5f6870; --faint: #8a929a; --line: #e3e0d8;
  --code: #f1efe9; --accent: #23824a; --accent-soft: #e3f2e7; --accent-line: #b9dcc4;
  --note: #fff7e0; --note-line: #ecd48a; --note-fg: #6b5112;
  --t-comment: #8a929a; --t-string: #a5571a; --t-key: #1f6fa8; --t-num: #8f3fa6; --t-form: #b5254d; --t-built: #23824a;
  --t-math: #4b5bb0; --t-paren: #9aa1a8;
  --shadow: 0 1px 2px rgba(20, 30, 25, 0.05), 0 4px 16px rgba(20, 30, 25, 0.04);
}
@media (prefers-color-scheme: dark) {
  :root {
    --bg: #111315; --surface: #181b1e; --fg: #e8e7e2; --muted: #a0a8b0; --faint: #747c84; --line: #2a2f34;
    --code: #1e2226; --accent: #6fd391; --accent-soft: #1b2a21; --accent-line: #2f5a3d;
    --note: #2a2516; --note-line: #5c4d22; --note-fg: #e8d39a;
    --t-comment: #737c85; --t-string: #e3a56f; --t-key: #7cc0ec; --t-num: #d29be6; --t-form: #f07f9b; --t-built: #6fd391;
    --t-math: #a3aef0; --t-paren: #6b737b;
    --shadow: none;
  }
}
* { box-sizing: border-box; }
html { -webkit-text-size-adjust: 100%; }
body { margin: 0; background: var(--bg); color: var(--fg); font: 16px/1.65 -apple-system, "Segoe UI", system-ui, sans-serif;
  display: grid; grid-template-columns: 16rem minmax(0, 52rem); justify-content: center; column-gap: 4rem; padding: 0 1.5rem; }
main { padding: 3rem 0 6rem; min-width: 0; }
a { color: var(--accent); text-underline-offset: 0.15em; }
p, ul { margin: 0 0 1rem; }
strong { font-weight: 650; }
[id] { scroll-margin-top: 1.5rem; }

/* Headings */
h1, h2, h3 { line-height: 1.2; letter-spacing: -0.015em; font-weight: 700; }
h2 { font-size: 1.4rem; margin: 2.8rem 0 0.9rem; }
h3 { font-size: 1.1rem; margin: 2rem 0 0.7rem; }
header.part { margin: 5rem 0 1.5rem; padding-top: 2.5rem; border-top: 1px solid var(--line); }
header.part h1 { font-size: 2.2rem; margin: 0; }
.eyebrow { display: block; font-size: 0.78rem; font-weight: 700; letter-spacing: 0.12em; text-transform: uppercase;
  color: var(--accent); margin-bottom: 0.5rem; }

/* The title */
header.hero { padding: 1rem 0 2rem; }
header.hero h1 { font-size: 2.9rem; letter-spacing: -0.03em; margin: 0 0 1.1rem; }
header.hero h1 .ext { color: var(--accent); }
header.hero .lead { font-size: 1.2rem; line-height: 1.6; color: var(--fg); max-width: 42rem; }
header.hero .meta { color: var(--muted); font-size: 0.92rem; display: flex; align-items: center; gap: 0.6rem; }
.badge { display: inline-block; background: var(--accent-soft); color: var(--accent); border: 1px solid var(--accent-line);
  border-radius: 999px; padding: 0.05rem 0.65rem; font-weight: 650; font-size: 0.85rem; }

/* Inline code and highlighted code */
code { font: 0.86em/1.5 ui-monospace, "Cascadia Code", "SF Mono", Consolas, monospace; font-variant-ligatures: none;
  background: var(--code); padding: 0.12em 0.35em; border-radius: 5px; }
.c { color: var(--t-comment); font-style: italic; } .s { color: var(--t-string); } .k { color: var(--t-key); }
.n { color: var(--t-num); } .f { color: var(--t-form); font-weight: 600; } .b { color: var(--t-built); font-weight: 600; }
.m { color: var(--t-math); } .p { color: var(--t-paren); }
code.w { white-space: nowrap; }
figure.code { margin: 1.2rem 0 1.6rem; background: var(--surface); border: 1px solid var(--line); border-radius: 10px;
  overflow: hidden; box-shadow: var(--shadow); position: relative; }
figure.code figcaption { display: flex; align-items: center; gap: 0.5rem; padding: 0.45rem 0.9rem; font-size: 0.8rem;
  color: var(--muted); border-bottom: 1px solid var(--line); background: var(--code); }
figure.code figcaption::before { content: ""; width: 0.55rem; height: 0.55rem; border-radius: 50%; background: var(--accent); }
figure.code pre { margin: 0; padding: 1rem 1.1rem; overflow-x: auto; }
figure.code pre code { background: none; padding: 0; font-size: 0.84rem; line-height: 1.6; }
figure.code button.copy { position: absolute; top: 0.4rem; right: 0.5rem; font: 600 0.72rem system-ui, sans-serif;
  color: var(--muted); background: var(--surface); border: 1px solid var(--line); border-radius: 6px; padding: 0.2rem 0.55rem;
  cursor: pointer; opacity: 0; transition: opacity 0.15s; }
figure.code:hover button.copy, figure.code button.copy:focus { opacity: 1; }
figure.code button.copy.done { color: var(--accent); border-color: var(--accent-line); }

/* Notes and rules */
aside.note { display: flex; gap: 0.8rem; margin: 1.3rem 0 1.6rem; padding: 0.85rem 1rem; background: var(--note);
  border: 1px solid var(--note-line); border-radius: 10px; }
aside.note::before { content: "!"; flex: none; width: 1.4rem; height: 1.4rem; border-radius: 50%; background: var(--note-line);
  color: var(--note-fg); font-weight: 800; font-size: 0.85rem; display: grid; place-items: center; margin-top: 0.1rem; }
aside.note p { margin: 0; }
ul.rules { list-style: none; padding: 0; display: grid; gap: 0.6rem; margin: 1rem 0 1.6rem; }
ul.rules li { background: var(--surface); border: 1px solid var(--line); border-left: 3px solid var(--accent);
  border-radius: 8px; padding: 0.65rem 0.95rem; }
ul.rules li > strong:first-child { color: var(--fg); }

/* Tables */
.table { overflow-x: auto; margin: 1.2rem 0 1.6rem; background: var(--surface); border: 1px solid var(--line); border-radius: 10px;
  box-shadow: var(--shadow); }
table { border-collapse: collapse; width: 100%; font-size: 0.93rem; }
th, td { text-align: left; vertical-align: top; padding: 0.55rem 0.85rem; border-bottom: 1px solid var(--line); }
tbody tr:last-child td { border-bottom: none; }
th { font-size: 0.74rem; font-weight: 700; text-transform: uppercase; letter-spacing: 0.06em; color: var(--muted);
  background: var(--code); }
td:first-child { white-space: nowrap; }

/* Built-in entries */
.entry { margin: 1.1rem 0; background: var(--surface); border: 1px solid var(--line); border-radius: 12px; box-shadow: var(--shadow);
  overflow: hidden; }
.entry > header { padding: 0.75rem 1rem 0.2rem; display: flex; flex-direction: column; gap: 0.15rem; }
.entry > header code { background: none; padding: 0; font-size: 0.95rem; }
.entry .desc { padding: 0 1rem 0.85rem; margin: 0; color: var(--fg); }
.entry .desc > em:first-child { font-style: normal; font-size: 0.72rem; font-weight: 700; letter-spacing: 0.05em;
  text-transform: uppercase; color: var(--accent); background: var(--accent-soft); border-radius: 999px; padding: 0.1rem 0.5rem;
  margin-right: 0.35rem; vertical-align: 0.1em; }
.args { border-top: 1px solid var(--line); overflow-x: auto; }
.args table { table-layout: fixed; min-width: 36rem; font-size: 0.84rem; }
.args th { background: transparent; padding: 0.45rem 0.85rem 0.3rem; }
.args td { padding: 0.35rem 0.85rem; overflow-wrap: anywhere; }
.args th:nth-child(1) { width: 18%; } .args th:nth-child(2) { width: 20%; } .args th:nth-child(3) { width: 11%; }
.args th:nth-child(4) { width: 16%; }
.args td:first-child { white-space: normal; }
.args td:first-child code { color: var(--t-key); }
.args td:nth-child(2) { color: var(--muted); }
.args caption { caption-side: top; text-align: left; color: var(--muted); font-size: 0.78rem; font-weight: 700;
  text-transform: uppercase; letter-spacing: 0.06em; padding: 0.6rem 0.85rem 0; }
.args p.also { margin: 0; padding: 0.45rem 0.85rem 0.6rem; font-size: 0.82rem; color: var(--muted); border-top: 1px dashed var(--line); }

/* Navigation */
nav.tree { position: sticky; top: 0; height: 100vh; overflow-y: auto; padding: 2.5rem 1.25rem 3rem 0; font-size: 0.87rem;
  border-right: 1px solid var(--line); scrollbar-width: thin; }
nav.tree > details { margin-bottom: 1.4rem; }
nav.tree > details > summary { list-style: none; margin-bottom: 0.6rem; }
nav.tree > details > summary::-webkit-details-marker { display: none; }
nav.tree > details:first-child > summary a { font-weight: 750; font-size: 0.98rem; color: var(--fg); padding: 0; }
nav.tree > details:first-child > summary a .ext { color: var(--accent); }
nav.tree > details.index > summary { font-size: 0.72rem; font-weight: 700; text-transform: uppercase; letter-spacing: 0.1em;
  color: var(--muted); padding-left: 0.4rem; }
nav.tree ul { list-style: none; margin: 0; padding-left: 0.85rem; }
nav.tree > details > ul { padding-left: 0; }
nav.tree li { margin: 0.05rem 0; }
nav.tree summary { cursor: pointer; }
nav.tree summary::marker { color: var(--faint); }
nav.tree a { color: var(--muted); text-decoration: none; display: inline-block; padding: 0.1rem 0.4rem; border-radius: 5px; }
nav.tree a:hover { color: var(--fg); background: var(--code); }
nav.tree a.current { color: var(--accent); background: var(--accent-soft); font-weight: 650; }
nav.tree .num { display: inline-block; min-width: 1.1rem; color: var(--faint); font-variant-numeric: tabular-nums; }
nav.tree code { background: none; padding: 0; }
nav.tree p.names { margin: 0; padding-left: 0.4rem; line-height: 1.75; }
nav.tree p.names a { display: inline; padding: 0; white-space: nowrap; color: var(--accent); }
nav.tree p.names a:hover { background: none; text-decoration: underline; }
nav.tree p.names a.current { background: var(--accent-soft); }

@media (max-width: 64rem) {
  body { display: block; padding: 0; }
  main { padding: 2rem 1rem 4rem; }
  nav.tree { position: static; height: auto; border-right: none; border-bottom: 1px solid var(--line); padding: 0.9rem 1rem; }
  nav.tree > details { margin-bottom: 0.5rem; }
  nav.tree > details > summary { list-style: revert; margin-bottom: 0; }
  nav.tree > details[open] > summary { margin-bottom: 0.6rem; }
  header.hero h1 { font-size: 2.1rem; }
  header.part h1 { font-size: 1.8rem; }
  header.part { margin-top: 3.5rem; }
}
)css";

// The navigation tree follows the reader: the link of the section or built-in in view is marked, its branch opened and
// scrolled into the tree's view. On a narrow screen, where the tree sits above the text, it starts closed. Each code
// block gets a button that copies it.
constexpr const char* kScript = R"js(
(() => {
  const nav = document.querySelector('nav.tree');
  const roots = [...nav.querySelectorAll(':scope > details')];
  const narrow = matchMedia('(max-width: 64rem)');
  if (narrow.matches) roots.forEach(r => r.open = false);
  const links = new Map();
  nav.querySelectorAll('a[href^="#"]').forEach(a => links.set(a.getAttribute('href').slice(1), a));
  const targets = [...links.keys()].map(id => document.getElementById(id)).filter(Boolean);
  let current = null, pending = false;
  function update() {
    pending = false;
    let found = null;
    for (const t of targets) {
      if (t.getBoundingClientRect().top > 80) break;
      found = t;
    }
    const a = found ? links.get(found.id) : null;
    if (a === current) return;
    if (current) current.classList.remove('current');
    current = a;
    if (!a) return;
    a.classList.add('current');
    if (narrow.matches) return;
    for (let d = a.closest('details'); d && !roots.includes(d); d = d.parentElement.closest('details')) d.open = true;
    const r = a.getBoundingClientRect(), n = nav.getBoundingClientRect();
    if (r.top < n.top || r.bottom > n.bottom) a.scrollIntoView({block: 'center'});
  }
  addEventListener('scroll', () => { if (!pending) { pending = true; requestAnimationFrame(update); } }, {passive: true});
  update();
  document.querySelectorAll('figure.code').forEach(f => {
    const b = document.createElement('button');
    b.className = 'copy';
    b.type = 'button';
    b.textContent = 'Copy';
    b.addEventListener('click', async () => {
      try {
        await navigator.clipboard.writeText(f.querySelector('pre').innerText);
        b.textContent = 'Copied';
        b.classList.add('done');
      } catch (e) {
        b.textContent = 'Select and copy';
      }
      setTimeout(() => { b.textContent = 'Copy'; b.classList.remove('done'); }, 1500);
    });
    f.appendChild(b);
  });
})();
)js";

// One place the navigation tree links to: a heading, by its level, or a built-in, a level below the headings.
struct NavItem {
    int level = 1;
    std::string id;
    std::string label;  // HTML
};

// The items from i on that are deeper than parent, nested by level: a branch a <details>, open for the parts.
std::string NavTree(const std::vector<NavItem>& items, size_t& i, int parent) {
    std::string out = "<ul>";
    while (i < items.size() && items[i].level > parent) {
        const NavItem& item = items[i++];
        std::string link = std::format("<a href=\"#{}\">{}</a>", item.id, item.label);
        if (i < items.size() && items[i].level > item.level) {
            std::string children = NavTree(items, i, item.level);
            out += std::format("<li><details{}><summary>{}</summary>{}</details></li>", item.level == 1 ? " open" : "", link, children);
        } else {
            out += "<li>" + link + "</li>";
        }
    }
    return out + "</ul>";
}

// A built-in in the index beside the contents.
struct IndexItem {
    std::string id;
    std::string name;
};

// The index: every built-in's name, a link apiece, in alphabetical order, one run of text a space apart.
std::string NavIndex(std::vector<IndexItem> items) {
    std::stable_sort(items.begin(), items.end(), [](const IndexItem& a, const IndexItem& b) { return a.name < b.name; });
    std::string out = "<p class=\"names\">";
    for (size_t i = 0; i < items.size(); ++i)
        out += std::format("{}<a href=\"#{}\"><code>{}</code></a>", i ? " " : "", items[i].id, Escape(items[i].name));
    return out + "</p>";
}

// A built-in's name, from its form: (sphere :r) is sphere.
std::string FormName(const std::string& form) {
    std::string plain = PlainInline(form);
    size_t start = plain.find('(');
    if (start == std::string::npos) return {};
    size_t end = plain.find_first_of(" )\n", start + 1);
    return plain.substr(start + 1, end == std::string::npos ? std::string::npos : end - start - 1);
}

// A part's heading split in two: "Part 2: Shapes" is "Part 2" and "Shapes". Any other heading has no part.
std::pair<std::string, std::string> PartOf(const std::string& heading) {
    size_t colon = heading.find(": ");
    if (!heading.starts_with("Part ") || colon == std::string::npos) return {"", heading};
    return {heading.substr(0, colon), heading.substr(colon + 2)};
}

// A title with its file extension set apart, for color: "... (.slime)" ends in a span.
std::string TitleHtml(const std::string& title) {
    size_t open = title.rfind(" (");
    if (open == std::string::npos || title.back() != ')') return Escape(title);
    return Escape(title.substr(0, open)) + " <span class=\"ext\">" + Escape(title.substr(open + 1)) + "</span>";
}

// A list of rules, each item opening with a bold lead: **Meters, full sizes.** ...
bool IsRules(const DocBlock& b) {
    return !b.items.empty() && std::all_of(b.items.begin(), b.items.end(), [](const std::string& s) { return s.starts_with("**"); });
}

// A code block as a card: a first line naming the file, "; crate.slime", becomes its caption.
std::string CodeHtml(const std::string& text) {
    std::string caption, code = text;
    size_t end = text.find('\n');
    std::string first = text.substr(0, end);
    if (first.starts_with("; ") && first.ends_with(".slime") && end != std::string::npos) {
        caption = first.substr(2);
        code = text.substr(end + 1);
    }
    std::string out = "<figure class=\"code\">";
    if (!caption.empty()) out += "<figcaption>" + Escape(caption) + "</figcaption>";
    return out + "<pre><code>" + Highlight(code) + "</code></pre></figure>\n";
}

}  // namespace

std::string RenderText(const std::vector<DocBlock>& doc) {
    // The frontmatter that makes the file an agent skill: its name, and when an agent should load it.
    std::string out =
        "---\n"
        "name: slime\n"
        "description: The Slime language reference (shapes, operations and materials in .slime files) and how to build a\n"
        "  scene live in the Slime editor. Use when writing, editing or debugging a .slime file, or building a scene.\n"
        "---\n";
    bool keyed = false;
    std::set<std::string> seen;
    for (const DocBlock& b : doc) {
        if (!out.empty()) out += "\n";
        switch (b.kind) {
            case DocBlock::Kind::Heading: out += std::string(b.level, '#') + " " + PlainInline(b.text) + "\n"; break;
            case DocBlock::Kind::Paragraph: out += PlainInline(b.text) + "\n"; break;
            case DocBlock::Kind::Note: out += "Note: " + PlainInline(b.text) + "\n"; break;
            case DocBlock::Kind::List:
                for (const std::string& item : b.items) out += "- " + PlainInline(item) + "\n";
                break;
            case DocBlock::Kind::Code: out += "```\n" + b.text + "\n```\n"; break;
            case DocBlock::Kind::Table: {
                if (b.args.empty()) {
                    out += TextTable(b.rows);
                    break;
                }
                // A table of built-ins: the key to their signatures before the first.
                if (!keyed) out += PlainInline(kSignatureKey) + "\n";
                keyed = true;
                for (size_t r = 1; r < b.rows.size(); ++r) out += (r > 1 ? "\n" : "") + BuiltinText(b.rows[r], b.args[r], seen);
                break;
            }
        }
    }
    return out;
}

std::string RenderHtml(const std::vector<DocBlock>& doc) {
    std::string body;
    std::string title;
    std::string titleId;
    std::vector<NavItem> nav;
    // Ids are unique: a second "Curves" is curves-2.
    std::map<std::string, int> used;
    auto unique = [&](const std::string& slug) {
        int n = ++used[slug];
        return n == 1 ? slug : std::format("{}-{}", slug, n);
    };
    std::vector<IndexItem> index;
    // The title's header holds the paragraphs right after it: the lead, then the version.
    bool hero = false;
    int heroParagraphs = 0;
    auto closeHero = [&] {
        if (hero) body += "</header>\n";
        hero = false;
    };
    for (const DocBlock& b : doc) {
        if (b.kind != DocBlock::Kind::Paragraph) closeHero();
        switch (b.kind) {
            case DocBlock::Kind::Heading: {
                std::string id = unique(Slug(b.text));
                // The title heads the tree; every other heading is in it, a part's by its number and name.
                if (title.empty()) {
                    title = PlainInline(b.text);
                    titleId = id;
                    body += std::format("<header class=\"hero\"><h1 id=\"{}\">{}</h1>\n", id, TitleHtml(title));
                    hero = true;
                    break;
                }
                auto [part, name] = PartOf(PlainInline(b.text));
                if (b.level == 1 && !part.empty()) {
                    nav.push_back({1, id, std::format("<span class=\"num\">{}</span> {}", Escape(part.substr(5)), Escape(name))});
                    body += std::format("<header class=\"part\"><h1 id=\"{}\"><span class=\"eyebrow\">{}</span>{}</h1></header>\n", id,
                                        Escape(part), Escape(name));
                    break;
                }
                nav.push_back({b.level, id, HtmlInline(b.text)});
                body += std::format("<h{} id=\"{}\">{}</h{}>\n", b.level, id, HtmlInline(b.text), b.level);
                break;
            }
            case DocBlock::Kind::Paragraph:
                if (hero) {
                    // The version line: its bold lead a badge.
                    if (heroParagraphs++ == 0) {
                        body += "<p class=\"lead\">" + HtmlInline(b.text) + "</p>\n";
                    } else {
                        std::vector<Span> spans = Spans(b.text);
                        std::string meta;
                        for (const Span& s : spans) {
                            std::string badge = s.text.ends_with(".") ? s.text.substr(0, s.text.size() - 1) : s.text;
                            meta += s.kind == Span::Kind::Bold ? "<span class=\"badge\">" + HtmlInline(badge) + "</span>" : HtmlSpan(s);
                        }
                        body += "<p class=\"meta\">" + meta + "</p>\n";
                    }
                    break;
                }
                body += "<p>" + HtmlInline(b.text) + "</p>\n";
                break;
            case DocBlock::Kind::Note: body += "<aside class=\"note\"><p>" + HtmlInline(b.text) + "</p></aside>\n"; break;
            case DocBlock::Kind::List:
                body += IsRules(b) ? "<ul class=\"rules\">" : "<ul>";
                for (const std::string& item : b.items) body += "<li>" + HtmlInline(item) + "</li>";
                body += "</ul>\n";
                break;
            case DocBlock::Kind::Code: body += CodeHtml(b.text); break;
            case DocBlock::Kind::Table: {
                if (b.args.empty()) {
                    body += "<div class=\"table\"><table><thead>" + HtmlRow(b.rows[0], "th") + "</thead><tbody>";
                    for (size_t r = 1; r < b.rows.size(); ++r) body += HtmlRow(b.rows[r], "td");
                    body += "</tbody></table></div>\n";
                    break;
                }
                // A table of built-ins: each one a card, its forms, what it is, and a table of what it takes.
                for (size_t r = 1; r < b.rows.size(); ++r) {
                    std::string name = FormName(b.rows[r][0]);
                    std::string id = unique("builtin-" + Slug(name));
                    index.push_back({id, name});
                    body += std::format("<section class=\"entry\" id=\"{}\"><header>", id);
                    for (const std::string& line : Lines(b.rows[r][0])) body += HtmlInline(line);
                    body += "</header><p class=\"desc\">" + HtmlCell(b.rows[r][1]) + "</p>";
                    for (const DocArgs& t : b.args[r]) {
                        body += "<div class=\"args\"><table>";
                        if (!t.caption.empty()) body += "<caption>" + HtmlInline(t.caption) + "</caption>";
                        body += "<thead>" + HtmlRow(t.rows[0], "th") + "</thead><tbody>";
                        for (size_t k = 1; k < t.rows.size(); ++k) body += HtmlRow(t.rows[k], "td");
                        body += "</tbody></table>";
                        if (!t.also.empty()) body += "<p class=\"also\">Also takes " + HtmlInline(t.also) + "</p>";
                        body += "</div>";
                    }
                    body += "</section>\n";
                }
                break;
            }
        }
    }
    closeHero();
    // The navigation tree beside the text: the title, then the parts and their sections; below them, every built-in.
    size_t first = 0;
    std::string tree = std::format("<nav class=\"tree\" aria-label=\"Contents\"><details open><summary><a href=\"#{}\">{}</a></summary>{}</details>"
                                   "<details class=\"index\" open><summary>Built-in functions</summary>{}</details></nav>\n",
                                   titleId, TitleHtml(title), NavTree(nav, first, 0), NavIndex(index));
    return std::format("<!doctype html>\n<html lang=\"en\">\n<head>\n<meta charset=\"utf-8\">\n"
                       "<meta name=\"viewport\" content=\"width=device-width, initial-scale=1\">\n"
                       "<meta name=\"color-scheme\" content=\"light dark\">\n<title>{}</title>\n"
                       "<style>{}</style>\n</head>\n<body>\n{}<main>\n{}</main>\n<script>{}</script>\n</body>\n</html>\n",
                       Escape(title), kStyle, tree, body, kScript);
}

}  // namespace slime
