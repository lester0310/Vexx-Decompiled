// Vexx (GJXP51) - x_math
// Range: 0x80134800 - 0x801368EC, 31 functions. Owns .rodata 0x80271028-0x802715C8.

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_80271028[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80271054[] = "OS HALTED in DebugHalt()\n";
// The bits of a float that stay when its last 0 to 16 bits are cleared
extern const unsigned short kFractionMasks[] __asm__("bmask$218") = {
    0xFFFF, 0xFFFE, 0xFFFC, 0xFFF8, 0xFFF0, 0xFFE0, 0xFFC0, 0xFF80, 0xFF00, 0xFE00, 0xFC00, 0xF800, 0xF000, 0xE000, 0xC000, 0x8000, 0,
};
}

extern "C" {
extern float x_sin__Ff(float);
extern float x_cos__Ff(float);
extern float x_sqrt__Ff(float);
extern float x_MinAngleDiff__Fff(float, float);
extern float x_ModAngle2__Ff(float);
}

extern "C" {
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
        r = 0.0f;
        if (x < r) {
            r = -1.0f;
        }
    } else {
        bits = 23 - bits;
        while (bits > 15) {
            *p-- = 0;
            bits -= 16;
        }
        if (bits > 0) {
            *p &= kFractionMasks[bits];
        }
        if (x < 0.0f && u.f != x) {
            u.f = (float)((double)u.f - 1.0);
        }
        r = u.f;
    }
    if (r < x) {
        r = (float)((double)r + 1.0);
    }
    return r;
}

static inline float fmod_floor(float q) {
    union {
        float f;
        unsigned short h[2];
    } u;
    u.f = q;
    unsigned short* p = &u.h[1];
    int exp = ((u.h[0] >> 7) & 0xff) - 0x7f;
    if (exp < 0) {
        return (q < 0.0f) ? -1.0f : 0.0f;
    }
    exp = 23 - exp;
    while (exp > 15) {
        *p-- = 0;
        exp -= 16;
    }
    if (exp > 0) {
        *p &= kFractionMasks[exp];
    }
    if (q < 0.0f && u.f != q) {
        u.f = (float)((double)u.f - 1.0);
    }
    return u.f;
}

// 0x801348DC (268 bytes): x_fmod__Fff
float x_fmod__Fff(float x, float y) {
    float q = x / y;
    float r = x;
    if (q < 0.0f) {
        r -= x_floor__Ff(q) * y;
    } else {
        r -= fmod_floor(q) * y;
    }
    return r;
}
extern double s_PosInf64;
extern float s_PosInf32;

