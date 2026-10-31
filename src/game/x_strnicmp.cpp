#include "x_string.hpp"
int x_strnicmp(const char *left, const char *right, int count)
{
    if (count == 0) return 0;
    while (--count && *left) {
        int a = quickLower[static_cast<signed char>(*left++)];
        int b = quickLower[static_cast<signed char>(*right++)];
        int difference = a - b;
        if (difference) return difference;
    }
    return quickLower[static_cast<signed char>(*left)] - quickLower[static_cast<signed char>(*right)];
}
