// NONMATCHING: 240/244 instructions (+16 bytes)
// BLOCKER: codegen
// NOTES: fn_8019cdcc | 240 B vs 244 B | one missing `addi` pointer materialisation; compiler reuses one vector-base poi

extern "C" {
extern const float lbl_8027D7D8;
extern const float lbl_8027D7DC;
extern char lbl_802B68B8[];

void fn_8019B7D4(void* self);

void* fn_8019CDCC(void* selfv)
{
    char* self = static_cast<char*>(selfv);

    fn_8019B7D4(self);

    const float initial = lbl_8027D7D8;
    const float zero = lbl_8027D7DC;

    *(void**)(self + 0x260) = lbl_802B68B8;
    *(int*)(self + 0x2C8) = 1;
    *(int*)(self + 0x2A8) = 4;
    *(float*)(self + 0x298) = initial;
    *(int*)(self + 0x29C) = 0;
    *(int*)(self + 0x2A0) = 0;
    *(int*)(self + 0x2A4) = 4;
    *(int*)(self + 0x2AC) = 0;
    *(int*)(self + 0x2B0) = 0;
    *(int*)(self + 0x2C4) = 0;
    *(int*)(self + 0x2CC) = 0;
    *(int*)(self + 0x35C) = 0;
    *(float*)(self + 0x294) = zero;
    *(int*)(self + 0x354) = 0;
    *(int*)(self + 0x358) = 0;
    *(float*)(self + 0x288) = zero;
    *(float*)(self + 0x28C) = zero;
    *(float*)(self + 0x290) = zero;

    float* vec = reinterpret_cast<float*>(self + 0x2D0);
    vec[0] = zero;
    vec[2] = zero;
    vec[1] = zero;
    vec = reinterpret_cast<float*>(self + 0x2DC);
    vec[0] = zero;
    vec[2] = zero;
    vec[1] = zero;

    char* entry = self + 0x344;
    for (int i = 0; i < 4; i++) {
        *(int*)(entry - 0x30) = 0;
        *(int*)(entry - 0x20) = 0;
        *(float*)(entry - 0x40) = initial;
        *(int*)(entry - 0x50) = -1;
        *(int*)(entry - 0x10) = 0;
        *(int*)(entry - 0x90) = 0;
        *(int*)(entry) = 0;
        entry += 4;
    }

    return self;
}
}
