#ifndef GAME_X_SCAN_HPP
#define GAME_X_SCAN_HPP

static inline bool x_isdigit(int c) { return c >= '0' && c <= '9'; }

static inline int x_times10(int value) { return (value << 3) + (value << 1); }

// Reads a whole number. Returns false when there is no digit; `length` is the number of characters used.
static inline int x_atoi_2(const char* text, int& value, int& length) {
    const char* start = text;
    int found = 0;
    while (*text == ' ')
        ++text;
    int c = *text++;
    int sign = c;
    if (c == '-' || c == '+')
        c = *text++;
    int result = 0;
    while (x_isdigit(c)) {
        result = x_times10(result) + (c - '0');
        c = *text++;
        found = 1;
    }
    if (sign == '-')
        result = -result;
    value = result;
    length = text - start;
    return found;
}

int x_atof_2(const char* text, double& value, int& length);

#endif
