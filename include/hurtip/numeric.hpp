#pragma once

#include <string>

namespace hurtip
{
    bool isValidNumber(const std::string &value);

    double parseNumber(const std::string &value);

    std::string formatNumber(double value);
}
