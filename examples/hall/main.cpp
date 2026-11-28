// The reference scene: a 24 x 24 m hall with two wings, built in Hall.cpp.
// F1 to F3 choose how to move; Escape frees the mouse.

#include "Engine.h"
#include "Hall.h"

int main(int argc, char** argv) {
    return RunApp(argc, argv, BuildHall(), {.title = "Hall"});
}
