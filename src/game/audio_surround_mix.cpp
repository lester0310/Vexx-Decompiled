#include "audio_internal.hpp"

extern "C" {

int fn_8001B250(u32 ch, void* out_ptr) {
    if (ch >= 2) {
        return -0x80;
    }

    u8* p = &lbl_80300F00[ch * 0x110];
    if (*(u32*)(p + 0x10c) == 0) {
        return -0x80;
    }

    int key = fn_80032A14();
    if (*(u32*)p == 0) {
        fn_80032A3C(key);
        return -3;
    }

    if (*(s32*)(p + 4) == -1) {
        fn_80032A3C(key);
        return -1;
    }

    *(s32*)(p + 4) = -1;
    *(u32*)(p + 0xd0) = 0;
    *(void**)out_ptr = p;

    fn_80032A3C(key);
    return 0;
}

}
