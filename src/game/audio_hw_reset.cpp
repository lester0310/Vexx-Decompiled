#include "audio_internal.hpp"

extern "C" {

int fn_8001B778(u32 ch, u32 count) {
    u8* p = &lbl_80300F00[ch * 0x110];
    if (*(u32*)p == 0) {
        return -3;
    }

    u8* r8 = *(u8**)(p + 0x88);
    u16 avail = *(u16*)(r8 + 6);
    if (avail < count) {
        return -9;
    }

    *(u16*)(r8 + 6) = avail - count;
    u16 r11 = *(u16*)(r8 + 8);
    u16 r12 = 0;

    for (u32 i = 0; i < count; ++i) {
        u16 r10 = *(u16*)(p + 0x10);
        r11++;
        if (r11 < 5 || r11 >= r10) {
            r11 = 5;
        }
        u16* entry = (u16*)(r8 + (r11 << 1));
        if (*entry == 0) {
            *entry = r12;
            r12 = r11;
        }
    }

    *(u16*)(r8 + 8) = r11;
    *(u16*)(p + 0xbe) = r12;

    return fn_8001B92C(ch, r8);
}

int fn_8001B890(u32 ch, u32 voice_idx) {
    u8* p = &lbl_80300F00[ch * 0x110];
    if (*(u32*)p == 0) {
        return -3;
    }

    u8* r8 = *(u8**)(p + 0x88);
    while (voice_idx != 0xffff) {
        if (voice_idx < 5 || voice_idx >= *(u16*)(p + 0x10)) {
            return -6;
        }
        u16* entry = (u16*)(r8 + (voice_idx << 1));
        voice_idx = *entry;
        *entry = 0;
        *(u16*)(r8 + 6) += 1;
    }

    return fn_8001B92C(ch, r8);
}

}
