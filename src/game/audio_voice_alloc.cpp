#include "audio_internal.hpp"

extern "C" {

void fn_80018C84(void) {
    int val = fn_80032A14();
    lbl_80320300 = 0;
    fn_8014E550();
    fn_80020B6C();
    while (fn_80020BAC() != 0) {
        // spin
    }
    fn_80020B24();
    fn_80032A3C(val);
}

void fn_80018CD8(void (*cb)(void)) {
    lbl_80320300 = cb;
}

void* fn_80018CE0(void) {
    return &lbl_802EFAC0[0];
}

}
