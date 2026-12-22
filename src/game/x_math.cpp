// Vexx (GJXP51) - x_math
// Address: 0x80134800 - 0x801368EC, 31 functions.

extern "C" {
extern float x_sin__Ff(float);
extern float x_cos__Ff(float);
extern float x_sqrt__Ff(float);
extern float x_MinAngleDiff__Fff(float, float);
extern float x_ModAngle2__Ff(float);
}

typedef float PairedFloat __attribute__((mode(PS)));

extern "C" {
extern unsigned short safe_bmask_218[];
extern const float lbl_80271090;
extern const float lbl_80271094;
extern const double lbl_80271098;

// 0x80134800 (220 bytes): x_floor__Ff — IEEE-754 float floor/ceil bit-masking.
float x_floor__Ff(float x) {
    union {
        float f;
        unsigned short h[2];
    } u;
    u.f = x;
    unsigned short* p = &u.h[1];
    int bits = ((u.h[0] >> 7) & 0xff) - 0x7f;
    float r;
    if (bits < 0) {
        r = lbl_80271090;
        if (x < r) {
            r = lbl_80271094;
        }
    } else {
        bits = 23 - bits;
        while (bits > 15) {
            *p-- = 0;
            bits -= 16;
        }
        if (bits > 0) {
            *p &= safe_bmask_218[bits];
        }
        if (x < lbl_80271090 && u.f != x) {
            u.f = (float)((double)u.f - lbl_80271098);
        }
        r = u.f;
    }
    if (r < x) {
        r = (float)((double)r + lbl_80271098);
    }
    return r;
}
extern const float lbl_802710A0;
extern const float lbl_802710A4;
extern const double lbl_802710A8;

static inline float fmod_floor(float q) {
    union {
        float f;
        unsigned short h[2];
    } u;
    u.f = q;
    unsigned short* p = &u.h[1];
    int exp = ((u.h[0] >> 7) & 0xff) - 0x7f;
    if (exp < 0) {
        return (q < lbl_802710A0) ? lbl_802710A4 : lbl_802710A0;
    }
    exp = 23 - exp;
    while (exp > 15) {
        *p-- = 0;
        exp -= 16;
    }
    if (exp > 0) {
        *p &= safe_bmask_218[exp];
    }
    if (q < lbl_802710A0 && u.f != q) {
        u.f = (float)((double)u.f - lbl_802710A8);
    }
    return u.f;
}

// 0x801348DC (268 bytes): x_fmod__Fff
float x_fmod__Fff(float x, float y) {
    float q = x / y;
    float r = x;
    if (q < lbl_802710A0) {
        r -= x_floor__Ff(q) * y;
    } else {
        r -= fmod_floor(q) * y;
    }
    return r;
}
extern const float lbl_802710B0;
extern float lbl_8030AD30;
extern const float lbl_802710B4;
extern const float lbl_802710B8;
extern const float lbl_802710BC;
extern const float lbl_802710C0;
extern const float lbl_802710C4;
extern const float lbl_802710C8;
extern const float lbl_802710CC;
extern const float lbl_802710D0;
extern const float lbl_802710D4;
extern const float lbl_802710D8;
extern const float lbl_802710DC;
extern const float lbl_802710E8;
extern const float lbl_802710EC;
extern const float lbl_802710F0;

// 0x801349E8 (360 bytes): x_log__Ff
float x_log__Ff(float x) {
    float fe = lbl_802710B0;
    if (x <= fe) {
        return -lbl_8030AD30;
    }
    int e;
    if (x != fe) {
        union {
            float f;
            struct {
                unsigned int sign : 1;
                unsigned int exp : 8;
                unsigned int mant : 23;
            } b;
        } u;
        u.f = x;
        e = (int)u.b.exp - 0x7E;
        u.b.exp = 0x7E;
        x = u.f;
    } else {
        e = 0;
        x = fe;
    }
    if (x < lbl_802710B4) {
        e -= 1;
        x = (x + x) - lbl_802710B8;
    } else {
        x = x - lbl_802710B8;
    }
    float p = x * lbl_802710BC - lbl_802710C0;
    p = p * x + lbl_802710C4;
    p = p * x - lbl_802710C8;
    p = p * x + lbl_802710CC;
    p = p * x - lbl_802710D0;
    p = p * x + lbl_802710D4;
    p = p * x - lbl_802710D8;
    p = p * x + lbl_802710DC;
    p = p * x;
    float x2 = x * x;
    float r = p * x2;
    if (e != 0) {
        fe = (float)e;
        r += fe * lbl_802710E8;
    }
    r += x2 * lbl_802710EC;
    x2 = x + r;
    if (e != 0) {
        x2 += fe * lbl_802710F0;
    }
    return x2;
}
extern const float lbl_802710F4;
extern const float lbl_802710F8;

// 0x80134B50 (212 bytes): x_ldexp__Ffi — IEEE-754 single-precision ldexp.
float x_ldexp__Ffi(float x, int exp) {
    unsigned short* p = (unsigned short*)&x;
    int e = (p[0] >> 7) & 0xFF;
    if (e == 0) {
        do {
            if (x == lbl_802710F4) {
                return lbl_802710F4;
            }
            if (exp > 0) {
                x += x;
                exp--;
            }
            if (exp < 0) {
                if (exp < -24) {
                    return lbl_802710F4;
                }
                x *= lbl_802710F8;
                exp++;
            }
            if (exp == 0) {
                return x;
            }
            e = (p[0] >> 7) & 0xFF;
        } while (e == 0);
    }
    e += exp;
    if (e > 255) {
        return lbl_8030AD30;
    }
    p[0] &= 0x807F;
    if (e <= 0) {
        return lbl_802710F4;
    }
    p[0] |= (unsigned short)((e & 0xFF) << 7);
    return x;
}
extern const float lbl_80271140[], lbl_80271184[], lbl_802711A8[];
extern float x_ldexp__Ffi(float, int);
}

