#pragma once
#include <map>
#include "app/LineService.h"
#include "app/LineSimulator.h"
#include "app/MeasurementRecorder.h"

namespace smartline {
class SimulationService {
public:
    SimulationService(const LineService& lines, RepositoryMaker make,
                      std::chrono::milliseconds period = std::chrono::seconds(1))
        : lines_(lines), period_(period), recorder_(queue_, std::move(make)) {}

    void start(long long lineId, UpdateHandler onUpdate) {
        if (running(lineId)) return;
        auto line = lines_.open(lineId);
        auto simulator = std::make_unique<LineSimulator>(line, queue_, period_,
                                                         std::move(onUpdate));
        sessions_.emplace(lineId, Session{std::move(line), std::move(simulator)});
    }
    void stop(long long lineId) { sessions_.erase(lineId); }
    void stopAll() { sessions_.clear(); }
    bool running(long long lineId) const { return sessions_.count(lineId) != 0; }

private:
    struct Session {
        std::shared_ptr<ProductionLine> line;          // owner
        std::unique_ptr<LineSimulator> simulator;      // destroyed first
    };

    // Destruction order: sessions, then recorder, then queue.
    const LineService& lines_;
    std::chrono::milliseconds period_;
    BlockingQueue<Measurement> queue_;
    MeasurementRecorder recorder_;
    std::map<long long, Session> sessions_;
};
}
