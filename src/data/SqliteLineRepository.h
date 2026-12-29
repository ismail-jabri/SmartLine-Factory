#pragma once
#include "data/BaseDeDonnee.h"
#include "domain/ILineRepository.h"

namespace smartline {
class SqliteLineRepository : public ILineRepository {
public:
    explicit SqliteLineRepository(const BaseDeDonnee& database) : database_(database) {}
    void save(const ProductionLine& line) override;
    std::vector<ProductionLine> loadAll() const override;

private:
    const BaseDeDonnee& database_;
};
}
