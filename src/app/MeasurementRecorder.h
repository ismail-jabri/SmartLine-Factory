#pragma once
#include <functional>
#include <iostream>
#include <memory>
#include <thread>
#include "app/BlockingQueue.h"
#include "domain/Measurement.h"

namespace smartline {
// Called inside the recorder thread, so the connection belongs to that thread.
using RepositoryMaker = std::function<std::unique_ptr<IMeasurementRepository>()>;

class MeasurementRecorder {
public:
    MeasurementRecorder(BlockingQueue<Measurement>& queue, RepositoryMaker make)
        : queue_(queue), thread_([this, make] { consume(make); }) {}

    // Saves what is still queued, then joins.
    ~MeasurementRecorder() {
        queue_.stop();
        thread_.join();
    }
    MeasurementRecorder(const MeasurementRecorder&) = delete;
    MeasurementRecorder& operator=(const MeasurementRecorder&) = delete;

private:
    void consume(const RepositoryMaker& make) {
        try {
            const auto repository = make();
            while (const auto item = queue_.pop()) {
                try {
                    repository->save(*item);
                } catch (const std::exception& error) {
                    std::cerr << "Measurement not saved: " << error.what() << '\n';
                }
            }
        } catch (const std::exception& error) {
            std::cerr << "Recorder stopped: " << error.what() << '\n';
        }
    }

    BlockingQueue<Measurement>& queue_;
    std::thread thread_;
};
}
