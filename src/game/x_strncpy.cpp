#include "x_string.hpp"
char *x_strncpy(char *destination, const char *source, unsigned int count)
{
    char *dest = destination;
    if (count != 0) {
        while ((*dest++ = *source++) != 0) {
            if (--count == 0) return destination;
        }
        if (count != 0) {
            while (--count != 0) {
                *dest++ = 0;
            }
        }
    }
    return destination;
}
