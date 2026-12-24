// x_files: numbers from text (0x80139E08-0x80139F10).
#include "game/x_scan.hpp"

int x_atoi(const char* text) {
    int value, length;
    if (!x_atoi_2(text, value, length))
        return 0;
    return value;
}

double x_atof(const char* text) {
    double value;
    int length;
    if (x_atof_2(text, value, length))
        return value;
    return 0.0;
}
