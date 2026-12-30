#pragma once
#include <algorithm>
#include <memory>
#include <string>
#include <utility>
#include <vector>
#include "domain/Equipment.h"

namespace smartline {

class ProductionLine {
public:
    ProductionLine(const std::string& name, std::string family, long long id = 0)
        : id_(id), family_(std::move(family)) {
        rename(name);
    }

    void add(std::unique_ptr<Equipment> item) {
        if (!item) throw SmartLineError("Null equipment");
        const auto* machine = dynamic_cast<const Machine*>(item.get());
        if (machine && machine->family() != family_)
            throw SmartLineError("Machine is not compatible with the line family");
        if (std::any_of(equipment_.begin(), equipment_.end(),
                        [&item](const auto& other) { return *other == *item; }))
            throw SmartLineError("Equipment is already in the line");
        equipment_.push_back(std::move(item));
    }

    void rename(const std::string& name) {
        if (name.find_first_not_of(" \t") == std::string::npos)
            throw SmartLineError("Line name is empty");
        name_ = name;
    }

    long long id() const { return id_; }
    const std::string& name() const { return name_; }
    const std::string& family() const { return family_; }
    const std::vector<std::unique_ptr<Equipment>>& equipment() const { return equipment_; }

private:
    long long id_;
    std::string name_;
    std::string family_;
    std::vector<std::unique_ptr<Equipment>> equipment_;
};
}
