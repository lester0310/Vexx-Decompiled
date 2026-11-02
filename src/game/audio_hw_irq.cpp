#include "audio_internal.hpp"

extern "C" {

int fn_8001B4EC(u32 ch) {
    u8* p = &lbl_80300F00[ch * 0x110];
    int key = fn_80032A14();

    while (ch < 2 && *(s32*)(p + 4) == -1) {
        fn_8003531C(p + 0x8c);
    }

    fn_80032A3C(key);
    return (ch < 2) ? *(s32*)(p + 4) : -0x80;
}

int fn_8001B584(int mode) {
    if (mode == 0) {
        if (fn_8001D514(0) == -1 && fn_8001D514(1) == -1) {
            return 0;
        }
    }
    return 1;
}

int fn_8001B5D4(void* p) {
    return *(int*)((u8*)p + 0x88);
}

}
