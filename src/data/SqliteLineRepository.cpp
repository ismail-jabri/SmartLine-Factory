#include "data/SqliteLineRepository.h"
#include <QVariant>
#include <memory>
#include "data/Transaction.h"

namespace smartline {
namespace {
std::unique_ptr<Equipment> makeEquipment(EquipmentType type, const std::string& name,
                                         EquipmentState state) {
    switch (type) {
    case EquipmentType::Machine: return std::make_unique<Machine>(name, state);
    case EquipmentType::Robot: return std::make_unique<Robot>(name, state);
    case EquipmentType::Sensor: return std::make_unique<Sensor>(name, state);
    case EquipmentType::QualityDevice: return std::make_unique<QualityDevice>(name, state);
    }
    throw SmartLineError("Unknown equipment type");
}
}

void SqliteLineRepository::save(const ProductionLine& line) {
    Transaction transaction(database_.handle());

    QSqlQuery insertLine(database_.handle());
    BaseDeDonnee::prepare(insertLine, "INSERT INTO lines(name, family) VALUES(?, ?)");
    insertLine.addBindValue(QString::fromStdString(line.name()));
    insertLine.addBindValue(QString::fromStdString(line.family()));
    BaseDeDonnee::exec(insertLine);
    const QVariant lineId = insertLine.lastInsertId();

    QSqlQuery insertItem(database_.handle());
    BaseDeDonnee::prepare(insertItem,
        "INSERT INTO equipment(line_id, type, name, state) VALUES(?, ?, ?, ?)");
    for (const auto& item : line.equipment()) {
        insertItem.bindValue(0, lineId);
        insertItem.bindValue(1, static_cast<int>(item->type()));
        insertItem.bindValue(2, QString::fromStdString(item->name()));
        insertItem.bindValue(3, static_cast<int>(item->state()));
        BaseDeDonnee::exec(insertItem);
    }
    transaction.commit();
}

std::vector<ProductionLine> SqliteLineRepository::loadAll() const {
    std::vector<ProductionLine> result;
    QSqlQuery lines(database_.handle());
    BaseDeDonnee::prepare(lines, "SELECT id, name, family FROM lines ORDER BY id");
    BaseDeDonnee::exec(lines);

    while (lines.next()) {
        ProductionLine line(lines.value(1).toString().toStdString(),
                            lines.value(2).toString().toStdString());
        QSqlQuery items(database_.handle());
        BaseDeDonnee::prepare(items,
            "SELECT type, name, state FROM equipment WHERE line_id = ? ORDER BY id");
        items.addBindValue(lines.value(0));
        BaseDeDonnee::exec(items);
        while (items.next()) {
            line.add(makeEquipment(static_cast<EquipmentType>(items.value(0).toInt()),
                                   items.value(1).toString().toStdString(),
                                   static_cast<EquipmentState>(items.value(2).toInt())));
        }
        result.push_back(std::move(line));
    }
    return result;
}
}
