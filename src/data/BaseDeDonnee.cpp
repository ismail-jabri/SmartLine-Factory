#include "data/BaseDeDonnee.h"
#include <QSqlError>
#include <QSqlRecord>
#include <QUuid>
#include "domain/Errors.h"

namespace smartline {

BaseDeDonnee::BaseDeDonnee(const QString& path)
    : connection_(QUuid::createUuid().toString()) {
    QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE", connection_);
    db.setDatabaseName(path);
    if (!db.open()) throw SmartLineError(db.lastError().text().toStdString());

    const auto run = [&db](const char* sql) {
        QSqlQuery query(db);
        prepare(query, sql);
        exec(query);
    };
    run("PRAGMA foreign_keys = ON");
    run("CREATE TABLE IF NOT EXISTS lines ("
        " id INTEGER PRIMARY KEY AUTOINCREMENT,"
        " name TEXT NOT NULL UNIQUE,"
        " family TEXT NOT NULL)");
    run("CREATE TABLE IF NOT EXISTS equipment ("
        " id INTEGER PRIMARY KEY AUTOINCREMENT,"
        " line_id INTEGER NOT NULL REFERENCES lines(id) ON DELETE CASCADE,"
        " type INTEGER NOT NULL,"
        " name TEXT NOT NULL,"
        " state INTEGER NOT NULL)");

    run("CREATE TABLE IF NOT EXISTS measurements ("
        " id INTEGER PRIMARY KEY AUTOINCREMENT,"
        " sensor_id INTEGER NOT NULL REFERENCES equipment(id) ON DELETE CASCADE,"
        " time_ms INTEGER NOT NULL,"
        " value REAL NOT NULL)");

    // Upgrade a Step 1 database without losing its lines.
    if (!db.record("equipment").contains("power_kw"))
        run("ALTER TABLE equipment ADD COLUMN power_kw REAL NOT NULL DEFAULT 0");
    if (!db.record("equipment").contains("capacity"))
        run("ALTER TABLE equipment ADD COLUMN capacity INTEGER NOT NULL DEFAULT 0");
}

BaseDeDonnee::~BaseDeDonnee() {
    {
        QSqlDatabase db = QSqlDatabase::database(connection_, false);
        db.close();
    }
    QSqlDatabase::removeDatabase(connection_);
}

QSqlDatabase BaseDeDonnee::handle() const {
    return QSqlDatabase::database(connection_);
}

void BaseDeDonnee::prepare(QSqlQuery& query, const char* sql) {
    if (!query.prepare(sql))
        throw SmartLineError(query.lastError().text().toStdString());
}

void BaseDeDonnee::exec(QSqlQuery& query) {
    if (!query.exec())
        throw SmartLineError(query.lastError().text().toStdString());
}
}