// 0x801349E8 (360 bytes): x_log__Ff
float x_log__Ff(float x) {
    float fe = 0.0f;
    if (x <= fe) {
        return -s_PosInf32;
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
    if (x < 0.70710677f) {
        e -= 1;
        x = (x + x) - 1.0f;
    } else {
        x = x - 1.0f;
    }
    float p = x * 0.070376836f - 0.1151461f;
    p = p * x + 0.116769984f;
    p = p * x - 0.12420141f;
    p = p * x + 0.14249323f;
    p = p * x - 0.16668057f;
    p = p * x + 0.20000714f;
    p = p * x - 0.24999994f;
    p = p * x + 0.3333333f;
    p = p * x;
    float x2 = x * x;
    float r = p * x2;
    if (e != 0) {
        fe = (float)e;
        r += fe * -0.00021219444f;
    }
    r += x2 * -0.5f;
    x2 = x + r;
    if (e != 0) {
        x2 += fe * 0.6933594f;
    }
    return x2;
}

// 0x80134B50 (212 bytes): x_ldexp__Ffi — IEEE-754 single-precision ldexp.
float x_ldexp__Ffi(float x, int exp) {
    unsigned short* p = (unsigned short*)&x;
    int e = (p[0] >> 7) & 0xFF;
    if (e == 0) {
        do {
            if (x == 0.0f) {
                return 0.0f;
            }
            if (exp > 0) {
                x += x;
                exp--;
            }
            if (exp < 0) {
                if (exp < -24) {
                    return 0.0f;
                }
                x *= 0.5f;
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
        return s_PosInf32;
    }
    p[0] &= 0x807F;
    if (e <= 0) {
        return 0.0f;
    }
    p[0] |= (unsigned short)((e & 0xFF) << 7);
    return x;
}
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
    if (bits > 0) *p &= kFractionMasks[bits];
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

// Constants of a float exp (Cephes expf) that the original linker dropped as unused.
extern const float lbl_802710FC = 88.72284f;
extern const float lbl_80271100 = -103.27893f;
extern const float lbl_80271104 = 0.0f;
extern const float lbl_80271108 = 1.442695f;
extern const float lbl_8027110C = 0.5f;
extern const float lbl_80271110 = -1.0f;
extern const double lbl_80271118 = 1.0;
extern const float lbl_80271120 = 0.6933594f;
extern const float lbl_80271124 = -0.00021219444f;
extern const float lbl_80271128 = 0.00019875691f;
extern const float lbl_8027112C = 0.0013981999f;
extern const float lbl_80271130 = 0.008333452f;
extern const float lbl_80271134 = 0.041665796f;
extern const float lbl_80271138 = 0.16666666f;
extern const float lbl_8027113C = 1.0f;

// log2/exp2 tables for x_pow (Cephes powf): 2^(-i/16), its rounding error, and 2^(i/16).
extern const float kA_350[17] = {
    1.0f, 0.9576033f, 0.91700405f, 0.8781261f, 0.8408964f, 0.80524516f,
    0.7711054f, 0.7384131f, 0.70710677f, 0.6771278f, 0.6484198f, 0.6209289f,
    0.59460354f, 0.5693943f, 0.5452539f, 0.52213687f, 0.5f,
};
extern const float kB_351[9] = {
    0.0f, -5.619639e-09f, -1.2377663e-08f, 4.0354524e-09f, 1.21016175e-08f, -2.0094998e-08f,
    1.8988176e-08f, -6.53877e-09f, 0.0f,
};
extern const float kAinv_352[17] = {
    1.0f, 1.0442737f, 1.0905077f, 1.1387886f, 1.1892071f, 1.2418578f,
    1.2968396f, 1.3542556f, 1.4142135f, 1.4768262f, 1.5422108f, 1.6104903f,
    1.6817929f, 1.7562522f, 1.8340081f, 1.9152066f, 2.0f,
};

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
    if (x <= kA_350[9]) i = 9;
    if (x <= kA_350[i + 4]) i += 4;
    if (x <= kA_350[i + 2]) i += 2;
    if (x >= kA_350[1]) i = -1;
    i += 1;
    x -= kA_350[i];
    x -= kB_351[i >> 1];
    x *= kAinv_352[i];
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
    if (w > 2048.0f) return s_PosInf32;
    if (w < -2.4e+03f) return -s_PosInf32;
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
    w = kA_350[e];
    z = w + w * z;
    z = x_ldexp__Ffi(z, i);
    if (negative) {
        w = 2.0f * PowFloor(w * 0.5f);
        if (w != y) z = -z;
    }
    return z;
}
extern double x_frexp__FdPi(double, int*);

// 0x80135428 (284 bytes): x_log__Fd — double-precision natural logarithm.
double x_log__Fd(double x) {
    if (x <= 0.0) {
        return s_PosInf64;
    }
    int n;
    double m = x_frexp__FdPi(x, &n);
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
    return (dn * -0.00021219444005469057 + r) + dn * 0.693359375;
}
extern double x_ldexp__Fdi(double, int);

// 0x80135544 (304 bytes): x_exp__Fd — double-precision exp(x).
double x_exp__Fd(double x) {
    double g;
    double y;
    if (x > -2.710505e-20 && x < 2.710505e-20) {
        return 1.0;
    }
    y = x * 1.4426950408889634;
    int n = (int)y;
    if (n < 0) {
        n -= 1;
    }
    if (y - (double)n >= 0.5) {
        n += 1;
    }
    g = (double)n;
    g = (x - g * 0.693359375) + g * 0.00021219444005469057;
    y = g * g;
    double p = ((y * 1.6520330026827912e-05 + 0.006943600015117929) * y + 0.25) * g;
    return x_ldexp__Fdi(p / (((y * 0.0004958628849054413 + 0.05555386669690012) * y + 0.5) - p) + 0.5, n + 1);
}

// 0x80135674 (324 bytes): x_pow__Fdd — double-precision pow(x, y).
double x_pow__Fdd(double x, double y) {
    if (y == 0.0) {
        return 1.0;
    }
    if (x == 0.0) {
        if (y < 0.0) {
            return s_PosInf64;
        }
        return 0.0;
    }
    if (x < 0.0) {
        int iy = (int)y;
        if ((double)iy == y) {
            double r = x_log__Fd(-x) * y;
            if (iy & 1) {
                return -x_exp__Fd(r);
            }
            return x_exp__Fd(r);
        }
        iy = (int)(1.0 / y);
        double diff = y - (double)iy * y;
        if (diff > -2.710505e-20 && diff < 2.710505e-20 && (iy & 1)) {
            goto neg_pow;
        }
        return s_PosInf64;
    neg_pow:
        return -x_exp__Fd(x_log__Fd(-x) * y);
    }
    return x_exp__Fd(x_log__Fd(x) * y);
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

// Constants of a helper that the original linker dropped as unused.
extern const double lbl_80271340 = 0.0;
extern const double lbl_80271348 = 4503599627370496.0;
extern const double lbl_80271350 = 1.0;

// 0x801357B8 (304 bytes): x_modf__FdPd — double modf(x, iptr).
double x_modf__FdPd(double x, double* iptr) {
    if (x > 0.0) {
        *iptr = modf_floor_pos(x);
    } else {
        *iptr = modf_ceil_neg(x);
    }
    return x - *iptr;
}

struct DoubleBits {
    unsigned int sign : 1;
    unsigned int exp : 11;
    unsigned int mant_hi : 20;
    unsigned int mant_lo;
};

// 0x801358E8 (328 bytes): x_ldexp__Fdi — double-precision ldexp(x, exp).
double x_ldexp__Fdi(double x, int exp) {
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
                    x = 1.7976931348623157e+308;
                    bits->sign = sign;
                    return s_PosInf64;
                }
                if ((unsigned int)e <= (unsigned int)-54) {
                    unsigned int sign = bits->sign;
                    x = 0.0;
                    bits->sign = sign;
                    return x;
                }
            }
            bits->exp = 1;
            x *= x_ldexp__Fdi(1.0, e - 1);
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
        return x_ldexp__Fdi(x * x_ldexp__Fdi(1.0, 53), exp - 53);
    }
    return x;
}
}

