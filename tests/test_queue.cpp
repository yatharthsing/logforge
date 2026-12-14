#include <atomic>
#include <chrono>
#include <thread>
#include <vector>

#include "check.hpp"
#include "logforge/queue.hpp"

using logforge::BoundedQueue;
using namespace std::chrono_literals;

int main() {
    {  // FIFO order; close() lets the remaining items drain
        BoundedQueue<int> q(2);
        CHECK(q.push(1));
        CHECK(q.push(2));
        q.close();
        CHECK(!q.push(3));
        CHECK(q.pop() == 1);
        CHECK(q.pop() == 2);
        CHECK(!q.pop().has_value());
    }
    {  // capacity 1, four consumers: the total must be exact
        BoundedQueue<int> q(1);
        std::atomic<long long> sum{0};
        std::vector<std::thread> consumers;
        for (int i = 0; i < 4; ++i)
            consumers.emplace_back([&] {
                while (auto item = q.pop()) sum += *item;
            });
        for (int i = 1; i <= 10000; ++i) q.push(i);
        q.close();
        for (auto& t : consumers) t.join();
        CHECK(sum == 50005000);
    }
    {  // close() wakes a producer stuck on a full queue
        BoundedQueue<int> q(1);
        q.push(1);
        bool accepted = true;
        std::thread producer([&] { accepted = q.push(2); });
        std::this_thread::sleep_for(20ms);  // give it time to block
        q.close();
        producer.join();
        CHECK(!accepted);
    }
    {  // close() wakes a consumer stuck on an empty queue
        BoundedQueue<int> q(1);
        bool got_item = true;
        std::thread consumer([&] { got_item = q.pop().has_value(); });
        std::this_thread::sleep_for(20ms);
        q.close();
        consumer.join();
        CHECK(!got_item);
    }
}
