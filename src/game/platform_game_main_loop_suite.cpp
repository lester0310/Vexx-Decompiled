// Vexx (GJXP51) - C runtime: formatting, maths and 64-bit division
// Range: 0x8003A638 - 0x8003F964 (21292 bytes, 46 functions)
// The Dolphin SDK code before it is in platform_dolphin_sdk_suite.cpp; splash_screen.cpp follows.
#include "game/platform_game_varargs.hpp"
extern "C" int x_vsprintf_pointer(char*, const char*, void*);
extern "C" { extern const unsigned char platform_ctype_offset[]; }
extern "C" { extern void (*lbl_80256F40[])(); }
union RecoveryWordPair { unsigned long long value; struct { unsigned int high, low; } words; };
struct RecoveryFormatBuffer { char* cursor; int unused1; int limit1; unsigned short flags; short descriptor; char* begin; int limit2; char unused3[68]; char** state; };
extern "C" { extern int lbl_8031FF80 __attribute__((section(".sdata"))); }
extern "C" { extern int lbl_8032061C __attribute__((section(".sbss"))); }
extern "C" { extern char** lbl_8031FFEC __attribute__((section(".sdata"))); }
extern "C" { extern int lbl_80320508 __attribute__((section(".sbss"))); extern int lbl_8031FF88 __attribute__((section(".sdata"))); extern unsigned lbl_803205C8 __attribute__((section(".sbss"))); extern volatile int lbl_80320578 __attribute__((section(".sbss"))); }
extern "C" { extern const char lbl_802A46E4[]; }
extern "C" { int x_vsprintf__FPcPCcPc(char*, void*, const char*, void*); }
extern "C" { extern char lbl_80258EA0[]; }
extern "C" { void* __nw__FUi(unsigned int); }
extern "C" {
// 0x8003A638 (28 bytes): fn_8003A638
int fn_8003A638(int c) { const unsigned char* p=platform_ctype_offset+c; return (*p & 1) ? c+32 : c; }
}

extern "C" {
// 0x8003A654 (216 bytes): x_sprintf__FPcPCce
int x_sprintf__FPcPCce(char* dest, const char* format, ...) { PlatformVaList args; RecoveryFormatBuffer stream; stream.flags=520; stream.cursor=dest; stream.limit1=0x7fffffff; stream.limit2=0x7fffffff; stream.begin=dest; stream.state=lbl_8031FFEC; platform_va_start(args,format); int result=x_vsprintf_pointer((char*)&stream,format,args); platform_va_end(args); *stream.cursor=0; return result; }
}

extern "C" {
// 0x8003A72C (92 bytes): fn_8003A72C
int fn_8003A72C(char* str, int n) { if (n > 0) { --n; if (str[n] > '4') { do { str[n] = '0'; --n; } while (n > 0 && str[n] == '9'); if (str[n] == '9') return 0; str[n]++; } } return 1; }
}

extern "C" {
// 0x8003A788 (76 bytes): fn_8003A788
void fn_8003A788(char* str) {
    int i = 0; while (str[i]) ++i; int j = 0; --i; while (j < i) { char c = str[j]; str[j] = str[i]; str[i] = c; ++j; --i; }
}
}

extern "C" {
// 0x8003A7D4 (124 bytes): fn_8003A7D4
void fn_8003A7D4(unsigned int number, char* out, int base) { unsigned int negative = number >> 31; if (negative && base == 10) number = -number; int i = 0; do { out[i++] = lbl_802A46E4[number % (unsigned int)base]; number /= (unsigned int)base; } while (number); if (negative) out[i++] = '-'; out[i] = 0; fn_8003A788(out); }
}

extern "C" {
// 0x8003A850 (1152 bytes): fn_8003A850
extern char* lbl_80320618 __attribute__((section(".sbss")));
extern const double lbl_80258DE0, lbl_80258DE8, lbl_80258DF0, lbl_80258E00;
extern double lbl_80258E08;
double fn_8003CB98(double);
double fn_8003C6E0(double, double);

char* fn_8003A850(char* out, double value, int precision, int format, int trim) {
    int remaining = precision;
    int count = 0;
    if (value < lbl_80258DE0) {
        *out = '-';
        value = -value;
        lbl_80320618 = out + 1;
    } else {
        lbl_80320618 = out;
    }

    // Extract the whole part from least to most significant digit.
    if (value >= lbl_80258DE8) {
        double whole = fn_8003CB98(value);
        value -= whole;
        do {
            int digit = int(fn_8003C6E0(whole, 10.0));
            lbl_80320618[count++] = '0' + digit;
            whole -= digit;
            whole /= lbl_80258DF0;
        } while (whole >= lbl_80258DE8);
        for (int i = 0, j = count - 1; i < j; ++i, --j) {
            char tmp = lbl_80320618[i];
            lbl_80320618[i] = lbl_80320618[j];
            lbl_80320618[j] = tmp;
        }
    }

    int exponent = count;
    if (count == 0) {
        if (format != 'f') {
            if (value != lbl_80258DE0) {
                while ((value *= lbl_80258DF0) < lbl_80258DE8 && exponent > -1021)
                    --exponent;
                --exponent;
            }
            if (value >= lbl_80258DE8) {
                value /= lbl_80258DF0;
                ++remaining;
            }
        } else {
            lbl_80320618[count++] = '0';
        }
    }

    int last;
    if (exponent < 0)
        last = remaining;
    else if (format == 'f')
        last = remaining + (exponent < 1 ? 1 : exponent);
    else
        last = remaining + 1;

    // Stop extracting digits once the residual is within the accumulated error.
    double tolerance = lbl_80258E00;
    for (;;) {
        value *= lbl_80258DF0;
        int digit = int(value);
        tolerance *= lbl_80258DF0;
        value -= digit;
        if (count < last && value >= tolerance && value <= lbl_80258DE8 - tolerance) {
            lbl_80320618[count++] = '0' + digit;
        } else {
            if (value >= lbl_80258E08)
                ++digit;
            lbl_80320618[count++] = '0' + digit;
            break;
        }
    }
    while (count <= last)
        lbl_80320618[count++] = '0';
    if (!fn_8003A72C(lbl_80320618, last + 1)) {
        lbl_80320618[0] = '1';
        ++last;
        ++exponent;
    }
    if (precision != 0) {
        int point;
        if (format == 'f') {
            point = 1;
            if (exponent > 0)
                point = exponent;
        } else {
            point = 1;
        }
        for (count = last; count > point; --count)
            lbl_80320618[count] = lbl_80320618[count - 1];
        lbl_80320618[point] = '.';
    } else {
        --last;
    }
    if (trim) {
        while (last && lbl_80320618[last] == '0')
            --last;
        if (lbl_80320618[last] == '.')
            --last;
    }
    if (format != 'f') {
        lbl_80320618[++last] = format;
        if (exponent >= 0) {
            lbl_80320618[++last] = '+';
            if (exponent)
                --exponent;
            if (exponent <= 9)
                lbl_80320618[++last] = '0';
        } else {
            lbl_80320618[++last] = '-';
            if (exponent > -10)
                lbl_80320618[++last] = '0';
            exponent = -exponent;
        }
        ++last;
        fn_8003A7D4(exponent, lbl_80320618 + last, 10);
    } else {
        lbl_80320618[last + 1] = 0;
    }
    return out;
}
}

extern "C" {
// 0x8003ACD0 (56 bytes): x_vsprintf_pointer
struct FormatContext { char prefix[92]; char* buffer; };
int x_vsprintf_pointer(char* p, const char* format, void* args) { return x_vsprintf__FPcPCcPc(((FormatContext*)p)->buffer, p, format, args); }
}