static inline float PowFloor(float x) {
    union {
        float f;
        unsigned short h[2];
    } u;
    u.f = x;
    unsigned short* p = u.h;
    p++;
    int bits = ((u.h[0] >> 7) & 0xff) - 0x7f;
    if (bits < 0) {
        if (x < 0.0f) return -1.0f;
        return 0.0f;
    }
    bits = 23 - bits;
    while (bits > 15) {
        *p-- = 0;
        bits -= 16;
    }
    if (bits > 0) *p &= safe_bmask_218[bits];
    if (x < 0.0f && u.f != x) u.f = (float)((double)u.f - 1.0);
    return u.f;
}

static inline float PowFrexp(float x, int& e) {
    if (x != 0.0f) {
        union {
            float f;
            struct {
                unsigned int sign : 1;
                unsigned int exp : 8;
                unsigned int mant : 23;
            } b;
        } u;
        u.f = x;
        e = (int)u.b.exp - 0x7E;
        u.b.exp = 0x7E;
        return u.f;
    }
    e = 0;
    return 0.0f;
}

static inline float PowReduce(float x) {
    return PowFloor(x * 16.0f) * 0.0625f;
}

extern "C" {
// 0x80134C24 (2052 bytes): x_pow__Fff — Cephes powf: table-driven log2, then exp2.
float x_pow__Fff(float x, float y) {
    int negative = 0;
    int e;
    float w = PowFloor(y);
    if (x <= 0.0f) {
        if (x == 0.0f) {
            if (y == 0.0f) return 1.0f;
            return 0.0f;
        }
        if (w != y) return 0.0f;
        negative = 1;
        if (x < 0.0f) x = -x;
    }
    x = PowFrexp(x, e);
    int i = 1;
    if (x <= lbl_80271140[9]) i = 9;
    if (x <= lbl_80271140[i + 4]) i += 4;
    if (x <= lbl_80271140[i + 2]) i += 2;
    if (x >= lbl_80271140[1]) i = -1;
    i += 1;
    x -= lbl_80271140[i];
    x -= lbl_80271184[i >> 1];
    x *= lbl_802711A8[i];
    float z = x * x;
    w = (((x * -0.1663883f + 0.20037703f) * x - 0.25000063f) * x + 0.3333331f) * x * z;
    w -= 0.5f * z;
    w = w + w * 0.44269505f;
    z = w + x * 0.44269505f;
    z = z + x;
    w = (float)-i;
    w = (float)(w * 0.0625);
    w += (float)e;
    float ya = PowReduce(y);
    float yb = y - ya;
    float W = z * y + w * yb;
    float Wa = PowReduce(W);
    float Wb = W - Wa;
    W = Wa + w * ya;
    Wa = PowReduce(W);
    float u = W - Wa;
    W = Wb + u;
    Wb = PowReduce(W);
    w = (Wa + Wb) * 16.0f;
    if (w > 2048.0f) return lbl_8030AD30;
    if (w < -2.4e+03f) return -lbl_8030AD30;
    e = (int)w;
    Wb = W - Wb;
    if (Wb > 0.0f) {
        e += 1;
        Wb -= 0.0625f;
    }
    z = (((Wb * 0.009416994f + 0.055493563f) * Wb + 0.24022628f) * Wb + 0.6931472f) * Wb;
    if (e < 0) i = -(-e >> 4);
    else i = (e >> 4) + 1;
    e = (i << 4) - e;
    w = lbl_80271140[e];
    z = w + w * z;
    z = x_ldexp__Ffi(z, i);
    if (negative) {
        w = 2.0f * PowFloor(w * 0.5f);
        if (w != y) z = -z;
    }
    return z;
}
extern double fn_80136470(double, int*);
extern double lbl_8030AD28;

// 0x80135428 (284 bytes): fn_80135428 — double-precision natural logarithm.
double fn_80135428(double x) {
    if (x <= 0.0) {
        return lbl_8030AD28;
    }
    int n;
    double m = fn_80136470(x, &n);
    double znum;
    if (m > 0.7071067811865476) {
        znum = m - 0.5;
        znum -= 0.5;
        m = m * 0.5 + 0.5;
    } else {
        n -= 1;
        znum = m - 0.5;
        m = znum * 0.5 + 0.5;
    }
    double z = znum / m;
    double z2 = z * z;
    double num = (z2 * -0.7895611288749126 + 16.383943563021536) * z2 - 64.12494342374558;
    double den = ((z2 - 35.66797773903465) * z2 + 312.03222091924533) * z2 - 769.4993210849487;
    double r = z + z * (z2 * num / den);
    double dn = (double)n;
    return dn * 0.693359375 + (dn * -0.00021219444005469057 + r);
}
extern double fn_801358E8(double, int);
extern const double lbl_802712B0;
extern const double lbl_802712B8;
extern const double lbl_802712C0;
extern const double lbl_802712C8;
extern const double lbl_802712D8;
extern const double lbl_802712E0;
extern const double lbl_802712E8;
extern const double lbl_802712F0;
extern const double lbl_802712F8;
extern const double lbl_80271300;
extern const double lbl_80271308;
extern const double lbl_80271310;

// 0x80135544 (304 bytes): fn_80135544 — double-precision exp(x).
double fn_80135544(double x) {
    double g;
    double y;
    if (x > lbl_802712B0 && x < lbl_802712B8) {
        return lbl_802712C0;
    }
    y = x * lbl_802712C8;
    int n = (int)y;
    if (n < 0) {
        n -= 1;
    }
    if (y - (double)n >= lbl_802712D8) {
        n += 1;
    }
    g = (double)n;
    g = (x - g * lbl_802712E0) + g * lbl_802712E8;
    y = g * g;
    double p = ((y * lbl_802712F0 + lbl_802712F8) * y + lbl_80271300) * g;
    return fn_801358E8(p / (((y * lbl_80271308 + lbl_80271310) * y + lbl_802712D8) - p) + lbl_802712D8, n + 1);
}
extern const double lbl_80271318;
extern const double lbl_80271320;
extern const double lbl_80271330;
extern const double lbl_80271338;

// 0x80135674 (324 bytes): fn_80135674 — double-precision pow(x, y).
double fn_80135674(double x, double y) {
    if (y == lbl_80271318) {
        return lbl_80271320;
    }
    if (x == lbl_80271318) {
        if (y < lbl_80271318) {
            return lbl_8030AD28;
        }
        return lbl_80271318;
    }
    if (x < lbl_80271318) {
        int iy = (int)y;
        if ((double)iy == y) {
            double r = fn_80135428(-x) * y;
            if (iy & 1) {
                return -fn_80135544(r);
            }
            return fn_80135544(r);
        }
        iy = (int)(lbl_80271320 / y);
        double diff = y - (double)iy * y;
        if (diff > lbl_80271330 && diff < lbl_80271338 && (iy & 1)) {
            goto neg_pow;
        }
        return lbl_8030AD28;
    neg_pow:
        return -fn_80135544(fn_80135428(-x) * y);
    }
    return fn_80135544(fn_80135428(x) * y);
}

static inline double modf_floor_pos(double x) {
    if (x != x || x >= 4503599627370496.0) {
        return x;
    }
    if (x < 0.0) {
        double y = -x;
        if (y != y || y >= 4503599627370496.0) {
            return x;
        }
        double t = y + 4503599627370496.0;
        t -= 4503599627370496.0;
        if (y > t) {
            return -(t + 1.0);
        }
        return -t;
    }
    double t = x + 4503599627370496.0;
    t -= 4503599627370496.0;
    if (x < t) {
        return t - 1.0;
    }
    return t;
}

static inline double modf_ceil_neg(double x) {
    if (x != x || x >= 4503599627370496.0) {
        return x;
    }
    if (x < 0.0) {
        double y = -x;
        if (y != y || y >= 4503599627370496.0) {
            return x;
        }
        double t = y + 4503599627370496.0;
        t -= 4503599627370496.0;
        if (y < t) {
            return -(t - 1.0);
        }
        return -t;
    }
    double t = x + 4503599627370496.0;
    t -= 4503599627370496.0;
    if (x > t) {
        return t + 1.0;
    }
    return t;
}

// 0x801357B8 (304 bytes): fn_801357B8 — double modf(x, iptr).
double fn_801357B8(double x, double* iptr) {
    if (x > 0.0) {
        *iptr = modf_floor_pos(x);
    } else {
        *iptr = modf_ceil_neg(x);
    }
    return x - *iptr;
}
extern const double lbl_80271370;
extern const double lbl_80271378;
extern const double lbl_80271380;

struct DoubleBits {
    unsigned int sign : 1;
    unsigned int exp : 11;
    unsigned int mant_hi : 20;
    unsigned int mant_lo;
};

// 0x801358E8 (328 bytes): fn_801358E8 — double-precision ldexp(x, exp).
double fn_801358E8(double x, int exp) {
    DoubleBits* bits = (DoubleBits*)&x;
    int e = bits->exp;
    if (e != 0) {
        if ((unsigned int)e <= 0x7FE) {
            e += exp;
            if (e != 0) {
                if ((unsigned int)e <= 0x7FE) {
                    bits->exp = e;
                    return x;
                }
                if (exp >= 0) {
                overflow:
                    unsigned int sign = bits->sign;
                    x = lbl_80271370;
                    bits->sign = sign;
                    return lbl_8030AD28;
                }
                if ((unsigned int)e <= (unsigned int)-54) {
                    unsigned int sign = bits->sign;
                    x = lbl_80271378;
                    bits->sign = sign;
                    return x;
                }
            }
            bits->exp = 1;
            x *= fn_801358E8(lbl_80271380, e - 1);
            return x;
        }
        if (bits->mant_hi == 0 && bits->mant_lo == 0) {
            if (exp >= 0) {
                goto overflow;
            }
            return x;
        }
        return x;
    }
    if (bits->mant_hi != 0 || bits->mant_lo != 0) {
        return fn_801358E8(x * fn_801358E8(lbl_80271380, 53), exp - 53);
    }
    return x;
}
extern float x_ModAngle__Ff(float);
extern const float lbl_80271388;
extern const float lbl_8027138C;
extern const float lbl_80271390;
extern const float lbl_80271394;
extern const float lbl_80271398;
extern const float lbl_8027139C;
extern const float lbl_802713A0;
extern const float lbl_802713A4;
extern const float lbl_802713A8;
extern const float lbl_802713AC;
extern const float lbl_802713B0;
extern const float lbl_802713B4;

// 0x80135A30 (272 bytes): x_sin__Ff — range-reduced minimax sine approximation.
float x_sin__Ff(float x) {
    float sign = lbl_80271388;
    if (x < lbl_8027138C || x > lbl_80271390) {
        x = x_ModAngle__Ff(x);
    }
    while (x < lbl_80271394) {
        x += lbl_80271398;
    }
    while (x >= lbl_8027139C) {
        x -= lbl_80271398;
    }
    if (x > lbl_802713A0) {
        x -= lbl_802713A4;
        sign = lbl_802713A8;
    }
    float x2 = x * x;
    float r = lbl_80271388 + ((lbl_802713B0 + x2 * lbl_802713B4) * x2 - lbl_802713AC) * x2;
    return sign * (r * x);
}
}

