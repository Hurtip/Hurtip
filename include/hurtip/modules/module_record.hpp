#pragma once

#include "hurtip/modules/function_registry.hpp"

#include <memory>

namespace hurtip
{

class Environment;

struct ModuleRecord
{
    std::shared_ptr<Environment> environment;
    FunctionRegistry functions;
};

} // namespace hurtip
