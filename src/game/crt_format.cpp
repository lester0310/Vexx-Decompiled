// Vexx (GJXP51) - C runtime: number formatting, memory and string functions
// Range: 0x8003A638 - 0x8003C6E0 (8360 bytes, 21 functions)
// SN's own formatting code and newlib's string functions, built with the stock compiler.
// platform_game_main_loop_suite.cpp (libm and libgcc) follows.
#include "game/platform_game_varargs.hpp"
extern "C" int x_vsprintf_pointer(char*, const char*, void*);
extern "C" { extern const char _ctype_[]; }  // crt_ctype.c
struct RecoveryFormatBuffer { char* cursor; int unused1; int limit1; unsigned short flags; short descriptor; char* begin; int limit2; char unused3[68]; char** state; };
extern "C" { extern char** _impure_ptr __attribute__((section(".sdata"))); }
extern "C" { char lbl_802A46E4[] = "0123456789abcdefghijklmnopqrstuvwxyz"; }
extern "C" { int x_vsprintf__FPcPCcPc(char*, void*, const char*, void*); }
extern "C" { extern const char lconv[]; }  // crt_locale.c
extern "C" {
// 0x8003A638 (28 bytes): tolower
// Name from the official library, identified by use; not in the PS2 symbols.
int tolower(int c) { const unsigned char* p=(const unsigned char*)_ctype_+1+c; return (*p & 1) ? c+32 : c; }
}

extern "C" {
// 0x8003A654 (216 bytes): x_sprintf__FPcPCce
int x_sprintf__FPcPCce(char* dest, const char* format, ...) { PlatformVaList args; RecoveryFormatBuffer stream; stream.flags=520; stream.cursor=dest; stream.limit1=0x7fffffff; stream.limit2=0x7fffffff; stream.begin=dest; stream.state=_impure_ptr; platform_va_start(args,format); int result=x_vsprintf_pointer((char*)&stream,format,args); platform_va_end(args); *stream.cursor=0; return result; }
}

extern "C" {
// 0x8003A72C (92 bytes): strround
// Name from the official library, identified by use; not in the PS2 symbols.
int strround(char* str, int n) { if (n > 0) { --n; if (str[n] > '4') { do { str[n] = '0'; --n; } while (n > 0 && str[n] == '9'); if (str[n] == '9') return 0; str[n]++; } } return 1; }
}

extern "C" {
// 0x8003A788 (76 bytes): strrev
// Name from the official library, identified by use; not in the PS2 symbols.
void strrev(char* str) {
    int i = 0; while (str[i]) ++i; int j = 0; --i; while (j < i) { char c = str[j]; str[j] = str[i]; str[i] = c; ++j; --i; }
}
}

extern "C" {
// 0x8003A7D4 (124 bytes): itoa
// Name from the official library, identified by use; not in the PS2 symbols.
void itoa(unsigned int number, char* out, int base) { unsigned int negative = number >> 31; if (negative && base == 10) number = -number; int i = 0; do { out[i++] = lbl_802A46E4[number % (unsigned int)base]; number /= (unsigned int)base; } while (number); if (negative) out[i++] = '-'; out[i] = 0; strrev(out); }
}

