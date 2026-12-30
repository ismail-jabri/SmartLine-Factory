#pragma once
#include "data/BaseDeDonnee.h"
#include "domain/ILineRepository.h"

namespace smartline {
class SqliteLineRepository : public ILineRepository {
public:
    explicit SqliteLineRepository(const BaseDeDonnee& database) : database_(database) {}
    void save(const ProductionLine& line) override;
    std::vector<ProductionLine> loadAll() const override;
    void rename(long long lineId, const std::string& name) override;
    void remove(long long lineId) override;
    void addEquipment(long long lineId, const Equipment& item) override;
    void updateEquipment(const Equipment& item) override;

private:
    const BaseDeDonnee& database_;
};
}
