#pragma once
#include <memory>
#include <string>
#include <utility>
#include <vector>
#include "domain/Equipment.h"

namespace smartline {

class ProductionLine {
public:
    ProductionLine(std::string name, std::string family)
        : name_(std::move(name)), family_(std::move(family)) {
        if (name_.find_first_not_of(" \t") == std::string::npos)
            throw SmartLineError("Line name is empty");
    }

    void add(std::unique_ptr<Equipment> item) {
        if (!item) throw SmartLineError("Null equipment");
        equipment_.push_back(std::move(item));
    }

    const std::string& name() const { return name_; }
    const std::string& family() const { return family_; }
    const std::vector<std::unique_ptr<Equipment>>& equipment() const { return equipment_; }

private:
    std::string name_;
    std::string family_;
    std::vector<std::unique_ptr<Equipment>> equipment_;
};
}