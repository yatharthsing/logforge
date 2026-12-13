#pragma once
#include <cstdlib>
#include <iostream>

#define CHECK(cond)                                        \
    do {                                                   \
        if (!(cond)) {                                     \
            std::cerr << "FAILED: " #cond " at line "      \
                      << __LINE__ << '\n';                 \
            std::exit(1);                                  \
        }                                                  \
    } while (0)
