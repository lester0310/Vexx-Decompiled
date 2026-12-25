// x_files: checksum, numbers and formatted input from text (0x80138EE4-0x801397F4).
#include "game/platform_game_varargs.hpp"
#include "game/x_scan.hpp"

extern "C" {
extern const unsigned int crc_table[256];
double fn_80135674(double base, double exponent);  // x_pow
void* fn_801386E4(int size, const char* file, int line);  // x_malloc
void x_free(void* memory) __asm__("__dt__8CPosTypeFv");
}

#define CRC_STEP crc = crc_table[(crc ^ *data++) & 0xFF] ^ (crc >> 8)

unsigned int x_crc32(const unsigned char* data, unsigned int length, unsigned int crc) {
    crc = ~crc;
    while (length >= 8) {
        CRC_STEP;
        CRC_STEP;
        CRC_STEP;
        CRC_STEP;
        CRC_STEP;
        CRC_STEP;
        CRC_STEP;
        CRC_STEP;
        length -= 8;
    }
    if (length) {
        do {
            CRC_STEP;
        } while (--length);
    }
    return ~crc;
}

// Reads a number with an optional fraction and exponent. Returns false when there is no digit.
int x_atof_2(const char* text, double& value, int& length) {
    double result;
    const char* start = text;
    int whole = 0;
    int fraction = 0;
    int scale = 1;
    int sign = 1;
    int found = 0;
    while (*text == ' ')
        ++text;
    if (*text == '-') {
        ++text;
        sign = -1;
    }
    if (*text == '+')
        ++text;
    int c = *text;
    while (x_isdigit(c)) {
        found = 1;
        whole = x_times10(whole) + (c - '0');
        c = *++text;
    }
    if (c == '.') {
        c = *++text;
        while (x_isdigit(c)) {
            found = 1;
            fraction = x_times10(fraction) + (c - '0');
            scale = x_times10(scale);
            c = *++text;
        }
    }
    if (c != 'e' && c != 'E') {
        if (sign > 0) {
            result = static_cast<float>(whole) + static_cast<float>(fraction) / static_cast<float>(scale);
            value = result;
        } else {
            result = -(static_cast<float>(whole) + static_cast<float>(fraction) / static_cast<float>(scale));
            value = result;
        }
        length = text - start;
        return found;
    }

    double wholePart = whole;
    double fractionPart = fraction;
    double scalePart = scale;
    double signPart = sign;
    double exponent = 0.0;
    double exponentSign = 1.0;
    ++text;
    if (*text == '-') {
        ++text;
        exponentSign = -1.0;
    }
    if (*text == '+')
        ++text;
    unsigned char digit = *text;
    while (x_isdigit(digit)) {
        found = 1;
        exponent = exponent * 10.0 + (static_cast<char>(digit) - '0');
        digit = *++text;
    }
    double power;
    if (exponent < 30.0) {
        power = 1.0;
        while (exponent != 0.0) {
            exponent -= 1.0;
            power *= 10.0;
        }
    } else {
        power = fn_80135674(10.0, exponent);
    }
    result = signPart * (wholePart + fractionPart / scalePart);
    if (exponentSign < 0.0)
        value = result / power;
    else
        value = result * power;
    length = text - start;
    return found;
}

// SN's va_arg for a pointer, written out for the shared PlatformVaState.
#define VA_POINTER(ap) (*({ void** p; \
    if ((signed char&)(ap).gpr + 1u <= 8) { p = (void**)((ap).saved + (signed char&)(ap).gpr * 4); (signed char&)(ap).gpr += 1; } \
    else if ((signed char&)(ap).gpr < 8) { (signed char&)(ap).gpr = 8; p = (void**)(ap).overflow; (ap).overflow += 4; } \
    else { p = (void**)(ap).overflow; (ap).overflow += 4; } p; }))

static inline int Length(const char* text) {
    const char* p = text;
    while (*p++) {}
    return p - text - 1;
}
static inline void Copy(char* to, const char* from) {
    while ((*to++ = *from++) != 0) {}
}

// Reads values from `text`. Supports %c, %s, %d, %i, %u, %e, %f and %g without a width.
// x_sscanf
extern "C" int x_sscanf__FPCcPCce(const char* text, const char* format, ...) {
    int count = 0;
    if (!format || !text)
        return 0;
    int size = Length(text) + 1;
    if (size == 1)
        return 0;
    char* copy = static_cast<char*>(fn_801386E4(size, "", 0));
    Copy(copy, text);
    PlatformVaList arguments;
    platform_va_start(arguments, format);
    const char* p = copy;
    while (*format) {
        int value;
        int length;
        double number;
        int field = 0;
        if (*format == '%') {
            void* target = VA_POINTER(arguments[0]);
            field = 1;
            ++format;
            switch (*format) {
            case 'c':
                *static_cast<char*>(target) = *p;
                ++count;
                ++format;
                break;
            case 's':
                Copy(static_cast<char*>(target), p);
                length = Length(static_cast<char*>(target));
                if (length) {
                    ++count;
                    p += length - 1;
                }
                ++format;
                break;
            case 'd':
            case 'i':
            case 'u':
                if (x_atoi_2(p, value, length)) {
                    ++count;
                    *static_cast<int*>(target) = value;
                    p += length - 1;
                }
                ++format;
                break;
            case 'e':
            case 'f':
            case 'g':
                if (x_atof_2(p, number, length)) {
                    ++count;
                    *static_cast<float*>(target) = number;
                    p += length - 1;
                }
                ++format;
                break;
            }
        } else {
            while (*p && *p != *format)
                ++p;
        }
        if (!*p) {
            if (!count)
                count = -1;
            break;
        }
        if (!field) {
            ++format;
            ++p;
        }
    }
    platform_va_end(arguments);
    x_free(copy);
    return count;
}