extern "C" {
// 0x8003AD08 (4976 bytes): x_vsprintf__FPcPCcPc
extern const char lbl_80258E10[], lbl_80258E20[], lbl_80258E30[], lbl_80258E44[];
extern const char lbl_80258E4C[], lbl_80258E60[];
extern const double lbl_80258E80, lbl_80258E88, lbl_80258E90;
extern unsigned lbl_8031FFD8 __attribute__((section(".sdata")));
extern char lbl_80303858[128];
void* fn_8003C108(const void*, int, unsigned);
void* fn_8003C258(void*, const void*, unsigned);
unsigned fn_8003C47C(const char*);
char* fn_8003C5C0();
int fn_8003C5E4(void*, int*, const unsigned char*, unsigned, int*);
double fn_8003CA6C(double);
unsigned long long fn_8003EF84(unsigned long long, unsigned long long);
unsigned long long fn_8003F49C(unsigned long long, unsigned long long);
int fn_800032FC(int, const char*, int);

enum FormatFlags {
    AlternateForm = 1, HexPrefix = 2, LeftAdjust = 4, LongDoubleArg = 8,
    LongArg = 16, QuadArg = 32, ShortArg = 64, ZeroFill = 128
};

// The saved integer registers precede the eight saved floating registers.
struct FormatRegisterSave {
    unsigned integer[8];
    double floating[8];
};

inline char* formatIntegerSlot(PlatformVaState* args, int words) {
    int index = (signed char)args->gpr;
    if (unsigned(index + words) <= 8) {
        if (words == 2 && (index & 1))
            ++index;
        args->gpr = index + words;
        FormatRegisterSave* saved = (FormatRegisterSave*)args->saved;
        return (char*)&saved->integer[index];
    }
    if (index < 8)
        args->gpr = 8;
    char* slot = args->overflow;
    args->overflow += 4 * words;
    return slot;
}

inline int formatInt(PlatformVaState* args) {
    return *(int*)formatIntegerSlot(args, 1);
}

inline double formatDouble(PlatformVaState* args) {
    int index = (signed char)args->fpr;
    if (index < 8) {
        ++args->fpr;
        FormatRegisterSave* saved = (FormatRegisterSave*)args->saved;
        return saved->floating[index];
    }
    char* slot = args->overflow;
    args->overflow += 8;
    return *(double*)slot;
}

inline unsigned long long formatUnsigned(PlatformVaState* args, int flags) {
    if (flags & QuadArg)
        return *(unsigned long long*)formatIntegerSlot(args, 2);
    if (flags & LongArg)
        return (unsigned)formatInt(args);
    if (flags & ShortArg)
        return (unsigned short)formatInt(args);
    return (unsigned)formatInt(args);
}

inline void writeFormat(RecoveryFormatBuffer* stream, const char* text, int count) {
    if (stream->flags & 0x200) {
        fn_8003C258(stream->cursor, text, count);
        stream->cursor += count;
    } else {
        if (!stream->flags && !stream->descriptor)
            stream->descriptor = 1;
        fn_800032FC(stream->descriptor, text, count);
    }
}

inline void fillFormat(RecoveryFormatBuffer* stream, const char* block, int count) {
    if (count > 0) {
        while (count > 16) {
            writeFormat(stream, block, 16);
            count -= 16;
        }
        writeFormat(stream, block, count);
    }
}

int x_vsprintf__FPcPCcPc(char*, void* output, const char* format, void* arguments) {
    RecoveryFormatBuffer* stream = (RecoveryFormatBuffer*)output;
    PlatformVaState* args = (PlatformVaState*)arguments;
    char buffer[348];
    char prefix[2];
    int total = 0;
    fn_8003C5C0();
    int character, state = 0;
    int* conversionState = &state;
    for (;;) {
        const char* text = format;
        int consumed;
        while ((consumed = fn_8003C5E4(lbl_8031FFEC, &character, (const unsigned char*)format,
                                       lbl_8031FFD8, conversionState)) > 0) {
            format += consumed;
            if (character == '%') {
                --format;
                break;
            }
        }
        int length = format - text;
        if (length) {
            writeFormat(stream, text, length);
            total += length;
        }
        if (consumed <= 0)
            break;
        ++format;
        char sign = 0;
        int width = 0, precision = -1, minimumDigits = 0, flags = 0;
        int conversion;
        const char* digits = 0;
        unsigned long long number;
        int base;
        bool integer = false;

        for (;;) {
            conversion = (signed char)*format++;
            if (conversion == ' ') {
                if (!sign)
                    sign = ' ';
            } else if (conversion == '+') {
                sign = '+';
            } else if (conversion == '#') {
                flags |= AlternateForm;
            } else if (conversion == '-') {
                flags |= LeftAdjust;
            } else if (conversion == '0') {
                flags |= ZeroFill;
            } else if (conversion == '*') {
                width = formatInt(args);
                if (width < 0) {
                    width = -width;
                    flags |= LeftAdjust;
                }
            } else if (conversion == '.') {
                if (*format == '*') {
                    ++format;
                    precision = formatInt(args);
                    if (precision < 0)
                        precision = -1;
                } else {
                    precision = 0;
                    while (*format >= '0' && *format <= '9')
                        precision = precision * 10 + *format++ - '0';
                }
            } else if (conversion >= '1' && conversion <= '9') {
                width = conversion - '0';
                while (*format >= '0' && *format <= '9')
                    width = width * 10 + *format++ - '0';
            } else if (conversion == 'h') {
                flags |= ShortArg;
            } else if (conversion == 'l') {
                if (*format == 'l') {
                    ++format;
                    flags |= QuadArg;
                } else {
                    flags |= LongArg;
                }
            } else if (conversion == 'q') {
                flags |= QuadArg;
            } else if (conversion == 'L') {
                flags |= LongDoubleArg;
            } else {
                break;
            }
        }

        text = 0;
        switch (conversion) {
        case 'D':
            flags |= LongArg;
        case 'd':
        case 'i': {
            long long value;
            if (flags & QuadArg)
                value = *(long long*)formatIntegerSlot(args, 2);
            else if (flags & LongArg)
                value = formatInt(args);
            else if (flags & ShortArg)
                value = (short)formatInt(args);
            else
                value = formatInt(args);
            number = value;
            if (value < 0) {
                sign = '-';
                number = -number;
            }
            base = 10;
            integer = true;
            break;
        }
        case 'e':
        case 'E':
        case 'f':
        case 'g':
        case 'G': {
            int trim = 0;
            if (precision == -1)
                precision = 6;
            double value = formatDouble(args);
            if (conversion == 'g' || conversion == 'G') {
                double magnitude = value == lbl_80258E80 ? lbl_80258E88 :
                    fn_8003CA6C(value < lbl_80258E80 ? -value : value);
                if (magnitude < lbl_80258E90 || magnitude >= precision)
                    conversion = conversion == 'g' ? 'e' : 'E';
                else
                    conversion = 'f';
                trim = 1;
            }
            if (flags & AlternateForm) {
                if (!precision)
                    precision = 1;
                trim = 0;
            }
            text = fn_8003A850(lbl_80303858, value, precision, conversion, trim);
            length = fn_8003C47C(text);
            break;
        }
        case 'n': {
            void* dest = *(void**)formatIntegerSlot(args, 1);
            if (flags & QuadArg)
                *(long long*)dest = total;
            else if (flags & LongArg)
                *(long*)dest = total;
            else if (flags & ShortArg)
                *(short*)dest = total;
            else
                *(int*)dest = total;
            continue;
        }
        case 's': {
            text = *(const char**)formatIntegerSlot(args, 1);
            if (!text)
                text = lbl_80258E44;
            if (precision >= 0) {
                const char* end = (const char*)fn_8003C108(text, 0, precision);
                length = end ? end - text : precision;
                if (length > precision)
                    length = precision;
            } else {
                length = fn_8003C47C(text);
            }
            sign = 0;
            break;
        }
        case 'p':
            number = (unsigned)formatInt(args);
            digits = lbl_80258E30;
            flags |= HexPrefix;
            conversion = 'x';
            base = 16;
            integer = true;
            sign = 0;
            break;
        case 'O':
            flags |= LongArg;
        case 'o':
            number = formatUnsigned(args, flags);
            base = 8;
            integer = true;
            sign = 0;
            break;
        case 'U':
            flags |= LongArg;
        case 'u':
            number = formatUnsigned(args, flags);
            base = 10;
            integer = true;
            sign = 0;
            break;
        case 'x':
        case 'X':
            digits = conversion == 'x' ? lbl_80258E30 : lbl_80258E4C;
            number = formatUnsigned(args, flags);
            if ((flags & AlternateForm) && number)
                flags |= HexPrefix;
            base = 16;
            integer = true;
            sign = 0;
            break;
        case 'c':
            conversion = formatInt(args);
            break;
        default:
            if (!conversion)
                return total;
            break;
        }
        if (integer) {
            minimumDigits = precision;
            if (precision >= 0)
                flags &= ~ZeroFill;
            char* start = buffer + sizeof(buffer);
            if (number || precision != 0) {
                switch (base) {
                case 8:
                    do {
                        *--start = '0' + (number & 7);
                        number >>= 3;
                    } while (number);
                    if ((flags & AlternateForm) && *start != '0')
                        *--start = '0';
                    break;
                case 10:
                    while (number > 9) {
                        *--start = '0' + fn_8003F49C(number, 10);
                        number = fn_8003EF84(number, 10);
                    }
                    *--start = '0' + number;
                    break;
                case 16:
                    do {
                        *--start = digits[number & 15];
                        number >>= 4;
                    } while (number);
                    break;
                default:
                    start = 0;
                    break;
                }
            }
            if (start) {
                text = start;
                length = buffer + sizeof(buffer) - start;
            } else {
                text = lbl_80258E60;
                length = fn_8003C47C(text);
            }
        } else if (!text) {
            buffer[0] = conversion;
            sign = 0;
            text = buffer;
            length = 1;
        }

        int field = length < minimumDigits ? minimumDigits : length;
        if (sign)
            ++field;
        else if (flags & HexPrefix)
            field += 2;
        if (!(flags & (LeftAdjust | ZeroFill)))
            fillFormat(stream, lbl_80258E10, width - field);
        if (sign)
            writeFormat(stream, &sign, 1);
        else if (flags & HexPrefix) {
            prefix[0] = '0';
            prefix[1] = conversion;
            writeFormat(stream, prefix, 2);
        }
        if ((flags & (LeftAdjust | ZeroFill)) == ZeroFill)
            fillFormat(stream, lbl_80258E20, width - field);
        fillFormat(stream, lbl_80258E20, minimumDigits - length);
        writeFormat(stream, text, length);
        if (flags & LeftAdjust)
            fillFormat(stream, lbl_80258E10, width - field);
        total += field < width ? width : field;
    }
    return total;
}
}

extern "C" {
// 0x8003C078 (52 bytes): fn_8003C078
int fn_8003C078(const char* format, void* args) {
    return x_vsprintf_pointer(lbl_8031FFEC[2], format, args);
}
}

extern "C" {
// 0x8003C0AC (92 bytes): fn_8003C0AC
int fn_8003C0AC(char* dest, const char* format, void* args) { RecoveryFormatBuffer stream; stream.limit1 = 0x7fffffff; stream.flags = 520; stream.limit2 = 0x7fffffff; stream.cursor = dest; stream.begin = dest; stream.state = lbl_8031FFEC; int result = x_vsprintf_pointer((char*)&stream, format, args); *stream.cursor = 0; return result; }
}

extern "C" {
// 0x8003C108 (192 bytes): fn_8003C108
void *fn_8003C108(const void *src_void, int c, unsigned int length) {
    const unsigned char *src = (const unsigned char*)src_void; unsigned long *asrc; unsigned long buffer, mask; unsigned char d; int i,j; d=c; if (length >= sizeof(long) && !((long)src & (sizeof(long)-1))) { asrc=(unsigned long*)src; mask=0; for(i=0;i<sizeof(long);i++) mask=(mask<<8)+d; while(length>=sizeof(long)) { buffer=*asrc; buffer^=mask; if (((buffer-0x01010101) & ~buffer & 0x80808080)) { src=(unsigned char*)asrc; for(j=0;j<sizeof(long);j++) { if(*src==d) return (void*)src; src++; } } length-=sizeof(long); asrc++; } src=(unsigned char*)asrc; } while(length--) { if(*src==d) return (void*)src; src++; } return 0;
}
}

