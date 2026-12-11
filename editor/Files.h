#pragma once

// Files and the system around the editor: reading and writing text, the system's file dialog, new .slime files,
// where temporary scenes and running editors are, and the Slime colouring of the text editor.

#include <TextEditor.h>

#include <windows.h>

#include <filesystem>
#include <string>

// Slime for the text editor: its special forms as keywords, its built-ins and math functions as known names, which
// show their usage and doc when the mouse is over one, keyword arguments, numbers, strings and ; comments.
const TextEditor::LanguageDefinition& SlimeLanguage();

// When the file at path was last written, or the epoch when it cannot be read.
std::filesystem::file_time_type WrittenAt(const std::string& path);

std::string ReadText(const std::string& path);

bool WriteText(const std::string& path, const std::string& text);

enum class FileKind { Slime, Glb, Scene };

// A file to open, or to create, from the system's dialog: a .slime file, a .glb file or a scene; empty on Cancel.
std::string AskFile(bool create, FileKind kind = FileKind::Slime);

// The main shape's name in a file at path: its stem, a '_' read as '-'.
std::string MainName(const std::string& path);

enum class Primitive { Sphere, Box };

// The text of a new file: its main shape, named like the file (a '_' read as '-'), a ball or a box, painted with a
// material the file defines at its top, to edit there.
std::string NewFileText(const std::string& path, Primitive primitive = Primitive::Sphere);

// Where temporary scenes are made, each in a folder of its own: %LOCALAPPDATA%\Slime\scenes, which the system's disk
// cleanup leaves alone, unlike %TEMP%.
std::filesystem::path TemporaryScenes();

// Whether path is inside folder.
bool Inside(const std::filesystem::path& path, const std::filesystem::path& folder);

// Where each running editor names its scene, for --info: a file per process, <pid>.txt, holding the scene file's path.
std::filesystem::path OpenEditors();

std::filesystem::path OpenEditorFile(DWORD process);

// Whether the process is still running.
bool Running(DWORD process);

// This program's path, for --info.
std::string ProgramPath();