extern "C" {
extern float x_ModAngle__Ff(float);

// 0x80135A30 (272 bytes): x_sin__Ff — range-reduced minimax sine approximation.
float x_sin__Ff(float x) {
    float sign = 1.0f;
    if (x < -100.53097f || x > 100.53097f) {
        x = x_ModAngle__Ff(x);
    }
    while (x < -1.5707964f) {
        x += 6.2831855f;
    }
    while (x >= 4.712389f) {
        x -= 6.2831855f;
    }
    if (x > 1.5707964f) {
        x -= 3.1415927f;
        sign = -1.0f;
    }
    const float a = 1.0f, b = 0.16666669f, d = 0.008332824f, e = -0.00019587841f;
    float x2 = x * x;
    return sign * ((((x2 * e + d) * x2 - b) * x2 + a) * x);
}
}

// ASM EXCEPTION (docs/asm-exceptions.md): paired-single square roots. The
// original wrote these as asm blocks with fixed registers f0-f3; PairedInvSqrt is
// the Gekko estimate plus one Newton step, PairedSqrtEstimate also inverts it.

static inline float PairedSqrtEstimate(float x) {
    float root;
    asm("ps_rsqrte 2,%1\n"
        "ps_mul 0,2,2\n"
        "ps_mul 1,2,%2\n"
        "ps_mul 0,%1,0\n"
        "ps_sub 0,%4,0\n"
        "ps_mul 3,0,1\n"
        "ps_res 2,3\n"
        "ps_mul 0,2,2\n"
        "ps_mul 1,2,%3\n"
        "ps_mul 0,0,3\n"
        "ps_sub %0,1,0"
        : "=f"(root) : "f"(x), "f"(0.5f), "f"(2.0f), "f"(3.0f) : "fr0", "fr1", "fr2", "fr3");
    return root;
}

