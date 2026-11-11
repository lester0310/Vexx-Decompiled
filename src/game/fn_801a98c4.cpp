// Vexx (GJXP51) - Span Area 1: fn_801a98c4
// Address: 0x801A98C4 - 0x801A9928 (size 0x64)
// Symbol: fn_801A98C4 (fn_801A98C4)



extern "C" {
extern const float lbl_80280548;
extern const float lbl_8028054C;
extern const float lbl_80280550;
int x_rand__Fv(void);

float fn_801A98C4(void) {
    float randomValue = (float)x_rand__Fv();
    float unitValue = randomValue * lbl_80280548;
    return unitValue * lbl_8028054C + lbl_80280550;
}
}