extern "C" {
// 0x8003C1C8 (144 bytes): fn_8003C1C8
int fn_8003C1C8(const void *m1, const void *m2, unsigned int n) {
    unsigned char *s1 = (unsigned char *)m1; unsigned char *s2 = (unsigned char *)m2; unsigned long *a1; unsigned long *a2;
 if (n >= sizeof(long) && !(((long)s1 & (sizeof(long)-1)) | ((long)s2 & (sizeof(long)-1)))) { a1 = (unsigned long*)s1; a2 = (unsigned long*)s2; while (n >= sizeof(long)) { if (*a1 != *a2) break; a1++; a2++; n -= sizeof(long); } s1 = (unsigned char*)a1; s2 = (unsigned char*)a2; }
 while (n--) { if (*s1 != *s2) return *s1 - *s2; s1++; s2++; } return 0;
}
}

extern "C" {
// 0x8003C258 (164 bytes): fn_8003C258
void* fn_8003C258(void* dst0, const void* src0, unsigned int len0) { char* dst = (char*)dst0; const char* src = (const char*)src0; long* aligned_dst; const long* aligned_src; if (len0 >= 16 && !(((long)src & 3) | ((long)dst & 3))) { aligned_dst = (long*)dst; aligned_src = (const long*)src; while (len0 >= 16) { *aligned_dst++ = *aligned_src++; *aligned_dst++ = *aligned_src++; *aligned_dst++ = *aligned_src++; *aligned_dst++ = *aligned_src++; len0 -= 16; } while (len0 >= 4) { *aligned_dst++ = *aligned_src++; len0 -= 4; } dst = (char*)aligned_dst; src = (const char*)aligned_src; } while (len0--) *dst++ = *src++; return dst0; }
}

extern "C" {
// 0x8003C2FC (236 bytes): fn_8003C2FC
void* fn_8003C2FC(void* dst_void, const void* src_void, unsigned int length) { char* dst = (char*)dst_void; const char* src = (const char*)src_void; long* aligned_dst; const long* aligned_src; unsigned int len = length; if (src < dst && dst < src + len) { src += len; dst += len; while (len--) *--dst = *--src; } else { if (len >= 16 && !(((long)src & 3) | ((long)dst & 3))) { aligned_dst = (long*)dst; aligned_src = (const long*)src; while (len >= 16) { *aligned_dst++ = *aligned_src++; *aligned_dst++ = *aligned_src++; *aligned_dst++ = *aligned_src++; *aligned_dst++ = *aligned_src++; len -= 16; } while (len >= 4) { *aligned_dst++ = *aligned_src++; len -= 4; } dst = (char*)aligned_dst; src = (const char*)aligned_src; } while (len--) *dst++ = *src++; } return dst_void; }
}

extern "C" {
// 0x8003C3E8 (148 bytes): fn_8003C3E8
// Adapted from newlib libc/string/memset.c.
void* fn_8003C3E8(void *m, int c, unsigned int n)
{
    char *s = (char *)m;
    int i;
    unsigned long buffer;
    unsigned long *aligned_addr;

    if (n >= sizeof(long) && !((long)m & (sizeof(long)-1))) {
        /* If we get this far, we know that n is large and m is word-aligned. */

        aligned_addr = (unsigned long *)m;

        /* Store C into each char sized location in BUFFER so that
           we can set large blocks quickly.  */
        c &= 0xff;
        if (sizeof(long) == 4) {
            buffer = (c << 8) | c;
            buffer |= (buffer << 16);
        } else {
            buffer = 0;
            for (i = 0; i < sizeof(long); i++)
                buffer = (buffer << 8) | c;
        }

        while (n >= sizeof(long) * 4) {
            *aligned_addr++ = buffer;
            *aligned_addr++ = buffer;
            *aligned_addr++ = buffer;
            *aligned_addr++ = buffer;
            n -= 4 * sizeof(long);
        }

        while (n >= sizeof(long)) {
            *aligned_addr++ = buffer;
            n -= sizeof(long);
        }
        /* Pick up the remainder with a bytewise loop.  */
        s = (char *)aligned_addr;
    }

    while (n--) {
        *s++ = (char)c;
    }

    return m;
}

}

extern "C" {
// 0x8003C47C (108 bytes): fn_8003C47C
unsigned int fn_8003C47C(const char* s) { const char* start = s; if (((unsigned int)s & 3) == 0) { unsigned int x = *(const unsigned int*)s; x = (x - 0x01010101) & ~x; while (!(x & 0x80808080)) { s += 4; x = *(const unsigned int*)s; x = (x - 0x01010101) & ~x; } } while (*s) ++s; return s - start; }
}

extern "C" {
// 0x8003C4E8 (204 bytes): fn_8003C4E8
char* fn_8003C4E8(char* dst0, const char* src0, unsigned int count) { char* dst = dst0; const char* src = src0; long* aligned_dst; const long* aligned_src; if (!(((long)src & 3) | ((long)dst & 3)) && count >= sizeof(long)) { aligned_dst = (long*)dst; aligned_src = (const long*)src; while (count >= sizeof(long) && !(((*aligned_src - 0x01010101) & ~*aligned_src & 0x80808080))) { count -= sizeof(long); *aligned_dst++ = *aligned_src++; } dst = (char*)aligned_dst; src = (char*)aligned_src; } while (count > 0) { --count; if ((*dst++ = *src++) == '\0') break; } while (count-- > 0) *dst++ = '\0'; return dst0; }
}

extern "C" {
// 0x8003C5B4 (12 bytes): fn_8003C5B4
char* fn_8003C5B4(void*) {
    return lbl_80258EA0;
}
}

extern "C" {
// 0x8003C5C0 (36 bytes): fn_8003C5C0
char* fn_8003C5C0() {
    return fn_8003C5B4(lbl_8031FFEC);
}
}

extern "C" {
// 0x8003C5E4 (84 bytes): fn_8003C5E4
int fn_8003C5E4(void*, int* out, const unsigned char* str, unsigned int n, int*) { int temp; if (!out) out = &temp; if (str) { if (!n) return -1; *out = *str; int r = 0; if (*str) r = 1; return r; } return 0; }
}

extern "C" {
// 0x8003C638 (168 bytes): fn_8003C638
int fn_8003C638(const char *s1, const char *s2) {
    unsigned long *a1; unsigned long *a2; if (!(((long)s1 & (sizeof(long)-1)) | ((long)s2 & (sizeof(long)-1)))) { a1=(unsigned long*)s1; a2=(unsigned long*)s2; while (*a1 == *a2) { if (((*a1 - 0x01010101) & ~*a1 & 0x80808080)) return 0; a1++; a2++; } s1=(char*)a1; s2=(char*)a2; } while (*s1 != '\0' && *s1 == *s2) { s1++; s2++; } return (*(unsigned char*)s1)-(*(unsigned char*)s2);
}
}

extern "C" {
// 0x8003C6E0 (908 bytes): fn_8003C6E0
/* A union which permits us to convert between a double and two 32 bit ints.  */
typedef union {
    double value;
    struct {
        unsigned int msw;
        unsigned int lsw;
    } parts;
} ieee_double_shape_type;

/* Get two 32 bit ints from a double.  */
#define EXTRACT_WORDS(ix0, ix1, d) \
    do { \
        ieee_double_shape_type ew_u; \
        ew_u.value = (d); \
        (ix0) = ew_u.parts.msw; \
        (ix1) = ew_u.parts.lsw; \
    } while (0)
/* Set a double from two 32 bit ints.  */
#define INSERT_WORDS(d, ix0, ix1) \
    do { \
        ieee_double_shape_type iw_u; \
        iw_u.parts.msw = (ix0); \
        iw_u.parts.lsw = (ix1); \
        (d) = iw_u.value; \
    } while (0)
extern const double lbl_80320AE0[] __attribute__((section(".sdata2")));

/*
 * ====================================================
 * Copyright (C) 1993 by Sun Microsystems, Inc. All rights reserved.
 *
 * Developed at SunPro, a Sun Microsystems, Inc. business.
 * Permission to use, copy, modify, and distribute this
 * software is freely granted, provided that this notice
 * is preserved.
 * ====================================================
 */
double fn_8003C6E0(double x, double y)
{
    int n;
    int hx, hy, hz, ix, iy, sx, i;
    unsigned int lx, ly, lz;

    EXTRACT_WORDS(hx, lx, x);
    EXTRACT_WORDS(hy, ly, y);
    sx = hx & 0x80000000;
    hx ^= sx;
    hy &= 0x7fffffff;

    if ((((hy | ly) == 0) | (hx >= 0x7ff00000)) || ((hy | ((ly | -ly) >> 31)) > 0x7ff00000))
        return (x*y)/(x*y);
    if (hx <= hy) {
        if ((hx < hy) | (lx < ly))
            return x;
        if (lx == ly)
            return lbl_80320AE0[(unsigned int)sx >> 31];
    }

    if (hx < 0x00100000) {
        if (hx == 0) {
            i = lx;
            ix = -1043;
            while (i > 0) {
                i = int(unsigned(i) << 1);
                --ix;
            }
        } else {
            i = (hx << 11);
            ix = -1022;
            while (i > 0) {
                i = int(unsigned(i) << 1);
                --ix;
            }
        }
    } else {
        ix = (hx >> 20) - 1023;
    }

    if (hy < 0x00100000) {
        if (hy == 0) {
            i = ly;
            iy = -1043;
            while (i > 0) {
                i = int(unsigned(i) << 1);
                --iy;
            }
        } else {
            i = (hy << 11);
            iy = -1022;
            while (i > 0) {
                i = int(unsigned(i) << 1);
                --iy;
            }
        }
    } else {
        iy = (hy >> 20) - 1023;
    }

    if (ix >= -1022)
        hx = 0x00100000 | (0x000fffff & hx);
    else {
        n = -1022 - ix;
        if (n <= 31) {
            hx = (hx << n) | (lx >> (32 - n));
            lx <<= n;
        } else {
            hx = lx << (n - 32);
            lx = 0;
        }
    }

    if (iy >= -1022)
        hy = 0x00100000 | (0x000fffff & hy);
    else {
        n = -1022 - iy;
        if (n <= 31) {
            hy = (hy << n) | (ly >> (32 - n));
            ly <<= n;
        } else {
            hy = ly << (n - 32);
            ly = 0;
        }
    }

    // Subtract aligned significands, propagating the low-word borrow.
    n = ix - iy;
    for (;;) {
        int old = n--;
        if (!old)
            break;

        hz = hx - hy;
        lz = lx - ly;
        int noBorrow = lx >= ly;
        unsigned keep = -noBorrow;
        hz = (hz & keep) | ((hz - 1) & ~keep);
        if (hz < 0) {
            hx = hx + hx + (lx >> 31);
            lx += lx;
        } else {
            if ((hz | lz) == 0)
                return lbl_80320AE0[(unsigned int)sx >> 31];
            hx = hz + hz + (lz >> 31);
            lx = lz + lz;
        }
    }

    hz = hx - hy;
    lz = lx - ly;
    int noBorrow = lx >= ly;
    unsigned keep = -noBorrow;
    hz = (hz & keep) | ((hz - 1) & ~keep);
    if (hz >= 0) {
        hx = hz;
        lx = lz;
    }
    if ((hx | lx) == 0)
        return lbl_80320AE0[(unsigned int)sx >> 31];

    while (hx < 0x00100000) {
        hx = hx + hx + (lx >> 31);
        lx = lx + lx;
        iy -= 1;
    }

    if (iy >= -1022) {
        hx = ((hx - 0x00100000) | ((iy + 1023) << 20));
        INSERT_WORDS(x, hx | sx, lx);
    } else {
        n = -1022 - iy;
        if (n <= 20) {
            lx = (lx >> n) | ((unsigned int)hx << (32 - n));
            hx >>= n;
        } else if (n <= 31) {
            lx = (hx << (32 - n)) | (lx >> n);
            hx = sx;
        } else {
            lx = hx >> (n - 32);
            hx = sx;
        }
        INSERT_WORDS(x, hx | sx, lx);
        x *= 1.0;
    }
    return x;
}
}