static inline float PairedSqrt(float x) {
    if (x <= 0.0f) return 0.0f;
    return PairedSqrtEstimate(x);
}

static inline float PairedInvSqrt(float x) {
    float inverse;
    asm("ps_rsqrte 2,%1\n"
        "ps_mul 0,2,2\n"
        "ps_mul 1,2,%2\n"
        "ps_mul 0,%1,0\n"
        "ps_sub 0,%3,0\n"
        "ps_mul %0,0,1"
        : "=f"(inverse) : "f"(x), "f"(0.5f), "f"(3.0f) : "fr0", "fr1", "fr2");
    return inverse;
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
    float p = ((((x * -0.011680528f + 0.03089188f) * x - 0.050174303f) * x + 0.08897899f) * x - 0.2145988f) * x + 1.5707963f;
    p = 1.5707964f - PairedSqrt(1.0f - x) * p;
    return sign * p;
}
// The angles for x == 0 and for y == 0
extern float SignArray_750[];

// 0x80135C2C (464 bytes): x_atan2__Fff
float x_atan2__Fff(float y, float x) {
    if (x > -1e-06f && x < 1e-06f) {
        x = 0.0f;
    }
    if (y > -1e-06f && y < 1e-06f) {
        y = 0.0f;
    }
    if (x == 0.0f && y == 0.0f) {
        return 0.0f;
    }
    if (x == 0.0f) {
        if (y >= 0.0f) {
            return 1.5707964f;
        }
        return -1.5707964f;
    }
    if (y == 0.0f) {
        if (x >= 0.0f) {
            return 0.0f;
        }
        return 3.1415927f;
    }
    int quad = 0;
    if (x < 0.0f) {
        quad = 1;
    }
    if (y < 0.0f) {
        quad |= 2;
    }
    float q = y / x;
    float aq = (quad == 0 || quad == 3) ? q : -q;
    if (aq < 1e-06f) {
        return SignArray_750[quad];
    }
    float s;
    if (q < 0.0f) {
        s = -1.0f;
    } else {
        s = 1.0f;
    }
    float t = q * s;
    float z = (t - 1.0f) / (t + 1.0f);
    float z2 = z * z;
    float r = z2 * -0.004054058f + 0.02186123f;
    r = r * z2 - 0.055909887f;
    r = r * z2 + 0.09642004f;
    r = r * z2 - 0.13908534f;
    r = r * z2 + 0.19946536f;
    r = r * z2 - 0.33329856f;
    r = r * z2 + 0.99999934f;
    r = r * z + 0.7853982f;
    return r * s + SignArray_750[quad];
}