// Reciprocal square root: Gekko estimate plus one Newton step. Retail does this
// (and the square root below) with hand-written paired-single assembly.

static inline PairedFloat PairedInvSqrt(float x) {
    PairedFloat value = (PairedFloat)x;
    PairedFloat estimate = __builtin_ps_rsqrte(value);
    PairedFloat square = __builtin_ps_mul(estimate, estimate);
    PairedFloat half = __builtin_ps_mul(estimate, (PairedFloat)0.5f);
    square = __builtin_ps_mul(value, square);
    square = __builtin_ps_sub((PairedFloat)3.0f, square);
    return __builtin_ps_mul(square, half);
}

static inline float PairedSqrt(float x) {
    if (x <= 0.0f) return 0.0f;
    PairedFloat inverse = PairedInvSqrt(x);
    PairedFloat root = __builtin_ps_res(inverse);
    PairedFloat twice = __builtin_ps_mul(root, (PairedFloat)2.0f);
    root = __builtin_ps_mul(root, root);
    root = __builtin_ps_mul(root, inverse);
    return (float)__builtin_ps_sub(twice, root);
}

extern "C" {
// 0x80135B40 (236 bytes): x_asin__Ff — polynomial arcsine:
// sign * (PI/2 - sqrt(1 - |x|) * p(|x|)), |x| clamped to 1.
float x_asin__Ff(float x) {
    float sign = 1.0f;
    if (x < 0.0f) {
        sign = -1.0f;
        x = -x;
    }
    if (x > 1.0f) x = 1.0f;
    float p = x * -0.011680528f + 0.03089188f;
    p = p * x - 0.050174303f;
    p = p * x + 0.08897899f;
    p = p * x - 0.2145988f;
    p = p * x + 1.5707963f;
    return sign * (1.5707964f - PairedSqrt(1.0f - x) * p);
}
extern const float lbl_802713EC;
extern const float lbl_802713F0;
extern const float lbl_802713F4;
extern const float lbl_802713F8;
extern const float lbl_802713FC;
extern const float lbl_80271400;
extern const float lbl_80271404;
extern const float lbl_80271408;
extern const float lbl_8027140C;
extern const float lbl_80271410;
extern const float lbl_80271414;
extern const float lbl_80271418;
extern const float lbl_8027141C;
extern const float lbl_80271420;
extern const float lbl_80271424;
extern const float lbl_80271428;
extern const float lbl_8027142C;
extern const float lbl_802A663C[];

// 0x80135C2C (464 bytes): x_atan2__Fff
float x_atan2__Fff(float y, float x) {
    if (x > lbl_802713EC && x < lbl_802713F0) {
        x = lbl_802713F4;
    }
    if (y > lbl_802713EC && y < lbl_802713F0) {
        y = lbl_802713F4;
    }
    if (x == lbl_802713F4 && y == lbl_802713F4) {
        return lbl_802713F4;
    }
    if (x == lbl_802713F4) {
        if (y >= lbl_802713F4) {
            return lbl_802713F8;
        }
        return lbl_802713FC;
    }
    if (y == lbl_802713F4) {
        if (x >= lbl_802713F4) {
            return lbl_802713F4;
        }
        return lbl_80271400;
    }
    int quad = 0;
    if (x < lbl_802713F4) {
        quad = 1;
    }
    if (y < lbl_802713F4) {
        quad |= 2;
    }
    float q = y / x;
    float aq = (quad == 0 || quad == 3) ? q : -q;
    if (aq < lbl_802713F0) {
        return lbl_802A663C[quad];
    }
    float s;
    if (q < lbl_802713F4) {
        s = lbl_80271404;
    } else {
        s = lbl_80271408;
    }
    float t = q * s;
    float z = (t - lbl_80271408) / (t + lbl_80271408);
    float z2 = z * z;
    float r = z2 * lbl_8027140C + lbl_80271410;
    r = r * z2 - lbl_80271414;
    r = r * z2 + lbl_80271418;
    r = r * z2 - lbl_8027141C;
    r = r * z2 + lbl_80271420;
    r = r * z2 - lbl_80271424;
    r = r * z2 + lbl_80271428;
    r = r * z + lbl_8027142C;
    return r * s + lbl_802A663C[quad];
}
extern const float lbl_80271430;
extern const float lbl_80271434;
extern const float lbl_80271438;
extern const float lbl_8027143C;
extern const float lbl_80271440;
extern const float lbl_80271444;
extern const float lbl_80271448;
extern const float lbl_8027144C;
extern const float lbl_80271450;
extern const float lbl_80271454;
extern const float lbl_80271458;

// 0x80135DFC (328 bytes): x_sincos__FfRfRf
void x_sincos__FfRfRf(float x, float* s, float* c) {
    if (x < lbl_80271430 || x > lbl_80271434) {
        x = x_ModAngle__Ff(x);
    }
    while (x < lbl_80271438) {
        x += lbl_8027143C;
    }
    while (x >= lbl_8027143C) {
        x -= lbl_8027143C;
    }
    float cx;
    if (x < lbl_80271440) {
        cx = lbl_80271440 - x;
    } else if (x < lbl_80271444) {
        cx = lbl_80271440 - x;
        x = lbl_80271444 - x;
    } else if (x < lbl_80271448) {
        cx = x - lbl_80271448;
        x = lbl_80271444 - x;
    } else {
        cx = x - lbl_80271448;
        x = x - lbl_8027143C;
    }
    float x2 = x * x;
    float cx2 = cx * cx;
    *s = (((x2 * lbl_80271458 + lbl_80271454) * x2 - lbl_80271450) * x2 + lbl_8027144C) * x;
    *c = (((cx2 * lbl_80271458 + lbl_80271454) * cx2 - lbl_80271450) * cx2 + lbl_8027144C) * cx;
}
extern float x_floor__Ff(float);
extern const float lbl_8027145C;
extern const float lbl_80271460;
extern const float lbl_80271464;
extern const double lbl_80271468;

static inline float x_round_floor_inline(float v) {
    union {
        float f;
        unsigned short s[2];
    } u;
    u.f = v;
    unsigned short* p = &u.s[1];
    int bits = ((u.s[0] >> 7) & 0xFF) - 0x7F;
    if (bits < 0) {
        if (v < lbl_8027145C) {
            return lbl_80271464;
        }
        return lbl_8027145C;
    }
    bits = 23 - bits;
    while (bits > 15) {
        *p-- = 0;
        bits -= 16;
    }
    if (bits > 0) {
        *p &= safe_bmask_218[bits];
    }
    if (v < lbl_8027145C && u.f != v) {
        u.f = (float)((double)u.f - lbl_80271468);
    }
    return u.f;
}

// 0x80135F44 (308 bytes): x_round__Fff
float x_round__Fff(float x, float y) {
    float q = x / y;
    if (q < lbl_8027145C) {
        float r = x_floor__Ff(q - lbl_80271460);
        x -= x - r * y;
    } else {
        float r = x_round_floor_inline(q + lbl_80271460);
        x -= x - r * y;
    }
    return x;
}

struct Vec3Clip {
    float x, y, z;
};
extern const float lbl_80271470;
extern const float lbl_80271474;
extern const float lbl_80271478;
extern float lbl_8027147C;

// 0x80136078 (468 bytes): fn_80136078 — clip polygon against plane (nx,ny,nz,d).
int fn_80136078(Vec3Clip* dst, int* dstCount, const Vec3Clip* src, int srcCount, float nx, float ny, float nz, float d) {
    int outCount = 0;
    int clipped = 0;
    *dstCount = 0;
    if (srcCount == 0) {
        return 0;
    }
    const Vec3Clip* prev = &src[srcCount - 1];
    int prevIn = ((prev->x * nx + prev->y * ny + prev->z * nz + d) >= lbl_80271470);
    for (int i = 0; i < srcCount; i++) {
        const Vec3Clip* cur = &src[i];
        int curIn = ((cur->x * nx + cur->y * ny + cur->z * nz + d) >= lbl_80271470);
        if (prevIn) {
            *dst++ = *prev;
            outCount++;
        }
        if (prevIn != curIn) {
            clipped = 1;
            Vec3Clip* out = dst++;
            outCount++;
            float d0 = prev->x * nx + prev->y * ny + prev->z * nz + d;
            float d1 = cur->x * nx + cur->y * ny + cur->z * nz + d;
            int inside0 = !(d0 < lbl_80271470);
            int outside1 = d1 < lbl_80271470;
            if (inside0 == outside1) {
                d1 = d0 - d1;
                if (d1 < lbl_80271474 && d1 > lbl_80271478) {
                    // Retail loads this constant inside the loop.
                    d1 = *(volatile const float*)&lbl_8027147C;
                } else {
                    d1 = d0 / d1;
                }
                float t = d1;
                out->x = prev->x + t * (cur->x - prev->x);
                out->y = prev->y + t * (cur->y - prev->y);
                out->z = prev->z + t * (cur->z - prev->z);
            }
        }
        prev = cur;
        prevIn = curIn;
    }
    *dstCount = outCount;
    return clipped;
}
extern double lbl_802A6630;
extern float lbl_802A6638;

// 0x8013624C (60 bytes): fn_8013624C — static initializer guarded by a2==0xFFFF
// and a1!=0: copy lbl_802A6630 (double) and lbl_802A6638 (float) to .bss.
void fn_8013624C(int a1, int a2) {
    if (a2 == 0xFFFF) {
        if (a1 != 0) {
            double d = lbl_802A6630;
            float f = lbl_802A6638;
            lbl_8030AD28 = d;
            lbl_8030AD30 = f;
        }
    }
}

// 0x80136288 (100 bytes): x_sqrt__Ff
float x_sqrt__Ff(float x) {
    return PairedSqrt(x);
}
extern const float lbl_80271490;
extern const float lbl_80271494;
extern const double lbl_80271498;

// 0x801362EC (192 bytes): x_ceil__Ff — IEEE-754 single-precision floor/ceil via
// halfword bitmasking (bmask$218).
float x_ceil__Ff(float x) {
    union {
        float f;
        unsigned short h[2];
    } u;
    u.f = x;
    unsigned short* p = &u.h[1];
    int bits = ((u.h[0] >> 7) & 0xff) - 0x7f;
    float r;
    if (bits < 0) {
        r = lbl_80271490;
        if (x < r) {
            r = lbl_80271494;
        }
    } else {
        bits = 23 - bits;
        while (bits > 15) {
            *p-- = 0;
            bits -= 16;
        }
        if (bits > 0) {
            *p &= safe_bmask_218[bits];
        }
        if (x < lbl_80271490 && u.f != x) {
            u.f = (float)((double)u.f - lbl_80271498);
        }
        r = u.f;
    }
    return r;
}
extern float lbl_802714A4;

// 0x801363AC (44 bytes): x_log10__Ff — x_log(x) * log10(e).
float x_log10__Ff(float x) {
    return x_log__Ff(x) * lbl_802714A4;
}
extern double lbl_802714B0;
extern double lbl_802714B8;
extern double lbl_802714C0;

// 0x801363D8 (152 bytes): fn_801363D8 — double floor via 2^52 rounding trick.
double fn_801363D8(double x) {
    if (x != x) {
        return x;
    }
    double big = lbl_802714B0;
    if (x >= big) {
        return x;
    }
    if (x < lbl_802714B8) {
        x = -x;
        if (x != x || x >= big) {
            return -x;
        }
        double d = (x + big) - big;
        if (x > d) {
            return -(d + lbl_802714C0);
        }
        return -d;
    }
    double d = (x + big) - big;
    if (x < d) {
        return d - lbl_802714C0;
    }
    return d;
}
extern const double lbl_80271500;

union FrexpBits {
    double d;
    struct {
        unsigned int sign : 1;
        unsigned int exp : 11;
        unsigned int mant_hi : 20;
        unsigned int mant_lo : 32;
    } f;
};

// 0x80136470 (92 bytes): fn_80136470 — double frexp(x, exp).
double fn_80136470(double x, int* exp) {
    if (x != lbl_80271500) {
        FrexpBits b;
        b.d = x;
        int e = (int)b.f.exp - 0x3fe;
        b.f.exp = 0x3fe;
        *exp = e;
        return b.d;
    }
    *exp = 0;
    return lbl_80271500;
}

// 0x801364CC (76 bytes): x_1oversqrt__Ff — zero is replaced by 0.001.
float x_1oversqrt__Ff(float x) {
    if (x == 0.0f) x = 0.001f;
    return (float)PairedInvSqrt(x);
}
extern float lbl_80271534;
extern float lbl_80271538;

// 0x80136518 (44 bytes): x_cos__Ff — x_sin(x + PI/2).
float x_cos__Ff(float x) {
    return x_sin__Ff(x + lbl_80271534);
}

// 0x80136544 (52 bytes): x_tan__Ff — x_sincos(x, &s, &c); return s / c.
float x_tan__Ff(float x) {
    float s, c;
    x_sincos__FfRfRf(x, &s, &c);
    return s / c;
}

// 0x80136578 (44 bytes): x_acos__Ff — PI/2 - x_asin(x).
float x_acos__Ff(float x) {
    return lbl_80271538 - x_asin__Ff(x);
}
extern const float lbl_8027153C;
extern const float lbl_80271540;
extern const float lbl_80271544;
extern const float lbl_80271548;
extern const float lbl_8027154C;
extern const float lbl_80271550;
extern const float lbl_80271554;
extern const float lbl_80271558;
extern const float lbl_8027155C;
extern const float lbl_80271560;
extern const float lbl_80271564;
extern const float lbl_80271568;

// 0x801365A4 (176 bytes): x_atan__Ff — range-reduced minimax polynomial for atan(x).
float x_atan__Ff(float x) {
    float sign = (x < lbl_8027153C) ? lbl_80271540 : lbl_80271544;
    float ax = x * sign;
    float z = (ax - lbl_80271544) / (ax + lbl_80271544);
    float z2 = z * z;
    float r = z2 * lbl_80271548 + lbl_8027154C;
    r = r * z2 - lbl_80271550;
    r = r * z2 + lbl_80271554;
    r = r * z2 - lbl_80271558;
    r = r * z2 + lbl_8027155C;
    r = r * z2 - lbl_80271560;
    r = r * z2 + lbl_80271564;
    r = r * z + lbl_80271568;
    return r * sign;
}
extern float lbl_8027156C;
extern float lbl_80271570;
extern float lbl_80271574;
extern float lbl_80271578;

// 0x80136654 (184 bytes): x_ModAngle__Ff — normalize angle to [0, 2*PI).
float x_ModAngle__Ff(float a) {
    if (a > lbl_8027156C || a < lbl_80271570) {
        float two_pi = lbl_80271574;
        a = x_fmod__Fff(a, two_pi);
        if (a < lbl_80271578) {
            a += two_pi;
        }
    } else {
        while (a >= lbl_80271574) {
            a -= lbl_80271574;
        }
        while (a < lbl_80271578) {
            a += lbl_80271574;
        }
    }
    return a;
}
extern float lbl_8027157C;
extern float lbl_80271580;
extern float lbl_80271584;
extern float lbl_80271588;
extern float lbl_8027158C;

// 0x8013670C (216 bytes): x_ModAngle2__Ff — normalize angle to [-PI, PI).
float x_ModAngle2__Ff(float a) {
    float v = a + lbl_8027157C;
    if (v > lbl_80271580 || v < lbl_80271584) {
        float two_pi = lbl_80271588;
        float t = x_fmod__Fff(v, two_pi);
        if (t < lbl_8027158C) {
            t += two_pi;
        }
        v = t;
    } else {
        while (v >= lbl_80271588) {
            v -= lbl_80271588;
        }
        while (v < lbl_8027158C) {
            v += lbl_80271588;
        }
    }
    return v - lbl_8027157C;
}
extern float lbl_80271590;
extern float lbl_80271594;
extern float lbl_80271598;
extern float lbl_8027159C;
extern float lbl_802715A0;

// 0x801367E4 (220 bytes): x_MinAngleDiff__Fff — shortest signed angle diff.
float x_MinAngleDiff__Fff(float a, float b) {
    float v = (a - b) + lbl_80271590;
    if (v > lbl_80271594 || v < lbl_80271598) {
        float two_pi = lbl_8027159C;
        float t = x_fmod__Fff(v, two_pi);
        if (t < lbl_802715A0) {
            t += two_pi;
        }
        v = t;
    } else {
        while (v >= lbl_8027159C) {
            v -= lbl_8027159C;
        }
        while (v < lbl_802715A0) {
            v += lbl_8027159C;
        }
    }
    return v - lbl_80271590;
}

// 0x801368C0 (44 bytes): fn_801368C0 — wrapper: fn_8013624C(1, 0xFFFF).
void fn_801368C0() {
    fn_8013624C(1, 0xFFFF);
}
}
