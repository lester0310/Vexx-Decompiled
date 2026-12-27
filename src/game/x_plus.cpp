// Vexx (GJXP51) - the small functions of x_files: sorting, text, memory, random numbers, reading of numbers
// Range: 0x80138964 - 0x80139F10 (5548 bytes). The functions from 0x80138EE4 share one string block of x_debug.hpp in retail, so they are one original file.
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

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_80271BC0[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80271BEC[] = "OS HALTED in DebugHalt()\n";
}

// Sorting and copying (0x80138964-0x80138EE4).
// INFERRED: that these three functions belong to this file. They have no constants, and nothing in the retail game or in the PS2 build
// shows where the file of the memory functions (x_memory_heap.cpp) ended. In the PS2 build x_qsort stands directly before x_srand.

// The sorting functions have the shape of the qsort of 4.2BSD: quicksort down to four elements, then one insertion sort.
extern "C" {
typedef int (*Compare)(const void* a, const void* b);

int QRecSize;      // size of an element
int QThresh;      // 4 elements: the smallest part to partition
int QMThresh;      // 6 elements: the smallest part with a median of three
Compare QCompare;

void PseudoQuickSort__FPUcPUc(char* base, char* max);
}

extern "C" {
// x_qsort
void x_qsort__FPCviiPFPCvPCv_i(void* data, int count, int size, Compare compare) {
    char* base = static_cast<char*>(data);
    unsigned char c;
    char *i, *j, *lo, *hi;
    char *min, *max;

    if (count <= 1)
        return;
    QRecSize = size;
    QCompare = compare;
    QThresh = QRecSize * 4;
    QMThresh = QRecSize * 6;
    max = base + count * QRecSize;
    if (count >= 4) {
        PseudoQuickSort__FPUcPUc(base, max);
        hi = base + QThresh;
    } else {
        hi = max;
    }
    // The smallest element goes first, as a guard for the insertion sort.
    for (j = lo = base; (lo += QRecSize) < hi;)
        if (QCompare(j, lo) > 0)
            j = lo;
    if (j != base) {
        for (i = base, hi = base + QRecSize; i < hi;) {
            c = *j;
            *j++ = *i;
            *i++ = c;
        }
    }
    for (min = base; (hi = min += QRecSize) < max;) {
        do {
            hi -= QRecSize;
        } while (QCompare(hi, min) > 0);
        if ((hi += QRecSize) != min) {
            for (lo = min + QRecSize; --lo >= min;) {
                c = *lo;
                for (i = j = lo; (j -= QRecSize) >= hi; i = j)
                    *i = *j;
                *i = c;
            }
        }
    }
}

// Sorts [base, max) down to parts of less than four elements.
void PseudoQuickSort__FPUcPUc(char* base, char* max) {
    char c, *i, *j, *jj;
    int ii;
    char *mid, *tmp;
    int lo, hi;

    lo = max - base;
    do {
        mid = i = base + QRecSize * (static_cast<unsigned int>(lo / QRecSize) >> 1);
        if (lo >= QMThresh) {
            j = QCompare((jj = base), i) > 0 ? jj : i;
            if (QCompare(j, (tmp = max - QRecSize)) > 0) {
                j = j == jj ? i : jj;
                if (QCompare(j, tmp) < 0)
                    j = tmp;
            }
            if (j != i) {
                ii = QRecSize;
                do {
                    c = *i;
                    *i++ = *j;
                    *j++ = c;
                } while (--ii);
            }
        }
        for (i = base, j = max - QRecSize;;) {
            while (i < mid && QCompare(i, mid) <= 0)
                i += QRecSize;
            while (j > mid) {
                if (QCompare(mid, j) <= 0) {
                    j -= QRecSize;
                    continue;
                }
                tmp = i + QRecSize;
                if (i == mid) {
                    mid = jj = j;
                } else {
                    jj = j;
                    j -= QRecSize;
                }
                goto swap;
            }
            if (i == mid) {
                break;
            } else {
                jj = mid;
                tmp = mid = i;
                j -= QRecSize;
            }
        swap:
            ii = QRecSize;
            do {
                c = *i;
                *i++ = *jj;
                *jj++ = c;
            } while (--ii);
            i = tmp;
        }
        i = (j = mid) + QRecSize;
        if ((lo = j - base) <= (hi = max - i)) {
            if (lo >= QThresh)
                PseudoQuickSort__FPUcPUc(base, j);
            base = i;
            lo = hi;
        } else {
            if (hi >= QThresh)
                PseudoQuickSort__FPUcPUc(i, max);
            max = j;
        }
    } while (lo >= QThresh);
}
}

