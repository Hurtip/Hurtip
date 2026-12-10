#pragma once

#include "hurtip/ast/ast.hpp"
#include "hurtip/modules/function_registry.hpp"

#include <memory>
#include <vector>

namespace hurtip
{

class Environment;

enum class ModuleState
{
    Loading,
    Loaded
};

struct ModuleRecord
{
    // Owns the AST nodes referenced by the function registry.
    std::unique_ptr<std::vector<std::unique_ptr<ASTNode>>> statements;

    std::shared_ptr<Environment> environment;

    FunctionRegistry functions;

    ModuleState state = ModuleState::Loading;
};

} // namespace hurtip
