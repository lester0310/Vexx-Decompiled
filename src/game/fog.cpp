// Vexx (GJXP51) - fog
// Address: 0x80125B3C - 0x8012658C, 22 functions.

extern "C" {
extern void fn_80231544(void*);
extern void __builtin_delete(void*);
extern const float lbl_8026EABC;

struct FogRGBA {
    unsigned char r, g, b, a;

    FogRGBA(unsigned char red, unsigned char green, unsigned char blue, unsigned char alpha) {
        r = red;
        a = alpha;
        g = green;
        b = blue;
    }
};

// 0x80125B3C (220 bytes): convert normalized fog channels to an opaque color.
FogRGBA fn_80125B3C(const void* self) {
    const float* channels = (const float*)self;
    int r = (int)(channels[5] * lbl_8026EABC);
    int g = (int)(channels[6] * lbl_8026EABC);
    int b = (int)(channels[7] * lbl_8026EABC);
    return FogRGBA(r < 0 ? 0 : r > 255 ? 255 : r,
                   g < 0 ? 0 : g > 255 ? 255 : g,
                   b < 0 ? 0 : b > 255 ? 255 : b, 255);
}
extern int GetProperty__15CTextFileParserFPvPC9CProperty(void*, void*, void*);
extern char lbl_8026EAD8[];
extern char lbl_8026EB28[];

struct FogColorVec {
    float r, g, b;
};

struct FogColorProps {
    int f00;
    float f04, f08, f0c;
    int color;
    FogColorVec colorVec;
    float rate;
    float f24, f28, f2c;
    int activeColor;
};

struct FogParserVtable {
    char pad[368];
    short thisOffset;
    short index;
    int (*getColor)(void*, void*, int*);
};

struct FogParser {
    FogParserVtable* vtable;
};

// Packed colour, stored low byte first.
struct FogPackedColor {
    unsigned char a, b, g, r;

    FogPackedColor(unsigned char red, unsigned char green, unsigned char blue, unsigned char alpha) {
        r = red;
        g = green;
        b = blue;
        a = alpha;
    }
};

static inline void unpack_fog_color(FogColorVec* out, unsigned int color) {
    out->r = (color >> 24) / 255.0f;
    out->g = ((color >> 16) & 0xff) / 255.0f;
    out->b = ((color >> 8) & 0xff) / 255.0f;
}

// 0x80125C18 (340 bytes): fn_80125C18
int fn_80125C18(void* self, void* parserArg) {
    FogColorProps* props = (FogColorProps*)self;
    FogParser* parser = (FogParser*)parserArg;
    int handled = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, props, lbl_8026EAD8) != 0) {
        props->f24 = props->f08;
        props->f28 = props->f0c;
        props->f2c = props->f04;
        handled = 1;
    } else {
        int value;
        if (parser->vtable->getColor((char*)parser + parser->vtable->thisOffset, lbl_8026EB28, &value) != 0) {
            unsigned int bits = value;
            FogPackedColor packed(bits >> 24, bits >> 16, bits >> 8, bits);
            props->color = *(int*)&packed;
            unpack_fog_color(&props->colorVec, props->color);
            props->activeColor = props->color;
            handled = 1;
        }
    }
    return handled;
}
extern void* _g_pFogManager;

struct FogManagerView {
    int pad[17];
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void SetFog(float nearDist, float farDist, float density);
};

struct FogSettings {
    float f0;
    float density;
    float nearDist;
    float farDist;
};

static inline float clamp_fog_density(float value, float low, float high) {
    return value <= low ? low : (value >= high ? high : value);
}

static inline float fog_far_distance(float nearDist, float farDist, float density) {
    if (density > 0.01f) {
        farDist = nearDist + (farDist - nearDist) / density;
    }
    return farDist;
}

// 0x80125D6C (232 bytes): ApplyDistanceFogSettings__4CFogCFv — clamp density
// to [lbl_8026EB3C, lbl_8026EB40] and dispatch virtual fog-range call on
// _g_pFogManager->vtable[+64/+68].
void ApplyDistanceFogSettings__4CFogCFv(void* self) {
    const FogSettings* fog = (const FogSettings*)self;
    FogManagerView* manager = (FogManagerView*)_g_pFogManager;
    if (manager != 0) {
        float clamped = clamp_fog_density(fog->density, 0.0f, 1.0f);
        float density = fog->density;
        if (clamped == 1.0f || clamped < 0.01f) {
            manager->SetFog(fog->nearDist, fog->farDist, clamped);
        } else {
            manager->SetFog(fog->nearDist,
                            fog_far_distance(fog->nearDist, fog->farDist, density), density);
        }
    }
}
}

