// seal.exe: prints a SEAL file's evaluated output (SEAL-OUTPUT.md), or its error; or the built-ins, for the docs.
//
//     seal crate.seal [--width N]
//     seal --nodes-json

#include "seal/Builtins.h"
#include "seal/Error.h"
#include "seal/Evaluator.h"
#include "seal/Printer.h"

#include <cstdio>
#include <cstdlib>
#include <string>

int main(int argc, char** argv) {
    std::string path;
    size_t width = 100;
    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "--nodes-json") {
            printf("%s", seal::RegistryJson().c_str());
            return 0;
        }
        if (arg == "--width" && i + 1 < argc) {
            width = (size_t)std::strtoul(argv[++i], nullptr, 10);
        } else if (path.empty() && arg[0] != '-') {
            path = arg;
        } else {
            path.clear();
            break;
        }
    }
    if (path.empty()) {
        fprintf(stderr, "usage: seal <file.seal> [--width N] | seal --nodes-json\n");
        return 2;
    }
    try {
        printf("%s\n", seal::Print(seal::Evaluate(path), width).c_str());
    } catch (const seal::Error& e) {
        fprintf(stderr, "%s\n", e.what());
        return 1;
    }
    return 0;
}
