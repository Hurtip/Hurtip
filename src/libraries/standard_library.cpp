#include "hurtip/libraries/standard_library.hpp"
#include "hurtip/libraries/math.hpp"
#include "hurtip/libraries/string.hpp"
#include "hurtip/libraries/array.hpp"

namespace hurtip
{
    void registerStandardLibraries(Interpreter &interpreter)
    {
        registerMathLibrary(interpreter);
        registerStringLibrary(interpreter);
        registerArrayLibrary(interpreter);
    }
}
