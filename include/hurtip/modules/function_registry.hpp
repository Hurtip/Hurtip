#pragma once

#include <string>
#include <unordered_map>

namespace hurtip
{

struct FunctionDeclaration;

using FunctionRegistry =
    std::unordered_map<std::string, const FunctionDeclaration*>;

} // namespace hurtip
