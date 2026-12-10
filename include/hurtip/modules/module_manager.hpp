#pragma once

#include "hurtip/modules/function_registry.hpp"
#include "hurtip/modules/module_namespace.hpp"
#include "hurtip/modules/module_record.hpp"
#include "hurtip/modules/native_registry.hpp"

#include <optional>
#include <string>
#include <unordered_map>

namespace hurtip
{

class ModuleManager
{
public:
    ModuleManager() = default;

    explicit ModuleManager(NativeRegistry registry);

    void registerNativeLibrary(const std::string& name, NativeFunctionRegistry functions);

    bool hasNativeLibrary(const std::string& name) const;

    const NativeFunction* findNativeFunction(const std::string& libraryName,
                                             const std::string& functionName) const;

    bool registerNativeAlias(const std::string& alias, const std::string& libraryName);

    const std::string* findNativeAlias(const std::string& alias) const;

    bool hasNativeAlias(const std::string& alias) const;

    bool registerModuleNamespace(const std::string& alias, const std::string& moduleKey,
                                 FunctionRegistry functions = {});

    bool hasModuleNamespace(const std::string& alias) const;

    FunctionRegistry* findModuleNamespace(const std::string& alias);

    const FunctionRegistry* findModuleNamespace(const std::string& alias) const;

    const std::string* findModuleKey(const std::string& alias) const;

    bool setModuleEnvironment(const std::string& moduleKey,
                              std::shared_ptr<Environment> environment);

    std::shared_ptr<Environment> findModuleEnvironment(const std::string& moduleKey) const;

    bool setModuleStatements(const std::string& moduleKey,
                             std::unique_ptr<std::vector<std::unique_ptr<ASTNode>>> statements);

    const std::vector<std::unique_ptr<ASTNode>>*
    findModuleStatements(const std::string& moduleKey) const;

    std::optional<ModuleState> findModuleState(const std::string& moduleKey) const;

    bool markModuleLoaded(const std::string& moduleKey);

    // Remove an incomplete module and all its aliases.
    // Successfully loaded modules are preserved.
    bool rollbackModuleLoad(const std::string& moduleKey) noexcept;

    bool removeModuleNamespace(const std::string& alias);

private:
    NativeRegistry nativeRegistry;

    std::unordered_map<std::string, std::string> nativeAliases;

    std::unordered_map<std::string, ModuleNamespace> moduleNamespaces;

    std::unordered_map<std::string, ModuleRecord> modules;
};

} // namespace hurtip