// One unsigned counter drives every copy loop. SN GCC only emits
// mtctr/bdnz for `do { } while (--n)` with an unsigned count, and keeping
// the source address in the same variable before the alignment test is what
// places it in CTR (retail `mtctr r4` ... `mfctr r11`).
void *x_memcpy(void *destination, const void *source, int count)
{
#ifndef TARGET_GC
    if (count < 0) throw std::invalid_argument("negative memory copy size");
#endif
    if (!count) return destination;
    if (source == destination) return destination;
    unsigned char *d = static_cast<unsigned char *>(destination);
    const unsigned char *s = static_cast<const unsigned char *>(source);
    unsigned int n;
    if ((game_size_t)d < (game_size_t)s) {
        n = (game_size_t)s;
        if (((game_size_t)s | (game_size_t)d) & 3) {
            if ((((game_size_t)s ^ (game_size_t)d) & 3) || count <= 3) n = count;
            else n = 4 - (n & 3);
            count -= n;
            do { *d++ = *s++; } while (--n);
        }
        n = count / 4;
        if (n) do { *(int *)d = *(const int *)s; s += 4; d += 4; } while (--n);
        n = count & 3;
        if (n) do { *d++ = *s++; } while (--n);
    } else {
        s += count;
        d += count;
        n = (game_size_t)s;
        if (((game_size_t)s | (game_size_t)d) & 3) {
            if ((((game_size_t)s ^ (game_size_t)d) & 3) || count <= 4) n = count;
            else n = n & 3;
            count -= n;
            do { *--d = *--s; } while (--n);
        }
        n = count / 4;
        if (n) do { s -= 4; d -= 4; *(int *)d = *(const int *)s; } while (--n);
        n = count & 3;
        if (n) do { *--d = *--s; } while (--n);
    }
    return destination;
}

// x_files: checksum, numbers and formatted input from text (0x80138EE4-0x801397F4).

