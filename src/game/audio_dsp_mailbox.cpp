#include "audio_internal.hpp"

extern "C" {

int fn_8001A95C(u32 ch) {
    u8* p = &lbl_80300F00[ch * 0x110];
    if (fn_80026198(ch, 0, 4) == 0) {
        fn_80026984(ch);
        return -3;
    }

    fn_80030E70(p + 0xe0);
    u8 cmd_type = *(p + 0x94);

    if (cmd_type == 0xf1 || cmd_type < 0xf3) {
        u32 bus = *(volatile u32*)0x800000F8;
        fn_80030E08(p + 0xe0, 0, (bus >> 2) * 100, (void*)fn_8001A8B8);
    }

    if (fn_800258A0(ch, p + 0x94, *(s32*)(p + 0xa0), 1) == 0) {
        fn_800262C4(ch);
        fn_80026984(ch);
        return -3;
    }

    if (*(p + 0x94) == 0x52) {
        if (fn_800258A0(ch, (void*)(*(u32*)(p + 0x80) + 0x200), *(s32*)(p + 0x14), 1) == 0) {
            fn_800262C4(ch);
            fn_80026984(ch);
            return -3;
        }
    }

    if (*(s32*)(p + 0xa4) == -1) {
        fn_800262C4(ch);
        fn_80026984(ch);
        return 0;
    }

    int sz = (*(p + 0x94) == 0x52) ? 0x200 : 0x80;
    if (fn_80025940(ch, *(s32*)(p + 0xb4), sz, *(s32*)(p + 0xa4), (void*)fn_8001A530) == 0) {
        fn_800262C4(ch);
        fn_80026984(ch);
        return -3;
    }

    return 0;
}

int fn_8001AB88(u32 ch, int res) {
    u8* p = &lbl_80300F00[ch * 0x110];
    if (res >= 0) {
        *(void (**)(void))(p + 0xdc) = (void (*)(void))fn_8001AB88;
        if (fn_80026890(ch, 0, (int)fn_8001A5D8) != 0) {
            *(u32*)(p + 0xdc) = 0;
            res = fn_8001A95C(ch);
        } else {
            res = 0;
        }
    }

    if (res < 0) {
        u8 cmd = *(p + 0x94);
        if (cmd == 0x52) {
            void (*cb)(u32) = *(void (**)(u32))(p + 0xc8);
            if (cb != 0) {
                *(u32*)(p + 0xc8) = 0;
                cb(ch);
            }
        } else if (cmd >= 0xf1 && cmd <= 0xf4) {
            void (*cb)(u32) = *(void (**)(u32))(p + 0xcc);
            if (cb != 0) {
                *(u32*)(p + 0xcc) = 0;
                cb(ch);
            }
        }
    }

    return res;
}

int fn_8001AC98(u32 ch, void* cb1, void* cb2) {
    int key = fn_80032A14();
    u8* p = &lbl_80300F00[ch * 0x110];

    if (*(u32*)p == 0) {
        fn_80032A3C(key);
        return -3;
    }

    if (cb1 != 0) *(void**)(p + 0xc8) = cb1;
    if (cb2 != 0) *(void**)(p + 0xcc) = cb2;

    *(void (**)(void))(p + 0xdc) = (void (*)(void))fn_8001AB88;
    if (fn_80026890(ch, 0, (int)fn_8001A5D8) == 0) {
        fn_80032A3C(key);
        return -1;
    }

    *(u32*)(p + 0xdc) = 0;
    if (fn_80026198(ch, 0, 4) == 0) {
        fn_80026984(ch);
        fn_80032A3C(key);
        return -3;
    }

    fn_80030E70(p + 0xe0);
    fn_80032A3C(key);
    return 0;
}

int fn_8001AE4C(u32 ch) {
    u8* p = &lbl_80300F00[ch * 0x110];
    *(p + 0x94) = 0x52;
    u32 b0 = *(u32*)(p + 0xb0);
    *(p + 0x95) = (u8)(b0 >> 17);
    *(p + 0x96) = (u8)(b0 >> 9);
    *(p + 0x97) = (u8)(b0 >> 7);
    *(p + 0x98) = (u8)(b0 & 0x7f);

    *(s32*)(p + 0xa0) = 5;
    *(s32*)(p + 0xa4) = 0;
    *(s32*)(p + 0xa8) = 0;

    int res = fn_8001AC98(ch, 0, 0);
    if (res == -1) return 0;
    if (res < 0) return res;

    if (fn_800258A0(ch, p + 0x94, *(s32*)(p + 0xa0), 1) == 0) {
        *(u32*)(p + 0xc8) = 0;
        fn_800262C4(ch);
        fn_80026984(ch);
        return -3;
    }

    return 0;
}

int fn_8001AF80(u32 ch, void* arg) {
    u8* p = &lbl_80300F00[ch * 0x110];
    *(p + 0x94) = 0xf2;
    u32 b0 = *(u32*)(p + 0xb0);
    *(p + 0x95) = (u8)(b0 >> 17);
    *(p + 0x96) = (u8)(b0 >> 9);
    *(p + 0x97) = (u8)(b0 >> 7);
    *(p + 0x98) = (u8)(b0 & 0x7f);

    *(s32*)(p + 0xa0) = 5;
    *(s32*)(p + 0xa4) = 1;
    *(s32*)(p + 0xa8) = 3;

    int res = fn_8001AC98(ch, 0, arg);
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