extern "C" {
// 0x8003CA6C (300 bytes): fn_8003CA6C
/* newlib 1.8.2 libm/math/e_log10.c */

/* @(#)e_log10.c 5.1 93/09/24 */
/*
 * ====================================================
 * Copyright (C) 1993 by Sun Microsystems, Inc. All rights reserved.
 *
 * Developed at SunPro, a Sun Microsystems, Inc. business.
 * Permission to use, copy, modify, and distribute this
 * software is freely granted, provided that this notice
 * is preserved.
 * ====================================================
 */
/* Get the more significant 32 bit int from a double.  */
#define GET_HIGH_WORD(i, d) \
    do { \
        ieee_double_shape_type gh_u; \
        gh_u.value = (d); \
        (i) = gh_u.parts.msw; \
    } while (0)
#define SET_HIGH_WORD(d, v) \
    do { \
        ieee_double_shape_type sh_u; \
        sh_u.value = (d); \
        sh_u.parts.msw = (v); \
        (d) = sh_u.value; \
    } while (0)
extern double lbl_8031FFF0 __attribute__((section(".sdata")));
extern double lbl_8031FFF8 __attribute__((section(".sdata")));
extern double lbl_80320000 __attribute__((section(".sdata")));
extern double lbl_80320008 __attribute__((section(".sdata")));
extern double lbl_80320010 __attribute__((section(".sdata")));
extern double lbl_80320018 __attribute__((section(".sdata")));
extern double lbl_80320020 __attribute__((section(".sdata")));
double fn_8003CE60(double);
double fn_8003CA6C(double x) {
    int k, hx;
    unsigned lx;
    EXTRACT_WORDS(hx, lx, x);
    k = 0;
    if (hx < 0x00100000) {
        if (((hx & 0x7fffffff) | lx) == 0)
            return lbl_8031FFF0;
        if (hx < 0)
            return (x - x) / lbl_8031FFF8;
        k -= 54;
        x *= lbl_80320000;
        GET_HIGH_WORD(hx, x);
    }
    if (hx >= 0x7ff00000)
        return x + x;
    k += (hx >> 20) - 1023;

    int i = unsigned(k) >> 31;
    hx = (hx & 0x000fffff) | ((0x3ff - i) << 20);
    // Convert the signed exponent by biasing the low word of a double.
    ieee_double_shape_type packed;
    SET_HIGH_WORD(x, hx);
    packed.parts.msw = 0x43300000;
    packed.parts.lsw = unsigned(k + i) ^ 0x80000000u;
    double y = packed.value - lbl_80320008;
    double z = y * lbl_80320010 + fn_8003CE60(x) * lbl_80320018;
    return z + y * lbl_80320020;
}
}

extern "C" {
// 0x8003CB98 (364 bytes): fn_8003CB98
/* newlib 1.8.2 libm/math/s_floor.c */

/* @(#)s_floor.c 5.1 93/09/24 */
/*
 * ====================================================
 * Copyright (C) 1993 by Sun Microsystems, Inc. All rights reserved.
 *
 * Developed at SunPro, a Sun Microsystems, Inc. business.
 * Permission to use, copy, modify, and distribute this
 * software is freely granted, provided that this notice
 * is preserved.
 * ====================================================
 */
extern double lbl_80320028 __attribute__((section(".sdata")));
extern double lbl_80320030 __attribute__((section(".sdata")));
double fn_8003CB98(double x) {
    int high, low, exponent;
    unsigned mask, rounded;
    EXTRACT_WORDS(high, low, x);
    exponent = ((high >> 20) & 0x7ff) - 1023;
    // Adding the large constant raises inexact for fractional inputs.
    if (exponent < 20) {
        if (exponent < 0) {
            if (x + lbl_80320028 > lbl_80320030) {
                if (high >= 0) {
                    high = low = 0;
                } else if (((high & 0x7fffffff) | low) != 0) {
                    high = 0xbff00000;
                    low = 0;
                }
            }
        } else {
            mask = 0x000fffff >> exponent;
            if (((high & mask) | low) == 0) return x;
            if (x + lbl_80320028 > lbl_80320030) {
                if (high < 0) high += 0x00100000 >> exponent;
                high &= ~mask;
                low = 0;
            }
        }
    } else if (exponent > 51) {
        if (exponent == 0x400) return x + x;
        return x;
    } else {
        mask = 0xffffffffu >> (exponent - 20);
        if ((low & mask) == 0) return x;
        if (x + lbl_80320028 > lbl_80320030) {
            if (high < 0) {
                if (exponent == 20) {
                    high += 1;
                } else {
                    rounded = low + (1u << (52 - exponent));
                    // Increment the upper word only when the lower word wraps.
                    int noCarry = rounded >= (unsigned)low;
                    unsigned keep = -noCarry;
                    high = (high & keep) | ((high + 1) & ~keep);
                    low = rounded;
                }
            }
            low &= ~mask;
        }
    }
    INSERT_WORDS(x, high, low);
    return x;
}
#undef INSERT_WORDS

}

extern "C" {
// 0x8003CD04 (220 bytes): fn_8003CD04
/* newlib 1.8.2 libm/math/sf_cos.c */
/* sf_cos.c -- float version of s_cos.c.
 * Conversion to float by Ian Lance Taylor, Cygnus Support, ian@cygnus.com.
 */

/*
 * ====================================================
 * Copyright (C) 1993 by Sun Microsystems, Inc. All rights reserved.
 *
 * Developed at SunPro, a Sun Microsystems, Inc. business.
 * Permission to use, copy, modify, and distribute this
 * software is freely granted, provided that this notice
 * is preserved.
 * ====================================================
 */
union FloatWord { float value; unsigned word; int signedWord; };
#define GET_FLOAT_WORD(i, d) \
    do { \
        FloatWord gf_u; \
        gf_u.value = (d); \
        (i) = gf_u.word; \
    } while (0)

/* Set a float from a 32 bit int.  */
#define SET_FLOAT_WORD(d, i) \
    do { \
        FloatWord sf_u; \
        sf_u.word = (i); \
        (d) = sf_u.value; \
    } while (0)
float fn_8003D0F0(float x, float y);
float fn_8003D1D8(float x, float y, int iy);
float fn_8003D284(float x, float y, int iy);
int fn_8003D4A8(float x, float* y);
extern float lbl_80320038 __attribute__((section(".sdata")));
// The reducer writes a leading value and the residual correction.
// The scoped pair keeps both accesses frame-relative with ProDG.
struct ReducedAngle {
    float parts[2];
    ~ReducedAngle() {}
};

float fn_8003CD04(float x) {
    ReducedAngle angle;
    float zero = lbl_80320038;
    int quadrant, bits;
    GET_FLOAT_WORD(bits, x);
    bits &= 0x7fffffff;
    if (bits <= 0x3f490fd8) return fn_8003D0F0(x, zero);
    if (bits >= 0x7f800000) return x - x;

    quadrant = fn_8003D4A8(x, angle.parts);
    switch (quadrant & 3) {
    case 0: return fn_8003D0F0(angle.parts[0], angle.parts[1]);
    case 1: return -fn_8003D1D8(angle.parts[0], angle.parts[1], 1);
    case 2: return -fn_8003D0F0(angle.parts[0], angle.parts[1]);
    default: return fn_8003D1D8(angle.parts[0], angle.parts[1], 1);
    }
}
}