// 0x80135DFC (328 bytes): x_sincos__FfRfRf
void x_sincos__FfRfRf(float x, float* s, float* c) {
    if (x < -100.53097f || x > 100.53097f) {
        x = x_ModAngle__Ff(x);
    }
    while (x < 0.0f) {
        x += 6.2831855f;
    }
    while (x >= 6.2831855f) {
        x -= 6.2831855f;
    }
    float sx, cx;
    if (x < 1.5707964f) {
        sx = x;
        cx = 1.5707964f - x;
    } else if (x < 3.1415927f) {
        sx = 3.1415927f - x;
        cx = 1.5707964f - x;
    } else if (x < 4.712389f) {
        sx = 3.1415927f - x;
        cx = x - 4.712389f;
    } else {
        sx = x - 6.2831855f;
        cx = x - 4.712389f;
    }
    const float a = 1.0f, b = 0.16666669f, d = 0.008332824f, e = -0.00019587841f;
    float x2 = sx * sx;
    float cx2 = cx * cx;
    *s = (((x2 * e + d) * x2 - b) * x2 + a) * sx;
    *c = (((cx2 * e + d) * cx2 - b) * cx2 + a) * cx;
}
extern float x_floor__Ff(float);

static inline float x_round_floor_inline(float v) {
    union {
        float f;
        unsigned short s[2];
    } u;
    u.f = v;
    unsigned short* p = &u.s[1];
    int bits = ((u.s[0] >> 7) & 0xFF) - 0x7F;
    if (bits < 0) {
        if (v < 0.0f) {
            return -1.0f;
        }
        return 0.0f;
    }
    bits = 23 - bits;
    while (bits > 15) {
        *p-- = 0;
        bits -= 16;
    }
    if (bits > 0) {
        *p &= kFractionMasks[bits];
    }
    if (v < 0.0f && u.f != v) {
        u.f = (float)((double)u.f - 1.0);
    }
    return u.f;
}

// 0x80135F44 (308 bytes): x_round__Fff
float x_round__Fff(float x, float y) {
    float q = x / y;
    if (q < 0.0f) {
        float r = x_floor__Ff(q - 0.5f);
        x -= x - r * y;
    } else {
        float r = x_round_floor_inline(q + 0.5f);
        x -= x - r * y;
    }
    return x;
}

struct Vec3Clip {
    float x, y, z;
};

static inline float SafeDivide(float a, float b) {
    if (b < 0.001f && b > -0.001f) return 0.5f;
    return a / b;
}

// 0x80136078 (468 bytes): PolyInView__4viewFP7vector3iR7vector3RfR7vector3RfR7vector3RfR7vector3RfR7vector3RfR7vector3Rf — clip polygon against plane (nx,ny,nz,d).
int PolyInView__4viewFP7vector3iR7vector3RfR7vector3RfR7vector3RfR7vector3RfR7vector3RfR7vector3Rf(Vec3Clip* dst, int* dstCount, const Vec3Clip* src, int srcCount, float nx, float ny, float nz, float d) {
    int outCount = 0;
    int clipped = 0;
    *dstCount = 0;
    if (srcCount == 0) {
        return 0;
    }
    const Vec3Clip* prev = &src[srcCount - 1];
    int prevIn = ((prev->x * nx + prev->y * ny + prev->z * nz + d) >= 0.0f);
    for (int i = 0; i < srcCount; i++) {
        const Vec3Clip* cur = &src[i];
        int curIn = ((cur->x * nx + cur->y * ny + cur->z * nz + d) >= 0.0f);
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
            int inside0 = !(d0 < 0.0f);
            int outside1 = d1 < 0.0f;
            if (inside0 == outside1) {
                d1 = d0 - d1;
                d1 = SafeDivide(d0, d1);
                out->x = prev->x + d1 * (cur->x - prev->x);
                out->y = prev->y + d1 * (cur->y - prev->y);
                out->z = prev->z + d1 * (cur->z - prev->z);
            }
        }
        prev = cur;
        prevIn = curIn;
    }
    *dstCount = outCount;
    return clipped;
}
extern "C" {
double s_PosInf64Bits = 1e999;  // infinity
float s_PosInf32Bits = 1e39f;   // infinity
float SignArray_750[] = {0.0f, 3.1415927f, 0.0f, -3.1415927f};
}

