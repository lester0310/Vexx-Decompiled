
extern "C" {
extern const float lbl_8027D214;
extern const float lbl_8027D218;
extern const float lbl_8027D21C;
extern const float lbl_8027D220;

struct S {
    float f0, f4, f8, fc, f10, f14, f18;
};

S* fn_80199D2C(S* r3) {
    float f0 = lbl_8027D214;
    float f18 = lbl_8027D218;
    float f10 = lbl_8027D21C;
    float f14 = lbl_8027D220;
    r3->f0 = f0;
    r3->f10 = f10;
    r3->f14 = f14;
    r3->f18 = r3->fc = r3->f8 = r3->f4 = f18;
    return r3;
}
}
