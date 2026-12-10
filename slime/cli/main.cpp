// slime.exe: prints a Slime file's evaluated output, or its error; or writes the docs.
//
//     slime crate.slime [--width N]
//     slime crate.slime --slang          the Slang shape the engine compiles from it
//     slime crate.slime --parts          each part's module, as the renderer compiles them apart
//     slime --docs DIR [--check]     SKILL.md and slime.html in DIR; --check writes nothing and fails if they differ
//     slime --version                the language's version

#include "slime/Docs.h"
#include "slime/Error.h"
#include "slime/Evaluator.h"
#include "slime/Printer.h"
#include "slime/SlangShape.h"
#include "slime/Version.h"

#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <string>

namespace {

int Docs(const std::string& dir, bool check) {
    std::vector<slime::DocBlock> doc = slime::Documentation();
    const std::pair<const char*, std::string> files[] = {{"SKILL.md", slime::RenderText(doc)}, {"slime.html", slime::RenderHtml(doc)}};
    int stale = 0;
    for (const auto& [name, text] : files) {
        std::filesystem::path path = std::filesystem::path(dir) / name;
        std::ifstream in(path, std::ios::binary);
        std::string current = in ? std::string(std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>()) : std::string();
        // Git may have given the file CRLF line ends.
        std::erase(current, '\r');
        if (in && current == text) continue;
        if (check) {
            fprintf(stderr, "%s is out of date: run slime --docs %s\n", path.string().c_str(), dir.c_str());
            ++stale;
            continue;
        }
        in.close();
        std::ofstream out(path, std::ios::binary);
        out << text;
        if (!out) {
            fprintf(stderr, "%s: cannot write\n", path.string().c_str());
            return 1;
        }
        printf("wrote %s\n", path.string().c_str());
    }
    return stale ? 1 : 0;
}

}  // namespace

int main(int argc, char** argv) {
    std::string path;
    std::string docs;
    bool check = false;
    bool slang = false;
    bool parts = false;
    size_t width = 100;
    bool usage = argc < 2;
    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "--version") {
            printf("Slime %d\n", slime::kLanguageVersion);
            return 0;
        }
        if (arg == "--docs" && i + 1 < argc) {
            docs = argv[++i];
        } else if (arg == "--slang") {
            slang = true;
        } else if (arg == "--parts") {
            parts = true;
        } else if (arg == "--check") {
            check = true;
        } else if (arg == "--width" && i + 1 < argc) {
            width = (size_t)std::strtoul(argv[++i], nullptr, 10);
        } else if (path.empty() && arg[0] != '-') {
            path = arg;
        } else {
            usage = true;
        }
    }
    if (usage || docs.empty() == path.empty()) {
        fprintf(stderr, "usage: slime <file.slime> [--width N | --slang | --parts]\n       slime --docs DIR [--check]\n"
                        "       slime --version\n");
        return 2;
    }
    try {
        if (!docs.empty()) return Docs(docs, check);
        std::vector<slime::Warning> warnings;
        slime::Form output = slime::Evaluate(path, slime::ReadFile, &warnings);
        for (const slime::Warning& w : warnings) fprintf(stderr, "%s\n", w.Text().c_str());
        if (slang) printf("%s", slime::GenerateSlang(output, path).source.c_str());
        else if (parts)
            for (const std::string& part : slime::GenerateSlang(output, path).partSources) printf("%s\n", part.c_str());
        else printf("%s\n", slime::Print(output, width).c_str());
    } catch (const slime::Error& e) {
        fprintf(stderr, "%s\n", e.what());
        return 1;
    }
    return 0;
}
