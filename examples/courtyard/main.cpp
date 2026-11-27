// A castle courtyard in the sun, built in Courtyard.cpp.
// Fly around with the right mouse button and WASD.

#include "Courtyard.h"
#include "Engine.h"

int main(int argc, char** argv) {
    return RunApp(argc, argv, BuildCourtyard(), {.title = "Courtyard"});
}
