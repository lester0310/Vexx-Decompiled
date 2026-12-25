// Vexx (GJXP51) - fn_801b42ac
// Address: 0x801B42AC - 0x801B4320 (size 0x74)
// NONMATCHING: 25/29 instructions (112/116 bytes)
// BLOCKER: codegen/scheduling. All 29 instructions are present and match
// semantically; the residual is the Haifa priority decision in block 0
// (see can8D73.TMP.sched). GCC hoists `lfs f31,lbl_80281EE0` ahead of
// `addi r3,self+0x61c`, `addi r4,r1,0x8`, `fadds` and `stfs field[2]`.
// Retail issues `lfs f31` only after `stfs field[2]`, at 0x44 vs 0x34.

extern "C" {
extern const float lbl_80281EE0;
float x_frand__Fff(float min, float max);
const float& max__H1Zf_5x_stdRCX01T1_RCX01(const float& a, const float& b);

void ExitComeOnMode__Q26Bosses5CSumoFv(char *self) {
    float *field = (float *)(self + 0x614);
    float tmp[3];
    float rand_val = x_frand__Fff(-field[1], field[1]);
    field[2] = field[0] + rand_val;
    const float* pZero = &lbl_80281EE0;
    float zero = *pZero;
    tmp[0] = zero;
    field[2] = max__H1Zf_5x_stdRCX01T1_RCX01(field[2], tmp[0]);
    field[3] = zero;
}
}
