#include "hurtip/libraries/types.hpp"

#include <stdexcept>
#include <utility>
#include <vector>
#include <type_traits>
#include <cmath>
#include <string>

namespace hurtip
{
    void registerTypesLibrary(Interpreter &interpreter)
    {
        Interpreter::NativeFunctionRegistry functions;

        functions.emplace(
            "typeof",
            [](const std::vector<RuntimeValue> &arguments) -> RuntimeValue
            {
                if (arguments.size() != 1)
                {
                    throw std::runtime_error(
                        "Function 'typeof' expects exactly 1 argument");
                }

                return std::visit([](const auto &value) -> RuntimeValue
                {
                    using T = std::decay_t<decltype(value)>;

                    if constexpr (std::is_same_v<T, double>)
                    {
                        if (std::isnan(value))
                        {
                            return "nan";
                        }

                        if (std::isinf(value))
                        {
                            return "inf";
                        }

                        return "number";
                    }

                    if constexpr (std::is_same_v<T, std::string>)
                    {
                        return "string";
                    }

                    if constexpr (std::is_same_v<T, bool>)
                    {
                        return "boolean";
                    }

                    if constexpr (std::is_same_v<T, std::shared_ptr<ArrayValue>>)
                    {
                        return "array";
                    }

                    return "unknown";

                }, arguments[0]);
            });

        functions.emplace(
            "isNumber",
            [](const std::vector<RuntimeValue> &arguments) -> RuntimeValue
            {
                if (arguments.size() != 1)
                {
                    throw std::runtime_error(
                        "Function 'isNumber' expects exactly 1 argument");
                }

                return std::visit([](const auto &value) -> RuntimeValue
                {
                    using T = std::decay_t<decltype(value)>;

                    if constexpr (std::is_same_v<T, double>)
                    {
                        if (std::isnan(value))
                        {
                            return false;
                        }

                        if (std::isinf(value))
                        {
                            return false;
                        }

                        return true;
                    }
                    return false;
                }, arguments[0]);
            });

        functions.emplace(
            "isString",
            [](const std::vector<RuntimeValue> &arguments) -> RuntimeValue
            {
                if (arguments.size() != 1)
                {
                    throw std::runtime_error(
                        "Function 'isString' expects exactly 1 argument");
                }

                return std::visit([](const auto &value) -> RuntimeValue
                {
                    using T = std::decay_t<decltype(value)>;

                    if constexpr (std::is_same_v<T, std::string>)
                    {
                        return true;
                    }
                    return false;
                }, arguments[0]);
            });

        functions.emplace(
            "isBoolean",
            [](const std::vector<RuntimeValue> &arguments) -> RuntimeValue
            {
                if (arguments.size() != 1)
                {
                    throw std::runtime_error(
                        "Function 'isBoolean' expects exactly 1 argument");
                }

                return std::visit([](const auto &value) -> RuntimeValue
                {
                    using T = std::decay_t<decltype(value)>;

                    if constexpr (std::is_same_v<T, bool>)
                    {
                        return true;
                    }
                    return false;
                }, arguments[0]);
            });

        functions.emplace(
            "isArray",
            [](const std::vector<RuntimeValue> &arguments) -> RuntimeValue
            {
                if (arguments.size() != 1)
                {
                    throw std::runtime_error(
                        "Function 'isArray' expects exactly 1 argument");
                }

                return std::visit([](const auto &value) -> RuntimeValue
                {
                    using T = std::decay_t<decltype(value)>;

                    if constexpr (std::is_same_v<T, std::shared_ptr<ArrayValue>>)
                    {
                        return true;
                    }
                    return false;
                }, arguments[0]);
            });

        functions.emplace(
            "isNaN",
            [](const std::vector<RuntimeValue> &arguments) -> RuntimeValue
            {
                if (arguments.size() != 1)
                {
                    throw std::runtime_error(
                        "Function 'isNaN' expects exactly 1 argument");
                }

                return std::visit([](const auto &value) -> RuntimeValue
                {
                    using T = std::decay_t<decltype(value)>;

                    if constexpr (std::is_same_v<T, double>)
                    {
                        if (std::isnan(value))
                        {
                            return true;
                        }
                    }
                    return false;
                }, arguments[0]);
            });

        functions.emplace(
            "isInfinity",
            [](const std::vector<RuntimeValue> &arguments) -> RuntimeValue
            {
                if (arguments.size() != 1)
                {
                    throw std::runtime_error(
                        "Function 'isInfinity' expects exactly 1 argument");
                }

                return std::visit([](const auto &value) -> RuntimeValue
                {
                    using T = std::decay_t<decltype(value)>;

                    if constexpr (std::is_same_v<T, double>)
                    {
                        if (std::isinf(value))
                        {
                            return true;
                        }
                    }
                    return false;
                }, arguments[0]);
            });

        functions.emplace(
            "isFinite",
            [](const std::vector<RuntimeValue> &arguments) -> RuntimeValue
            {
                if (arguments.size() != 1)
                {
                    throw std::runtime_error(
                        "Function 'isFinite' expects exactly 1 argument");
                }

                return std::visit([](const auto &value) -> RuntimeValue
                {
                    using T = std::decay_t<decltype(value)>;

                    if constexpr (std::is_same_v<T, double>)
                    {
                        return std::isfinite(value);
                    }
                    
                    return false;
                } ,arguments[0]);
            });

        functions.emplace(
            "isDouble",
            [](const std::vector<RuntimeValue> &arguments) -> RuntimeValue
            {
                if (arguments.size() != 1)
                {
                    throw std::runtime_error(
                        "Function 'isDouble' expects exactly 1 argument");
                }

                return std::visit([](const auto &value) -> RuntimeValue
                {
                    using T = std::decay_t<decltype(value)>;

                    if constexpr (std::is_same_v<T, double>)
                    {
                        return true;
                    }
                    return false;
                }, arguments[0]);
            });

        interpreter.registerLibrary(
            "types",
            std::move(functions));
    }
}
