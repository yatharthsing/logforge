#include <stdlib.h>
#include <sys/stat.h>

#include <filesystem>
#include <fstream>
#include <stdexcept>
#include <string>

#include "check.hpp"
#include "logforge/file_io.hpp"

namespace fs = std::filesystem;
using logforge::Index;
using logforge::load_index;
using logforge::save_index;

template <class Fn>
static bool throws(Fn&& fn) {
    try {
        fn();
    } catch (const std::runtime_error&) {  // system_error is one too
        return true;
    }
    return false;
}

static int file_count(const fs::path& dir) {
    int n = 0;
    for ([[maybe_unused]] const auto& entry : fs::directory_iterator(dir)) ++n;
    return n;
}

int main() {
    std::string name =
        (fs::temp_directory_path() / "logforge_io_XXXXXX").string();
    CHECK(::mkdtemp(name.data()) != nullptr);
    const fs::path dir = name;
    const std::string path = (dir / "v1.idx").string();

    Index first;
    logforge::add_text(first, "error error ok");
    save_index(first, path);
    CHECK(load_index(path) == first);

    Index second;
    logforge::add_text(second, "timeout");
    save_index(second, path);  // replaces the old file
    CHECK(load_index(path) == second);
    CHECK(file_count(dir) == 1);  // no temp files left behind

    struct stat info {};
    CHECK(::stat(path.c_str(), &info) == 0);
    CHECK((info.st_mode & 0777) == 0644);

    // Saving into a missing directory fails.
    CHECK(throws([&] { save_index(first, (dir / "no/v.idx").string()); }));

    // rename() cannot replace a directory: the temp file must be removed.
    fs::create_directory(dir / "taken");
    CHECK(throws([&] { save_index(first, (dir / "taken").string()); }));
    CHECK(file_count(dir) == 2);  // v1.idx and taken

    CHECK(throws([&] { load_index((dir / "missing").string()); }));
    std::ofstream(path, std::ios::app) << "junk";
    CHECK(throws([&] { load_index(path); }));

    fs::remove_all(dir);
    std::cout << "file io tests passed\n";
}
