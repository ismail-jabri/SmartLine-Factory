#pragma once
#include <condition_variable>
#include <mutex>
#include <optional>
#include <queue>
#include <utility>

namespace smartline {
template <typename T>
class BlockingQueue {
public:
    void push(T value) {
        {
            std::lock_guard<std::mutex> lock(mutex_);
            if (stopped_) return;
            items_.push(std::move(value));
        }
        ready_.notify_one();
    }

    // Waits for an item. Returns nothing once stopped and empty.
    std::optional<T> pop() {
        std::unique_lock<std::mutex> lock(mutex_);
        ready_.wait(lock, [this] { return stopped_ || !items_.empty(); });
        if (items_.empty()) return std::nullopt;
        T value = std::move(items_.front());
        items_.pop();
        return value;
    }

    void stop() {
        {
            std::lock_guard<std::mutex> lock(mutex_);
            stopped_ = true;
        }
        ready_.notify_all();
    }

private:
    std::queue<T> items_;
    std::mutex mutex_;
    std::condition_variable ready_;
    bool stopped_ = false;
};
}
