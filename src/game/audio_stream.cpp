#include "audio_internal.hpp"

extern "C" {

void fn_800198AC(void* arg) {
    lbl_80320340 = 0;
    fn_800317E4(&lbl_802EFB00[0], 0x3b00);
    fn_800317E4(&lbl_802EFB00[0x3b00], 0x1000);
    fn_80017EF0();

    u32 r29 = (u32)arg + 0x10000 - 0x55f0;

    for (int prio = 0x1f; prio > 0; prio--) {
        u8* voice = (u8*)fn_80017594(prio);
        while (voice != 0) {
            if (*(u32*)(voice + 0x20) != 0) {
                u32 ch = *(u32*)(voice + 0x18);
                fn_80019114(&lbl_802EFB00[ch * 0xEC]);
            }

            if (*(u16*)(voice + 0x146) == 1 || *(u32*)(voice + 0x28) != 0) {
                if (*(u16*)(voice + 0x140) != 2) {
                    u32 idx = *(u16*)(voice + 0x1de);
                    r29 += *(u32*)(&lbl_8029CB78[idx * 4]);
                }
                if (lbl_80320338 <= r29) {
                    u32 ch = *(u32*)(voice + 0x18);
                    u8* ch_ptr = &lbl_802EFB00[ch * 0xEC];
                    if (*(u16*)(ch_ptr + 0xe) == 1) {
                        fn_80019114(ch_ptr);
                    }
                    *(u16*)(ch_ptr + 0x4c) = 0;
                    *(u16*)(ch_ptr + 0x4a) = 0;
                    *(u16*)(ch_ptr + 0x48) = 0;
                    *(u16*)(ch_ptr + 0x46) = 0;
                    *(u16*)(ch_ptr + 0x44) = 0;
                    *(u16*)(ch_ptr + 0x0e) = 0;
                    *(u16*)(voice + 0x146) = 0;
                    fn_800177A8(voice);
                } else {
                    fn_800191B0(voice);
                }
            } else {
                fn_800191B0(voice);
            }

            *(u32*)(voice + 0x1c) = 0;
            *(u32*)(voice + 0x20) = 0;
            *(u32*)(voice + 0x28) = 0;
            *(u32*)(voice + 0x24) = 0;
            *(u32*)(voice + 0x30) = (u32)(voice + 0x34);

            voice = *(u8**)voice;
        }
    }

    lbl_8032033C = r29;

    u8* voice = (u8*)fn_80017594(0);
    while (voice != 0) {
        if (*(u32*)(voice + 0x20) != 0) {
            u32 ch = *(u32*)(voice + 0x18);
            fn_80019114(&lbl_802EFB00[ch * 0xEC]);
        }
        *(u32*)(voice + 0x20) = 0;
        u32 ch = *(u32*)(voice + 0x18);
        u8* ch_ptr = &lbl_802EFB00[ch * 0xEC];
        *(u16*)(ch_ptr + 0x4c) = 0;
        *(u16*)(ch_ptr + 0x4a) = 0;
        *(u16*)(ch_ptr + 0x48) = 0;
        *(u16*)(ch_ptr + 0x46) = 0;
        *(u16*)(ch_ptr + 0x44) = 0;
        *(u16*)(ch_ptr + 0x0e) = 0;
        voice = *(u8**)voice;
    }

    fn_80031814(&lbl_802EFB00[0], 0x3b00);
    fn_80031814(&lbl_802EFB00[0x3b00], 0x1000);
    fn_80031814(&lbl_802EFB00[0x4b00], 0x4000);
}

void* fn_80019B14(void) {
    return &lbl_802EFB00[0];
}

void fn_80019B20(u8* voice) {
    *(u16*)(voice + 0x146) = 0;
    u8* p = voice + 0x34;
    for (int i = 0; i < 0xa4; ++i) {
        p[i] = 0;
    }
}

}
