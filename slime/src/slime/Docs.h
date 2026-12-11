#pragma once

// Slime's documentation: the spec, written here as blocks of text, with the tables of built-ins and math functions
// made from their registries and its examples checked by the tests, so none of it can drift from the code.
// Rendered as an agent skill (Markdown with frontmatter), also for copying into a prompt, and as one HTML page.
//
// Text in blocks may mark `code`, **bold** and *italic*. A table cell's lines are separated by '\n'.

#include <string>
#include <vector>

namespace slime {

// What a built-in takes, under its row of a table: a row per argument, Argument, Type, Limits, Default and Meaning,
// the header first, and a last row naming what it works on.
struct DocArgs {
    std::string caption;                          // empty, or which form it is for: "On a profile"
    std::vector<std::vector<std::string>> rows;
    std::string also;                             // the shared arguments it takes as well, or empty
};

struct DocBlock {
    enum class Kind { Heading, Paragraph, List, Code, Table, Note };
    Kind kind = Kind::Paragraph;
    int level = 0;                                // a heading's: 1 to 3
    std::string text;                             // a heading's, paragraph's, note's or code block's
    std::vector<std::string> items;               // a list's
    std::vector<std::vector<std::string>> rows;   // a table's, the header first
    std::vector<std::vector<DocArgs>> args;       // a table of built-ins': each row's, after the header's (none)
};

// A material of the library (content/materials): the slot name that finds it, and its main function's doc string.
struct LibraryMaterial {
    std::string name;
    std::string doc;
};

// The spec, listing the library's materials. Throws Error if an example in it does not evaluate.
std::vector<DocBlock> Documentation(const std::vector<LibraryMaterial>& library = {});

// Its examples: the code blocks whose first line names a file ("; crate.slime"), by that name.
std::vector<std::pair<std::string, std::string>> DocExamples(const std::vector<DocBlock>& doc);

std::string RenderText(const std::vector<DocBlock>& doc);
std::string RenderHtml(const std::vector<DocBlock>& doc);

}  // namespace slime
