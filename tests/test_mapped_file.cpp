#include <cstdio>
#include <fstream>
#include <iostream>
#include <string>

#include "check.hpp"
#include "logforge/mapped_file.hpp"

namespace {

void write_file(const char* path, const std::string& text) {
    std::ofstream out(path, std::ios::binary);
    out << text;
}

bool throws(const char* path) {
    try {
        const logforge::MappedFile file(path);
    } catch (const std::exception&) {
        return true;
    }
    return false;
}

}  // namespace

int main() {
    const char* path = "mapped_test.tmp";

    const std::string text("one two\0three", 13);  // includes a zero byte
    write_file(path, text);
    {
        const logforge::MappedFile file(path);
        CHECK(file.view() == text);
    }

    write_file(path, "");
    {
        const logforge::MappedFile file(path);
        CHECK(file.view().empty());
    }

    std::remove(path);
    CHECK(throws(path));
    CHECK(throws("."));
    std::cout << "mapped_file tests passed\n";
}
