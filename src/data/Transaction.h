#pragma once
#include <QSqlDatabase>
#include "domain/Errors.h"

namespace smartline {
class Transaction {
public:
    explicit Transaction(QSqlDatabase db) : db_(db) {
        if (!db_.transaction()) throw SmartLineError("Cannot start transaction");
    }
    ~Transaction() {
        if (!committed_) db_.rollback();
    }
    Transaction(const Transaction&) = delete;
    Transaction& operator=(const Transaction&) = delete;

    void commit() {
        if (!db_.commit()) throw SmartLineError("Cannot commit transaction");
        committed_ = true;
    }

private:
    QSqlDatabase db_;
    bool committed_ = false;
};
}
