#include "x_string.hpp"
int x_strlen(const char *text)
{
    const char *cursor = text;
    while (*cursor++) {}
    return static_cast<int>(cursor - text - 1);
}
char *x_strcpy(char *destination, const char *source)
{
    char *result = destination;
    while ((*destination++ = *source++)) {}
    return result;
}
