#pragma once
#include <fcntl.h>
#include <unistd.h>

#include <cerrno>
#include <string>
#include <system_error>
#include <utility>

namespace logforge {

// Owns one file descriptor and closes it automatically.
class Fd {
public:
    Fd() = default;
    explicit Fd(int fd) noexcept : fd_(fd) {}
    ~Fd() { if (fd_ >= 0) ::close(fd_); }

    Fd(const Fd&) = delete;
    Fd& operator=(const Fd&) = delete;

    Fd(Fd&& other) noexcept : fd_(std::exchange(other.fd_, -1)) {}
    Fd& operator=(Fd&& other) noexcept {
        if (this != &other) {
            if (fd_ >= 0) ::close(fd_);
            fd_ = std::exchange(other.fd_, -1);
        }
        return *this;
    }

    static Fd open(const std::string& path, int flags, mode_t mode = 0644) {
        const int fd = ::open(path.c_str(), flags | O_CLOEXEC, mode);
        if (fd < 0) {
            const int err = errno;
            throw std::system_error(err, std::generic_category(),
                                    "open " + path);
        }
        return Fd(fd);
    }

    int get() const noexcept { return fd_; }

    // Close now and report failure (needed when saving data).
    void close() {
        const int fd = std::exchange(fd_, -1);
        if (fd >= 0 && ::close(fd) < 0) {
            const int err = errno;
            throw std::system_error(err, std::generic_category(), "close");
        }
    }

private:
    int fd_ = -1;
};

}  // namespace logforge
