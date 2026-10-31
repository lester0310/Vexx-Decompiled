#include "x_string.hpp"
int x_strcmp(const char *left, const char *right)
{
    int difference;
    while ((difference = static_cast<signed char>(*left) - static_cast<signed char>(*right)) == 0 && *left) {
        ++left;
        ++right;
    }
    return difference;
}
int x_strncmp(const char *left, const char *right, int count)
{
    if (count == 0) return 0;
    while (--count && *left && *left == *right) {
        ++left;
        ++right;
    }
    return static_cast<signed char>(*left) - static_cast<signed char>(*right);
}
