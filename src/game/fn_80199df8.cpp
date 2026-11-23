// Vexx GJXP51: self-returning initializer; register-copy recovery, 2026-11-19.
extern "C" {
extern const float lbl_8027D248;
extern const float lbl_8027D24C;
extern const float lbl_8027D250;
extern const float lbl_8027D254;
extern const float lbl_8027D258;
extern const float lbl_8027D25C;
extern const float lbl_8027D260;
extern const float lbl_8027D264;
extern const float lbl_8027D268;

void* fn_80199DF8(void* self) {
    float* p = static_cast<float*>(self);
    p[0] = lbl_8027D248;
    p[1] = lbl_8027D24C;
    p[2] = lbl_8027D250;
    p[3] = lbl_8027D254;
    p[4] = lbl_8027D258;
    p[5] = lbl_8027D25C;
    p[6] = lbl_8027D260;
    p[7] = lbl_8027D264;
    p[8] = lbl_8027D268;
    return self;
}
}