// 0x8013624C (60 bytes): __sinit_x_math_cpp — static initializer guarded by a2==0xFFFF
// and a1!=0: copy s_PosInf64Bits (double) and s_PosInf32Bits (float) to .bss.
void __sinit_x_math_cpp(int a1, int a2) {
    if (a2 == 0xFFFF) {
        if (a1 != 0) {
            double d = s_PosInf64Bits;
            float f = s_PosInf32Bits;
            s_PosInf64 = d;
            s_PosInf32 = f;
        }
    }
}

// 0x80136288 (100 bytes): x_sqrt__Ff
float x_sqrt__Ff(float x) {
    if (x <= 0.0f) return 0.0f;
    return PairedSqrtEstimate(x);
}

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
        r = 0.0f;
        if (x < r) {
            r = -1.0f;
        }
    } else {
        bits = 23 - bits;
        while (bits > 15) {
            *p-- = 0;
            bits -= 16;
        }
        if (bits > 0) {
            *p &= kFractionMasks[bits];
        }
        if (x < 0.0f && u.f != x) {
            u.f = (float)((double)u.f - 1.0);
        }
        r = u.f;
    }
    return r;
}

// Constants of a helper that the original linker dropped as unused.
extern const float lbl_802714A0 = 0.0f;

// 0x801363AC (44 bytes): x_log10__Ff — x_log(x) * log10(e).
float x_log10__Ff(float x) {
    return x_log__Ff(x) * 0.4342945f;
}

// Constants of a float log2 that the original linker dropped as unused.
extern const float lbl_802714A8 = 1.442695f;

// 0x801363D8 (152 bytes): x_floor__Fd — double floor via 2^52 rounding trick.
double x_floor__Fd(double x) {
    if (x != x) {
        return x;
    }
    double big = 4503599627370496.0;
    if (x >= big) {
        return x;
    }
    if (x < 0.0) {
        x = -x;
        if (x != x || x >= big) {
            return -x;
        }
        double d = (x + big) - big;
        if (x > d) {
            return -(d + 1.0);
        }
        return -d;
    }
    double d = (x + big) - big;
    if (x < d) {
        return d - 1.0;
    }
    return d;
}

union FrexpBits {
    double d;
    struct {
        unsigned int sign : 1;
        unsigned int exp : 11;
        unsigned int mant_hi : 20;
        unsigned int mant_lo : 32;
    } f;
};

// Constants of the double ceil, log10, log2 and one more helper that the original linker dropped as unused.
extern const double lbl_802714C8 = 4503599627370496.0;
extern const double lbl_802714D0 = 0.0;
extern const double lbl_802714D8 = 1.0;
extern const double lbl_802714E0 = 0.4342944819032518;
extern const double lbl_802714E8 = 1.442695041;
extern const double lbl_802714F0 = 0.0;
extern const double lbl_802714F8 = 4503599627370496.0;

// 0x80136470 (92 bytes): x_frexp__FdPi — double frexp(x, exp).
double x_frexp__FdPi(double x, int* exp) {
    if (x != 0.0) {
        FrexpBits b;
        b.d = x;
        int e = (int)b.f.exp - 0x3fe;
        b.f.exp = 0x3fe;
        *exp = e;
        return b.d;
    }
    *exp = 0;
    return 0.0;
}

// Constants of two helpers that the original linker dropped as unused.
extern const double lbl_80271508 = 0.0;
extern const double lbl_80271510 = 0.0;
extern const double lbl_80271518 = 4503599627370496.0;

// 0x801364CC (76 bytes): x_1oversqrt__Ff — zero is replaced by 0.001.
float x_1oversqrt__Ff(float x) {
    if (x == 0.0f) x = 0.001f;
    return PairedInvSqrt(x);
}

// Constants of a helper that the original linker dropped as unused.
extern const float lbl_80271530 = 0.0f;

// 0x80136518 (44 bytes): x_cos__Ff — x_sin(x + PI/2).
float x_cos__Ff(float x) {
    return x_sin__Ff(x + 1.5707964f);
}