extern "C" {
// 0x8003A850 (1152 bytes): fftoa
static char* lbl_80320618 __attribute__((section(".sbss"))) = 0;  // the text that fftoa writes
double floor(double);
double fmod(double, double);

// Name from the official library, identified by use; not in the PS2 symbols.
char* fftoa(char* out, double value, int precision, int format, int trim) {
    int remaining = precision;
    int count = 0;
    int digit;
    if (value < 0.0) {
        *out = '-';
        value = -value;
        lbl_80320618 = out + 1;
    } else {
        lbl_80320618 = out;
    }

    // Extract the whole part from least to most significant digit.
    if (value >= 1.0) {
        double whole = floor(value);
        value -= whole;
        do {
            digit = int(fmod(whole, 10.0));
            lbl_80320618[count++] = '0' + digit;
            whole -= digit;
            whole /= 10.0;
        } while (whole >= 1.0);
        for (int i = 0, j = count - 1; i < j; ++i, --j) {
            char tmp = lbl_80320618[i];
            lbl_80320618[i] = lbl_80320618[j];
            lbl_80320618[j] = tmp;
        }
    }

    int exponent = count;
    if (count == 0) {
        if (format != 'f') {
            if (value != 0.0) {
                while ((value *= 10.0) < 1.0 && exponent > -1021)
                    --exponent;
                --exponent;
            }
            if (value >= 1.0) {
                value /= 10.0;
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
    double tolerance = 5.5511151231257827e-17;
    for (;;) {
        value *= 10.0;
        digit = int(value);
        tolerance *= 10.0;
        value -= digit;
        if (count < last && value >= tolerance && value <= 1.0 - tolerance)
            lbl_80320618[count++] = '0' + digit;
        else
            break;
    }
    if (value >= 0.5)
        ++digit;
    lbl_80320618[count++] = '0' + digit;
    while (count <= last)
        lbl_80320618[count++] = '0';
    if (!strround(lbl_80320618, last + 1)) {
        lbl_80320618[0] = '1';
        ++last;
        ++exponent;
    }
    if (precision != 0) {
        int point;
        if (format == 'f') {
            if (exponent > 0)
                point = exponent;
            else
                point = 1;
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
        itoa(exponent, lbl_80320618 + last, 10);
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
extern int __mb_cur_max __attribute__((section(".sdata")));  // __mb_cur_max
char lbl_80303858[128];
void* memchr(const void*, int, unsigned);
// memcpy under another name: retail always calls it, but the compiler expands copies of a few bytes when it knows the name.
void* CopyBytes(void*, const void*, unsigned) __asm__("memcpy");
unsigned strlen(const char*);
char* localeconv();
int _mbtowc_r(void*, int*, const unsigned char*, unsigned, int*);
double log10(double);
int fn_800032FC(int, const char*, int);
}

// SN's va_arg, written out for the shared PlatformVaState.
#define GPR(ap) ((signed char&)(ap)->gpr)
#define FPR(ap) ((signed char&)(ap)->fpr)
#define VA_INT(ap, T) (*({ T* p; \
    if (GPR(ap) + 1u <= 8) { p = (T*)((ap)->saved + GPR(ap) * 4 + 4 - sizeof(T)); GPR(ap) += 1; } \
    else if (GPR(ap) < 8) { GPR(ap) = 8; p = (T*)(ap)->overflow; (ap)->overflow += 4; } \
    else { p = (T*)(ap)->overflow; (ap)->overflow += 4; } p; }))
#define VA_LL(ap, T) (*({ T* p; \
    if (GPR(ap) + 2u <= 8) { if (GPR(ap) & 1) GPR(ap)++; p = (T*)((ap)->saved + GPR(ap) * 4); GPR(ap) += 2; } \
    else if (GPR(ap) < 8) { GPR(ap) = 8; p = (T*)(ap)->overflow; (ap)->overflow += 8; } \
    else { p = (T*)(ap)->overflow; (ap)->overflow += 8; } p; }))
#define VA_DBL(ap) (*({ double* p; \
    if (FPR(ap) < 8) { p = (double*)((ap)->saved + 32 + FPR(ap) * 8); FPR(ap)++; } \
    else { p = (double*)(ap)->overflow; (ap)->overflow += 8; } p; }))
#define PRINT(ptr, len) { \
    if (fp->flags & 0x200) { CopyBytes(fp->cursor, (ptr), (len)); fp->cursor += (len); } \
    else { if (!fp->flags && !fp->descriptor) fp->descriptor = 1; fn_800032FC(fp->descriptor, (ptr), (len)); } }
#define PAD(howmany, with) { if ((n = (howmany)) > 0) { while (n > 16) { PRINT(with, 16); n -= 16; } PRINT(with, n); } }
#define SARG() (flags & 32 ? VA_LL(ap, long long) : flags & 16 ? VA_INT(ap, long) : flags & 64 ? (long)(short)VA_INT(ap, int) : (long)VA_INT(ap, int))
#define UARG() (flags & 32 ? VA_LL(ap, unsigned long long) : flags & 16 ? VA_INT(ap, unsigned long) : flags & 64 ? (unsigned long)(unsigned short)VA_INT(ap, int) : (unsigned long)VA_INT(ap, unsigned))
#define is_digit(c) ((unsigned)((c) - '0') <= 9)