extern "C" {
extern const unsigned int crc_table[256];
double x_pow__Fdd(double base, double exponent);  // x_pow
void* x_fn_malloc__FiPCci(int size, const char* file, int line);  // x_malloc
void x_free(void* memory) __asm__("x_free__FPv");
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
        power = x_pow__Fdd(10.0, exponent);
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
    char* copy = static_cast<char*>(x_fn_malloc__FiPCci(size, "", 0));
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

unsigned int s_LastRand = 1;

static inline int next_random()
{
    s_LastRand = s_LastRand * 0x7ff8a3edu + 0x2aa01d31u;
    int value = static_cast<int>(s_LastRand);
    if (value < 0) value = static_cast<int>(0u - s_LastRand);
    return value;
}
extern "C" void x_srand(unsigned int seed) { s_LastRand = seed; }
int x_rand() { return next_random(); }
int x_irand(int lower, int upper)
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

// The upper and the lower case of each character. Letters with accents stay as they are.
extern const unsigned char quickUpper[256] = {
      0,   1,   2,   3,   4,   5,   6,   7,   8,   9,  10,  11,  12,  13,  14,  15,
     16,  17,  18,  19,  20,  21,  22,  23,  24,  25,  26,  27,  28,  29,  30,  31,
     32,  33,  34,  35,  36,  37,  38,  39,  40,  41,  42,  43,  44,  45,  46,  47,
     48,  49,  50,  51,  52,  53,  54,  55,  56,  57,  58,  59,  60,  61,  62,  63,
     64,  65,  66,  67,  68,  69,  70,  71,  72,  73,  74,  75,  76,  77,  78,  79,
     80,  81,  82,  83,  84,  85,  86,  87,  88,  89,  90,  91,  92,  93,  94,  95,
     96,  65,  66,  67,  68,  69,  70,  71,  72,  73,  74,  75,  76,  77,  78,  79,
     80,  81,  82,  83,  84,  85,  86,  87,  88,  89,  90, 123, 124, 125, 126, 127,
    128, 129, 130, 131, 132, 133, 134, 135, 136, 137, 138, 139, 140, 141, 142, 143,
    144, 145, 146, 147, 148, 149, 150, 151, 152, 153, 154, 155, 156, 157, 158, 159,
    160, 161, 162, 163, 164, 165, 166, 167, 168, 169, 170, 171, 172, 173, 174, 175,
    176, 177, 178, 179, 180, 181, 182, 183, 184, 185, 186, 187, 188, 189, 190, 191,
    192, 193, 194, 195, 196, 197, 198, 199, 200, 201, 202, 203, 204, 205, 206, 207,
    208, 209, 210, 211, 212, 213, 214, 215, 216, 217, 218, 219, 220, 221, 222, 223,
    224, 225, 226, 227, 228, 229, 230, 231, 232, 233, 234, 235, 236, 237, 238, 239,
    240, 241, 242, 243, 244, 245, 246, 247, 248, 249, 250, 251, 252, 253, 254, 255
};

extern const unsigned char quickLower[256] = {
      0,   1,   2,   3,   4,   5,   6,   7,   8,   9,  10,  11,  12,  13,  14,  15,
     16,  17,  18,  19,  20,  21,  22,  23,  24,  25,  26,  27,  28,  29,  30,  31,
     32,  33,  34,  35,  36,  37,  38,  39,  40,  41,  42,  43,  44,  45,  46,  47,
     48,  49,  50,  51,  52,  53,  54,  55,  56,  57,  58,  59,  60,  61,  62,  63,
     64,  97,  98,  99, 100, 101, 102, 103, 104, 105, 106, 107, 108, 109, 110, 111,
    112, 113, 114, 115, 116, 117, 118, 119, 120, 121, 122,  91,  92,  93,  94,  95,
     96,  97,  98,  99, 100, 101, 102, 103, 104, 105, 106, 107, 108, 109, 110, 111,
    112, 113, 114, 115, 116, 117, 118, 119, 120, 121, 122, 123, 124, 125, 126, 127,
    128, 129, 130, 131, 132, 133, 134, 135, 136, 137, 138, 139, 140, 141, 142, 143,
    144, 145, 146, 147, 148, 149, 150, 151, 152, 153, 154, 155, 156, 157, 158, 159,
    160, 161, 162, 163, 164, 165, 166, 167, 168, 169, 170, 171, 172, 173, 174, 175,
    176, 177, 178, 179, 180, 181, 182, 183, 184, 185, 186, 187, 188, 189, 190, 191,
    192, 193, 194, 195, 196, 197, 198, 199, 200, 201, 202, 203, 204, 205, 206, 207,
    208, 209, 210, 211, 212, 213, 214, 215, 216, 217, 218, 219, 220, 221, 222, 223,
    224, 225, 226, 227, 228, 229, 230, 231, 232, 233, 234, 235, 236, 237, 238, 239,
    240, 241, 242, 243, 244, 245, 246, 247, 248, 249, 250, 251, 252, 253, 254, 255
};

// CRC-32 (reversed polynomial 0xEDB88320)
extern "C" const unsigned int crc_table[256] = {
    0x00000000, 0x77073096, 0xEE0E612C, 0x990951BA, 0x076DC419, 0x706AF48F, 0xE963A535, 0x9E6495A3,
    0x0EDB8832, 0x79DCB8A4, 0xE0D5E91E, 0x97D2D988, 0x09B64C2B, 0x7EB17CBD, 0xE7B82D07, 0x90BF1D91,
    0x1DB71064, 0x6AB020F2, 0xF3B97148, 0x84BE41DE, 0x1ADAD47D, 0x6DDDE4EB, 0xF4D4B551, 0x83D385C7,
    0x136C9856, 0x646BA8C0, 0xFD62F97A, 0x8A65C9EC, 0x14015C4F, 0x63066CD9, 0xFA0F3D63, 0x8D080DF5,
    0x3B6E20C8, 0x4C69105E, 0xD56041E4, 0xA2677172, 0x3C03E4D1, 0x4B04D447, 0xD20D85FD, 0xA50AB56B,
    0x35B5A8FA, 0x42B2986C, 0xDBBBC9D6, 0xACBCF940, 0x32D86CE3, 0x45DF5C75, 0xDCD60DCF, 0xABD13D59,
    0x26D930AC, 0x51DE003A, 0xC8D75180, 0xBFD06116, 0x21B4F4B5, 0x56B3C423, 0xCFBA9599, 0xB8BDA50F,
    0x2802B89E, 0x5F058808, 0xC60CD9B2, 0xB10BE924, 0x2F6F7C87, 0x58684C11, 0xC1611DAB, 0xB6662D3D,
    0x76DC4190, 0x01DB7106, 0x98D220BC, 0xEFD5102A, 0x71B18589, 0x06B6B51F, 0x9FBFE4A5, 0xE8B8D433,
    0x7807C9A2, 0x0F00F934, 0x9609A88E, 0xE10E9818, 0x7F6A0DBB, 0x086D3D2D, 0x91646C97, 0xE6635C01,
    0x6B6B51F4, 0x1C6C6162, 0x856530D8, 0xF262004E, 0x6C0695ED, 0x1B01A57B, 0x8208F4C1, 0xF50FC457,
    0x65B0D9C6, 0x12B7E950, 0x8BBEB8EA, 0xFCB9887C, 0x62DD1DDF, 0x15DA2D49, 0x8CD37CF3, 0xFBD44C65,
    0x4DB26158, 0x3AB551CE, 0xA3BC0074, 0xD4BB30E2, 0x4ADFA541, 0x3DD895D7, 0xA4D1C46D, 0xD3D6F4FB,
    0x4369E96A, 0x346ED9FC, 0xAD678846, 0xDA60B8D0, 0x44042D73, 0x33031DE5, 0xAA0A4C5F, 0xDD0D7CC9,
    0x5005713C, 0x270241AA, 0xBE0B1010, 0xC90C2086, 0x5768B525, 0x206F85B3, 0xB966D409, 0xCE61E49F,
    0x5EDEF90E, 0x29D9C998, 0xB0D09822, 0xC7D7A8B4, 0x59B33D17, 0x2EB40D81, 0xB7BD5C3B, 0xC0BA6CAD,
    0xEDB88320, 0x9ABFB3B6, 0x03B6E20C, 0x74B1D29A, 0xEAD54739, 0x9DD277AF, 0x04DB2615, 0x73DC1683,
    0xE3630B12, 0x94643B84, 0x0D6D6A3E, 0x7A6A5AA8, 0xE40ECF0B, 0x9309FF9D, 0x0A00AE27, 0x7D079EB1,
    0xF00F9344, 0x8708A3D2, 0x1E01F268, 0x6906C2FE, 0xF762575D, 0x806567CB, 0x196C3671, 0x6E6B06E7,
    0xFED41B76, 0x89D32BE0, 0x10DA7A5A, 0x67DD4ACC, 0xF9B9DF6F, 0x8EBEEFF9, 0x17B7BE43, 0x60B08ED5,
    0xD6D6A3E8, 0xA1D1937E, 0x38D8C2C4, 0x4FDFF252, 0xD1BB67F1, 0xA6BC5767, 0x3FB506DD, 0x48B2364B,
    0xD80D2BDA, 0xAF0A1B4C, 0x36034AF6, 0x41047A60, 0xDF60EFC3, 0xA867DF55, 0x316E8EEF, 0x4669BE79,
    0xCB61B38C, 0xBC66831A, 0x256FD2A0, 0x5268E236, 0xCC0C7795, 0xBB0B4703, 0x220216B9, 0x5505262F,
    0xC5BA3BBE, 0xB2BD0B28, 0x2BB45A92, 0x5CB36A04, 0xC2D7FFA7, 0xB5D0CF31, 0x2CD99E8B, 0x5BDEAE1D,
    0x9B64C2B0, 0xEC63F226, 0x756AA39C, 0x026D930A, 0x9C0906A9, 0xEB0E363F, 0x72076785, 0x05005713,
    0x95BF4A82, 0xE2B87A14, 0x7BB12BAE, 0x0CB61B38, 0x92D28E9B, 0xE5D5BE0D, 0x7CDCEFB7, 0x0BDBDF21,
    0x86D3D2D4, 0xF1D4E242, 0x68DDB3F8, 0x1FDA836E, 0x81BE16CD, 0xF6B9265B, 0x6FB077E1, 0x18B74777,
    0x88085AE6, 0xFF0F6A70, 0x66063BCA, 0x11010B5C, 0x8F659EFF, 0xF862AE69, 0x616BFFD3, 0x166CCF45,
    0xA00AE278, 0xD70DD2EE, 0x4E048354, 0x3903B3C2, 0xA7672661, 0xD06016F7, 0x4969474D, 0x3E6E77DB,
    0xAED16A4A, 0xD9D65ADC, 0x40DF0B66, 0x37D83BF0, 0xA9BCAE53, 0xDEBB9EC5, 0x47B2CF7F, 0x30B5FFE9,
    0xBDBDF21C, 0xCABAC28A, 0x53B39330, 0x24B4A3A6, 0xBAD03605, 0xCDD70693, 0x54DE5729, 0x23D967BF,
    0xB3667A2E, 0xC4614AB8, 0x5D681B02, 0x2A6F2B94, 0xB40BBE37, 0xC30C8EA1, 0x5A05DF1B, 0x2D02EF8D
};

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_80272258[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80272284[] = "OS HALTED in DebugHalt()\n";
}