// 0x80136544 (52 bytes): x_tan__Ff — x_sincos(x, &s, &c); return s / c.
float x_tan__Ff(float x) {
    float s, c;
    x_sincos__FfRfRf(x, &s, &c);
    return s / c;
}

// 0x80136578 (44 bytes): x_acos__Ff — PI/2 - x_asin(x).
float x_acos__Ff(float x) {
    return 1.5707964f - x_asin__Ff(x);
}

// 0x801365A4 (176 bytes): x_atan__Ff — range-reduced minimax polynomial for atan(x).
float x_atan__Ff(float x) {
    float sign = (x < 0.0f) ? -1.0f : 1.0f;
    float ax = x * sign;
    float z = (ax - 1.0f) / (ax + 1.0f);
    float z2 = z * z;
    float r = z2 * -0.004054058f + 0.02186123f;
    r = r * z2 - 0.055909887f;
    r = r * z2 + 0.09642004f;
    r = r * z2 - 0.13908534f;
    r = r * z2 + 0.19946536f;
    r = r * z2 - 0.33329856f;
    r = r * z2 + 0.99999934f;
    r = r * z + 0.7853982f;
    return r * sign;
}

// 0x80136654 (184 bytes): x_ModAngle__Ff — normalize angle to [0, 2*PI).
float x_ModAngle__Ff(float a) {
    if (a > 25.132742f || a < -25.132742f) {
        float two_pi = 6.2831855f;
        a = x_fmod__Fff(a, two_pi);
        if (a < 0.0f) {
            a += two_pi;
        }
    } else {
        while (a >= 6.2831855f) {
            a -= 6.2831855f;
        }
        while (a < 0.0f) {
            a += 6.2831855f;
        }
    }
    return a;
}

// 0x8013670C (216 bytes): x_ModAngle2__Ff — normalize angle to [-PI, PI).
float x_ModAngle2__Ff(float a) {
    float v = a + 3.1415927f;
    if (v > 25.132742f || v < -25.132742f) {
        float two_pi = 6.2831855f;
        float t = x_fmod__Fff(v, two_pi);
        if (t < 0.0f) {
            t += two_pi;
        }
        v = t;
    } else {
        while (v >= 6.2831855f) {
            v -= 6.2831855f;
        }
        while (v < 0.0f) {
            v += 6.2831855f;
        }
    }
    return v - 3.1415927f;
}

// 0x801367E4 (220 bytes): x_MinAngleDiff__Fff — shortest signed angle diff.
float x_MinAngleDiff__Fff(float a, float b) {
    float v = (a - b) + 3.1415927f;
    if (v > 25.132742f || v < -25.132742f) {
        float two_pi = 6.2831855f;
        float t = x_fmod__Fff(v, two_pi);
        if (t < 0.0f) {
            t += two_pi;
        }
        v = t;
    } else {
        while (v >= 6.2831855f) {
            v -= 6.2831855f;
        }
        while (v < 0.0f) {
            v += 6.2831855f;
        }
    }
    return v - 3.1415927f;
}

// 0x801368C0 (44 bytes): _GLOBAL__I_x_math_cpp — wrapper: __sinit_x_math_cpp(1, 0xFFFF).
void _GLOBAL__I_x_math_cpp() {
    __sinit_x_math_cpp(1, 0xFFFF);
}
}

extern "C" {
double s_PosInf64;
float s_PosInf32;
}

// Constants of functions that the original linker removed; nothing reads them.
extern "C" {
extern const float lbl_802715A4 = 0.0f;
extern const float lbl_802715A8 = 0.001f;
extern const float lbl_802715AC = -0.001f;
extern const float lbl_802715B0 = 0.5f;
extern const float lbl_802715B4 = 0.001f;
extern const float lbl_802715B8 = -0.001f;
extern const float lbl_802715BC = 0.0f;
extern const float lbl_802715C0 = 0.0001f;
extern const float lbl_802715C4 = 0.0f;
}

// INFERRED: nothing reads it; retail leaves room for it here
int lbl_8030AD34[5];
