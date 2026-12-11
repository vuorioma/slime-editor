#pragma once

// The language's version. Raised by hand, by one, whenever the language changes: what a file may say, or what it
// means. Not for changes that leave every file as it was. Nothing converts a file from one version to the next: an
// older file is brought up to date by hand, or dropped.

namespace slime {

inline constexpr int kLanguageVersion = 12;

}  // namespace slime
