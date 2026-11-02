#include "audio_internal.hpp"

extern "C" {

void fn_800185E4(void) {
    lbl_803202E8 = 0;
    lbl_803202D8 = 0;
    lbl_803202DC = (u32)&lbl_802EACA0[0];
    lbl_803202E4 = 1;
}

void fn_80018608(void) {
}

void fn_8001860C(u32 val) {
    if (lbl_803202E8 != val) {
        lbl_803202E8 = val;
    }
}

}
