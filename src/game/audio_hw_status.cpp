#include "audio_internal.hpp"

extern "C" {

int fn_8001B36C(u32 ch) {
    if (ch >= 2) {
        return -0x80;
    }
    return *(s32*)(&lbl_80300F00[ch * 0x110 + 4]);
}

}
