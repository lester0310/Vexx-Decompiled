#include "x_string.hpp"
int x_stricmp(const char *left, const char *right)
{
    const unsigned char *table = quickUpper;
    int a, b;
    do {
        b = table[static_cast<signed char>(*right++)];
        a = table[static_cast<signed char>(*left++)];
    } while (b && b == a);
    return a - b;
}
