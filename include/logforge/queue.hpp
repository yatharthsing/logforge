#pragma once
#include <condition_variable>
#include <cstddef>
#include <mutex>
#include <optional>
#include <queue>
#include <stdexcept>
#include <utility>

namespace logforge {

// A thread-safe FIFO that holds at most `capacity` items.
template <class T>
class BoundedQueue {
public:
    explicit BoundedQueue(std::size_t capacity) : capacity_(capacity) {
        if (capacity_ == 0)
            throw std::invalid_argument("queue capacity is zero");
    }

    // Waits while full. Returns false if the queue was closed.
    bool push(T value) {
        std::unique_lock lock(mutex_);
        not_full_.wait(lock, [&] { return items_.size() < capacity_ || closed_; });
        if (closed_) return false;
        items_.push(std::move(value));
        not_empty_.notify_one();
        return true;
    }

    // Waits while empty. Returns nullopt once closed and drained.
    std::optional<T> pop() {
        std::unique_lock lock(mutex_);
        not_empty_.wait(lock, [&] { return !items_.empty() || closed_; });
        if (items_.empty()) return std::nullopt;
        std::optional<T> value(std::move(items_.front()));
        items_.pop();
        not_full_.notify_one();
        return value;
    }

    // No more pushes. Wakes every sleeping thread.
    void close() {
        std::lock_guard lock(mutex_);
        closed_ = true;
        not_full_.notify_all();
        not_empty_.notify_all();
    }

private:
    const std::size_t capacity_;
    std::mutex mutex_;                   // guards items_ and closed_
    std::condition_variable not_full_;   // producers sleep here
    std::condition_variable not_empty_;  // consumers sleep here
    std::queue<T> items_;
    bool closed_ = false;
};

}  // namespace logforge
