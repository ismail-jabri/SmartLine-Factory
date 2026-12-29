#pragma once
#include <string>
#include <vector>
#include "domain/Factory.h"
#include "domain/ILineRepository.h"

namespace smartline {
class LineService {
public:
    LineService(ILineRepository& repository, const IEquipmentFactory& factory)
        : repository_(repository), factory_(factory) {}

    void createLine(const std::string& name);
    std::vector<ProductionLine> lines() const;

private:
    ILineRepository& repository_;
    const IEquipmentFactory& factory_;
};
}
