#pragma once
#include <vector>
#include "domain/ProductionLine.h"

namespace smartline {
class ILineRepository {
public:
    virtual ~ILineRepository() = default;
    virtual void save(const ProductionLine& line) = 0;
    virtual std::vector<ProductionLine> loadAll() const = 0;
    virtual void rename(long long lineId, const std::string& name) = 0;
    virtual void remove(long long lineId) = 0;
    virtual void addEquipment(long long lineId, const Equipment& item) = 0;
    virtual void updateEquipment(const Equipment& item) = 0;
};
}
