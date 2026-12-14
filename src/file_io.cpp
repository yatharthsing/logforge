#include "logforge/file_io.hpp"

#include <stdlib.h>
#include <sys/stat.h>
#include <unistd.h>

#include <cerrno>
#include <cstddef>
#include <cstdio>
#include <filesystem>
#include <string_view>
#include <system_error>

#include "logforge/fd.hpp"
#include "logforge/storage.hpp"

namespace logforge {
namespace {

[[noreturn]] void fail(const std::string& what) {
    const int err = errno;  // read it before anything can change it
    throw std::system_error(err, std::generic_category(), what);
}

// write() may accept only part of the buffer, so loop until it is all gone.
void write_all(int fd, std::string_view data) {
    while (!data.empty()) {
        const ssize_t n = ::write(fd, data.data(), data.size());
        if (n < 0) {
            if (errno == EINTR) continue;
            fail("write");
        }
        data.remove_prefix(static_cast<std::size_t>(n));
    }
}

// Deletes the temporary file unless the save reached rename().
struct TempGuard {
    const std::string& path;
    bool armed = true;
    ~TempGuard() { if (armed) ::unlink(path.c_str()); }
};

}  // namespace

void save_index(const Index& index, const std::string& path) {
    const std::string bytes = serialize(index);

    std::string dir = std::filesystem::path(path).parent_path().string();
    if (dir.empty()) dir = ".";

    // 1. A uniquely named temp file next to the target.
    std::string temp = path + ".tmp.XXXXXX";
    const int raw = ::mkostemp(temp.data(), O_CLOEXEC);
    if (raw < 0) fail("create temporary file for " + path);
    Fd file(raw);
    TempGuard guard{temp};

    // 2 and 3. Write everything, force it to disk, close.
    if (::fchmod(file.get(), 0644) < 0) fail("chmod " + temp);
    write_all(file.get(), bytes);
    if (::fsync(file.get()) < 0) fail("fsync " + temp);
    file.close();

    // 4. Swap the new file into place.
    if (::rename(temp.c_str(), path.c_str()) < 0) fail("rename to " + path);
    guard.armed = false;

    // 5. Force the directory entry to disk too.
    const Fd folder = Fd::open(dir, O_RDONLY | O_DIRECTORY);
    if (::fsync(folder.get()) < 0) fail("fsync " + dir);
}

Index load_index(const std::string& path) {
    const Fd file = Fd::open(path, O_RDONLY);
    std::string bytes;
    char buffer[1 << 16];
    for (;;) {
        const ssize_t n = ::read(file.get(), buffer, sizeof(buffer));
        if (n < 0) {
            if (errno == EINTR) continue;
            fail("read " + path);
        }
        if (n == 0) break;
        bytes.append(buffer, static_cast<std::size_t>(n));
    }
    return deserialize(bytes);
}

}  // namespace logforge
