/* Shared declarations of the libm units: SN Systems' prebuilt maths library, which is newlib's fdlibm.
   See analysis-notes/sessions/2026-12-22-older-library-compiler.md. */
#ifndef GAME_LIBM_H
#define GAME_LIBM_H

/* The library names, given as the symbols the project uses. */
#define __ieee754_fmod        fn_8003C6E0
#define __ieee754_log10       fn_8003CA6C
#define floor                 fn_8003CB98
#define cosf                  fn_8003CD04
#define tanf                  fn_8003CDE0
#define __ieee754_log         fn_8003CE60
#define __kernel_cosf         fn_8003D0F0
#define __kernel_sinf         fn_8003D1D8
#define __kernel_tanf         fn_8003D284
#define __ieee754_rem_pio2f   fn_8003D4A8
#define fabsf                 fn_8003D7F8
#define __kernel_rem_pio2f    fn_8003D81C
#define floorf                fn_8003E0A8
#define scalbnf               fn_8003E180
#define copysignf             fn_8003E29C
#define __ieee754_powf        fn_80153704
#define __ieee754_sqrtf       fn_80153E34

typedef int __int32_t;
typedef unsigned int __uint32_t;

/* The words of a double. PowerPC keeps the high word first. */
typedef union {
    double value;
    struct {
        __uint32_t msw;
        __uint32_t lsw;
    } parts;
} ieee_double_shape_type;

typedef union {
    float value;
    __uint32_t word;
} ieee_float_shape_type;

#define EXTRACT_WORDS(high, low, d) \
    do { \
        ieee_double_shape_type ew_u; \
        ew_u.value = (d); \
        (high) = ew_u.parts.msw; \
        (low) = ew_u.parts.lsw; \
    } while (0)

#define INSERT_WORDS(d, high, low) \
    do { \
        ieee_double_shape_type iw_u; \
        iw_u.parts.msw = (high); \
        iw_u.parts.lsw = (low); \
        (d) = iw_u.value; \
    } while (0)

#define GET_HIGH_WORD(high, d) \
    do { \
        ieee_double_shape_type gh_u; \
        gh_u.value = (d); \
        (high) = gh_u.parts.msw; \
    } while (0)

#define SET_HIGH_WORD(d, high) \
    do { \
        ieee_double_shape_type sh_u; \
        sh_u.value = (d); \
        sh_u.parts.msw = (high); \
        (d) = sh_u.value; \
    } while (0)

#define GET_FLOAT_WORD(w, d) \
    do { \
        ieee_float_shape_type gf_u; \
        gf_u.value = (d); \
        (w) = gf_u.word; \
    } while (0)

#define SET_FLOAT_WORD(d, w) \
    do { \
        ieee_float_shape_type sf_u; \
        sf_u.word = (w); \
        (d) = sf_u.value; \
    } while (0)

double __ieee754_fmod(double x, double y);
double __ieee754_log(double x);
double __ieee754_log10(double x);
float __ieee754_powf(float x, float y);
float __ieee754_sqrtf(float x);
double floor(double x);
float cosf(float x);
float tanf(float x);
float fabsf(float x);
float floorf(float x);
float scalbnf(float x, int n);
float copysignf(float x, float y);
float __kernel_sinf(float x, float y, int iy);
float __kernel_cosf(float x, float y);
float __kernel_tanf(float x, float y, int iy);
int __ieee754_rem_pio2f(float x, float* y);
int __kernel_rem_pio2f(float* x, float* y, int e0, int nx, int prec, const int* ipio2);

#endif
