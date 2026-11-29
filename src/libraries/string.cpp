#include "hurtip/libraries/string.hpp"

#include <algorithm>
#include <cerrno>
#include <cctype>
#include <cmath>
#include <cstdlib>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace hurtip
{
    namespace
    {
        bool isValidNumericString(const std::string &str)
        {
            if (str.empty())
                return false;

            std::size_t i = 0;

            if (str[i] == '+' || str[i] == '-')
                i++;

            std::size_t integerStart = i;

            while (i < str.size() &&
                   std::isdigit(static_cast<unsigned char>(str[i])))
            {
                i++;
            }

            if (i == integerStart)
                return false;

            if (i < str.size() && str[i] == '.')
            {
                i++;

                std::size_t decimalStart = i;

                while (i < str.size() &&
                       std::isdigit(static_cast<unsigned char>(str[i])))
                {
                    i++;
                }

                if (i == decimalStart)
                    return false;
            }

            if (i < str.size() && (str[i] == 'e' || str[i] == 'E'))
            {
                i++;

                if (i < str.size() && (str[i] == '+' || str[i] == '-'))
                    i++;

                std::size_t exponentStart = i;

                while (i < str.size() &&
                       std::isdigit(static_cast<unsigned char>(str[i])))
                {
                    i++;
                }

                if (i == exponentStart)
                    return false;
            }

            return i == str.size();
        }
    }

    void registerStringLibrary(Interpreter &interpreter)
    {
        Interpreter::NativeFunctionRegistry functions;

        functions.emplace(
            "indexOf",
            [](const std::vector<RuntimeValue> &arguments) -> RuntimeValue
            {
                if (arguments.size() != 2)
                {
                    throw std::runtime_error("Function 'indexOf' expects exactly 2 arguments");
                }

                const std::string *str = std::get_if<std::string>(&arguments[0]);
                const std::string *search = std::get_if<std::string>(&arguments[1]);

                if (!str || !search)
                {
                    throw std::runtime_error("Function 'indexOf' expects string arguments");
                }

                std::size_t pos = str->find(*search);

                if (pos == std::string::npos)
                {
                    return -1.0;
                }
                return (double)pos;
            });

        functions.emplace(
            "lastIndexOf",
            [](const std::vector<RuntimeValue> &arguments) -> RuntimeValue
            {
                if (arguments.size() != 2)
                {
                    throw std::runtime_error("Function 'lastIndexOf' expects exactly 2 arguments");
                }

                const std::string *str = std::get_if<std::string>(&arguments[0]);
                const std::string *search = std::get_if<std::string>(&arguments[1]);

                if (!str || !search)
                {
                    throw std::runtime_error("Function 'lastIndexOf' expects string arguments");
                }

                std::size_t pos = str->rfind(*search);

                if (pos == std::string::npos)
                {
                    return -1.0;
                }
                return (double)pos;
            });

        functions.emplace(
            "charAt",
            [](const std::vector<RuntimeValue> &arguments) -> RuntimeValue
            {
                if (arguments.size() != 2)
                {
                    throw std::runtime_error(
                        "Function 'charAt' expects exactly 2 arguments");
                }

                const std::string *str =
                    std::get_if<std::string>(&arguments[0]);

                const double *index =
                    std::get_if<double>(&arguments[1]);

                if (!str || !index)
                {
                    throw std::runtime_error(
                        "Function 'charAt' expects a string and a numeric argument");
                }

                if (*index < 0 || *index != std::floor(*index))
                {
                    throw std::runtime_error("Index must be a non-negative integer");
                }

                if (*index >= str->size())
                {
                    throw std::runtime_error("Index exceeds string length");
                }

                return std::string(1, str->at(static_cast<std::size_t>(*index)));
            });

        functions.emplace(
            "slice",
            [](const std::vector<RuntimeValue> &arguments) -> RuntimeValue
            {
                if (arguments.size() != 3)
                {
                    throw std::runtime_error("Function 'slice' expects exactly 3 arguments");
                }

                const std::string *str = std::get_if<std::string>(&arguments[0]);
                const double *l1 = std::get_if<double>(&arguments[1]);
                const double *l2 = std::get_if<double>(&arguments[2]);

                if (!str || !l1 || !l2)
                {
                    throw std::runtime_error("Function 'slice' expects one string argument and two numeric arguments");
                }

                if (!std::isfinite(*l1) || !std::isfinite(*l2) ||
                    *l1 < 0 || *l1 != std::floor(*l1) ||
                    *l2 < 0 || *l2 != std::floor(*l2))
                {
                    throw std::runtime_error("Index must be a non-negative integer");
                }

                if (*l1 > static_cast<double>(str->size()) ||
                    *l2 > static_cast<double>(str->size()))
                {
                    throw std::runtime_error("Function 'slice' indices must not exceed the string length");
                }

                if (*l1 > *l2)
                {
                    throw std::runtime_error("Function 'slice' expects start to be less than or equal to end");
                }

                const std::size_t start = static_cast<std::size_t>(*l1);
                const std::size_t end = static_cast<std::size_t>(*l2);

                return str->substr(start, end - start);
            });

        functions.emplace(
            "reverse",
            [](const std::vector<RuntimeValue> &arguments) -> RuntimeValue
            {
                if (arguments.size() != 1)
                {
                    throw std::runtime_error("Function 'reverse' expects exactly 1 argument");
                }

                const std::string *str = std::get_if<std::string>(&arguments[0]);

                if (!str)
                {
                    throw std::runtime_error("Function 'reverse' expects string argument");
                }

                std::string result = *str;

                std::reverse(result.begin(), result.end());

                return result;
            });

        functions.emplace(
            "length",
            [](const std::vector<RuntimeValue> &arguments) -> RuntimeValue
            {
                if (arguments.size() != 1)
                {
                    throw std::runtime_error("Function 'length' expects exactly 1 argument");
                }

                const std::string *str = std::get_if<std::string>(&arguments[0]);

                if (!str)
                {
                    throw std::runtime_error("Function 'length' expects string argument");
                }

                return static_cast<double>((*str).size());
            });

        functions.emplace(
            "includes",
            [](const std::vector<RuntimeValue> &arguments) -> RuntimeValue
            {
                if (arguments.size() != 2)
                {
                    throw std::runtime_error("Function 'includes' expects exactly 2 arguments");
                }

                const std::string *str = std::get_if<std::string>(&arguments[0]);
                const std::string *search = std::get_if<std::string>(&arguments[1]);

                if (!str || !search)
                {
                    throw std::runtime_error("Function 'includes' expects string arguments");
                }

                if (str->find(*search) == std::string::npos)
                {
                    return false;
                }
                return true;
            });

        functions.emplace(
            "startsWith",
            [](const std::vector<RuntimeValue> &arguments) -> RuntimeValue
            {
                if (arguments.size() != 2)
                {
                    throw std::runtime_error("Function 'startsWith' expects exactly 2 arguments");
                }

                const std::string *str = std::get_if<std::string>(&arguments[0]);
                const std::string *search = std::get_if<std::string>(&arguments[1]);

                if (!str || !search)
                {
                    throw std::runtime_error("Function 'startsWith' expects string arguments");
                }

                return str->find(*search) == 0;
            });

        functions.emplace(
            "isNumeric",
            [](const std::vector<RuntimeValue> &arguments) -> RuntimeValue
            {
                if (arguments.size() != 1)
                {
                    throw std::runtime_error(
                        "Function 'isNumeric' expects exactly 1 argument");
                }

                const std::string *str =
                    std::get_if<std::string>(&arguments[0]);

                if (!str)
                {
                    throw std::runtime_error(
                        "Function 'isNumeric' expects a string argument");
                }

                return isValidNumericString(*str);
            });

        functions.emplace(
            "toNumber",
            [](const std::vector<RuntimeValue> &arguments) -> RuntimeValue
            {
                if (arguments.size() != 1)
                {
                    throw std::runtime_error(
                        "Function 'toNumber' expects exactly 1 argument");
                }

                const std::string *str =
                    std::get_if<std::string>(&arguments[0]);

                if (!str)
                {
                    throw std::runtime_error(
                        "Function 'toNumber' expects a string argument");
                }

                if (!isValidNumericString(*str))
                {
                    throw std::runtime_error("Invalid numeric string");
                }
                char *end = nullptr;
                errno = 0;

                const double value = std::strtod(str->c_str(), &end);

                if (end == str->c_str() || *end != '\0')
                {
                    throw std::runtime_error("Invalid numeric string");
                }

                if (errno == ERANGE)
                {
                    throw std::runtime_error("Numeric value out of range");
                }

                if (!std::isfinite(value))
                {
                    throw std::runtime_error("Invalid numeric string");
                }

                return value;
            });

        interpreter.registerLibrary(
            "string",
            std::move(functions));
    }
}