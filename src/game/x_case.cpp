#include "x_memory.hpp"
#include "x_string.hpp"
#ifndef TARGET_GC
#include <stdexcept>
#endif
int x_toupper(int value)
{
#ifndef TARGET_GC
    if (value < -128 || value > 255) throw std::out_of_range("case lookup index");
#endif
    return quickUpper[value];
}
int x_tolower(int value)
{
#ifndef TARGET_GC
    if (value < -128 || value > 255) throw std::out_of_range("case lookup index");
#endif
    return quickLower[value];
}
