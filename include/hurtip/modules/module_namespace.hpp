#pragma once

#include "hurtip/modules/function_registry.hpp"

#include <string>

namespace hurtip
{

struct ModuleNamespace
{
    std::string moduleKey;

    FunctionRegistry functions;
};

} // namespace hurtip
