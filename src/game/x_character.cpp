#include "x_memory.hpp"
#include "x_string.hpp"

const char *x_strchr(const char *text, char value)
{
    if (text) {
        signed char c = (unsigned char)value;
        signed char ch = *text;
        goto test;
        do {
            ch = *++text;
test:
            if (!ch) goto not_found;
        } while (ch != c);
        if (*text) return text;
not_found:
        text = 0;
    }
    return text;
}

const char *x_strrchr(const char *text, int value)
{
    const char *start = text;
    while (*text++) {}
    while (--text != start && *text != static_cast<signed char>(value)) {}
    if (*text == static_cast<signed char>(value)) return text;
    return 0;
}
