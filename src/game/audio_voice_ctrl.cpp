#include "audio_internal.hpp"

extern "C" {

void fn_80018CEC(void) {
    u32 r5 = lbl_80320310;
    s32 r4 = (s32)(((s64)r5 * 0x66666667LL) >> 38);
    if (r4 > 0x14) r4 = 0x14;
    if (r4 < -0x14) r4 = -0x14;

    if (r4 != 0) {
        *(u32*)(&lbl_802EFAC0[0]) = r5;
        lbl_80320310 -= r4 * 0xa0;
        *(s16*)(&lbl_802EFAC0[0x34]) = (s16)(-r4);
    } else {
        lbl_80320310 = 0;
        *(u32*)(&lbl_802EFAC0[0x30]) = 0;
        *(s16*)(&lbl_802EFAC0[0x34]) = 0;
    }

    fn_80031814(&lbl_802EFAC0[0], 0x36);
}

void fn_800190E4(void) {
    lbl_80320330 = 0;
    lbl_8032032C = 0;
    lbl_80320328 = 0;
    lbl_80320324 = 0;
    lbl_80320320 = 0;
    lbl_8032031C = 0;
    lbl_80320318 = 0;
    lbl_80320314 = 0;
    lbl_80320310 = 0;
}

void fn_80019110(void) {
}

void fn_80019114(const u8* src) {
    lbl_80320310 += *(const s16*)(src + 0x52);
    lbl_8032031C += *(const s16*)(src + 0x54);
    lbl_80320328 += *(const s16*)(src + 0x56);
    lbl_80320314 += *(const s16*)(src + 0x58);
    lbl_80320320 += *(const s16*)(src + 0x5a);
    lbl_8032032C += *(const s16*)(src + 0x5c);
    lbl_80320318 += *(const s16*)(src + 0x5e);
    lbl_80320324 += *(const s16*)(src + 0x60);
    lbl_80320330 += *(const s16*)(src + 0x62);
}

u32 fn_800191A8(void) {
    return lbl_80320340;
}

}