// 0x8003AD08 (4976 bytes): x_vsprintf__FPcPCcPc
// The structure is BSD vfprintf: one switch for flags and conversions, with "reswitch" for digits.
extern "C" int x_vsprintf__FPcPCcPc(char* data, void* stream, const char* fmt0, void* arguments) {
    RecoveryFormatBuffer* fp = (RecoveryFormatBuffer*)stream;
    PlatformVaState* ap = (PlatformVaState*)arguments;
    const char* fmt;
    int ch;
    int n;
    const char* cp;
    int flags;
    int ret, width, prec;
    char sign;
    int wc;
    int state;
    unsigned long long uquad;
    enum { OCT, DEC, HEX };
    unsigned base;
    int dprec, realsz, size;
    const char* xdigs;
    char expstr[7];
    char buf[348];
    char ox[3];
    static const char blanks[16] = { ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ' };
    static const char zeroes[16] = { '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0' };

    localeconv();
    state = 0;
    fmt = fmt0;
    ret = 0;
    for (;;) {
        cp = fmt;
        while ((n = _mbtowc_r(_impure_ptr, &wc, (const unsigned char*)fmt, __mb_cur_max, &state)) > 0) {
            fmt += n;
            if (wc == '%') { fmt--; break; }
        }
        int m;
        if ((m = fmt - cp) != 0) { PRINT(cp, m); ret += m; }
        if (n <= 0) goto done;
        fmt++;
        flags = 0; dprec = 0; width = 0; prec = -1; sign = 0;
rflag:  ch = (signed char)*fmt++;
reswitch:
        switch (ch) {
        case ' ': if (!sign) sign = ' '; goto rflag;
        case '#': flags |= 1; goto rflag;
        case '*': if ((width = VA_INT(ap, int)) >= 0) goto rflag; width = -width;
        case '-': flags |= 4; goto rflag;
        case '+': sign = '+'; goto rflag;
        case '.':
            if ((ch = (signed char)*fmt++) == '*') { n = VA_INT(ap, int); prec = n < 0 ? -1 : n; goto rflag; }
            n = 0;
            while (is_digit(ch)) { n = 10 * n + (ch - '0'); ch = (signed char)*fmt++; }
            prec = n < 0 ? -1 : n;
            goto reswitch;
        case '0': flags |= 128; goto rflag;
        case '1': case '2': case '3': case '4': case '5': case '6': case '7': case '8': case '9':
            n = 0;
            do { n = 10 * n + (ch - '0'); ch = (signed char)*fmt++; } while (is_digit(ch));
            width = n;
            goto reswitch;
        case 'L': flags |= 8; goto rflag;
        case 'h': flags |= 64; goto rflag;
        case 'l': if (*fmt == 'l') { fmt++; flags |= 32; } else flags |= 16; goto rflag;
        case 'q': flags |= 32; goto rflag;
        case 'c': *(char*)(cp = buf) = VA_INT(ap, int); size = 1; sign = 0; break;
        case 'D': flags |= 16;
        case 'd': case 'i':
            uquad = SARG();
            if ((long long)uquad < 0) { uquad = -uquad; sign = '-'; }
            base = DEC;
            goto number;
        case 'e': case 'E': case 'f': case 'g': case 'G': {
            int trim = 0;
            if (prec == -1) prec = 6;
            double value = VA_DBL(ap);
            if (ch == 'g' || ch == 'G') {
                double mag = value == 0.0 ? 1.0 : log10(value < 0.0 ? -value : value);
                if (mag < -4.0 || mag >= prec) ch = ch == 'g' ? 'e' : 'E'; else ch = 'f';
                trim = 1;
            }
            if (flags & 1) { if (prec == 0) prec = 1; trim = 0; }
            cp = fftoa(lbl_80303858, value, prec, (signed char)ch, trim);
            size = strlen(cp);
            break;
        }
        case 'n':
            if (flags & 32) *VA_INT(ap, long long*) = ret;
            else if (flags & 16) *VA_INT(ap, long*) = ret;
            else if (flags & 64) *VA_INT(ap, short*) = ret;
            else *VA_INT(ap, int*) = ret;
            continue;
        case 'O': flags |= 16;
        case 'o': uquad = UARG(); base = OCT; goto nosign;
        case 'p': uquad = (unsigned long)VA_INT(ap, void*); base = HEX; xdigs = "0123456789abcdef"; flags |= 2; ch = 'x'; goto nosign;
        case 's':
            if ((cp = VA_INT(ap, char*)) == 0) cp = "(null)";
            if (prec >= 0) {
                char* p = (char*)memchr(cp, 0, prec);
                if (p != 0) { size = p - cp; if (size > prec) size = prec; } else size = prec;
            } else size = strlen(cp);
            sign = 0;
            break;
        case 'U': flags |= 16;
        case 'u': uquad = UARG(); base = DEC; goto nosign;
        case 'X': xdigs = "0123456789ABCDEF"; goto hex;
        case 'x': xdigs = "0123456789abcdef";
hex:        uquad = UARG(); base = HEX;
            if (flags & 1 && uquad != 0) flags |= 2;
nosign:     sign = 0;
number:     if ((dprec = prec) >= 0) flags &= ~128;
            cp = buf + 348;
            if (uquad != 0 || prec != 0) {
                switch (base) {
                case OCT:
                    do { *(char*)--cp = (uquad & 7) + '0'; uquad >>= 3; } while (uquad);
                    if (flags & 1 && *cp != '0') *(char*)--cp = '0';
                    break;
                case DEC:
                    while (uquad >= 10) { *(char*)--cp = uquad % 10 + '0'; uquad = uquad / 10; }
                    *(char*)--cp = uquad + '0';
                    break;
                case HEX:
                    do { *(char*)--cp = xdigs[uquad & 15]; uquad >>= 4; } while (uquad);
                    break;
                default: cp = "bug in vfprintf: bad base"; size = strlen(cp); goto skipsize;
                }
            }
            size = buf + 348 - cp;
skipsize:   break;
        default:
            if (ch == 0) goto done;
            *(char*)(cp = buf) = ch; size = 1; sign = 0;
            break;
        }
        realsz = dprec > size ? dprec : size;
        if (sign) realsz++; else if (flags & 2) realsz += 2;
        if ((flags & (4 | 128)) == 0) PAD(width - realsz, blanks);
        if (sign) { PRINT(&sign, 1); }
        else if (flags & 2) { ox[0] = '0'; ox[1] = ch; PRINT(ox, 2); }
        if ((flags & (4 | 128)) == 128) PAD(width - realsz, zeroes);
        PAD(dprec - size, zeroes);
        PRINT(cp, size);
        if (flags & 4) PAD(width - realsz, blanks);
        ret += width > realsz ? width : realsz;
    }
done:
    return ret;
}

extern "C" {
// 0x8003C078 (52 bytes): vprintf
// Name from the official library, identified by use; not in the PS2 symbols.
int vprintf(const char* format, void* args) {
    return x_vsprintf_pointer(_impure_ptr[2], format, args);
}
}

extern "C" {
// 0x8003C0AC (92 bytes): vsprintf
// Name from the official library, identified by use; not in the PS2 symbols.
int vsprintf(char* dest, const char* format, void* args) { RecoveryFormatBuffer stream; stream.limit1 = 0x7fffffff; stream.flags = 520; stream.limit2 = 0x7fffffff; stream.cursor = dest; stream.begin = dest; stream.state = _impure_ptr; int result = x_vsprintf_pointer((char*)&stream, format, args); *stream.cursor = 0; return result; }
}

extern "C" {
// 0x8003C108 (192 bytes): memchr
// Name from the official library, identified by use; not in the PS2 symbols.
void *memchr(const void *src_void, int c, unsigned int length) {
    const unsigned char *src = (const unsigned char*)src_void; unsigned long *asrc; unsigned long buffer, mask; unsigned char d; int i,j; d=c; if (length >= sizeof(long) && !((long)src & (sizeof(long)-1))) { asrc=(unsigned long*)src; mask=0; for(i=0;i<sizeof(long);i++) mask=(mask<<8)+d; while(length>=sizeof(long)) { buffer=*asrc; buffer^=mask; if (((buffer-0x01010101) & ~buffer & 0x80808080)) { src=(unsigned char*)asrc; for(j=0;j<sizeof(long);j++) { if(*src==d) return (void*)src; src++; } } length-=sizeof(long); asrc++; } src=(unsigned char*)asrc; } while(length--) { if(*src==d) return (void*)src; src++; } return 0;
}
}

extern "C" {
// 0x8003C1C8 (144 bytes): memcmp
// Name from the official library, identified by use; not in the PS2 symbols.
int memcmp(const void *m1, const void *m2, unsigned int n) {
    unsigned char *s1 = (unsigned char *)m1; unsigned char *s2 = (unsigned char *)m2; unsigned long *a1; unsigned long *a2;
 if (n >= sizeof(long) && !(((long)s1 & (sizeof(long)-1)) | ((long)s2 & (sizeof(long)-1)))) { a1 = (unsigned long*)s1; a2 = (unsigned long*)s2; while (n >= sizeof(long)) { if (*a1 != *a2) break; a1++; a2++; n -= sizeof(long); } s1 = (unsigned char*)a1; s2 = (unsigned char*)a2; }
 while (n--) { if (*s1 != *s2) return *s1 - *s2; s1++; s2++; } return 0;
}
}

extern "C" {
// 0x8003C258 (164 bytes): memcpy
// Name from the official library, identified by use; not in the PS2 symbols.
void* memcpy(void* dst0, const void* src0, unsigned int len0) { char* dst = (char*)dst0; const char* src = (const char*)src0; long* aligned_dst; const long* aligned_src; if (len0 >= 16 && !(((long)src & 3) | ((long)dst & 3))) { aligned_dst = (long*)dst; aligned_src = (const long*)src; while (len0 >= 16) { *aligned_dst++ = *aligned_src++; *aligned_dst++ = *aligned_src++; *aligned_dst++ = *aligned_src++; *aligned_dst++ = *aligned_src++; len0 -= 16; } while (len0 >= 4) { *aligned_dst++ = *aligned_src++; len0 -= 4; } dst = (char*)aligned_dst; src = (const char*)aligned_src; } while (len0--) *dst++ = *src++; return dst0; }
}

extern "C" {
// 0x8003C2FC (236 bytes): memmove
// Name from the official library, identified by use; not in the PS2 symbols.
void* memmove(void* dst_void, const void* src_void, unsigned int length) { char* dst = (char*)dst_void; const char* src = (const char*)src_void; long* aligned_dst; const long* aligned_src; unsigned int len = length; if (src < dst && dst < src + len) { src += len; dst += len; while (len--) *--dst = *--src; } else { if (len >= 16 && !(((long)src & 3) | ((long)dst & 3))) { aligned_dst = (long*)dst; aligned_src = (const long*)src; while (len >= 16) { *aligned_dst++ = *aligned_src++; *aligned_dst++ = *aligned_src++; *aligned_dst++ = *aligned_src++; *aligned_dst++ = *aligned_src++; len -= 16; } while (len >= 4) { *aligned_dst++ = *aligned_src++; len -= 4; } dst = (char*)aligned_dst; src = (const char*)aligned_src; } while (len--) *dst++ = *src++; } return dst_void; }
}

extern "C" {
// 0x8003C3E8 (148 bytes): memset
// Adapted from newlib libc/string/memset.c.
// Name from the official library, identified by use; not in the PS2 symbols.
void* memset(void *m, int c, unsigned int n)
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
// 0x8003C47C (108 bytes): strlen
// Name from the official library, identified by use; not in the PS2 symbols.
unsigned int strlen(const char* s) { const char* start = s; if (((unsigned int)s & 3) == 0) { unsigned int x = *(const unsigned int*)s; x = (x - 0x01010101) & ~x; while (!(x & 0x80808080)) { s += 4; x = *(const unsigned int*)s; x = (x - 0x01010101) & ~x; } } while (*s) ++s; return s - start; }
}

extern "C" {
// 0x8003C4E8 (204 bytes): strncpy
// Name from the official library, identified by use; not in the PS2 symbols.
char* strncpy(char* dst0, const char* src0, unsigned int count) { char* dst = dst0; const char* src = src0; long* aligned_dst; const long* aligned_src; if (!(((long)src & 3) | ((long)dst & 3)) && count >= sizeof(long)) { aligned_dst = (long*)dst; aligned_src = (const long*)src; while (count >= sizeof(long) && !(((*aligned_src - 0x01010101) & ~*aligned_src & 0x80808080))) { count -= sizeof(long); *aligned_dst++ = *aligned_src++; } dst = (char*)aligned_dst; src = (char*)aligned_src; } while (count > 0) { --count; if ((*dst++ = *src++) == '\0') break; } while (count-- > 0) *dst++ = '\0'; return dst0; }
}

extern "C" {
// 0x8003C5B4 (12 bytes): _localeconv_r
// Name from the official library, identified by use; not in the PS2 symbols.
char* _localeconv_r(void*) {
    return (char*)lconv;
}
}

extern "C" {
// 0x8003C5C0 (36 bytes): localeconv
// Name from the official library, identified by use; not in the PS2 symbols.
char* localeconv() {
    return _localeconv_r(_impure_ptr);
}
}

extern "C" {
// 0x8003C5E4 (84 bytes): _mbtowc_r
// Name from the official library, identified by use; not in the PS2 symbols.
int _mbtowc_r(void*, int* out, const unsigned char* str, unsigned int n, int*) { int temp; if (!out) out = &temp; if (str) { if (!n) return -1; *out = *str; int r = 0; if (*str) r = 1; return r; } return 0; }
}

extern "C" {
// 0x8003C638 (168 bytes): strcmp
// Name from the official library, identified by use; not in the PS2 symbols.
int strcmp(const char *s1, const char *s2) {
    unsigned long *a1; unsigned long *a2; if (!(((long)s1 & (sizeof(long)-1)) | ((long)s2 & (sizeof(long)-1)))) { a1=(unsigned long*)s1; a2=(unsigned long*)s2; while (*a1 == *a2) { if (((*a1 - 0x01010101) & ~*a1 & 0x80808080)) return 0; a1++; a2++; } s1=(char*)a1; s2=(char*)a2; } while (*s1 != '\0' && *s1 == *s2) { s1++; s2++; } return (*(unsigned char*)s1)-(*(unsigned char*)s2);
}
}
