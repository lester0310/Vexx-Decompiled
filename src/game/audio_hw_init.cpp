#include "audio_internal.hpp"

extern "C" {

int fn_8001B39C(u32 ch, u32* p1, u32* p2) {
    void* local_18;
    int res = fn_8001B250(ch, &local_18);
    if (res < 0) {
        return res;
    }

    u8* p = (u8*)local_18;
    int r30 = fn_8001B5D4(p);
    int r3 = fn_8001B9D8(p);

    if (r30 == 0 && r3 == 0) {
        int key = fn_80032A14();
        if (*(u32*)p != 0 || *(s32*)(p + 4) == -1) {
            *(s32*)(p + 4) = -6;
        }
        fn_80032A3C(key);
        return -6;
    }

    if (p1 != 0) {
        u8* r4 = (u8*)local_18;
        *p1 = *(u32*)(r4 + 0xc) * *(u16*)(p + 6);
    }

    if (p2 != 0) {
        *p2 = 0;
        u8* ptr = (u8*)local_18;
        for (int i = 0; i < 0x7f; ++i) {
            if (*(ptr + 8) == 0xff) {
                *p2 += 1;
            }
            ptr += 0x40;
        }
    }

    int key = fn_80032A14();
    if (*(u32*)p != 0 || *(s32*)(p + 4) == -1) {
        *(s32*)(p + 4) = 0;
    }
    fn_80032A3C(key);
    return 0;
}

}
