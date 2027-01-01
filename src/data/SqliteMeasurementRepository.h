#pragma once
#include "data/BaseDeDonnee.h"
#include "domain/Measurement.h"

namespace smartline {
// Owns its connection: create and use it in one thread only.
class SqliteMeasurementRepository : public IMeasurementRepository {
public:
    explicit SqliteMeasurementRepository(const QString& path) : database_(path) {}
    void save(const Measurement& measurement) override;
    std::vector<HistoryEntry> history(long long lineId, int limit) const override;

private:
    BaseDeDonnee database_;
};
}
