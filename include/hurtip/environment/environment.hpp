
#pragma once

#include "hurtip/runtime/value.hpp"

#include <memory>
#include <string>
#include <unordered_map>

namespace hurtip
{

class Environment
{
public:
    explicit Environment(std::shared_ptr<Environment> parent = nullptr);

    bool define(const std::string& name, const RuntimeValue& value);

    bool assign(const std::string& name, const RuntimeValue& value);

    bool get(const std::string& name, RuntimeValue& value) const;

    bool contains(const std::string& name) const;

private:
    std::unordered_map<std::string, RuntimeValue> variables;

    std::shared_ptr<Environment> parent;
};

} // namespace hurtip
