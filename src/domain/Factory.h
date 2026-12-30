#pragma once
#include <map>
#include <memory>
#include <string>
#include "domain/Equipment.h"

namespace smartline {

class IEquipmentFactory {
public:
    virtual ~IEquipmentFactory() = default;
    virtual std::string family() const = 0;
    virtual std::unique_ptr<Machine> createMachine() const = 0;
    virtual std::unique_ptr<Robot> createRobot() const = 0;
    virtual std::unique_ptr<Sensor> createSensor() const = 0;
    virtual std::unique_ptr<QualityDevice> createQualityDevice() const = 0;
};

class AutomotiveFactory : public IEquipmentFactory {
public:
    std::string family() const override { return "Automotive"; }
    std::unique_ptr<Machine> createMachine() const override {
        return std::make_unique<Machine>("Stamping press", family(), 75, 600);
    }
    std::unique_ptr<Robot> createRobot() const override {
        return std::make_unique<Robot>("Welding robot");
    }
    std::unique_ptr<Sensor> createSensor() const override {
        return std::make_unique<Sensor>("Position sensor");
    }
    std::unique_ptr<QualityDevice> createQualityDevice() const override {
        return std::make_unique<QualityDevice>("Dimensional scanner");
    }
};

class ElectronicsFactory : public IEquipmentFactory {
public:
    std::string family() const override { return "Electronics"; }
    std::unique_ptr<Machine> createMachine() const override {
        return std::make_unique<Machine>("Solder paste printer", family(), 3, 240);
    }
    std::unique_ptr<Robot> createRobot() const override {
        return std::make_unique<Robot>("Assembly robot");
    }
    std::unique_ptr<Sensor> createSensor() const override {
        return std::make_unique<Sensor>("Temperature sensor");
    }
    std::unique_ptr<QualityDevice> createQualityDevice() const override {
        return std::make_unique<QualityDevice>("Optical inspection camera");
    }
};

using FactoryMap = std::map<std::string, std::unique_ptr<IEquipmentFactory>>;
}
