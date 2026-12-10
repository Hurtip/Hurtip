#include "hurtip/interpreter/interpreter.hpp"
#include "hurtip/parser/parser.hpp"
#include "interpreter_signals.hpp"

#include "hurtip/lexer/lexer.hpp"

#include <cmath>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>

namespace hurtip
{
namespace
{
struct BreakSignal
{
    int line;
};

struct ContinueSignal
{
    int line;
};
} // namespace

// Interpreter construction

Interpreter::Interpreter(NativeRegistry registry)
    : moduleManager(std::move(registry))
{
}

// Interpreter entry points

void Interpreter::interpret(const std::vector<std::unique_ptr<ASTNode>>& statements)
{
    currentFilePath.clear();
    currentNamespace.clear();
    currentEnvironment = globalEnvironment;

    executeStatements(statements);
}

void Interpreter::interpret(const std::vector<std::unique_ptr<ASTNode>>& statements,
                            const std::filesystem::path& sourcePath)
{
    currentFilePath = std::filesystem::absolute(sourcePath).lexically_normal();

    std::error_code error;

    std::filesystem::path canonicalPath = std::filesystem::weakly_canonical(currentFilePath, error);

    if (!error)
    {
        currentFilePath = canonicalPath;
    }

    currentNamespace.clear();
    currentEnvironment = globalEnvironment;

    executeStatements(statements);
}

// Native library registration

void Interpreter::registerLibrary(const std::string& name, NativeFunctionRegistry nativeFunctions)
{
    moduleManager.registerNativeLibrary(name, std::move(nativeFunctions));
}

// Statement execution

void Interpreter::executeStatements(const std::vector<std::unique_ptr<ASTNode>>& statements)
{
    for (const auto& statement : statements)
    {
        try
        {
            execute(*statement);
        }
        catch (const BreakSignal& signal)
        {
            throw std::runtime_error("Line " + std::to_string(signal.line) +
                                     ": 'break' can only be used inside a loop");
        }
        catch (const ContinueSignal& signal)
        {
            throw std::runtime_error("Line " + std::to_string(signal.line) +
                                     ": 'continue' can only be used inside a loop");
        }
    }
}

void Interpreter::execute(const ASTNode& statement)
{
    // Variable declaration
    if (const auto* create = dynamic_cast<const CreateStatement*>(&statement))
    {
        RuntimeValue value = evaluate(*create->value);

        if (!currentEnvironment->define(create->name, value))
        {
            throw std::runtime_error("Line " + std::to_string(create->line) +
                                     ": Variable already declared: " + create->name);
        }

        return;
    }
    // Variable increment

    if (const auto* increment = dynamic_cast<const IncrementStatement*>(&statement))
    {
        RuntimeValue value;

        if (!currentEnvironment->get(increment->name, value))
        {
            throw std::runtime_error("Line " + std::to_string(increment->line) +
                                     ": Undefined variable: " + increment->name);
        }

        const double* number = std::get_if<double>(&value);

        if (!number)
        {
            throw std::runtime_error("Line " + std::to_string(increment->line) +
                                     ": Increment operator requires a number");
        }

        const double result = *number + 1.0;

        if (!currentEnvironment->assign(increment->name, result))
        {
            throw std::runtime_error("Line " + std::to_string(increment->line) +
                                     ": Undefined variable: " + increment->name);
        }

        return;
    }
    // Variable assignment

    if (const auto* assignment = dynamic_cast<const AssignmentStatement*>(&statement))
    {
        // Assignment using an expression target.

        if (assignment->target)
        {
            // Direct variable assignment.

            if (const auto* identifier =
                    dynamic_cast<const IdentifierExpression*>(assignment->target.get()))
            {
                if (!currentEnvironment->contains(identifier->name))
                {
                    throw std::runtime_error("Line " + std::to_string(assignment->line) +
                                             ": Undefined variable: " + identifier->name);
                }

                RuntimeValue value = evaluate(*assignment->value);

                currentEnvironment->assign(identifier->name, value);

                return;
            }

            // Array element assignment.

            if (const auto* index = dynamic_cast<const IndexExpression*>(assignment->target.get()))
            {
                RuntimeValue object = evaluate(*index->object);
                RuntimeValue indexValue = evaluate(*index->index);

                const auto* array = std::get_if<std::shared_ptr<ArrayValue>>(&object);

                if (!array || !*array)
                {
                    throw std::runtime_error("Line " + std::to_string(index->line) +
                                             ": Index assignment requires an array");
                }

                const auto* number = std::get_if<double>(&indexValue);

                if (!number)
                {
                    throw std::runtime_error("Line " + std::to_string(index->line) +
                                             ": Array index must be a number");
                }

                if (!std::isfinite(*number) || *number < 0.0 || std::floor(*number) != *number)
                {
                    throw std::runtime_error("Line " + std::to_string(index->line) +
                                             ": Array index must be a non-negative integer");
                }

                const std::size_t arrayIndex = static_cast<std::size_t>(*number);

                if (arrayIndex >= (*array)->elements.size())
                {
                    (*array)->elements.resize(arrayIndex + 1, 0.0);
                }

                RuntimeValue value = evaluate(*assignment->value);

                (*array)->elements[arrayIndex] = value;

                return;
            }

            throw std::runtime_error("Line " + std::to_string(assignment->line) +
                                     ": Invalid assignment target");
        }

        // Legacy assignment support.

        if (!currentEnvironment->contains(assignment->name))
        {
            throw std::runtime_error("Line " + std::to_string(assignment->line) +
                                     ": Undefined variable: " + assignment->name);
        }

        RuntimeValue value = evaluate(*assignment->value);

        currentEnvironment->assign(assignment->name, value);

        return;
    }

    // Load statement

    if (const auto* load = dynamic_cast<const LoadStatement*>(&statement))
    {
        executeLoad(*load);

        return;
    }

    // Import statement

    if (const auto* import = dynamic_cast<const ImportStatement*>(&statement))
    {
        executeImport(*import);

        return;
    }

    // Function declaration

    if (const auto* function = dynamic_cast<const FunctionDeclaration*>(&statement))
    {
        FunctionRegistry* registry = &functions;

        if (!currentNamespace.empty())
        {
            auto* namespaceFunctions = moduleManager.findModuleNamespace(currentNamespace);

            if (namespaceFunctions == nullptr)
            {
                throw std::runtime_error("Line " + std::to_string(function->line) +
                                         ": Namespace not initialized: " + currentNamespace);
            }

            registry = namespaceFunctions;
        }

        if (registry->find(function->name) != registry->end())
        {
            throw std::runtime_error("Line " + std::to_string(function->line) +
                                     ": Function already declared: " + function->name);
        }

        registry->emplace(function->name, function);

        return;
    }

    // Return statement

    if (const auto* returnStatement = dynamic_cast<const ReturnStatement*>(&statement))
    {
        RuntimeValue value = std::string("");

        if (returnStatement->value)
        {
            value = evaluate(*returnStatement->value);
        }

        throw detail::ReturnSignal{value};
    }

    // If statement

    if (const auto* ifStatement = dynamic_cast<const IfStatement*>(&statement))
    {
        RuntimeValue condition = evaluate(*ifStatement->condition);

        const bool* boolean = std::get_if<bool>(&condition);

        if (!boolean)
        {
            throw std::runtime_error("Line " + std::to_string(ifStatement->line) +
                                     ": If condition must be a boolean");
        }

        if (*boolean)
        {
            execute(*ifStatement->thenBranch);
        }
        else if (ifStatement->elseBranch)
        {
            execute(*ifStatement->elseBranch);
        }

        return;
    }

    // Break statement

    if (const auto* breakStatement = dynamic_cast<const BreakStatement*>(&statement))
    {
        throw BreakSignal{breakStatement->line};
    }

    // Continue statement

    if (const auto* continueStatement = dynamic_cast<const ContinueStatement*>(&statement))
    {
        throw ContinueSignal{continueStatement->line};
    }

    // For statement

    if (const auto* forStatement = dynamic_cast<const ForStatement*>(&statement))
    {
        const auto previousEnvironment = currentEnvironment;

        currentEnvironment = std::make_shared<Environment>(previousEnvironment);

        try
        {
            // Initialization
            execute(*forStatement->initializer);

            while (true)
            {
                // Condition
                RuntimeValue condition = evaluate(*forStatement->condition);

                const bool* boolean = std::get_if<bool>(&condition);

                if (!boolean)
                {
                    throw std::runtime_error("Line " + std::to_string(forStatement->line) +
                                             ": For condition must be a boolean");
                }

                if (!*boolean)
                {
                    break;
                }

                // Loop body
                try
                {
                    execute(*forStatement->body);
                }
                catch (const ContinueSignal&)
                {
                    // Continue still executes the increment.
                }
                catch (const BreakSignal&)
                {
                    break;
                }

                // Increment
                evaluate(*forStatement->increment);
            }
        }
        catch (...)
        {
            currentEnvironment = previousEnvironment;
            throw;
        }

        currentEnvironment = previousEnvironment;

        return;
    }

    // While statement

    if (const auto* whileStatement = dynamic_cast<const WhileStatement*>(&statement))
    {
        while (true)
        {
            RuntimeValue condition = evaluate(*whileStatement->condition);

            const bool* boolean = std::get_if<bool>(&condition);

            if (!boolean)
            {
                throw std::runtime_error("Line " + std::to_string(whileStatement->line) +
                                         ": While condition must be a boolean");
            }

            if (!*boolean)
            {
                break;
            }

            try
            {
                execute(*whileStatement->body);
            }
            catch (const ContinueSignal&)
            {
                continue;
            }
            catch (const BreakSignal&)
            {
                break;
            }
        }

        return;
    }

    // Block statement with its own environment

    if (const auto* block = dynamic_cast<const BlockStatement*>(&statement))
    {
        const auto previousEnvironment = currentEnvironment;

        currentEnvironment = std::make_shared<Environment>(previousEnvironment);

        try
        {
            for (const auto& blockStatement : block->statements)
            {
                execute(*blockStatement);
            }
        }
        catch (...)
        {
            currentEnvironment = previousEnvironment;
            throw;
        }

        currentEnvironment = previousEnvironment;

        return;
    }

    // Function call as a statement

    if (const auto* call = dynamic_cast<const CallExpression*>(&statement))
    {
        executeCall(*call);

        return;
    }

    throw std::runtime_error("Unknown statement");
}

// Module loading

void Interpreter::executeLoad(const LoadStatement& statement)
{
    std::filesystem::path modulePath(statement.path);

    if (modulePath.extension() != ".hurtip")
    {
        throw std::runtime_error("Line " + std::to_string(statement.line) +
                                 ": Modules must use the .hurtip extension");
    }

    // Resolve paths relative to the file containing the load statement.

    if (modulePath.is_relative())
    {
        if (!currentFilePath.empty())
        {
            modulePath = currentFilePath.parent_path() / modulePath;
        }
        else
        {
            modulePath = std::filesystem::current_path() / modulePath;
        }
    }

    modulePath = std::filesystem::absolute(modulePath).lexically_normal();

    std::error_code error;

    std::filesystem::path canonicalPath = std::filesystem::weakly_canonical(modulePath, error);

    if (!error)
    {
        modulePath = canonicalPath;
    }

    const std::string moduleKey = modulePath.string();

    const std::string alias =
        statement.alias.empty() ? modulePath.stem().string() : statement.alias;

    // A module cannot reuse an alias assigned to a native library.

    if (moduleManager.hasNativeAlias(alias))
    {
        throw std::runtime_error("Line " + std::to_string(statement.line) +
                                 ": Namespace already imported: " + alias);
    }

    const auto moduleState =
        moduleManager.findModuleState(moduleKey);

    // A namespace cannot be reused for a different module.

    const auto* existingModuleKey = moduleManager.findModuleKey(alias);

    if (existingModuleKey != nullptr)
    {
        if (*existingModuleKey != moduleKey ||
            moduleState != ModuleState::Loaded)
        {
            throw std::runtime_error("Line " + std::to_string(statement.line) +
                                     ": Namespace already declared: " + alias);
        }
    }

    // Reuse an already loaded module.

    if (moduleState == ModuleState::Loaded)
    {
        if (!moduleManager.registerModuleNamespace(
                alias, moduleKey))
        {
            throw std::runtime_error("Line " + std::to_string(statement.line) +
                                     ": Namespace already declared: " + alias);
        }

        return;
    }

    // Detect circular dependencies.

    if (moduleState == ModuleState::Loading)
    {
        throw std::runtime_error("Line " + std::to_string(statement.line) +
                                 ": Circular module dependency: " + moduleKey);
    }

    std::ifstream file(modulePath);

    if (!file.is_open())
    {
        throw std::runtime_error("Line " + std::to_string(statement.line) +
                                 ": Could not open module: " + moduleKey);
    }

    std::stringstream buffer;

    buffer << file.rdbuf();

    if (file.bad())
    {
        throw std::runtime_error("Could not read module: " + moduleKey);
    }

    const std::string source = buffer.str();

    std::filesystem::path previousFilePath = currentFilePath;

    std::string previousNamespace = currentNamespace;

    auto previousEnvironment = currentEnvironment;

    bool contextRestored = false;
    bool moduleLoadStarted = false;

    // Restore the previous context without allocating memory.

    const auto restoreContext = [&]() noexcept
    {
        if (contextRestored)
        {
            return;
        }

        currentFilePath.swap(previousFilePath);
        currentNamespace.swap(previousNamespace);
        currentEnvironment.swap(previousEnvironment);

        contextRestored = true;
    };

    try
    {
        // Create the namespace and persistent environment.

        if (!moduleManager.registerModuleNamespace(alias, moduleKey))
        {
            throw std::runtime_error("Line " + std::to_string(statement.line) +
                                     ": Namespace already declared: " + alias);
        }

        moduleLoadStarted = true;

        auto moduleEnvironment =
            std::make_shared<Environment>(globalEnvironment);

        if (!moduleManager.setModuleEnvironment(
                moduleKey, moduleEnvironment))
        {
            throw std::runtime_error(
                "Line " + std::to_string(statement.line) +
                ": Could not initialize module environment: " + alias);
        }

        Lexer lexer(source);

        std::vector<Token> tokens = lexer.tokenize();

        Parser parser(tokens);

        auto statements = parser.parse();

        // Transfer AST ownership before executing the module.

        auto module =
            std::make_unique<std::vector<std::unique_ptr<ASTNode>>>(
                std::move(statements));

        if (!moduleManager.setModuleStatements(
                moduleKey, std::move(module)))
        {
            throw std::runtime_error(
                "Line " + std::to_string(statement.line) +
                ": Could not initialize module AST: " + alias);
        }

        const auto* modulePointer =
            moduleManager.findModuleStatements(moduleKey);

        if (modulePointer == nullptr)
        {
            throw std::runtime_error(
                "Line " + std::to_string(statement.line) +
                ": Module AST not initialized: " + alias);
        }

        // Execute the module in its own context.

        currentFilePath = modulePath;
        currentNamespace = alias;
        currentEnvironment = moduleEnvironment;

        executeStatements(*modulePointer);

        // Verify that the module namespace is initialized.

        const auto* namespaceFunctions =
            moduleManager.findModuleNamespace(alias);

        if (namespaceFunctions == nullptr)
        {
            throw std::runtime_error("Line " + std::to_string(statement.line) +
                                     ": Namespace not initialized: " + alias);
        }

        // Restore the previous execution context.

        restoreContext();

        if (!moduleManager.markModuleLoaded(moduleKey))
        {
            throw std::runtime_error(
                "Line " + std::to_string(statement.line) +
                ": Could not finalize module loading: " + alias);
        }
    }
    catch (...)
    {
        // Restore the previous execution context.

        restoreContext();

        if (moduleLoadStarted)
        {
            moduleManager.rollbackModuleLoad(moduleKey);
        }

        throw;
    }
}

// Native library importing

void Interpreter::executeImport(const ImportStatement& statement)
{
    if (!moduleManager.hasNativeLibrary(statement.name))
    {
        throw std::runtime_error("Line " + std::to_string(statement.line) +
                                 ": Unknown native library: " + statement.name);
    }

    const std::string alias =
        statement.alias.empty() ? statement.name : statement.alias;

    // A native library cannot reuse an alias assigned to a module.
    if (moduleManager.hasModuleNamespace(alias))
    {
        throw std::runtime_error("Line " + std::to_string(statement.line) +
                                 ": Namespace already declared: " + alias);
    }

    if (!moduleManager.registerNativeAlias(alias, statement.name))
    {
        throw std::runtime_error("Line " + std::to_string(statement.line) +
                                 ": Namespace already imported: " + alias);
    }
}
} // namespace hurtip
