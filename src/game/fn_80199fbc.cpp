// Vexx GJXP51: self-returning initializer; register-copy recovery, 2026-11-19.
extern "C" {
extern const float lbl_8027D2C4;
extern const float lbl_8027D2C8;
extern const float lbl_8027D2CC;
extern const float lbl_8027D2D0;
extern const float lbl_8027D2D4;
extern const float lbl_8027D2D8;
extern const float lbl_8027D2DC;
extern const float lbl_8027D2E0;
extern const float lbl_8027D2E4;

void* fn_80199FBC(void* self) {
    float* p = static_cast<float*>(self);
    p[0] = lbl_8027D2C4;
    p[1] = lbl_8027D2C8;
    p[2] = lbl_8027D2CC;
    p[3] = lbl_8027D2CC;
    p[4] = lbl_8027D2D0;
    p[5] = lbl_8027D2D4;
    p[6] = lbl_8027D2D8;
    p[7] = lbl_8027D2D8;
    p[8] = lbl_8027D2DC;
    p[9] = lbl_8027D2E0;
    p[10] = lbl_8027D2E4;
    return self;
}
}
