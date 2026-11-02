#include "audio_internal.hpp"

extern "C" {

int fn_8001B09C(u32 ch, u32 param) {
    u8* p = &lbl_80300F00[ch * 0x110];
    *(p + 0x94) = 0xf1;
    *(p + 0x95) = (u8)(param >> 17);
    *(p + 0x96) = (u8)(param >> 8);

    *(s32*)(p + 0xa0) = 3;
    *(s32*)(p + 0xa4) = -1;
    *(s32*)(p + 0xa8) = 3;

    int res = fn_8001AC98(ch, 0, 0);
    if (res == -1) return 0;
    if (res < 0) return res;

    if (fn_800258A0(ch, p + 0x94, *(s32*)(p + 0xa0), 1) == 0) {
        *(u32*)(p + 0xcc) = 0;
        fn_800262C4(ch);
        fn_80026984(ch);
        return -3;
    }

    return 0;
}

}
