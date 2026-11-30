#pragma once

#include <string>

// Where a program finds its files. Run from a package (a folder with shaders/ beside the executable, which the
// <name>_package targets make), every file is in that folder; otherwise in the source and build trees, where the
// build left them.
//
// The package's layout, beside <name>.exe and its DLLs:
//   shaders/    the engine's Slang code (slang/)
//   resources/  the engine's own files (the loading screen's image and font)
//   textures/   the program's textures and skies, compressed
//   sounds/     the program's sounds (examples/<name>/sounds/)
//   objects/    the object library's textures, compressed
//   content/, examples/  the shape files, rigs and the object library's sounds, at their paths in the source tree
//   cache/      the compiled shaders and the baked sun and point light visibility
bool Packaged();

// A file of the source tree's content/ or examples/, by its path there: ContentPath("examples/rig/Armature.glb").
std::string ContentPath(const std::string& relative);

const std::string& ShaderDir();
const std::string& ResourceDir();
const std::string& CacheDir();
const std::string& ObjectTextureDir();
// The program's own textures: textures/ in a package, else devDir (the build's folder for the program).
std::string TextureDir(const std::string& devDir);
// The program's own sounds: sounds/ in a package, else devDir (examples/<name>/sounds/ in the source tree).
std::string SoundDir(const std::string& devDir);
