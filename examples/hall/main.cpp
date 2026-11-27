// The reference scene: a 24 x 24 m hall with two wings, built in Hall.cpp.
// Fly around with the right mouse button and WASD.

#include "Engine.h"
#include "Hall.h"

int main(int argc, char** argv) {
    return RunApp(argc, argv, BuildHall(), {.title = "Hall"});
}
