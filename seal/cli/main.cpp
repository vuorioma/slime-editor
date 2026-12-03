// seal.exe: prints a SEAL file's evaluated output, or its error; or writes the docs.
//
//     seal crate.seal [--width N] [--const NAME=VALUE ...]
//     seal crate.seal --slang          the Slang shape the engine compiles from it
//     seal --docs DIR [--check]     seal.txt and seal.html in DIR; --check writes nothing and fails if they differ
//     seal --version                the language's version

#include "seal/Docs.h"
#include "seal/Error.h"
#include "seal/Evaluator.h"
#include "seal/Printer.h"
#include "seal/Reader.h"
#include "seal/SlangShape.h"
#include "seal/Version.h"

#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <string>

namespace {

int Docs(const std::string& dir, bool check) {
    std::vector<seal::DocBlock> doc = seal::Documentation();
    const std::pair<const char*, std::string> files[] = {{"seal.txt", seal::RenderText(doc)}, {"seal.html", seal::RenderHtml(doc)}};
    int stale = 0;
    for (const auto& [name, text] : files) {
        std::filesystem::path path = std::filesystem::path(dir) / name;
        std::ifstream in(path, std::ios::binary);
        std::string current = in ? std::string(std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>()) : std::string();
        // Git may have given the file CRLF line ends.
        std::erase(current, '\r');
        if (in && current == text) continue;
        if (check) {
            fprintf(stderr, "%s is out of date: run seal --docs %s\n", path.string().c_str(), dir.c_str());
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
    seal::Constants constants;
    std::string badConstant;
    size_t width = 100;
    bool usage = argc < 2;
    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "--version") {
            printf("SEAL %d\n", seal::kLanguageVersion);
            return 0;
        }
        if (arg == "--docs" && i + 1 < argc) {
            docs = argv[++i];
        } else if (arg == "--const" && i + 1 < argc) {
            // NAME=VALUE, the value as SEAL writes it: 1, 0.5, true, [1 2 3].
            std::string text = argv[++i];
            size_t equals = text.find('=');
            std::vector<seal::Form> value;
            try {
                if (equals != std::string::npos) value = seal::Read(text.substr(equals + 1), "--const");
            } catch (const seal::Error&) {
            }
            if (value.size() != 1) badConstant = text;
            else constants[text.substr(0, equals)] = value[0];
        } else if (arg == "--slang") {
            slang = true;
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
    if (!badConstant.empty()) {
        fprintf(stderr, "--const %s: give NAME=VALUE, the value a number, a vector or a bool\n", badConstant.c_str());
        return 2;
    }
    if (usage || docs.empty() == path.empty()) {
        fprintf(stderr, "usage: seal <file.seal> [--width N | --slang] [--const NAME=VALUE ...]\n       seal --docs DIR [--check]\n"
                        "       seal --version\n");
        return 2;
    }
    try {
        if (!docs.empty()) return Docs(docs, check);
        std::vector<seal::Warning> warnings;
        seal::Form output = seal::Evaluate(path, seal::ReadFile, constants, &warnings);
        for (const seal::Warning& w : warnings) fprintf(stderr, "%s\n", w.Text().c_str());
        if (slang) printf("%s", seal::GenerateSlang(output, path).source.c_str());
        else printf("%s\n", seal::Print(output, width).c_str());
    } catch (const seal::Error& e) {
        fprintf(stderr, "%s\n", e.what());
        return 1;
    }
    return 0;
}
