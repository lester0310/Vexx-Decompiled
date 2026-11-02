#include "audio_internal.hpp"

extern "C" {

void fn_80018620(u32 ticks) {
    x_GetTimerTicks__Fv();
    *(u32*)(&lbl_802EB2A0[0x784]) = 0;
    *(u32*)(&lbl_802EB2A0[0x780]) = 0;

    fn_800198AC((void*)ticks);
    fn_80018CEC();
    fn_80017EF8();

    fn_80020A50(0xbabe0180);
    fn_80020A50(ticks);
    fn_800175AC();

    x_GetTimerTicks__Fv();
    fn_80017CA8();
    x_GetTimerTicks__Fv();
    x_GetTimerTicks__Fv();

    if (lbl_80320300 != 0) {
        lbl_80320300();
    }

    x_GetTimerTicks__Fv();
    fn_80017F34(&lbl_802EB2A0[0x500], &lbl_802EB2A0[lbl_803202F0 * 0x280]);
    lbl_803202F0 = (lbl_803202F0 + 1) & 1;
    fn_8014E4B0(&lbl_802EB2A0[lbl_803202F0 * 0x280]);
    x_GetTimerTicks__Fv();
    fn_800191A8();

    void* p = fn_8001A218();
    if (p != 0) {
        u8* dst = (u8*)p;
        u8* src = &lbl_802EB2A0[0x780];
        for (int i = 0; i < 56; ++i) {
            dst[i] = src[i];
        }
    }
}

}
