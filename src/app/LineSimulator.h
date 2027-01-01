#pragma once
#include <chrono>
#include <condition_variable>
#include <functional>
#include <map>
#include <memory>
#include <mutex>
#include <random>
#include <thread>
#include "app/BlockingQueue.h"
#include "domain/Measurement.h"
#include "domain/ProductionLine.h"

namespace smartline {
struct LineUpdate {
    long long lineId;
    std::map<long long, EquipmentState> states;
};

using UpdateHandler = std::function<void(const LineUpdate&)>;

// Produces measurements in its own thread. Stops and joins on destruction.
class LineSimulator {
public:
    LineSimulator(std::weak_ptr<ProductionLine> line, BlockingQueue<Measurement>& queue,
                  std::chrono::milliseconds period, UpdateHandler onUpdate)
        : line_(std::move(line)), queue_(queue), period_(period),
          onUpdate_(std::move(onUpdate)), thread_([this] { loop(); }) {}

    ~LineSimulator() {
        {
            std::lock_guard<std::mutex> lock(mutex_);
            stopped_ = true;
        }
        wake_.notify_all();
        thread_.join();
    }
    LineSimulator(const LineSimulator&) = delete;
    LineSimulator& operator=(const LineSimulator&) = delete;

private:
    void loop() {
        std::mt19937 random(std::random_device{}());
        std::bernoulli_distribution fault(0.05);
        std::uniform_real_distribution<double> value(20.0, 30.0);
        std::unique_lock<std::mutex> lock(mutex_);
        while (!stopped_) {
            const auto line = line_.lock();
            if (!line) return;
            const long long now = std::chrono::duration_cast<std::chrono::milliseconds>(
                std::chrono::system_clock::now().time_since_epoch()).count();
            LineUpdate update{line->id(), {}};
            for (const auto& item : line->equipment()) {
                const bool failed = item->type() == EquipmentType::Machine && fault(random);
                item->setState(failed ? EquipmentState::Fault : EquipmentState::Running);
                update.states[item->id()] = item->state();
                if (item->type() == EquipmentType::Sensor)
                    queue_.push({item->id(), now, value(random)});
            }
            if (onUpdate_) onUpdate_(update);
            wake_.wait_for(lock, period_, [this] { return stopped_; });
        }
    }

    std::weak_ptr<ProductionLine> line_;
    BlockingQueue<Measurement>& queue_;
    std::chrono::milliseconds period_;
    UpdateHandler onUpdate_;
    std::mutex mutex_;
    std::condition_variable wake_;
    bool stopped_ = false;
    std::thread thread_;       // last: starts after the other members exist
};
}
