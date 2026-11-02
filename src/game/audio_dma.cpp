#include "audio_internal.hpp"

extern "C" {

void fn_80018810(void) {
    lbl_80320304 = 1;
}

void fn_8001881C(void) {
    if (lbl_803202F4 == 2) {
        lbl_803202F4 = 0;
        x_GetTimerTicks__Fv();
        u32 dt = (0 - lbl_803202FC) >> 2;
        fn_80018620(dt);
    } else {
        lbl_803202F4 = 1;
    }
}

void fn_80018874(void) {
    lbl_80320308 = 1;
}

void fn_80018880(void) {
    *(u32*)(&lbl_802EB2A0[0x7c4]) = (u32)&lbl_8029E6A0[0];
    *(u32*)(&lbl_802EB2A0[0x7c8]) = lbl_8031FE50;
    *(u32*)(&lbl_802EB2A0[0x7cc]) = 0;
    *(u32*)(&lbl_802EB2A0[0x7d0]) = (u32)&lbl_802EB2A0[0x808];
    *(u32*)(&lbl_802EB2A0[0x7d4]) = 0x2000;
    *(u32*)(&lbl_802EB2A0[0x7d8]) = 0;
    *(u16*)(&lbl_802EB2A0[0x7dc]) = 0x10;
    *(u16*)(&lbl_802EB2A0[0x7de]) = 0x30;
    *(u32*)(&lbl_802EB2A0[0x7e0]) = (u32)fn_80018810;
    *(u32*)(&lbl_802EB2A0[0x7e4]) = (u32)fn_8001881C;
    *(u32*)(&lbl_802EB2A0[0x7e8]) = (u32)fn_80018874;
    *(u32*)(&lbl_802EB2A0[0x7ec]) = 0;
    *(u32*)(&lbl_802EB2A0[0x7bc]) = 0;
    lbl_80320304 = 0;
    lbl_80320308 = 0;

    if (fn_80020B1C() == 0) {
        fn_80020A64();
    }
    fn_80020BBC(&lbl_802EB2A0[0x7b8]);
    while (lbl_80320304 == 0) {
        // wait
    }
}

}
