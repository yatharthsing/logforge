#include <string>
#include <vector>

#include "check.hpp"
#include "logforge/index.hpp"
#include "logforge/query.hpp"

using logforge::Index;

static std::string show(const std::vector<logforge::WordCount>& v) {
    std::string out;
    for (const auto& [word, count] : v)
        out += word + ':' + std::to_string(count) + ' ';
    return out;
}

int main() {
    Index index;
    logforge::add_text(index, "b b b d d c c a");

    CHECK(logforge::freq(index, "b") == 3);
    CHECK(logforge::freq(index, "B") == 3);
    CHECK(logforge::freq(index, "missing") == 0);

    CHECK(logforge::top_k(index, 0).empty());
    CHECK(show(logforge::top_k(index, 1)) == "b:3 ");
    CHECK(show(logforge::top_k(index, 2)) == "b:3 c:2 ");  // c beats d on a tie
    CHECK(show(logforge::top_k(index, 99)) == "b:3 c:2 d:2 a:1 ");
    CHECK(logforge::top_k(Index{}, 5).empty());
    std::cout << "query tests passed\n";
}
