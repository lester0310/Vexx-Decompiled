// NONMATCHING: 148/144 instructions (-16 bytes)
// BLOCKER: register-matrix
// NOTES: fn_801981dc | 36 (0x90) | 35/36 | 0x50 extra `mr r0,r3`; result kept in r0, retail uses r4 | 4 register matrix

extern "C" {
extern const float lbl_8027CF34;
int fn_80183AE4();
void fn_800D5944(void*, int);
float x_frand(float, float);

int fn_801981DC(char* p, float dt) {
    if (*(int*)(p + 0x26c) == 0) {
        return 0;
    }
    if (*(unsigned int*)(p + 0xa3c) > 1) {
        return 0;
    }
    float v = *(float*)(p + 0x270) - dt;
    *(float*)(p + 0x270) = v;
    if (v <= lbl_8027CF34) {
        *(int*)(p + 0xa3c) = fn_80183AE4();
        fn_800D5944(p, *(int*)(p + 0xa3c));
        *(int*)(p + 0xf54) = 0;
        *(float*)(p + 0x270) = x_frand(*(float*)(p + 0x4fc),
                                       *(float*)(p + 0x500));
    }
    return 0;
}
}
