// Vexx GJXP51: self-returning initializer; register-copy recovery, 2026-11-19.
extern "C" {
extern const float lbl_8027D26C;
extern const float lbl_8027D270;
extern const float lbl_8027D274;
extern const float lbl_8027D278;
extern const float lbl_8027D27C;
extern const float lbl_8027D280;
extern const float lbl_8027D284;
extern const float lbl_8027D288;
extern const float lbl_8027D28C;

void* fn_80199E7C(void* self) {
    float* p = static_cast<float*>(self);
    p[0] = lbl_8027D26C;
    p[1] = lbl_8027D270;
    p[2] = lbl_8027D274;
    p[3] = lbl_8027D278;
    p[4] = lbl_8027D27C;
    p[5] = lbl_8027D270;
    p[6] = lbl_8027D280;
    p[7] = lbl_8027D284;
    p[8] = lbl_8027D288;
    p[9] = lbl_8027D28C;
    return self;
}
}
