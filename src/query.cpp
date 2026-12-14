#include "logforge/query.hpp"

#include <queue>

namespace logforge {

std::uint64_t freq(const Index& index, std::string_view word) {
    std::string key(word);
    for (char& c : key) c = to_lower(c);
    const auto it = index.find(key);
    return it == index.end() ? 0 : it->second;
}

std::vector<WordCount> top_k(const Index& index, std::size_t k) {
    if (k == 0) return {};

    struct Item {
        std::string_view word;  // points at a key inside index
        std::uint64_t count;
    };
    const auto better = [](const Item& a, const Item& b) {
        return a.count != b.count ? a.count > b.count : a.word < b.word;
    };
    // With "better" as the ordering, top() is the worst item kept.
    std::priority_queue<Item, std::vector<Item>, decltype(better)> heap(better);

    for (const auto& [word, count] : index) {
        const Item item{word, count};
        if (heap.size() < k) {
            heap.push(item);
        } else if (better(item, heap.top())) {
            heap.pop();
            heap.push(item);
        }
    }

    std::vector<WordCount> result(heap.size());
    for (std::size_t i = result.size(); i-- > 0; heap.pop())
        result[i] = {std::string(heap.top().word), heap.top().count};
    return result;
}

}  // namespace logforge
