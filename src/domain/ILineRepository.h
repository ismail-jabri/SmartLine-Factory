#pragma once
#include <vector>
#include "domain/ProductionLine.h"

namespace smartline {
class ILineRepository {
public:
    virtual ~ILineRepository() = default;
    virtual void save(const ProductionLine& line) = 0;
    virtual std::vector<ProductionLine> loadAll() const = 0;
};
}