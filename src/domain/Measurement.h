#pragma once
#include <string>
#include <vector>

namespace smartline {
struct Measurement {
    long long sensorId;
    long long timeMs;          // milliseconds since the Unix epoch
    double value;
};

struct HistoryEntry {
    long long timeMs;
    std::string sensor;
    double value;
};

class IMeasurementRepository {
public:
    virtual ~IMeasurementRepository() = default;
    virtual void save(const Measurement& measurement) = 0;
    // Newest first.
    virtual std::vector<HistoryEntry> history(long long lineId, int limit) const = 0;
};
}
