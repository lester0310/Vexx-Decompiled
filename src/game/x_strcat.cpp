#include "x_string.hpp"
char *x_strcat(char *destination, const char *source)
{
    char *cursor = destination;
    if (*cursor) {
        while (*++cursor) {}
    }
    while ((*cursor++ = *source++)) {}
    return destination;
}
