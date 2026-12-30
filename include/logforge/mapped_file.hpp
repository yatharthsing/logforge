#pragma once
#include <sys/mman.h>
#include <sys/stat.h>

#include <cerrno>
#include <cstddef>
#include <stdexcept>
#include <string>
#include <string_view>
#include <system_error>

#include "logforge/fd.hpp"

namespace logforge {

// Maps a whole file read-only and unmaps it automatically.
class MappedFile {
public:
    explicit MappedFile(const std::string& path) {
        const Fd fd = Fd::open(path, O_RDONLY);

        struct stat st {};
        if (::fstat(fd.get(), &st) < 0)
            throw std::system_error(errno, std::generic_category(),
                                    "fstat " + path);
        if (!S_ISREG(st.st_mode))
            throw std::runtime_error("not a regular file: " + path);
        if (st.st_size == 0) return;  // mmap rejects length 0

        const auto size = static_cast<std::size_t>(st.st_size);
        void* p = ::mmap(nullptr, size, PROT_READ, MAP_PRIVATE, fd.get(), 0);
        if (p == MAP_FAILED)
            throw std::system_error(errno, std::generic_category(),
                                    "mmap " + path);
        data_ = static_cast<const char*>(p);
        size_ = size;
        ::madvise(p, size, MADV_SEQUENTIAL);  // only a hint, so ignore errors
    }

    ~MappedFile() {
        if (data_) ::munmap(const_cast<char*>(data_), size_);
    }

    MappedFile(const MappedFile&) = delete;
    MappedFile& operator=(const MappedFile&) = delete;

    // Valid only while this object is alive.
    std::string_view view() const noexcept { return {data_, size_}; }

private:
    const char* data_ = nullptr;
    std::size_t size_ = 0;
};

}  // namespace logforge
