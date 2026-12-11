#pragma once

// Material files (slime/docs/SKILL.md, Part 5): a .slime file in a materials/ folder, whose main function, named like
// the file, gives a material, its parameters the material's Params. A shape paints named slots, and a slot finds its
// material by its name without the variant (@rusty-iron/lid finds rusty_iron.slime), looking first in the shape's
// folder's materials/, then the scene's, then the library's, content/materials/ and the folders in it. A slot whose
// name finds no file gets a constant material guessed from the name.

#include "core/Scene.h"

#include <string>
#include <vector>

// Whether path is a material file: a .slime file in a folder named materials, or in a folder inside one.
bool IsMaterialFile(const std::string& path);

// The folders a material is looked for in, in order: the shape's folder's materials/ (when shapeFolder is given), the
// scene's folder's materials/ (when sceneFolder is), and the library's, content/materials/, which is searched with
// the folders in it. Those that do not exist are left out.
std::vector<std::string> MaterialFolders(const std::string& shapeFolder, const std::string& sceneFolder);

// The material file named name, its stem ("rusty_iron"; '-' and '_' alike), in the first of MaterialFolders that has
// it; empty when none does.
std::string FindMaterialFile(const std::string& name, const std::string& shapeFolder, const std::string& sceneFolder);

// Every material file MaterialFolders hold, the first of each stem: what a slot may be bound to.
std::vector<std::string> MaterialFiles(const std::string& shapeFolder, const std::string& sceneFolder);

// The material of the material file at path, from its text: named like the file's stem, with its file, its Params and
// their defaults; a procedural one with its module (Material::code). Throws ShapeError, with the line and column of the
// error, when the file cannot be read or does not compile. warnings, when given, gets what compiles but may not do what
// it seems to.
Material LoadMaterial(const std::string& path, std::vector<std::string>* warnings = nullptr);
Material MaterialFromText(const std::string& path, const std::string& text, std::vector<std::string>* warnings = nullptr);

// A constant material guessed from a material's name, for a slot whose name finds no file: a color word in it
// (red-paint, dark-green, gold) gives that color, darker or paler for dark and light or pale, and a metal's word a
// metal; any other name a muted color from a hash of it, the same from run to run. Named name, and guessed.
Material GuessMaterial(const std::string& name);
