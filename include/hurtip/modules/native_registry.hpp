
#pragma once

#include "hurtip/modules/native_function.hpp"

#include <string>
#include <unordered_map>

namespace hurtip
{

class NativeRegistry
{
public:
    void registerLibrary(const std::string& name, NativeFunctionRegistry functions);

    bool hasLibrary(const std::string& name) const;

    const NativeFunctionRegistry* findLibrary(const std::string& name) const;

    const NativeFunction* findFunction(const std::string& libraryName,
                                       const std::string& functionName) const;

private:
    std::unordered_map<std::string, NativeFunctionRegistry> libraries;
};

} // namespace hurtip
