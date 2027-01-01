#include "data/SqliteMeasurementRepository.h"
#include <QVariant>

namespace smartline {
void SqliteMeasurementRepository::save(const Measurement& measurement) {
    QSqlQuery query(database_.handle());
    BaseDeDonnee::prepare(query,
        "INSERT INTO measurements(sensor_id, time_ms, value) VALUES(?, ?, ?)");
    query.addBindValue(measurement.sensorId);
    query.addBindValue(measurement.timeMs);
    query.addBindValue(measurement.value);
    BaseDeDonnee::exec(query);
}

std::vector<HistoryEntry> SqliteMeasurementRepository::history(long long lineId,
                                                              int limit) const {
    QSqlQuery query(database_.handle());
    BaseDeDonnee::prepare(query,
        "SELECT m.time_ms, e.name, m.value FROM measurements m"
        " JOIN equipment e ON e.id = m.sensor_id"
        " WHERE e.line_id = ? ORDER BY m.id DESC LIMIT ?");
    query.addBindValue(lineId);
    query.addBindValue(limit);
    BaseDeDonnee::exec(query);
    std::vector<HistoryEntry> result;
    while (query.next())
        result.push_back({query.value(0).toLongLong(),
                          query.value(1).toString().toStdString(), query.value(2).toDouble()});
    return result;
}
}