extern "C" {
// 0x8003CDE0 (128 bytes): fn_8003CDE0
/* newlib 1.8.2 libm/math/sf_tan.c */
/* sf_tan.c -- float version of s_tan.c.
 * Conversion to float by Ian Lance Taylor, Cygnus Support, ian@cygnus.com.
 */

/*
 * ====================================================
 * Copyright (C) 1993 by Sun Microsystems, Inc. All rights reserved.
 *
 * Developed at SunPro, a Sun Microsystems, Inc. business.
 * Permission to use, copy, modify, and distribute this
 * software is freely granted, provided that this notice
 * is preserved.
 * ====================================================
 */
extern float lbl_80320040 __attribute__((section(".sdata")));
float fn_8003CDE0(float x) {
    ReducedAngle angle;
    float zero = lbl_80320040;
    int quadrant, bits;
    GET_FLOAT_WORD(bits, x);
    bits &= 0x7fffffff;
    if (bits <= 0x3f490fda) return fn_8003D284(x, zero, 1);
    if (bits >= 0x7f800000) return x - x;

    quadrant = fn_8003D4A8(x, angle.parts);
    return fn_8003D284(angle.parts[0], angle.parts[1], 1 - ((quadrant & 1) << 1));
}
}

extern "C" {
// 0x8003CE60 (656 bytes): fn_8003CE60
/* newlib 1.8.2 libm/math/e_log.c */

/* @(#)e_log.c 5.1 93/09/24 */
/*
 * ====================================================
 * Copyright (C) 1993 by Sun Microsystems, Inc. All rights reserved.
 *
 * Developed at SunPro, a Sun Microsystems, Inc. business.
 * Permission to use, copy, modify, and distribute this
 * software is freely granted, provided that this notice
 * is preserved.
 * ====================================================
 */
extern double lbl_80320048 __attribute__((section(".sdata")));
extern double lbl_80320050 __attribute__((section(".sdata")));
extern double lbl_80320058 __attribute__((section(".sdata")));
extern double lbl_80320060 __attribute__((section(".sdata")));
extern double lbl_80320068 __attribute__((section(".sdata")));
extern double lbl_80320070 __attribute__((section(".sdata")));
extern double lbl_80320078 __attribute__((section(".sdata")));
extern double lbl_80320080 __attribute__((section(".sdata")));
extern double lbl_80320088 __attribute__((section(".sdata")));
extern double lbl_80320090 __attribute__((section(".sdata")));
extern double lbl_80320098 __attribute__((section(".sdata")));
extern double lbl_803200A0 __attribute__((section(".sdata")));
extern double lbl_803200A8 __attribute__((section(".sdata")));
extern double lbl_803200B0 __attribute__((section(".sdata")));
extern double lbl_803200B8 __attribute__((section(".sdata")));
extern double lbl_803200C0 __attribute__((section(".sdata")));
extern double lbl_803200C8 __attribute__((section(".sdata")));
inline double logExponent(int k) {
    ieee_double_shape_type packed;
    packed.parts.lsw = unsigned(k) ^ 0x80000000u;
    packed.parts.msw = 0x43300000;
    return packed.value - lbl_80320068;
}

double fn_8003CE60(double x) {
    int k, hx;
    unsigned lx;
    EXTRACT_WORDS(hx, lx, x);
    k = 0;
    if (hx < 0x00100000) {
        if (((hx & 0x7fffffff) | lx) == 0)
            return lbl_80320048;
        if (hx < 0)
            return (x - x) / lbl_80320050;
        k -= 54;
        x *= lbl_80320058;
        GET_HIGH_WORD(hx, x);
    }
    if (hx >= 0x7ff00000)
        return x + x;
    k += (hx >> 20) - 1023;

    // Normalize the mantissa around one.
    hx &= 0x000fffff;
    int i = (hx + 0x95f64) & 0x100000;
    SET_HIGH_WORD(x, hx | (i ^ 0x3ff00000));
    k += i >> 20;
    double f = x - lbl_80320060;
    double dk, r;
    if (((2 + hx) & 0x000fffff) < 3) {
        if (f == lbl_80320050) {
            if (k == 0)
                return lbl_80320050;
            dk = logExponent(k);
            return dk * lbl_80320070 + dk * lbl_80320078;
        }
        r = f * f * (lbl_80320088 - lbl_80320080 * f);
        if (k == 0)
            return f - r;
        dk = logExponent(k);
        return dk * lbl_80320070 - ((r - dk * lbl_80320078) - f);
    }

    double s = f / (lbl_80320090 + f);
    dk = logExponent(k);
    double z = s * s;
    i = hx - 0x6147a;
    double w = z * z;
    int j = 0x6b851 - hx;
    double t1 = w * (lbl_803200A8 + w * (lbl_803200A0 + w * lbl_80320098));
    double t2 = z * (lbl_803200C8 + w * (lbl_803200C0 + w * (lbl_803200B8 + w * lbl_803200B0)));
    i |= j;
    r = t2 + t1;
    if (i > 0) {
        double hfsq = lbl_80320088 * f * f;
        if (k == 0)
            return f - (hfsq - s * (hfsq + r));
        return dk * lbl_80320070 - ((hfsq - (s * (hfsq + r) + dk * lbl_80320078)) - f);
    }
    if (k == 0)
        return f - s * (f - r);
    return dk * lbl_80320070 - ((s * (f - r) - dk * lbl_80320078) - f);
}
#undef EXTRACT_WORDS
#undef GET_HIGH_WORD
#undef SET_HIGH_WORD
}

extern "C" {
// 0x8003D0F0 (232 bytes): fn_8003D0F0
/* newlib 1.8.2 libm/math/kf_cos.c */
/* kf_cos.c -- float version of k_cos.c
 * Conversion to float by Ian Lance Taylor, Cygnus Support, ian@cygnus.com.
 */

/*
 * ====================================================
 * Copyright (C) 1993 by Sun Microsystems, Inc. All rights reserved.
 *
 * Developed at SunPro, a Sun Microsystems, Inc. business.
 * Permission to use, copy, modify, and distribute this
 * software is freely granted, provided that this notice
 * is preserved.
 * ====================================================
 */
extern float lbl_803200D0 __attribute__((section(".sdata")));
extern float lbl_803200D4 __attribute__((section(".sdata")));
extern float lbl_803200D8 __attribute__((section(".sdata")));
extern float lbl_803200DC __attribute__((section(".sdata")));
extern float lbl_803200E0 __attribute__((section(".sdata")));
extern float lbl_803200E4 __attribute__((section(".sdata")));
extern float lbl_803200E8 __attribute__((section(".sdata")));
extern float lbl_803200EC __attribute__((section(".sdata")));
extern float lbl_803200F0 __attribute__((section(".sdata")));
float fn_8003D0F0(float x, float y) {
    int bits;
    GET_FLOAT_WORD(bits, x);
    bits &= 0x7fffffff;
    if (bits < 0x32000000 && int(x) == 0)
        return lbl_803200D0;

    float xy = x * y;
    float z = x * x;
    float r = z * (z * (z * (z * (z * (z * lbl_803200D4 + lbl_803200D8)
                + lbl_803200DC) + lbl_803200E0) + lbl_803200E4) + lbl_803200E8);
    if (bits < 0x3e99999a)
        return lbl_803200D0 - (z * lbl_803200EC - (z * r - xy));

    // Split the leading term to keep precision near the end of the interval.
    float qx;
    if (bits > 0x3f480000)
        qx = lbl_803200F0;
    else
        SET_FLOAT_WORD(qx, bits - 0x01000000);
    float hz = z * lbl_803200EC - qx;
    float a = lbl_803200D0 - qx;
    return a - (hz - (z * r - xy));
}
}

extern "C" {
// 0x8003D1D8 (172 bytes): fn_8003D1D8
/* newlib 1.8.2 libm/math/kf_sin.c */
/* kf_sin.c -- float version of k_sin.c
 * Conversion to float by Ian Lance Taylor, Cygnus Support, ian@cygnus.com.
 */

/*
 * ====================================================
 * Copyright (C) 1993 by Sun Microsystems, Inc. All rights reserved.
 *
 * Developed at SunPro, a Sun Microsystems, Inc. business.
 * Permission to use, copy, modify, and distribute this
 * software is freely granted, provided that this notice
 * is preserved.
 * ====================================================
 */
extern float lbl_803200F4 __attribute__((section(".sdata")));
extern float lbl_803200F8 __attribute__((section(".sdata")));
extern float lbl_803200FC __attribute__((section(".sdata")));
extern float lbl_80320100 __attribute__((section(".sdata")));
extern float lbl_80320104 __attribute__((section(".sdata")));
extern float lbl_80320108 __attribute__((section(".sdata")));
extern float lbl_8032010C __attribute__((section(".sdata")));
float fn_8003D1D8(float x, float y, int iy) {
    int bits;
    GET_FLOAT_WORD(bits, x);
    if ((bits & 0x7fffffff) < 0x32000000 && int(x) == 0)
        return x;

    float z = x * x;
    float v = z * x;
    float r = z * (z * (z * (z * lbl_803200F4 + lbl_803200F8) + lbl_803200FC) + lbl_80320100) + lbl_80320104;
    if (iy == 0)
        return v * (z * r + lbl_80320108) + x;
    return x - ((z * (y * lbl_8032010C - v * r) - y) - v * lbl_80320108);
}
}

