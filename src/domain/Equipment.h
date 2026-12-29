#pragma once
#include <string>
#include <utility>
#include "domain/Errors.h"

namespace smartline {

enum class EquipmentType { Machine, Robot, Sensor, QualityDevice };
enum class EquipmentState { Stopped, Running, Fault };

class Equipment {
public:
    virtual ~Equipment() = default;
    Equipment(const Equipment&) = delete;
    Equipment& operator=(const Equipment&) = delete;

    const std::string& name() const { return name_; }
    EquipmentState state() const { return state_; }
    virtual EquipmentType type() const = 0;

protected:
    Equipment(std::string name, EquipmentState state)
        : name_(std::move(name)), state_(state) {
        if (name_.empty()) throw SmartLineError("Equipment name is empty");
    }

private:
    std::string name_;
    EquipmentState state_;
};

class Machine : public Equipment {
public:
    explicit Machine(std::string name, EquipmentState s = EquipmentState::Stopped)
        : Equipment(std::move(name), s) {}
    EquipmentType type() const override { return EquipmentType::Machine; }
};

class Robot : public Equipment {
public:
    explicit Robot(std::string name, EquipmentState s = EquipmentState::Stopped)
        : Equipment(std::move(name), s) {}
    EquipmentType type() const override { return EquipmentType::Robot; }
};

class Sensor : public Equipment {
public:
    explicit Sensor(std::string name, EquipmentState s = EquipmentState::Stopped)
        : Equipment(std::move(name), s) {}
    EquipmentType type() const override { return EquipmentType::Sensor; }
};

class QualityDevice : public Equipment {
public:
    explicit QualityDevice(std::string name, EquipmentState s = EquipmentState::Stopped)
        : Equipment(std::move(name), s) {}
    EquipmentType type() const override { return EquipmentType::QualityDevice; }
};
}