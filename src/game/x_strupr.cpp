#include "x_memory.hpp"
#include "x_string.hpp"
char *x_strupr(char *text)
{
    char *cursor = text;
    signed char character = static_cast<signed char>(*cursor);
    while (character) {
        *cursor = static_cast<char>(quickUpper[character]);
        character = static_cast<signed char>(*++cursor);
    }
    return text;
}