extern "C" {
// 0x8003D284 (548 bytes): fn_8003D284
/* newlib 1.8.2 libm/math/kf_tan.c */
/* kf_tan.c -- float version of k_tan.c
 * Conversion to float by Ian Lance Taylor, Cygnus Support, ian@cygnus.com.
 */

/*
 * ====================================================
 * Copyright (C) 1993 by Sun Microsystems, Inc. All rights reserved.
 *
 * Developed at SunPro, a Sun Microsystems, Inc. business.
 * Permission to use, copy, modify, and distribute this
 * software is freely granted, provided that this notice
 * is preserved.
 * ====================================================
 */
float fn_8003D7F8(float);
extern float lbl_80320110 __attribute__((section(".sdata")));
extern float lbl_80320114 __attribute__((section(".sdata")));
extern float lbl_80320118 __attribute__((section(".sdata")));
extern float lbl_8032011C __attribute__((section(".sdata")));
extern float lbl_80320120 __attribute__((section(".sdata")));
extern const float lbl_80320BC4 __attribute__((section(".sdata2")));
extern const float lbl_80320BC8 __attribute__((section(".sdata2")));
extern const float lbl_80320BCC __attribute__((section(".sdata2")));
extern const float lbl_80320BD0 __attribute__((section(".sdata2")));
extern const float lbl_80320BD4 __attribute__((section(".sdata2")));
extern const float lbl_80320BD8 __attribute__((section(".sdata2")));
extern const float lbl_80320BDC __attribute__((section(".sdata2")));
extern const float lbl_80320BE0 __attribute__((section(".sdata2")));
extern const float lbl_80320BE4 __attribute__((section(".sdata2")));
extern const float lbl_80320BE8 __attribute__((section(".sdata2")));
extern const float lbl_80320BEC __attribute__((section(".sdata2")));
extern const float lbl_80320BF0 __attribute__((section(".sdata2")));
extern const float lbl_80320BF4 __attribute__((section(".sdata2")));
float fn_8003D284(float x, float y, int iy) {
    int hx;
    GET_FLOAT_WORD(hx, x);
    int ix = hx & 0x7fffffff;
    if (ix < 0x31800000 && int(x) == 0) {
        if ((ix | (iy + 1)) == 0)
            return lbl_80320110 / fn_8003D7F8(x);
        return iy == 1 ? x : lbl_80320114 / x;
    }

    // Near pi/4 evaluate the polynomial on the complementary angle.
    if (ix >= 0x3f2ca140) {
        if (hx < 0) {
            x = -x;
            y = -y;
        }
        float high = lbl_80320118 - x;
        float low = lbl_8032011C - y;
        x = high + low;
        y = lbl_80320120;
    }

    float z = x * x;
    float w = z * z;
    float r = w * (w * (w * (w * (w * lbl_80320BF0 + lbl_80320BE8) + lbl_80320BE0)
                  + lbl_80320BD8) + lbl_80320BD0) + lbl_80320BC8;
    float v = z * (w * (w * (w * (w * (w * lbl_80320BF4 + lbl_80320BEC) + lbl_80320BE4)
                  + lbl_80320BDC) + lbl_80320BD4) + lbl_80320BCC);
    float s = z * x;
    r = z * (s * (r + v) + y) + y;
    r = lbl_80320BC4 * s + r;
    w = x + r;
    if (ix >= 0x3f2ca140) {
        v = float(iy);
        float delta = x - (w * w / (w + v) - r);
        return float(1 - ((hx >> 30) & 2)) * (v - (delta + delta));
    }
    if (iy == 1)
        return w;

    // Split both operands before correcting the negative reciprocal.
    int bits;
    GET_FLOAT_WORD(bits, w);
    SET_FLOAT_WORD(z, bits & 0xfffff000);
    v = r - (z - x);
    float a = lbl_80320114 / w;
    float t;
    GET_FLOAT_WORD(bits, a);
    SET_FLOAT_WORD(t, bits & 0xfffff000);
    s = t * z + lbl_80320110;
    return a * (t * v + s) + t;
}
}

extern "C" {
// 0x8003D4A8 (848 bytes): fn_8003D4A8
/* newlib 1.8.2 libm/math/ef_rem_pio2.c */
/* ef_rem_pio2.c -- float version of e_rem_pio2.c
 * Conversion to float by Ian Lance Taylor, Cygnus Support, ian@cygnus.com.
 */

/*
 * ====================================================
 * Copyright (C) 1993 by Sun Microsystems, Inc. All rights reserved.
 *
 * Developed at SunPro, a Sun Microsystems, Inc. business.
 * Permission to use, copy, modify, and distribute this
 * software is freely granted, provided that this notice
 * is preserved.
 * ====================================================
 *
 */
int fn_8003D81C(float* x, float* y, int e0, int nx, int prec, const int* ipio2);
extern float lbl_80320130 __attribute__((section(".sdata")));
extern float lbl_80320134 __attribute__((section(".sdata")));
extern float lbl_80320138 __attribute__((section(".sdata")));
extern float lbl_8032013C __attribute__((section(".sdata")));
extern float lbl_80320140 __attribute__((section(".sdata")));
extern float lbl_80320144 __attribute__((section(".sdata")));
extern float lbl_80320148 __attribute__((section(".sdata")));
extern float lbl_80320158 __attribute__((section(".sdata")));
extern float lbl_8032015C __attribute__((section(".sdata")));
extern float lbl_80320160 __attribute__((section(".sdata")));
extern const int lbl_80320BF8[] __attribute__((section(".sdata2")));
extern const unsigned lbl_80320F10[] __attribute__((section(".sdata2")));
int fn_8003D4A8(float x, float* y) {
    float z, w, t, r, fn;
    float tx[3];
    int i, j, n, ix, hx;
    int e0, nx;

    GET_FLOAT_WORD(hx, x);
    ix = hx & 0x7fffffff;
    if (ix <= 0x3f490fd8) {
        y[0] = x;
        y[1] = lbl_80320130;
        return 0;
    }

    // For one quadrant, use an extra term when x is close to pi/2.
    if (ix < 0x4016cbe4) {
        if (hx > 0) {
            z = x - lbl_80320134;
            if ((ix & 0xfffffff0) != 0x3fc90fd0) {
                y[0] = z - lbl_80320138;
                y[1] = (z - y[0]) - lbl_80320138;
            } else {
                z -= lbl_8032013C;
                y[0] = z - lbl_80320140;
                y[1] = (z - y[0]) - lbl_80320140;
            }
            return 1;
        }
        z = x + lbl_80320134;
        if ((ix & 0xfffffff0) != 0x3fc90fd0) {
            y[0] = z + lbl_80320138;
            y[1] = (z - y[0]) + lbl_80320138;
        } else {
            z += lbl_8032013C;
            y[0] = z + lbl_80320140;
            y[1] = (z - y[0]) + lbl_80320140;
        }
        return -1;
    }

    if (ix <= 0x43490f80) {
        t = fn_8003D7F8(x);
        n = int(t * lbl_80320144 + lbl_80320148);
        fn = float(n);
        r = t - fn * lbl_80320134;
        w = fn * lbl_80320138;
        if (n < 32 && (ix & 0xffffff00) != lbl_80320F10[n - 1]) {
            y[0] = r - w;
        } else {
            // Recover low bits lost to cancellation near multiples of pi/2.
            unsigned high;
            j = ix >> 23;
            y[0] = r - w;
            GET_FLOAT_WORD(high, y[0]);
            i = j - ((high >> 23) & 0xff);
            if (i > 8) {
                t = r;
                w = fn * lbl_8032013C;
                r = t - w;
                w = fn * lbl_80320140 - ((t - r) - w);
                y[0] = r - w;
                GET_FLOAT_WORD(high, y[0]);
                i = j - ((high >> 23) & 0xff);
                if (i > 25) {
                    t = r;
                    w = fn * lbl_80320158;
                    r = t - w;
                    w = fn * lbl_8032015C - ((t - r) - w);
                    y[0] = r - w;
                }
            }
        }
        y[1] = (r - y[0]) - w;
    } else {
        if (ix >= 0x7f800000) {
            y[0] = y[1] = x - x;
            return 0;
        }
        // Split the significand into three base-256 digits.
        e0 = (ix >> 23) - 134;
        SET_FLOAT_WORD(z, ix - (e0 << 23));
        for (i = 0; i < 2; ++i) {
            tx[i] = float(int(z));
            z = (z - tx[i]) * lbl_80320160;
        }
        tx[2] = z;
        nx = 3;
        while (tx[nx - 1] == lbl_80320130)
            --nx;
        n = fn_8003D81C(tx, y, e0, nx, 2, lbl_80320BF8);
    }
    if (hx < 0) {
        y[0] = -y[0];
        y[1] = -y[1];
        return -n;
    }
    return n;
}
}

extern "C" {
// 0x8003D7F8 (36 bytes): fn_8003D7F8
// Derived from Sun fdlibm. Copyright (C) 1993 by Sun Microsystems, Inc. All rights reserved.
// Permission to use, copy, modify, and distribute this software is freely granted,
// provided that this notice is preserved.
float fn_8003D7F8(float x) {
    unsigned int ix;
    GET_FLOAT_WORD(ix, x);
    SET_FLOAT_WORD(x, ix & 0x7fffffff);
    return x;
}
}

