#include "app/LineService.h"
#include <algorithm>
#include <cctype>

namespace smartline {

void LineService::createLine(const std::string& name, const std::string& family) {
    const auto it = factories_.find(family);
    if (it == factories_.end()) throw SmartLineError("Unknown family");
    const IEquipmentFactory& factory = *it->second;
    ProductionLine line(name, factory.family());
    line.add(factory.createMachine());
    line.add(factory.createRobot());
    line.add(factory.createSensor());
    line.add(factory.createQualityDevice());
    repository_.save(line);
}

ProductionLine LineService::find(long long lineId) const {
    auto all = repository_.loadAll();
    const auto it = std::find_if(all.begin(), all.end(),
        [lineId](const ProductionLine& line) { return line.id() == lineId; });
    if (it == all.end()) throw SmartLineError("Line not found");
    return std::move(*it);
}

std::shared_ptr<ProductionLine> LineService::open(long long lineId) const {
    return std::make_shared<ProductionLine>(find(lineId));
}

void LineService::renameLine(long long lineId, const std::string& name) {
    ProductionLine line = find(lineId);
    line.rename(name);
    repository_.rename(lineId, line.name());
}

void LineService::deleteLine(long long lineId) { repository_.remove(lineId); }

void LineService::addFromModel(long long lineId, const std::string& model) {
    ProductionLine line = find(lineId);
    auto copy = registry_.model(model).clone();
    const Machine& machine = *copy;
    line.add(std::move(copy));                 // checks compatibility
    repository_.addEquipment(lineId, machine);
}

void LineService::updateEquipment(long long lineId, long long equipmentId,
                                  const std::string& name, double powerKw, int capacity) {
    const ProductionLine line = find(lineId);
    const auto& items = line.equipment();
    const auto it = std::find_if(items.begin(), items.end(),
        [equipmentId](const auto& item) { return item->id() == equipmentId; });
    if (it == items.end()) throw SmartLineError("Equipment not found");
    (*it)->rename(name);
    if (auto* machine = dynamic_cast<Machine*>(it->get()))
        machine->setCharacteristics(powerKw, capacity);
    repository_.updateEquipment(**it);
}

std::vector<ProductionLine> LineService::lines(const std::string& search) const {
    const auto same = [](unsigned char a, unsigned char b) {
        return std::tolower(a) == std::tolower(b);
    };
    auto result = repository_.loadAll();
    result.erase(std::remove_if(result.begin(), result.end(),
        [&](const ProductionLine& line) {
            const std::string& name = line.name();
            return !search.empty() && std::search(name.begin(), name.end(),
                search.begin(), search.end(), same) == name.end();
        }), result.end());
    std::sort(result.begin(), result.end(),
        [](const ProductionLine& a, const ProductionLine& b) { return a.name() < b.name(); });
    return result;
}

std::vector<std::string> LineService::families() const {
    std::vector<std::string> result;
    for (const auto& entry : factories_) result.push_back(entry.first);
    return result;
}

std::vector<std::string> LineService::models(const std::string& family) const {
    return registry_.names(family);
}
}
