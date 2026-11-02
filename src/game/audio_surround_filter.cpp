#include "audio_internal.hpp"

extern "C" {

void fn_8001B17C(void) {
    u8* base = &lbl_80300F00[0];
    if (*(u32*)(base + 0x10c) == 0 || *(u32*)(base + 0x21c) == 0) {
        fn_80020A64();
        fn_80030B60();

        u8* p = base;
        for (int i = 0; i < 2; ++i) {
            *(s32*)(p + 4) = -3;
            fn_80034838(p + 0x8c);
            fn_80030BAC(p + 0xe0);
            p += 0x110;
        }

        fn_8001B218(0x80000000);
        fn_80033578(&lbl_802A05C0[0]);
    }
}

}
