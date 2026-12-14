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

static std::string show(const std::vector<logforge::Change>& v) {
    std::string out;
    for (const auto& [word, before, after] : v)
        out += word + ':' + std::to_string(before) + '>' +
               std::to_string(after) + ' ';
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

    Index before, after;
    logforge::add_text(before, "same gone gone gone down down down up");
    logforge::add_text(after, "same down up up up new new");
    CHECK(show(logforge::diff(before, after, 99)) ==
          "gone:3>0 down:3>1 new:0>2 up:1>3 ");
    CHECK(show(logforge::diff(before, after, 1)) == "gone:3>0 ");
    CHECK(logforge::diff(before, after, 0).empty());
    CHECK(logforge::diff(before, before, 5).empty());
    std::cout << "query tests passed\n";
}
