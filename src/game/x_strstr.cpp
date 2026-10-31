#include "x_string.hpp"
const char *x_strstr(const char *text, const char *pattern)
{
    if (!*pattern) return text;
    while (*text) {
        const char *cursor = text;
        const char *match = pattern;
        while (*cursor && *match && *cursor == *match) {
            ++cursor;
            ++match;
        }
        if (!*match) return text;
        ++text;
    }
    return 0;
}
