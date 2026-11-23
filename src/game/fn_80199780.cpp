// MATCHING: 62/62 instructions (248 B). The body is void, but the retail ABI
// keeps `self` in r3 across the stores; declaring the function as returning
// `char*` and returning `self` reproduces the retail register allocation.

extern "C" {
extern const float lbl_8027D054;
extern const float lbl_8027D058;
extern const float lbl_8027D05C;
extern const float lbl_8027D060;
extern const float lbl_8027D064;
extern const float lbl_8027D068;
extern const float lbl_8027D06C;
extern const float lbl_8027D070;
extern const float lbl_8027D074;
extern const float lbl_8027D078;
extern const float lbl_8027D07C;
extern const float lbl_8027D080;
extern const float lbl_8027D084;
extern const float lbl_8027D088;
extern const float lbl_8027D08C;
extern const float lbl_8027D090;

char* fn_80199780(char* self) {
    float* p = (float*)self;
    p[0] = lbl_8027D054;
    p[1] = lbl_8027D058;
    p[2] = lbl_8027D05C;
    p[3] = lbl_8027D060;
    p[4] = lbl_8027D064;
    p[5] = lbl_8027D068;
    p[6] = lbl_8027D06C;
    p[7] = lbl_8027D070;
    p[8] = lbl_8027D074;
    p[9] = lbl_8027D078;
    p[10] = lbl_8027D07C;
    p[11] = lbl_8027D080;
    p[12] = lbl_8027D084;
    p[13] = lbl_8027D070;
    p[14] = lbl_8027D088;
    p[15] = lbl_8027D08C;
    p[16] = lbl_8027D068;
    p[17] = lbl_8027D070;
    p[18] = lbl_8027D074;
    p[19] = lbl_8027D07C;
    p[20] = lbl_8027D080;
    p[21] = lbl_8027D090;
    return self;
}
}
