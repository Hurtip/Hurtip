#pragma once

#include "hurtip/runtime/value.hpp"

#include <functional>
#include <string>
#include <unordered_map>
#include <vector>

namespace hurtip
{

using NativeFunction = std::function<RuntimeValue(const std::vector<RuntimeValue>&)>;

using NativeFunctionRegistry = std::unordered_map<std::string, NativeFunction>;

} // namespace hurtip