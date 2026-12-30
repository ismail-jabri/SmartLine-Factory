#include "data/SqliteLineRepository.h"
#include <QVariant>
#include <memory>
#include "data/Transaction.h"

namespace smartline {
namespace {
std::unique_ptr<Equipment> makeEquipment(const QSqlQuery& row, const std::string& family) {
    const std::string name = row.value(2).toString().toStdString();
    const auto state = static_cast<EquipmentState>(row.value(3).toInt());
    switch (static_cast<EquipmentType>(row.value(1).toInt())) {
    case EquipmentType::Machine:
        return std::make_unique<Machine>(name, family, row.value(4).toDouble(),
                                         row.value(5).toInt(), state);
    case EquipmentType::Robot: return std::make_unique<Robot>(name, state);
    case EquipmentType::Sensor: return std::make_unique<Sensor>(name, state);
    case EquipmentType::QualityDevice: return std::make_unique<QualityDevice>(name, state);
    }
    throw SmartLineError("Unknown equipment type");
}

// Fails when an update or delete matched no row.
void execOne(QSqlQuery& query) {
    BaseDeDonnee::exec(query);
    if (query.numRowsAffected() != 1) throw SmartLineError("Record not found");
}
}

void SqliteLineRepository::save(const ProductionLine& line) {
    Transaction transaction(database_.handle());

    QSqlQuery insertLine(database_.handle());
    BaseDeDonnee::prepare(insertLine, "INSERT INTO lines(name, family) VALUES(?, ?)");
    insertLine.addBindValue(QString::fromStdString(line.name()));
    insertLine.addBindValue(QString::fromStdString(line.family()));
    BaseDeDonnee::exec(insertLine);
    const long long lineId = insertLine.lastInsertId().toLongLong();

    for (const auto& item : line.equipment()) addEquipment(lineId, *item);
    transaction.commit();
}

void SqliteLineRepository::addEquipment(long long lineId, const Equipment& item) {
    const auto* machine = dynamic_cast<const Machine*>(&item);
    QSqlQuery query(database_.handle());
    BaseDeDonnee::prepare(query,
        "INSERT INTO equipment(line_id, type, name, state, power_kw, capacity)"
        " VALUES(?, ?, ?, ?, ?, ?)");
    query.addBindValue(lineId);
    query.addBindValue(static_cast<int>(item.type()));
    query.addBindValue(QString::fromStdString(item.name()));
    query.addBindValue(static_cast<int>(item.state()));
    query.addBindValue(machine ? machine->powerKw() : 0.0);
    query.addBindValue(machine ? machine->capacity() : 0);
    BaseDeDonnee::exec(query);
}

void SqliteLineRepository::updateEquipment(const Equipment& item) {
    const auto* machine = dynamic_cast<const Machine*>(&item);
    QSqlQuery query(database_.handle());
    BaseDeDonnee::prepare(query,
        "UPDATE equipment SET name = ?, power_kw = ?, capacity = ? WHERE id = ?");
    query.addBindValue(QString::fromStdString(item.name()));
    query.addBindValue(machine ? machine->powerKw() : 0.0);
    query.addBindValue(machine ? machine->capacity() : 0);
    query.addBindValue(item.id());
    execOne(query);
}

void SqliteLineRepository::rename(long long lineId, const std::string& name) {
    QSqlQuery query(database_.handle());
    BaseDeDonnee::prepare(query, "UPDATE lines SET name = ? WHERE id = ?");
    query.addBindValue(QString::fromStdString(name));
    query.addBindValue(lineId);
    execOne(query);
}

void SqliteLineRepository::remove(long long lineId) {
    QSqlQuery query(database_.handle());
    BaseDeDonnee::prepare(query, "DELETE FROM lines WHERE id = ?");
    query.addBindValue(lineId);
    execOne(query);
}

std::vector<ProductionLine> SqliteLineRepository::loadAll() const {
    std::vector<ProductionLine> result;
    QSqlQuery lines(database_.handle());
    BaseDeDonnee::prepare(lines, "SELECT id, name, family FROM lines ORDER BY id");
    BaseDeDonnee::exec(lines);

    while (lines.next()) {
        const std::string family = lines.value(2).toString().toStdString();
        ProductionLine line(lines.value(1).toString().toStdString(), family,
                            lines.value(0).toLongLong());
        QSqlQuery items(database_.handle());
        BaseDeDonnee::prepare(items,
            "SELECT id, type, name, state, power_kw, capacity FROM equipment"
            " WHERE line_id = ? ORDER BY id");
        items.addBindValue(lines.value(0));
        BaseDeDonnee::exec(items);
        while (items.next()) {
            auto item = makeEquipment(items, family);
            item->setId(items.value(0).toLongLong());
            line.add(std::move(item));
        }
        result.push_back(std::move(line));
    }
    return result;
}
}
