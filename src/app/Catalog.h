#pragma once
#include "domain/Factory.h"
#include "domain/PrototypeRegistry.h"

namespace smartline {
inline FactoryMap makeFactories() {
    FactoryMap factories;
    factories.emplace("Automotive", std::make_unique<AutomotiveFactory>());
    factories.emplace("Electronics", std::make_unique<ElectronicsFactory>());
    return factories;
}

inline void registerModels(PrototypeRegistry& registry) {
    registry.add(std::make_unique<Machine>("CNC milling machine", "Automotive", 22, 120));
    registry.add(std::make_unique<Machine>("Painting machine", "Automotive", 15, 60));
    registry.add(std::make_unique<Machine>("Pick-and-place machine", "Electronics", 5, 900));
    registry.add(std::make_unique<Machine>("Reflow oven", "Electronics", 30, 300));
}
}
