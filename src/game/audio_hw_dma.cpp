#include "audio_internal.hpp"

extern "C" {

void fn_8001B5DC(u32 ch, int val) {
    u8* p = &lbl_80300F00[ch * 0x110];
    u8* r3 = *(u8**)(p + 0x80);
    u8* r0 = *(u8**)(p + 0x88);
    u8* r4 = r3 + 0x6000;
    u8* r5 = r3 + 0x8000;

    if (r0 != r4) {
        *(u8**)(p + 0x88) = r5;
        fn_8003C258(r5, (void*)0, 0x2000);
    } else {
        *(u8**)(p + 0x88) = r4;
        fn_8003C258(r4, r5, 0x2000);
    }

    if (*(u32*)(p + 0xd0) == 0) {
        fn_8001B308(p, val);
    }

    void (*cb)(u32, int) = *(void (**)(u32, int))(p + 0xd8);
    if (cb != 0) {
        *(u32*)(p + 0xd8) = 0;
        cb(ch, val);
    }
}

int fn_8001B6B0(u32 ch, int val) {
    u8* p = &lbl_80300F00[ch * 0x110];
    u8* r5 = *(u8**)(p + 0x88);
    u8* r0 = *(u8**)(p + 0x80);
    u32 offset = ((u32)(r5 - r0)) >> 13;
    u32 sz = *(u32*)(p + 0xc) * offset;

    int res = fn_800208C8(ch, sz, 0x2000, r5, (void*)fn_8001B5DC);
    if (res >= 0) {
        return res;
    }

    if (*(u32*)(p + 0xd0) == 0) {
        fn_8001B308(p, res);
    }

    void (*cb)(u32, int) = *(void (**)(u32, int))(p + 0xd8);
    if (cb != 0) {
        *(u32*)(p + 0xd8) = 0;
        cb(ch, res);
    }

    return res;
}

}
