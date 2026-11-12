// NONMATCHING: 180/184 instructions (+16 bytes)
// BLOCKER: register-matrix
// NOTES: fn_80199f04 | FAIL size 180/184 | 0 | constant-pool load matrix reordered (lis/register assignment)

extern "C" {
extern const float lbl_8027D290;
extern const float lbl_8027D294;
extern const float lbl_8027D298;
extern const float lbl_8027D29C;
extern const float lbl_8027D2A0;
extern const float lbl_8027D2A4;
extern const float lbl_8027D2A8;
extern const float lbl_8027D2AC;
extern const float lbl_8027D2B0;
extern const float lbl_8027D2B4;
extern const float lbl_8027D2B8;
extern const float lbl_8027D2BC;
extern const float lbl_8027D2C0;

void fn_80199F04(float* p) {
    p[0] = lbl_8027D290;
    p[1] = lbl_8027D294;
    p[2] = lbl_8027D298;
    p[3] = lbl_8027D29C;
    p[4] = lbl_8027D2A0;
    p[5] = lbl_8027D2A4;
    p[6] = lbl_8027D2A8;
    p[7] = lbl_8027D2AC;
    p[8] = lbl_8027D2B0;
    p[9] = lbl_8027D2B4;
    p[10] = lbl_8027D2B8;
    p[11] = lbl_8027D2BC;
    p[12] = lbl_8027D2C0;
    p[13] = lbl_8027D2A0;
}
}
