// Vexx (GJXP51) - the small functions of x_files: text, memory, random numbers, reading of numbers
// Range: 0x80138EE4 - 0x80139F10 (4140 bytes). The functions share one string block of x_debug.hpp in retail, so they are one original file.
// INFERRED: the file name. Built with -mps-float.
#include "game/platform_game_varargs.hpp"
#include "game/x_scan.hpp"
#include "game/x_random.hpp"
#include "game/x_string.hpp"
#include "game/x_memory.hpp"
#include "game/game_allocator.hpp"
#ifndef TARGET_GC
#include <cmath>
#include <cstring>
#include <stdexcept>
#endif

// x_files: checksum, numbers and formatted input from text (0x80138EE4-0x801397F4).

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
    while (*p++)
        ;
    return p - text - 1;
}
static inline void Copy(char* to, const char* from) {
    while ((*to++ = *from++) != 0)
        ;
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

static inline int next_random()
{
    s_LastRand = s_LastRand * 0x7ff8a3edu + 0x2aa01d31u;
    int value = static_cast<int>(s_LastRand);
    if (value < 0) value = static_cast<int>(0u - s_LastRand);
    return value;
}
extern "C" void x_srand(unsigned int seed) { s_LastRand = seed; }
int x_rand() { return next_random(); }
int x_rand2(int lower, int upper)
{
    int value = next_random();
    unsigned int span_bits = static_cast<unsigned int>(upper) - static_cast<unsigned int>(lower) + 1u;
    int span = static_cast<int>(span_bits);
#ifndef TARGET_GC
    if (upper < lower || span <= 0) throw std::invalid_argument("invalid random integer range");
#endif
    return static_cast<int>(static_cast<unsigned int>(value % span) + static_cast<unsigned int>(lower));
}

float x_frand(float lower, float upper)
{
    s_LastRand = s_LastRand * 0x7ff8a3edu + 0x2aa01d31u;
    int value = static_cast<int>(s_LastRand);
    if (value < 0) value = static_cast<int>(0u - s_LastRand);
    float fraction = static_cast<float>(value) * (1.0f / 2147483648.0f);
    float difference = upper - lower;
#ifdef TARGET_GC
    return fraction * difference + lower;
#else
    return std::fma(fraction, difference, lower);
#endif
}

int x_strlen(const char *text)
{
    const char *cursor = text;
    while (*cursor++)
        ;
    return static_cast<int>(cursor - text - 1);
}
char *x_strcpy(char *destination, const char *source)
{
    char *result = destination;
    while ((*destination++ = *source++))
        ;
    return result;
}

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

char *x_strcat(char *destination, const char *source)
{
    char *cursor = destination;
    if (*cursor) {
        while (*++cursor)
            ;
    }
    while ((*cursor++ = *source++))
        ;
    return destination;
}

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

int x_strnicmp(const char *left, const char *right, int count)
{
    if (count == 0) return 0;
    while (--count && *left) {
        int a = quickLower[static_cast<signed char>(*left++)];
        int b = quickLower[static_cast<signed char>(*right++)];
        int difference = a - b;
        if (difference) return difference;
    }
    return quickLower[static_cast<signed char>(*left)] - quickLower[static_cast<signed char>(*right)];
}

int x_stricmp(const char *left, const char *right)
{
    const unsigned char *table = quickUpper;
    int a, b;
    do {
        b = table[static_cast<signed char>(*right++)];
        a = table[static_cast<signed char>(*left++)];
    } while (b && b == a);
    return a - b;
}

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
    while (*text++)
        ;
    while (--text != start && *text != static_cast<signed char>(value))
        ;
    if (*text == static_cast<signed char>(value)) return text;
    return 0;
}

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

extern "C" void *x_memcpy_pointer(void *destination, const void *source, int count)
{
    return x_memcpy(destination, source, count);
}

static inline unsigned int read_word(const void *pointer)
{
#ifdef TARGET_GC
    return *static_cast<const unsigned int *>(pointer);
#else
    unsigned int value;
    std::memcpy(&value, pointer, sizeof(value));
    return value;
#endif
}
static inline void write_word(void *pointer, unsigned int value)
{
#ifdef TARGET_GC
    *static_cast<unsigned int *>(pointer) = value;
#else
    std::memcpy(pointer, &value, sizeof(value));
#endif
}
void *x_memset(void *destination, int value, int count)
{
#ifndef TARGET_GC
    if (count < 0) throw std::invalid_argument("negative memory fill size");
    if (!count) return destination;
#endif
    unsigned int byte = static_cast<unsigned char>(value);
    unsigned char *end = static_cast<unsigned char *>(destination) + count;
    unsigned int packed = byte << 24 | byte << 16 | byte << 8 | byte;
    unsigned char *cursor = static_cast<unsigned char *>(destination);
    while (cursor < end && (reinterpret_cast<game_size_t>(cursor) & 3)) *cursor++ = byte;
#ifdef TARGET_GC
    unsigned int *words = reinterpret_cast<unsigned int *>(cursor);
    while (reinterpret_cast<unsigned char *>(words + 1) < end) {
        write_word(words, packed);
        ++words;
    }
    cursor = reinterpret_cast<unsigned char *>(words);
#else
    while (end - cursor > 4) {
        write_word(cursor, packed);
        cursor += 4;
    }
#endif
    while (cursor < end) *cursor++ = byte;
    return destination;
}
int x_memcmp(const void *left, const void *right, int count)
{
#ifndef TARGET_GC
    if (count < 0) throw std::invalid_argument("negative memory comparison size");
    if (!count) return 0;
#endif
    const unsigned char *a = static_cast<const unsigned char *>(left);
    const unsigned char *b = static_cast<const unsigned char *>(right);
    const unsigned char *end = a + count;
    if (count > 3 && !(reinterpret_cast<game_size_t>(a) & 3) && !(reinterpret_cast<game_size_t>(b) & 3)) {
        const unsigned char *last_word = end - 4;
        while (a <= last_word) {
            if (read_word(a) != read_word(b)) break;
            a += 4;
            b += 4;
        }
    }
    while (a < end) {
        unsigned int av = *a, bv = *b;
        if (av != bv) {
            if (av < bv) return -1;
            return 1;
        }
        ++a;
        ++b;
    }
    return 0;
}

int x_toupper(int value)
{
#ifndef TARGET_GC
    if (value < -128 || value > 255) throw std::out_of_range("case lookup index");
#endif
    return quickUpper[value];
}
int x_tolower(int value)
{
#ifndef TARGET_GC
    if (value < -128 || value > 255) throw std::out_of_range("case lookup index");
#endif
    return quickLower[value];
}

// x_files: numbers from text (0x80139E08-0x80139F10).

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
