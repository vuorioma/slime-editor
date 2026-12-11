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
//   objects/    the textures of the material library and the example scenes, compressed (<folder>/<stem>)
//   content/, examples/  the shape files, material files and rigs, at their paths in the source tree
//   cache/      the compiled shaders
bool Packaged();

// A file of the source tree's content/ or examples/, by its path there: ContentPath("examples/hall/hall.json").
std::string ContentPath(const std::string& relative);

const std::string& ShaderDir();
const std::string& ResourceDir();
const std::string& CacheDir();
const std::string& ObjectTextureDir();
// The program's own textures: textures/ in a package, else devDir (the build's folder for the program).
std::string TextureDir(const std::string& devDir);