extern "C" {
// 0x8003D81C (2188 bytes): fn_8003D81C
/* newlib 1.8.2 libm/math/kf_rem_pio2.c */
/* kf_rem_pio2.c -- float version of k_rem_pio2.c
 * Conversion to float by Ian Lance Taylor, Cygnus Support, ian@cygnus.com.
 */

/*
 * ====================================================
 * Copyright (C) 1993 by Sun Microsystems, Inc. All rights reserved.
 *
 * Developed at SunPro, a Sun Microsystems, Inc. business.
 * Permission to use, copy, modify, and distribute this
 * software is freely granted, provided that this notice
 * is preserved.
 * ====================================================
 */

float fn_8003E0A8(float);
float fn_8003E180(float, int);
extern const int lbl_80320FB8[] __attribute__((section(".sdata2")));
extern const float lbl_80320FC4[] __attribute__((section(".sdata2")));
extern float lbl_80320170 __attribute__((section(".sdata")));
extern float lbl_80320174 __attribute__((section(".sdata")));
extern float lbl_80320178 __attribute__((section(".sdata")));
extern float lbl_8032017C __attribute__((section(".sdata")));
extern float lbl_80320180 __attribute__((section(".sdata")));
extern float lbl_80320184 __attribute__((section(".sdata")));
extern float lbl_80320188 __attribute__((section(".sdata")));
int fn_8003D81C(float* x, float* y, int e0, int nx, int prec, const int* ipio2) {
    int jz, jx, jv, jp, jk, carry, n, iq[20], i, j, k, m, q0, ih;
    float z, fw, f[20], fq[20], q[20];

    // Convolve the input digits with the relevant window of 2/pi.
    jk = lbl_80320FB8[prec];
    jp = jk;
    jx = nx - 1;
    jv = (e0 - 3) / 8;
    if (jv < 0)
        jv = 0;
    q0 = e0 - 8 * (jv + 1);
    j = jv - jx;
    m = jx + jk;
    for (i = 0; i <= m; ++i, ++j)
        f[i] = j < 0 ? lbl_80320170 : float(ipio2[j]);
    for (i = 0; i <= jk; ++i) {
        for (j = 0, fw = lbl_80320170; j <= jx; ++j)
            fw += x[j] * f[jx + i - j];
        q[i] = fw;
    }

    jz = jk;
recompute:
    // Extract base-256 digits starting with the least significant.
    for (i = 0, j = jz, z = q[jz]; j > 0; ++i, --j) {
        fw = float(int(lbl_80320174 * z));
        iq[i] = int(z - lbl_80320178 * fw);
        z = q[j - 1] + fw;
    }
    z = fn_8003E180(z, q0);
    z -= lbl_80320180 * fn_8003E0A8(z * lbl_8032017C);
    n = int(z);
    z -= float(n);
    ih = 0;
    if (q0 > 0) {
        i = iq[jz - 1] >> (8 - q0);
        n += i;
        iq[jz - 1] -= i << (8 - q0);
        ih = iq[jz - 1] >> (7 - q0);
    } else if (q0 == 0) {
        ih = iq[jz - 1] >> 8;
    } else if (z >= lbl_80320184) {
        ih = 2;
    }

    // Round up by complementing the fractional digits.
    if (ih > 0) {
        ++n;
        carry = 0;
        for (i = 0; i < jz; ++i) {
            j = iq[i];
            if (carry == 0) {
                if (j != 0) {
                    carry = 1;
                    iq[i] = 0x100 - j;
                }
            } else {
                iq[i] = 0xff - j;
            }
        }
        if (q0 > 0) {
            switch (q0) {
            case 1: iq[jz - 1] &= 0x7f; break;
            case 2: iq[jz - 1] &= 0x3f; break;
            }
        }
        if (ih == 2) {
            z = lbl_80320188 - z;
            if (carry != 0)
                z -= fn_8003E180(lbl_80320188, q0);
        }
    }

    // Extend the convolution if cancellation consumed all guard digits.
    if (z == lbl_80320170) {
        j = 0;
        for (i = jz - 1; i >= jk; --i)
            j |= iq[i];
        if (j == 0) {
            for (k = 1; iq[jk - k] == 0; ++k) {}
            for (i = jz + 1; i <= jz + k; ++i) {
                f[jx + i] = float(ipio2[jv + i]);
                for (j = 0, fw = lbl_80320170; j <= jx; ++j)
                    fw += x[j] * f[jx + i - j];
                q[i] = fw;
            }
            jz += k;
            goto recompute;
        }
    }

    if (z == lbl_80320170) {
        --jz;
        q0 -= 8;
        while (iq[jz] == 0) {
            --jz;
            q0 -= 8;
        }
    } else {
        z = fn_8003E180(z, -q0);
        if (z >= lbl_80320178) {
            fw = float(int(lbl_80320174 * z));
            iq[jz] = int(z - lbl_80320178 * fw);
            ++jz;
            q0 += 8;
            iq[jz] = int(fw);
        } else {
            iq[jz] = int(z);
        }
    }

    // Multiply the fractional remainder by the split pi/2 table.
    fw = fn_8003E180(lbl_80320188, q0);
    for (i = jz; i >= 0; --i) {
        q[i] = fw * float(iq[i]);
        fw *= lbl_80320174;
    }
    for (i = jz; i >= 0; --i) {
        for (fw = lbl_80320170, k = 0; k <= jp && k <= jz - i; ++k)
            fw += lbl_80320FC4[k] * q[i + k];
        fq[jz - i] = fw;
    }
    switch (prec) {
    case 0:
        fw = lbl_80320170;
        for (i = jz; i >= 0; --i)
            fw += fq[i];
        y[0] = ih == 0 ? fw : -fw;
        break;
    case 1:
    case 2:
        fw = lbl_80320170;
        for (i = jz; i >= 0; --i)
            fw += fq[i];
        y[0] = ih == 0 ? fw : -fw;
        fw = fq[0] - fw;
        for (i = 1; i <= jz; ++i)
            fw += fq[i];
        y[1] = ih == 0 ? fw : -fw;
        break;
    case 3:
        for (i = jz; i > 0; --i) {
            fw = fq[i - 1] + fq[i];
            fq[i] += fq[i - 1] - fw;
            fq[i - 1] = fw;
        }
        for (i = jz; i > 1; --i) {
            fw = fq[i - 1] + fq[i];
            fq[i] += fq[i - 1] - fw;
            fq[i - 1] = fw;
        }
        for (fw = lbl_80320170, i = jz; i >= 2; --i)
            fw += fq[i];
        y[0] = ih == 0 ? fq[0] : -fq[0];
        y[1] = ih == 0 ? fq[1] : -fq[1];
        y[2] = ih == 0 ? fw : -fw;
    }
    return n & 7;
}
}

extern "C" {
// 0x8003E0A8 (216 bytes): fn_8003E0A8
extern float lbl_80320190 __attribute__((section(".sdata")));
extern float lbl_80320194 __attribute__((section(".sdata")));
float fn_8003E0A8(float x) {
    int bits;
    {
        FloatWord u;
        u.value = x;
        bits = u.signedWord;
    }
    int exponent = ((bits >> 23) & 0xff) - 127;
    if (exponent < 23) {
        if (exponent < 0) {
            if (x + lbl_80320190 > lbl_80320194) {
                if (bits >= 0) bits = 0;
                else {
                    // Preserve negative zero and round other negative fractions to -1.
                    int zero = (bits & 0x7fffffff) == 0;
                    int keep = -zero;
                    bits = (bits & keep) | (0xbf800000u & ~keep);
                }
            }
        } else {
            unsigned mask = 0x007fffff >> exponent;
            if (!(bits & mask)) return x;
            if (x + lbl_80320190 > lbl_80320194) {
                if (bits < 0) bits += 0x00800000 >> exponent;
                bits &= ~mask;
            }
        }
    } else {
        if (exponent == 128) return x + x;
        return x;
    }
    FloatWord result;
    result.signedWord = bits;
    return result.value;
}
}

extern "C" {
// 0x8003E180 (284 bytes): fn_8003E180
/* newlib 1.8.2 libm/common/sf_scalbn.c */
/* sf_scalbn.c -- float version of s_scalbn.c.
 * Conversion to float by Ian Lance Taylor, Cygnus Support, ian@cygnus.com.
 */

/*
 * ====================================================
 * Copyright (C) 1993 by Sun Microsystems, Inc. All rights reserved.
 *
 * Developed at SunPro, a Sun Microsystems, Inc. business.
 * Permission to use, copy, modify, and distribute this
 * software is freely granted, provided that this notice
 * is preserved.
 * ====================================================
 */

extern float lbl_80320198 __attribute__((section(".sdata")));
extern float lbl_8032019C __attribute__((section(".sdata")));
extern float lbl_803201A0 __attribute__((section(".sdata")));
extern float lbl_803201A4 __attribute__((section(".sdata")));
float fn_8003E29C(float, float);
float fn_8003E180(float x, int n) {
    int exponent;
    unsigned bits;
    GET_FLOAT_WORD(bits, x);
    exponent = (bits & 0x7f800000) >> 23;
    if (exponent == 0) {
        if ((bits & 0x7fffffff) == 0) return x;
        // Normalize a subnormal input by multiplying by 2^25.
        x *= lbl_80320198;
        GET_FLOAT_WORD(bits, x);
        exponent = int((bits & 0x7f800000) >> 23) - 25;
        if (n < -50000) return lbl_8032019C * x;
    }
    if (exponent == 0xff) return x + x;

    exponent = int(unsigned(exponent) + unsigned(n));
    if (exponent > 0xfe)
        return fn_8003E29C(lbl_803201A0, x) * lbl_803201A0;
    if (exponent > 0) {
        SET_FLOAT_WORD(x, (bits & 0x807fffff) | (exponent << 23));
        return x;
    }
    if (exponent <= -25) {
        // A very large positive n can wrap the exponent sum.
        if (n > 50000)
            return fn_8003E29C(lbl_803201A0, x) * lbl_803201A0;
        return fn_8003E29C(lbl_8032019C, x) * lbl_8032019C;
    }

    exponent += 25;
    SET_FLOAT_WORD(x, (bits & 0x807fffff) | (exponent << 23));
    return x * lbl_803201A4;
}
}

extern "C" {
// 0x8003E29C (52 bytes): fn_8003E29C
/* newlib 1.8.2 libm/common/sf_copysign.c */
/* sf_copysign.c -- float version of s_copysign.c.
 * Conversion to float by Ian Lance Taylor, Cygnus Support, ian@cygnus.com.
 */

/*
 * ====================================================
 * Copyright (C) 1993 by Sun Microsystems, Inc. All rights reserved.
 *
 * Developed at SunPro, a Sun Microsystems, Inc. business.
 * Permission to use, copy, modify, and distribute this
 * software is freely granted, provided that this notice
 * is preserved.
 * ====================================================
 */

/*
 * copysignf(float x, float y)
 * copysignf(x,y) returns a value with the magnitude of x and
 * with the sign bit of y.
 */

float fn_8003E29C(float x, float y) {
    unsigned int ix, iy;
    GET_FLOAT_WORD(ix, x);
    GET_FLOAT_WORD(iy, y);
    SET_FLOAT_WORD(x, (ix & 0x7fffffff) | (iy & 0x80000000));
    return x;
}
#undef GET_FLOAT_WORD
#undef SET_FLOAT_WORD
}

extern "C" {
// 0x8003E2D0 (144 bytes): fn_8003E2D0
void fn_8003E2D0() { unsigned long nptrs = (unsigned long)lbl_80256F40[0]; unsigned i; if (nptrs == (unsigned long)-1) for (nptrs = 0; lbl_80256F40[nptrs + 1] != 0; nptrs++); for (i = nptrs; i >= 1; i--) lbl_80256F40[i](); }
}

