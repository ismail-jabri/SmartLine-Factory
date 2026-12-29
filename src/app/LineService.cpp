#include "app/LineService.h"

namespace smartline {

void LineService::createLine(const std::string& name) {
    ProductionLine line(name, factory_.family());
    line.add(factory_.createMachine());
    line.add(factory_.createRobot());
    line.add(factory_.createSensor());
    line.add(factory_.createQualityDevice());
    repository_.save(line);
}

std::vector<ProductionLine> LineService::lines() const {
    return repository_.loadAll();
}
}
