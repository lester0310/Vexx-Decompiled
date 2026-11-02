#include "audio_internal.hpp"

extern "C" {

void fn_800187A8(void) {
    if (lbl_803202F4 == 0) {
        x_GetTimerTicks__Fv();
    }
    if (lbl_803202F4 == 1) {
        lbl_803202F4 = 0;
        fn_80018620(0);
    } else {
        lbl_803202F4 = 2;
        fn_80020C2C(&lbl_802EBA58[0]);
    }
}

}