extern "C" {
// 0x8003E360 (52 bytes): fn_8003E360
void fn_8003E360() {
    if (!lbl_8032061C) { lbl_8032061C = 1; fn_8003E2D0(); }
}
}

extern "C" {
// 0x8003E394 (64 bytes): fn_8003E394
unsigned long long fn_8003E394(unsigned long long x, int count) { RecoveryWordPair v, r; v.value=x; if (!count) return x; int inverse=32-count; if (inverse<=0) { r.words.low=0; r.words.high=v.words.low << -inverse; } else { unsigned int b = v.words.low >> inverse; r.words.low = v.words.low << count; unsigned int a = v.words.high << count; r.words.high = a | b; } return r.value; }
}

extern "C" {
// 0x8003E3D4 (64 bytes): fn_8003E3D4
long long fn_8003E3D4(long long x, int count) { RecoveryWordPair v, r; v.value=x; if (!count) return x; int inverse=32-count; if (inverse<=0) { r.words.high=(int)v.words.high >> 31; r.words.low=(int)v.words.high >> -inverse; } else { unsigned int b = v.words.high << inverse; r.words.high = (int)v.words.high >> count; unsigned int a = v.words.low >> count; r.words.low = a | b; } return r.value; }
}

extern "C" {
extern const unsigned char lbl_80321014[] __attribute__((section(".sdata2")));
extern const unsigned char lbl_80321114[] __attribute__((section(".sdata2")));
extern const unsigned char lbl_80321214[] __attribute__((section(".sdata2")));
extern const unsigned char lbl_80321314[] __attribute__((section(".sdata2")));
}

namespace {
typedef unsigned long long WideUnsigned;

inline unsigned normalizationShift(unsigned word, const unsigned char* lengths) {
    unsigned offset;
    if (word <= 0xffff)
        offset = word > 255 ? 8 : 0;
    else {
        int large = word > 0xffffff;
        offset = (24 & -large) | 16;
    }
    return 32 - (lengths[word >> offset] + offset);
}

// Estimate one base-65536 quotient digit. The normalized divisor has its
// top bit set, so at most two corrections are needed for its lower half.
#define DIVIDE_DIGIT(partial, digit, divisor, result) do { \
    unsigned estimate = partial / top; \
    unsigned product = estimate * bottom; \
    unsigned next = ((partial % top) << 16) | (digit); \
    if (next < product) { \
        --estimate; \
        next += divisor; \
        if (next >= divisor && next < product) { \
            --estimate; \
            next += divisor; \
        } \
    } \
    partial = next - product; \
    result = estimate; \
} while (0)

#define DIVIDE_WORD(hi, lo, divisor, quotient, remainder) do { \
    unsigned top = divisor >> 16, bottom = divisor & 0xffff; \
    unsigned partial = hi; \
    unsigned qh, ql; \
    DIVIDE_DIGIT(partial, (lo) >> 16, divisor, qh); \
    DIVIDE_DIGIT(partial, (lo) & 0xffff, divisor, ql); \
    remainder = partial; \
    quotient = (qh << 16) | ql; \
} while (0)

#define MULTIPLY_WORDS(a, b, high, low) do { \
    unsigned a0 = a & 0xffff, a1 = a >> 16; \
    unsigned b0 = b & 0xffff, b1 = b >> 16; \
    unsigned bottom = a0 * b0; \
    unsigned middle = a0 * b1 + (bottom >> 16); \
    unsigned cross = a1 * b0; \
    unsigned top = a1 * b1; \
    middle += cross; \
    int noCarry = middle >= cross; \
    unsigned mask = -noCarry; \
    top = (top & mask) | ((top + 0x10000) & ~mask); \
    high = top + (middle >> 16); \
    low = (middle << 16) + (bottom & 0xffff); \
} while (0)

#define SUBTRACT_WORDS(high, low, dh, dl) do { \
    unsigned difference = low - dl; \
    high = high - dh - (difference > low); \
    low = difference; \
} while (0)

inline WideUnsigned joinWords(unsigned high, unsigned low) {
    RecoveryWordPair result;
    result.words.high = high;
    result.words.low = low;
    return result.value;
}

inline WideUnsigned negateMagnitude(WideUnsigned value) {
    RecoveryWordPair input;
    input.value = value;
    unsigned low = -input.words.low;
    unsigned high = -input.words.high;
    unsigned borrow = (low | input.words.low) >> 31;
    return joinWords(high - borrow, low);
}

template<const unsigned char* lengths>
inline WideUnsigned divideMagnitude(WideUnsigned dividend, WideUnsigned divisor,
                                    WideUnsigned* remainder) {
    RecoveryWordPair numerator, denominator;
    numerator.value = dividend;
    denominator.value = divisor;
    unsigned high = numerator.words.high, low = numerator.words.low;
    unsigned dh = denominator.words.high, dl = denominator.words.low;
    unsigned upper, lower;

    if (dh == 0) {
        // A single-word divisor can produce two words of quotient.
        unsigned shift;
        if (dl > high) {
            shift = normalizationShift(dl, lengths);
            if (shift) {
                high = (high << shift) | (low >> (32 - shift));
                dl <<= shift;
                low <<= shift;
            }
            DIVIDE_WORD(high, low, dl, lower, high);
            upper = 0;
        } else {
            if (dl == 0)
                dl = 1u / dl;
            shift = normalizationShift(dl, lengths);
            if (shift == 0) {
                high -= dl;
                upper = 1;
            } else {
                unsigned inverse = 32 - shift;
                unsigned extra = high >> inverse;
                high = (high << shift) | (low >> inverse);
                dl <<= shift;
                low <<= shift;
                DIVIDE_WORD(extra, high, dl, upper, high);
            }
            DIVIDE_WORD(high, low, dl, lower, high);
        }
        if (remainder)
            *remainder = joinWords(0, high >> shift);
    } else if (dh > high) {
        upper = lower = 0;
        if (remainder)
            *remainder = dividend;
    } else {
        upper = 0;
        unsigned shift = normalizationShift(dh, lengths);
        if (shift == 0) {
            lower = 0;
            // The quotient is at most one.
            if ((high > dh) | (low >= dl)) {
                lower = 1;
                SUBTRACT_WORDS(high, low, dh, dl);
            }
            if (remainder)
                *remainder = joinWords(high, low);
        } else {
            unsigned inverse = 32 - shift;
            unsigned extra = high >> inverse;
            dh = (dh << shift) | (dl >> inverse);
            dl <<= shift;
            high = (high << shift) | (low >> inverse);
            low <<= shift;
            DIVIDE_WORD(extra, high, dh, lower, high);

            // Correct the quotient if the low divisor word causes a borrow.
            unsigned ph, pl;
            MULTIPLY_WORDS(lower, dl, ph, pl);
            if (ph > high || ((ph == high) & (pl > low))) {
                --lower;
                SUBTRACT_WORDS(ph, pl, dh, dl);
            }
            if (remainder) {
                SUBTRACT_WORDS(high, low, ph, pl);
                *remainder = joinWords(high >> shift, (high << inverse) | (low >> shift));
            }
        }
    }
    return joinWords(upper, lower);
}
#undef DIVIDE_DIGIT
#undef DIVIDE_WORD
#undef MULTIPLY_WORDS
#undef SUBTRACT_WORDS
}

extern "C" {
// 0x8003E414 (1424 bytes): fn_8003E414
long long fn_8003E414(long long a, long long b) {
    WideUnsigned x = a, y = b;
    int negative = 0;
    if (a < 0) {
        x = negateMagnitude(x);
        negative = -1;
    }
    if (b < 0) {
        y = negateMagnitude(y);
        negative = ~negative;
    }
    WideUnsigned quotient = divideMagnitude<lbl_80321014>(x, y, 0);
    return negative ? negateMagnitude(quotient) : quotient;
}
}

extern "C" {
// 0x8003E9A4 (92 bytes): __floatdidf
extern const double lbl_80259008, lbl_80259010, lbl_80259018;
double __floatdidf(long long value) {
    RecoveryWordPair input;
    input.value = value;
    ieee_double_shape_type packed;
    packed.parts.msw = 0x43300000;
    packed.parts.lsw = input.words.high ^ 0x80000000u;
    double high = packed.value - lbl_80259008;
    ieee_double_shape_type lower;
    lower.parts.msw = 0x43300000;
    lower.parts.lsw = input.words.low;
    double low = lower.value - lbl_80259018;
    return (high * lbl_80259010) * lbl_80259010 + low;
}
}

extern "C" {
// 0x8003EA00 (64 bytes): fn_8003EA00
unsigned long long fn_8003EA00(unsigned long long x, int count) { RecoveryWordPair v, r; v.value=x; if (!count) return x; int inverse=32-count; if (inverse<=0) { r.words.high=0; r.words.low=v.words.high >> -inverse; } else { unsigned int b = v.words.high << inverse; r.words.high = v.words.high >> count; unsigned int a = v.words.low >> count; r.words.low = a | b; } return r.value; }
}

extern "C" {
// 0x8003EA40 (1348 bytes): fn_8003EA40
long long fn_8003EA40(long long a, long long b) {
    WideUnsigned x = a, y = b, remainder;
    if (a < 0)
        x = negateMagnitude(x);
    if (b < 0)
        y = negateMagnitude(y);
    divideMagnitude<lbl_80321114>(x, y, &remainder);
    return a < 0 ? negateMagnitude(remainder) : remainder;
}
}

extern "C" {
// 0x8003EF84 (1304 bytes): fn_8003EF84
WideUnsigned fn_8003EF84(WideUnsigned a, WideUnsigned b) {
    return divideMagnitude<lbl_80321214>(a, b, 0);
}
}

extern "C" {
// 0x8003F49C (1224 bytes): fn_8003F49C
WideUnsigned fn_8003F49C(WideUnsigned a, WideUnsigned b) {
    WideUnsigned remainder;
    divideMagnitude<lbl_80321314>(a, b, &remainder);
    return remainder;
}
}
