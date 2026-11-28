// A castle courtyard in the sun, built in Courtyard.cpp.
// Fly around with the right mouse button and WASD.

#include "Courtyard.h"
#include "Engine.h"

int main(int argc, char** argv) {
    Scene scene = BuildCourtyard();
    // An invisible floor under the whole courtyard: it collides, and nothing draws it.
    Object ground("Ground", Sdf::Plane({0, 1, 0}, 0));
    ground.collision = true;
    ground.visible = false;
    scene.Add(ground);
    return RunApp(argc, argv, scene, {.title = "Courtyard"});
}
