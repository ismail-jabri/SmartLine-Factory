#pragma once
#include <map>
#include <string>
#include <vector>
#include "domain/Equipment.h"

namespace smartline {
class PrototypeRegistry {
public:
    void add(std::unique_ptr<Machine> model) {
        if (!model) throw SmartLineError("Null model");
        const std::string key = model->name();
        if (!models_.emplace(key, std::move(model)).second)
            throw SmartLineError("Duplicate model");
    }
    const Machine& model(const std::string& name) const {
        const auto it = models_.find(name);
        if (it == models_.end()) throw SmartLineError("Unknown model");
        return *it->second;
    }
    std::vector<std::string> names(const std::string& family) const {
        std::vector<std::string> result;
        for (const auto& [name, machine] : models_)
            if (machine->family() == family) result.push_back(name);
        return result;
    }
private:
    std::map<std::string, std::unique_ptr<Machine>> models_;
};
}
