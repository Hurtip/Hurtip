
#pragma once

#include <memory>
#include <string>
#include <variant>
#include <vector>

namespace hurtip
{

struct ArrayValue;

using RuntimeValue = std::variant<std::string, double, bool, std::shared_ptr<ArrayValue>>;

struct ArrayValue
{
    std::vector<RuntimeValue> elements;
};

} // namespace hurtip
