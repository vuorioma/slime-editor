#pragma once

// SEAL's documentation: the spec, written here as blocks of text, with the tables of built-ins and math functions
// made from their registries and the output example made by the evaluator, so none of it can drift from the code.
// Rendered as plain text, for copying into a prompt, and as one HTML page.
//
// Text in blocks may mark `code`, **bold** and *italic*. A table cell's lines are separated by '\n'.

#include <string>
#include <vector>

namespace seal {

struct DocBlock {
    enum class Kind { Heading, Paragraph, List, Code, Table };
    Kind kind = Kind::Paragraph;
    int level = 0;                                // a heading's: 1 to 3
    std::string text;                             // a heading's, paragraph's or code block's
    std::vector<std::string> items;               // a list's
    std::vector<std::vector<std::string>> rows;   // a table's, the header first
};

// The spec. Throws Error if an example in it does not evaluate.
std::vector<DocBlock> Documentation();

// Its examples: the code blocks whose first line names a file ("; crate.seal"), by that name.
std::vector<std::pair<std::string, std::string>> DocExamples(const std::vector<DocBlock>& doc);

std::string RenderText(const std::vector<DocBlock>& doc, size_t width = 100);
std::string RenderHtml(const std::vector<DocBlock>& doc);

}  // namespace seal
