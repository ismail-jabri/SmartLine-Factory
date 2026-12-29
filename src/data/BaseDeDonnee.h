#pragma once
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QString>

namespace smartline {
class BaseDeDonnee {
public:
    explicit BaseDeDonnee(const QString& path);
    ~BaseDeDonnee();
    BaseDeDonnee(const BaseDeDonnee&) = delete;
    BaseDeDonnee& operator=(const BaseDeDonnee&) = delete;

    QSqlDatabase handle() const;
    static void prepare(QSqlQuery& query, const char* sql);
    static void exec(QSqlQuery& query);

private:
    QString connection_;
};
}
