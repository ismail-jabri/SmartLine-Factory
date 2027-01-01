#pragma once
#include <memory>
#include <mutex>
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

    long long id() const { return id_; }          // 0 = not saved yet
    void setId(long long id) { id_ = id; }
    const std::string& name() const { return name_; }
    void rename(const std::string& name) {
        if (name.find_first_not_of(" \t") == std::string::npos)
            throw SmartLineError("Equipment name is empty");
        name_ = name;
    }
    EquipmentState state() const {
        std::lock_guard<std::mutex> lock(stateMutex_);
        return state_;
    }
    void setState(EquipmentState state) {
        std::lock_guard<std::mutex> lock(stateMutex_);
        state_ = state;
    }
    virtual EquipmentType type() const = 0;

    std::string describe() const { return name_; }
    std::string describe(const std::string& prefix) const { return prefix + name_; }

    bool operator==(const Equipment& other) const {
        return this == &other || (id_ != 0 && id_ == other.id_);
    }

protected:
    Equipment(const std::string& name, EquipmentState state) : state_(state) { rename(name); }

private:
    long long id_ = 0;
    std::string name_;
    EquipmentState state_;
    mutable std::mutex stateMutex_;
};

class Machine : public Equipment {
public:
    Machine(const std::string& name, std::string family, double powerKw = 0, int capacity = 0,
            EquipmentState s = EquipmentState::Stopped)
        : Equipment(name, s), family_(std::move(family)) {
        setCharacteristics(powerKw, capacity);
    }
    EquipmentType type() const override { return EquipmentType::Machine; }

    const std::string& family() const { return family_; }
    double powerKw() const { return powerKw_; }
    int capacity() const { return capacity_; }        // parts per hour
    void setCharacteristics(double powerKw, int capacity) {
        if (powerKw < 0 || capacity < 0) throw SmartLineError("Negative characteristic");
        powerKw_ = powerKw;
        capacity_ = capacity;
    }

    // Prototype: the copy has no identifier; the database gives it a new one.
    std::unique_ptr<Machine> clone() const {
        return std::make_unique<Machine>(name(), family_, powerKw_, capacity_, state());
    }

    // Name hiding: this describe() hides BOTH base overloads.
    // The using-declaration makes describe(prefix) visible again.
    using Equipment::describe;
    std::string describe() const {
        return name() + " (" + std::to_string(capacity_) + " parts/h)";
    }

private:
    std::string family_;
    double powerKw_ = 0;
    int capacity_ = 0;
};

class Robot : public Equipment {
public:
    explicit Robot(const std::string& name, EquipmentState s = EquipmentState::Stopped)
        : Equipment(name, s) {}
    EquipmentType type() const override { return EquipmentType::Robot; }
};

class Sensor : public Equipment {
public:
    explicit Sensor(const std::string& name, EquipmentState s = EquipmentState::Stopped)
        : Equipment(name, s) {}
    EquipmentType type() const override { return EquipmentType::Sensor; }
};

class QualityDevice : public Equipment {
public:
    explicit QualityDevice(const std::string& name, EquipmentState s = EquipmentState::Stopped)
        : Equipment(name, s) {}
    EquipmentType type() const override { return EquipmentType::QualityDevice; }
};
}
