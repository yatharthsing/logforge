#include <cstdlib>
#include <iostream>

#include "logforge/fd.hpp"

#define CHECK(cond)                                        \
    do {                                                   \
        if (!(cond)) {                                     \
            std::cerr << "FAILED: " #cond " at line "      \
                      << __LINE__ << '\n';                 \
            std::exit(1);                                  \
        }                                                  \
    } while (0)

static bool is_open(int fd) { return ::fcntl(fd, F_GETFD) != -1; }

int main() {
    using logforge::Fd;
    int raw = -1;
    {
        Fd a = Fd::open("/dev/null", O_RDONLY);
        raw = a.get();
        CHECK(is_open(raw));

        Fd b = std::move(a);
        CHECK(a.get() == -1);
        CHECK(b.get() == raw);
    }
    CHECK(!is_open(raw));  // closed when b went out of scope

    bool threw = false;
    try {
        Fd::open("/no/such/file", O_RDONLY);
    } catch (const std::system_error&) {
        threw = true;
    }
    CHECK(threw);
    std::cout << "fd tests passed\n";
}
