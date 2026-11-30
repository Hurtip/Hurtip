#pragma once

#include "hurtip/modules/native_registry.hpp"

#include <string>

namespace hurtip
{

class ModuleManager
{
public:
    ModuleManager() = default;

    explicit ModuleManager(NativeRegistry registry);

    void registerNativeLibrary(
        const std::string& name,
        NativeFunctionRegistry functions);

    bool hasNativeLibrary(
        const std::string& name) const;

    const NativeFunction* findNativeFunction(
        const std::string& libraryName,
        const std::string& functionName) const;

private:
    NativeRegistry nativeRegistry;
};

} // namespace hurtip