struct FogColorArg {
    int value;
    FogColorArg(int v) : value(v) {}
    FogColorArg(const FogColorArg& other) : value(other.value) {}
};

// Same channels as FogRGBA, but alpha is stored first.
struct FogOpaqueColor {
    unsigned char r, g, b, a;

    FogOpaqueColor(unsigned char red, unsigned char green, unsigned char blue, unsigned char alpha) {
        a = alpha;
        r = red;
        g = green;
        b = blue;
    }
};
extern "C" FogColorVec fog_color_to_vec(const FogColorArg&) __asm__("fn_8022B8E0");

static inline float fog_abs(float value) {
    if (value < 0.0f) {
        value = -value;
    }
    return value;
}

static inline FogOpaqueColor pack_fog_color(const FogColorVec& v) {
    return FogOpaqueColor((unsigned char)(int)(v.r * 255.99f), (unsigned char)(int)(v.g * 255.99f),
                          (unsigned char)(int)(v.b * 255.99f), 255);
}

extern "C" {
// 0x80125E54 (796 bytes): fn_80125E54
void fn_80125E54(void* self) {
    FogColorProps* fog = (FogColorProps*)self;
    if (fog->f08 != fog->f24) {
        fog->f08 += (fog->f24 - fog->f08) * fog->rate;
        if (fog_abs(fog->f08 - fog->f24) <= 0.1f) {
            fog->f08 = fog->f24;
        }
    }
    if (fog->f0c != fog->f28) {
        fog->f0c += (fog->f28 - fog->f0c) * fog->rate;
        if (fog_abs(fog->f0c - fog->f28) <= 0.1f) {
            fog->f0c = fog->f28;
        }
    }
    if (fog->f04 != fog->f2c) {
        fog->f04 += (fog->f2c - fog->f04) * fog->rate;
        if (fog_abs(fog->f04 - fog->f2c) <= 0.1f) {
            fog->f04 = fog->f2c;
        }
    }
    if ((fog->color & ~255) != (fog->activeColor & ~255)) {
        FogColorVec target = fog_color_to_vec(FogColorArg(fog->activeColor));
        FogColorVec current = fog->colorVec;
        current.r += (target.r - current.r) * fog->rate;
        current.g += (target.g - current.g) * fog->rate;
        current.b += (target.b - current.b) * fog->rate;
        // Retail tests the red channel three times.
        if (fog_abs(current.r - target.r) <= 0.001f && fog_abs(current.r - target.r) <= 0.001f &&
            fog_abs(current.r - target.r) <= 0.001f) {
            fog->color = fog->activeColor;
            unpack_fog_color(&fog->colorVec, fog->color);
        } else {
            fog->colorVec = current;
            *(FogOpaqueColor*)&fog->color = pack_fog_color(current);
        }
    }
}
extern const float lbl_8026EB74;
extern const float lbl_8026EB78;
extern const float lbl_8026EB7C;
extern const float lbl_8026EB80;

// 0x80126170 (164 bytes): fn_80126170 — ctor initializing float defaults,
// normalizing vec3 at +0x14 via fn_80231544, and storing fn_80125B3C result to +0x30/+0x10.
void* fn_80126170(void* self) {
    float* fp = (float*)self;
    int* ip = (int*)self;
    ip[0] = 0;
    fp[1] = lbl_8026EB74;
    fp[2] = lbl_8026EB78;
    fp[3] = lbl_8026EB7C;
    fp[9] = lbl_8026EB78;
    fp[10] = lbl_8026EB78;
    fp[11] = lbl_8026EB78;
    fp[8] = lbl_8026EB80;
    float* sub = fp + 5;
    sub[0] = lbl_8026EB74;
    sub[1] = lbl_8026EB74;
    sub[2] = lbl_8026EB74;
    fn_80231544(sub);
    FogRGBA color = fn_80125B3C(self);
    int v = *(int*)&color;
    ip[4] = v;
    ip[12] = v;
    return self;
}

// 0x80126214 (40 bytes): fn_80126214 — conditional delete: if the flag's low
// bit is set, delete self (retail: andi. r4,1; beq; bl __builtin_delete).
void fn_80126214(void* self, unsigned int flags) {
    if (flags & 1) {
        __builtin_delete(self);
    }
}

// 0x8012623C (8 bytes): SetFlags__4CFogFUi — CFog::SetFlags(unsigned): stw r4, 0(r3)
void SetFlags__4CFogFUi(void* self, unsigned int flags) {
    *(unsigned int*)self = flags;
}

// 0x80126244 (12 bytes): fn_80126244 — stfs f1, 0x2c(r3); stfs f1, 0x4(r3)
// volatile keeps retail's store order (compiler reordered the disjoint stores).
void fn_80126244(void* self, float value) {
    *(volatile float*)((char*)self + 0x2c) = value;
    *(volatile float*)((char*)self + 0x4) = value;
}

// 0x80126250 (8 bytes): fn_80126250 — stfs f1, 0x2c(r3)
void fn_80126250(void* self, float value) {
    *(float*)((char*)self + 0x2c) = value;
}

// 0x80126258 (20 bytes): fn_80126258 — stfs f1,0x24; f2,0x28; f1,0x8; f2,0xc
// volatile keeps retail's store order.
void fn_80126258(void* self, float a, float b) {
    *(volatile float*)((char*)self + 0x24) = a;
    *(volatile float*)((char*)self + 0x28) = b;
    *(volatile float*)((char*)self + 0x8) = a;
    *(volatile float*)((char*)self + 0xc) = b;
}

// 0x8012626C (12 bytes): fn_8012626C — stfs f2, 0x28(r3); stfs f1, 0x24(r3)
// volatile keeps retail's store order.
void fn_8012626C(void* self, float a, float b) {
    *(volatile float*)((char*)self + 0x28) = b;
    *(volatile float*)((char*)self + 0x24) = a;
}

// 0x80126278 (92 bytes): fn_80126278 — set all three floats at self+20/24/28,
// normalize via fn_80231544, then fn_80125B3C writes a word stored to +48 and +16.
void fn_80126278(void* self, float a, float b, float c) {
    char* s = (char*)self;
    char* base = s + 20;
    *(float*)base = a;
    *(float*)(base + 4) = b;
    *(float*)(base + 8) = c;
    fn_80231544(base);
    FogRGBA color = fn_80125B3C(self);
    int v = *(int*)&color;
    *(volatile int*)(s + 48) = v;
    *(volatile int*)(s + 16) = v;
}

// 0x801262D4 (12 bytes): fn_801262D4 — lwz r0, 0(r4); stw r0, 0x30(r3)
void fn_801262D4(void* self, const void* source) {
    *(int*)((char*)self + 0x30) = *(const int*)source;
}

// 0x801262E0 (100 bytes): fn_801262E0 — set float at self+20, preserving +24/+28.
void fn_801262E0(void* self, float a) {
    char* s = (char*)self;
    float keep24 = *(volatile float*)(s + 24);
    float keep28 = *(volatile float*)(s + 28);
    char* base = s + 20;
    *(volatile float*)base = a;
    *(volatile float*)(base + 4) = keep24;
    *(volatile float*)(base + 8) = keep28;
    fn_80231544(base);
    FogRGBA color = fn_80125B3C(self);
    int v = *(int*)&color;
    *(volatile int*)(s + 48) = v;
    *(volatile int*)(s + 16) = v;
}

// 0x80126344 (92 bytes): fn_80126344 — set float at self+24, preserving +28.
void fn_80126344(void* self, float a) {
    char* s = (char*)self;
    char* base = s + 20;
    float* ptr = (float*)base;
    float x = *(float*)(s + 20);
    float y = a;
    float z = *(float*)(s + 28);
    ptr[0] = x;
    ptr[1] = y;
    ptr[2] = z;
    fn_80231544(base);
    FogRGBA color = fn_80125B3C(self);
    int v = *(int*)&color;
    *(volatile int*)(s + 48) = v;
    *(volatile int*)(s + 16) = v;
}

// 0x801263A0 (92 bytes): fn_801263A0 — set float at self+28, preserving +24.
void fn_801263A0(void* self, float a) {
    char* s = (char*)self;
    char* base = s + 20;
    float* ptr = (float*)base;
    float x = *(float*)(s + 20);
    float y = *(float*)(s + 24);
    float z = a;
    ptr[0] = x;
    ptr[1] = y;
    ptr[2] = z;
    fn_80231544(base);
    FogRGBA color = fn_80125B3C(self);
    int v = *(int*)&color;
    *(volatile int*)(s + 48) = v;
    *(volatile int*)(s + 16) = v;
}

// 0x801263FC (140 bytes): Apply__4CFogCFv — unpack 3 flag bits to _g_pFogManager
// (+0x20/+0x24/+0x28), call ApplyDistanceFogSettings, then virtual-call
// _g_pFogManager->vtable[+0x48/+0x4c] with &color.
void Apply__4CFogCFv(void* self) {
    int* fm = (int*)_g_pFogManager;
    if (fm != 0) {
        unsigned int flags = *(unsigned int*)self;
        fm[8] = flags & 1;
        fm[9] = (flags >> 1) & 1;
        fm[10] = (flags >> 2) & 1;
    }
    ApplyDistanceFogSettings__4CFogCFv(self);
    char* fm2 = (char*)_g_pFogManager;
    if (fm2 != 0) {
        int col = *(int*)((char*)self + 16);
        char* vt = *(char**)(fm2 + 68);
        short delta = *(short*)(vt + 72);
        void (*fn)(void*, int*) = *(void (**)(void*, int*))(vt + 76);
        fn(fm2 + delta, &col);
    }
}
extern float lbl_8026EBB0;
extern int lbl_802B1528[];

struct ParticleColor {
    signed char r, g, b, a;

    void Set(int red, int green, int blue, int alpha) volatile {
        a = alpha;
        r = red;
        b = blue;
        g = green;
    }
};

struct ParticleVars {
    float f00, f04, f08, f0c;
    int i10, i14, i18;
    ParticleColor startColor;
    int i20, i24, i28, i2c;
    float f30, f34, f38, f3c;
    ParticleColor endColor;
    void* vtable;
};

// 0x80126488 (136 bytes): fn_80126488 — ctor: install the lbl_802B1528
// singleton at self[0x44], then zero eight floats (lbl_8026EBB0), seven
// int words and six bytes, and set the two flag bytes self[0x1f]/self[0x43]
// to -1. A volatile char base pins the retail store/addi interleave; the
// float is loaded once into an FPR and reused (retail f0). Returns self.
void* fn_80126488(void* self) {
    float zero = lbl_8026EBB0;
    volatile ParticleVars* vars = (volatile ParticleVars*)self;
    vars->vtable = lbl_802B1528;
    vars->f00 = zero;
    vars->f04 = zero;
    vars->f08 = zero;
    vars->f0c = zero;
    vars->startColor.Set(0, 0, 0, -1);
    vars->f3c = zero;
    vars->i20 = 0;
    vars->i24 = 0;
    vars->i28 = 0;
    vars->i2c = 0;
    vars->f30 = zero;
    vars->f34 = zero;
    vars->f38 = zero;
    vars->endColor.Set(0, 0, 0, -1);
    vars->i18 = 0;
    vars->i10 = 0;
    vars->i14 = 0;
    return self;
}
extern float lbl_8026EBB4;
extern float lbl_8026EBB8;

// 0x80126510 (56 bytes): fn_80126510 — store (a, b, c) and 1/(b-a) or 0.
void fn_80126510(void* self, float a, float b, float c) {
    float* p = (float*)self;
    p[2] = c;
    p[0] = a;
    p[1] = b;
    float v;
    if (a != b) {
        v = lbl_8026EBB4 / (b - a);
    } else {
        v = lbl_8026EBB8;
    }
    *(volatile float*)(p + 3) = v;
}

// 0x80126548 (12 bytes): fn_80126548 — lwz r0, 0(r4); stw r0, 0x1c(r3)
void fn_80126548(void* self, const void* source) {
    *(int*)((char*)self + 0x1c) = *(const int*)source;
}

// 0x80126554 (4 bytes): fn_80126554
void fn_80126554() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}

// 0x80126558 (52 bytes): fn_80126558 — self[0x44] = &lbl_802B1528 (.data
// singleton), then conditional delete on flags & 1.
void fn_80126558(void* self, unsigned int flags) {
    ((void**)self)[17] = lbl_802B1528;
    if (flags & 1) {
        __builtin_delete(self);
    }
}
}
