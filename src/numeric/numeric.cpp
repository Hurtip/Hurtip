#include "hurtip/numeric.hpp"

#include <cctype>
#include <charconv>
#include <cmath>
#include <iomanip>
#include <limits>
#include <locale>
#include <sstream>
#include <stdexcept>

namespace hurtip
{
bool isValidNumber(const std::string& value)
{
    if (value.empty())
        return false;

    std::size_t i = 0;

    if (value[i] == '+' || value[i] == '-')
        i++;

    const std::size_t integerStart = i;

    while (i < value.size() && std::isdigit(static_cast<unsigned char>(value[i])))
    {
        i++;
    }

    if (i == integerStart)
        return false;

    if (i < value.size() && value[i] == '.')
    {
        i++;

        const std::size_t decimalStart = i;

        while (i < value.size() && std::isdigit(static_cast<unsigned char>(value[i])))
        {
            i++;
        }

        if (i == decimalStart)
            return false;
    }

    if (i < value.size() && (value[i] == 'e' || value[i] == 'E'))
    {
        i++;

        if (i < value.size() && (value[i] == '+' || value[i] == '-'))
        {
            i++;
        }

        const std::size_t exponentStart = i;

        while (i < value.size() && std::isdigit(static_cast<unsigned char>(value[i])))
        {
            i++;
        }

        if (i == exponentStart)
            return false;
    }

    return i == value.size();
}

double parseNumber(const std::string& value)
{
    if (!isValidNumber(value))
    {
        throw std::runtime_error("Invalid numeric value");
    }

    const char* begin = value.data();
    const char* end = begin + value.size();

    if (*begin == '+')
    {
        begin++;
    }

    double result = 0.0;

    const std::from_chars_result conversion =
        std::from_chars(begin, end, result, std::chars_format::general);

    if (conversion.ec == std::errc::result_out_of_range)
    {
        throw std::runtime_error("Numeric value out of range");
    }

    if (conversion.ec != std::errc{} || conversion.ptr != end)
    {
        throw std::runtime_error("Invalid numeric value");
    }

    return result;
}

std::string formatNumber(double value)
{
    if (std::isnan(value))
    {
        return "nan";
    }

    if (std::isinf(value))
    {
        return std::signbit(value) ? "-inf" : "inf";
    }

    if (value == 0.0)
    {
        return std::signbit(value) ? "-0" : "0";
    }

    std::ostringstream output;
    output.imbue(std::locale::classic());

    output << std::defaultfloat
           << std::setprecision(
                  std::numeric_limits<double>::max_digits10)
           << value;

    return output.str();
}
} // namespace hurtip
