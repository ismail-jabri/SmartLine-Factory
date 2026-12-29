#include "data/BaseDeDonnee.h"
#include <QSqlError>
#include <QUuid>
#include "domain/Errors.h"

namespace smartline {

BaseDeDonnee::BaseDeDonnee(const QString& path)
    : connection_(QUuid::createUuid().toString()) {
    QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE", connection_);
    db.setDatabaseName(path);
    if (!db.open()) throw SmartLineError(db.lastError().text().toStdString());

    const char* statements[] = {
        "PRAGMA foreign_keys = ON",
        "CREATE TABLE IF NOT EXISTS lines ("
        " id INTEGER PRIMARY KEY AUTOINCREMENT,"
        " name TEXT NOT NULL UNIQUE,"
        " family TEXT NOT NULL)",
        "CREATE TABLE IF NOT EXISTS equipment ("
        " id INTEGER PRIMARY KEY AUTOINCREMENT,"
        " line_id INTEGER NOT NULL REFERENCES lines(id) ON DELETE CASCADE,"
        " type INTEGER NOT NULL,"
        " name TEXT NOT NULL,"
        " state INTEGER NOT NULL)"};

    for (const char* sql : statements) {
        QSqlQuery query(db);
        prepare(query, sql);
        exec(query);
    }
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
