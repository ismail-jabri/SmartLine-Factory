#pragma once
#include <string>
#include <vector>
#include "domain/Factory.h"
#include "domain/ILineRepository.h"
#include "domain/PrototypeRegistry.h"

namespace smartline {
class LineService {
public:
    LineService(ILineRepository& repository, const FactoryMap& factories,
                const PrototypeRegistry& registry)
        : repository_(repository), factories_(factories), registry_(registry) {}

    void createLine(const std::string& name, const std::string& family);
    void renameLine(long long lineId, const std::string& name);
    void deleteLine(long long lineId);
    void addFromModel(long long lineId, const std::string& model);
    void updateEquipment(long long lineId, long long equipmentId, const std::string& name,
                         double powerKw, int capacity);
    // Lines whose name contains the text (ignoring ASCII case), sorted by name.
    std::vector<ProductionLine> lines(const std::string& search = "") const;
    std::vector<std::string> families() const;
    std::shared_ptr<ProductionLine> open(long long lineId) const;
    std::vector<std::string> models(const std::string& family) const;

private:
    ProductionLine find(long long lineId) const;

    ILineRepository& repository_;
    const FactoryMap& factories_;
    const PrototypeRegistry& registry_;
};
}
