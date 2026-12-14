#include "logforge/query.hpp"

#include <queue>

namespace logforge {
namespace {

// Keeps the k best items offered; "better" decides what best means.
template <class Item, class Better>
class BestK {
public:
    BestK(std::size_t k, Better better)
        : k_(k), better_(better), heap_(better) {}

    void offer(const Item& item) {
        if (heap_.size() < k_) {
            heap_.push(item);
        } else if (k_ > 0 && better_(item, heap_.top())) {
            heap_.pop();
            heap_.push(item);
        }
    }

    // Empties the heap, best item first.
    std::vector<Item> take() {
        std::vector<Item> result(heap_.size());
        for (std::size_t i = result.size(); i-- > 0; heap_.pop())
            result[i] = heap_.top();
        return result;
    }

private:
    std::size_t k_;
    Better better_;
    // With "better" as the ordering, top() is the worst item kept.
    std::priority_queue<Item, std::vector<Item>, Better> heap_;
};

}  // namespace

std::uint64_t freq(const Index& index, std::string_view word) {
    std::string key(word);
    for (char& c : key) c = to_lower(c);
    const auto it = index.find(key);
    return it == index.end() ? 0 : it->second;
}

std::vector<WordCount> top_k(const Index& index, std::size_t k) {
    struct Item {
        std::string_view word;  // points at a key inside index
        std::uint64_t count;
    };
    const auto better = [](const Item& a, const Item& b) {
        return a.count != b.count ? a.count > b.count : a.word < b.word;
    };
    BestK<Item, decltype(better)> best(k, better);
    for (const auto& [word, count] : index) best.offer({word, count});

    std::vector<WordCount> result;
    for (const Item& item : best.take())
        result.push_back({std::string(item.word), item.count});
    return result;
}

std::vector<Change> diff(const Index& before, const Index& after,
                         std::size_t k) {
    struct Item {
        std::string_view word;
        std::uint64_t before;
        std::uint64_t after;
        std::uint64_t size() const {  // never negative, cannot overflow
            return after > before ? after - before : before - after;
        }
    };
    const auto better = [](const Item& a, const Item& b) {
        return a.size() != b.size() ? a.size() > b.size() : a.word < b.word;
    };
    BestK<Item, decltype(better)> best(k, better);

    // Every word of the old index, whether or not it survived.
    for (const auto& [word, count] : before) {
        const auto it = after.find(word);
        const std::uint64_t now = it == after.end() ? 0 : it->second;
        if (now != count) best.offer({word, count, now});
    }
    // Words that are new.
    for (const auto& [word, count] : after)
        if (!before.contains(word)) best.offer({word, 0, count});

    std::vector<Change> result;
    for (const Item& item : best.take())
        result.push_back({std::string(item.word), item.before, item.after});
    return result;
}

}  // namespace logforge
