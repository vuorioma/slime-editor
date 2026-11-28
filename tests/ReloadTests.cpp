#include "core/FileWatcher.h"

#include <doctest/doctest.h>

#include <chrono>
#include <filesystem>
#include <fstream>

TEST_CASE("the file watcher reports a file once per write") {
    std::filesystem::path path = std::filesystem::temp_directory_path() / "engine_watch_test.slang";
    std::ofstream(path) << "// one";
    FileWatcher watcher;
    watcher.Watch({path.string()});
    CHECK(watcher.Changed().empty());

    std::ofstream(path) << "// two";
    // File times can be coarse, so the write is dated clearly later.
    std::filesystem::last_write_time(path, std::filesystem::last_write_time(path) + std::chrono::seconds(2));
    CHECK(watcher.Changed() == std::vector<std::string>{path.string()});
    CHECK(watcher.Changed().empty());

    std::filesystem::remove(path);
    CHECK(watcher.Changed().empty());
}
