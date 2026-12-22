// Vexx (GJXP51) - Span 4: platform_audio_hardware_driver_suite
// 0x80017560 - 0x8001A30C
#include "audio_internal.hpp"

extern "C" {
    void fn_80017620(void);
}

// 0x80017560: _InitSys
void _InitSys(void)
{
    fn_80017594(0);
    fn_800175AC();
    fn_80017620();
}

void* fn_80017594(int prio)
{
    return 0;
}

void fn_800175AC(void)
{
}

void fn_80017620(void)
{
}

static int s_AAA_Initialized = 0;

void fn_800176D4(void)
{
    s_AAA_Initialized = 1;
}

int fn_80017788(void)
{
    return s_AAA_Initialized;
}

void fn_800177A8(void)
{
    s_AAA_Initialized = 0;
}

void fn_800177B8(void)
{
}

void fn_800177D4(void)
{
}

int fn_80017868(const char* name, int flags)
{
    return 0;
}

int fn_800178E8(int handle)
{
    return 0;
}

void* fn_80017A5C(int id)
{
    return 0;
}

void fn_80017B40(void)
{
}

void fn_80017B50(void) {}
void fn_80017B84(void) {}
void fn_80017BA4(void) {}
void fn_80017BC0(void) {}
void fn_80017BE0(void) {}
void fn_80017C00(void) {}
void fn_80017C20(void) {}
void fn_80017C54(void) {}
void fn_80017C70(void) {}
void fn_80017C8C(void) {}
extern "C" {
void fn_80017CA8(void) {}
void fn_80017EE4(void) {}
void fn_80017EF0(void) {}
void fn_80017EF8(void) {}
void fn_80017F34(void* dst, void* src) {}
}

extern "C" {

void fn_800185E4(void) {
    lbl_803202E8 = 0;
    lbl_803202D8 = 0;
    lbl_803202DC = (u32)&lbl_802EACA0[0];
    lbl_803202E4 = 1;
}

void fn_80018608(void) {
}

void fn_8001860C(u32 val) {
    if (lbl_803202E8 != val) {
        lbl_803202E8 = val;
    }
}

}

extern "C" {

void fn_80018620(u32 ticks) {
    x_GetTimerTicks__Fv();
    *(u32*)(&lbl_802EB2A0[0x784]) = 0;
    *(u32*)(&lbl_802EB2A0[0x780]) = 0;

    fn_800198AC((void*)ticks);
    fn_80018CEC();
    fn_80017EF8();

    fn_80020A50(0xbabe0180);
    fn_80020A50(ticks);
    fn_800175AC();

    x_GetTimerTicks__Fv();
    fn_80017CA8();
    x_GetTimerTicks__Fv();
    x_GetTimerTicks__Fv();

    if (lbl_80320300 != 0) {
        lbl_80320300();
    }

    x_GetTimerTicks__Fv();
    fn_80017F34(&lbl_802EB2A0[0x500], &lbl_802EB2A0[lbl_803202F0 * 0x280]);
    lbl_803202F0 = (lbl_803202F0 + 1) & 1;
    fn_8014E4B0(&lbl_802EB2A0[lbl_803202F0 * 0x280]);
    x_GetTimerTicks__Fv();
    fn_800191A8();

    void* p = fn_8001A218();
    if (p != 0) {
        u8* dst = (u8*)p;
        u8* src = &lbl_802EB2A0[0x780];
        for (int i = 0; i < 56; ++i) {
            dst[i] = src[i];
        }
    }
}

}

extern "C" {

void fn_800187A8(void) {
    if (lbl_803202F4 == 0) {
        x_GetTimerTicks__Fv();
    }
    if (lbl_803202F4 == 1) {
        lbl_803202F4 = 0;
        fn_80018620(0);
    } else {
        lbl_803202F4 = 2;
        fn_80020C2C(&lbl_802EBA58[0]);
    }
}

}

extern "C" {

void fn_80018810(void) {
    lbl_80320304 = 1;
}

void fn_8001881C(void) {
    if (lbl_803202F4 == 2) {
        lbl_803202F4 = 0;
        x_GetTimerTicks__Fv();
        u32 dt = (0 - lbl_803202FC) >> 2;
        fn_80018620(dt);
    } else {
        lbl_803202F4 = 1;
    }
}

void fn_80018874(void) {
    lbl_80320308 = 1;
}

void fn_80018880(void) {
    *(u32*)(&lbl_802EB2A0[0x7c4]) = (u32)&lbl_8029E6A0[0];
    *(u32*)(&lbl_802EB2A0[0x7c8]) = lbl_8031FE50;
    *(u32*)(&lbl_802EB2A0[0x7cc]) = 0;
    *(u32*)(&lbl_802EB2A0[0x7d0]) = (u32)&lbl_802EB2A0[0x808];
    *(u32*)(&lbl_802EB2A0[0x7d4]) = 0x2000;
    *(u32*)(&lbl_802EB2A0[0x7d8]) = 0;
    *(u16*)(&lbl_802EB2A0[0x7dc]) = 0x10;
    *(u16*)(&lbl_802EB2A0[0x7de]) = 0x30;
    *(u32*)(&lbl_802EB2A0[0x7e0]) = (u32)fn_80018810;
    *(u32*)(&lbl_802EB2A0[0x7e4]) = (u32)fn_8001881C;
    *(u32*)(&lbl_802EB2A0[0x7e8]) = (u32)fn_80018874;
    *(u32*)(&lbl_802EB2A0[0x7ec]) = 0;
    *(u32*)(&lbl_802EB2A0[0x7bc]) = 0;
    lbl_80320304 = 0;
    lbl_80320308 = 0;

    if (fn_80020B1C() == 0) {
        fn_80020A64();
    }
    fn_80020BBC(&lbl_802EB2A0[0x7b8]);
    while (lbl_80320304 == 0) {
        // wait
    }
}

}

extern "C" {

void fn_80018944(void) {
    lbl_803202F0 = 0;
    lbl_8032030C = 0;

    u32* ptr = (u32*)&lbl_802EB2A0[0];
    for (int i = 0; i < (0x400 / 4); ++i) {
        ptr[i] = 0;
    }

    fn_80031814(&lbl_802EB2A0[0x500], 0x280);
    fn_80018880();
    fn_8014E46C((void*)fn_800187A8);
    fn_80017F34(&lbl_802EB2A0[0x500], &lbl_802EB2A0[0x280]);

    lbl_803202F4 = 1;
    lbl_80320300 = 0;

    fn_8014E4B0(&lbl_802EB2A0[lbl_803202F0 * 0x280]);
    fn_8014E538();
}

}

extern "C" {

void fn_80018C84(void) {
    int val = fn_80032A14();
    lbl_80320300 = 0;
    fn_8014E550();
    fn_80020B6C();
    while (fn_80020BAC() != 0) {
        // spin
    }
    fn_80020B24();
    fn_80032A3C(val);
}

void fn_80018CD8(void (*cb)(void)) {
    lbl_80320300 = cb;
}

void* fn_80018CE0(void) {
    return &lbl_802EFAC0[0];
}

}

extern "C" {

void fn_80018CEC(void) {
    u32 r5 = lbl_80320310;
    s32 r4 = (s32)(((s64)r5 * 0x66666667LL) >> 38);
    if (r4 > 0x14) r4 = 0x14;
    if (r4 < -0x14) r4 = -0x14;

    if (r4 != 0) {
        *(u32*)(&lbl_802EFAC0[0]) = r5;
        lbl_80320310 -= r4 * 0xa0;
        *(s16*)(&lbl_802EFAC0[0x34]) = (s16)(-r4);
    } else {
        lbl_80320310 = 0;
        *(u32*)(&lbl_802EFAC0[0x30]) = 0;
        *(s16*)(&lbl_802EFAC0[0x34]) = 0;
    }

    fn_80031814(&lbl_802EFAC0[0], 0x36);
}

void fn_800190E4(void) {
    lbl_80320330 = 0;
    lbl_8032032C = 0;
    lbl_80320328 = 0;
    lbl_80320324 = 0;
    lbl_80320320 = 0;
    lbl_8032031C = 0;
    lbl_80320318 = 0;
    lbl_80320314 = 0;
    lbl_80320310 = 0;
}

void fn_80019110(void) {
}

void fn_80019114(const u8* src) {
    lbl_80320310 += *(const s16*)(src + 0x52);
    lbl_8032031C += *(const s16*)(src + 0x54);
    lbl_80320328 += *(const s16*)(src + 0x56);
    lbl_80320314 += *(const s16*)(src + 0x58);
    lbl_80320320 += *(const s16*)(src + 0x5a);
    lbl_8032032C += *(const s16*)(src + 0x5c);
    lbl_80320318 += *(const s16*)(src + 0x5e);
    lbl_80320324 += *(const s16*)(src + 0x60);
    lbl_80320330 += *(const s16*)(src + 0x62);
}

u32 fn_800191A8(void) {
    return lbl_80320340;
}

}

extern "C" {

void fn_800191B0(const u8* channel_data) {
    lbl_80320340++;
    u8* r6 = (u8*)(channel_data + 0x138);
    u32 ch_idx = *(const u32*)(channel_data + 0x18);
    u32 flags = *(const u32*)(channel_data + 0x1c);
    u8* r5 = &lbl_802EFB00[ch_idx * 0xEC];

    if (flags == 0) {
        *(u16*)(r6 + 0x0e) = *(u16*)(r5 + 0x0e);
        *(u16*)(r6 + 0x64) = *(u16*)(r5 + 0x64);
        *(u16*)(r6 + 0x7a) = *(u16*)(r5 + 0x7a);
        *(u16*)(r6 + 0x7c) = *(u16*)(r5 + 0x7c);
        return;
    }

    if ((flags & 1) != 0) {
        for (int i = 0; i < 0x38; i += 4) {
            *(u32*)(r5 + i) = *(u32*)(r6 + i);
        }
    }

    if ((flags & (1 << 6)) != 0) {
        *(u16*)(r5 + 0x40) = *(u16*)(r6 + 0x40);
        *(u16*)(r5 + 0x42) = *(u16*)(r6 + 0x42);
    }

    if ((flags & (1 << 5)) != 0) {
        for (int i = 0x36; i <= 0x42; i += 2) {
            *(u16*)(r5 + i) = *(u16*)(r6 + i);
        }
    }

    if ((flags & (1 << 15)) != 0) {
        *(u32*)(r5 + 0x76) = *(u32*)(r6 + 0x76);
    }

    if ((flags & (1 << 16)) != 0) {
        *(u32*)(r5 + 0x7a) = *(u32*)(r6 + 0x7a);
    }

    if ((flags & (1 << 12)) != 0) {
        for (int i = 0x6e; i <= 0x7a; i += 4) {
            *(u32*)(r5 + i) = *(u32*)(r6 + i);
        }
    } else {
        *(u16*)(r6 + 0x7a) = *(u16*)(r5 + 0x7a);
        *(u16*)(r6 + 0x7c) = *(u16*)(r5 + 0x7c);
    }

    if ((flags & (1 << 17)) != 0) {
        for (int i = 0x7e; i <= 0xa2; i += 4) {
            *(u32*)(r5 + i) = *(u32*)(r6 + i);
        }
    }

    if ((flags & (1 << 19)) != 0) {
        *(u16*)(r5 + 0xa6) = *(u16*)(r6 + 0xa6);
        *(u16*)(r5 + 0xa8) = *(u16*)(r6 + 0xa8);
    } else if ((flags & (1 << 18)) != 0) {
        for (int i = 0xa6; i <= 0xb2; i += 2) {
            *(u16*)(r5 + i) = *(u16*)(r6 + i);
        }
    }

    if ((flags & (1 << 20)) != 0) {
        *(u16*)(r5 + 0xb4) = *(u16*)(r6 + 0xb4);
        *(u16*)(r5 + 0xb6) = *(u16*)(r6 + 0xb6);
        *(u16*)(r5 + 0xb8) = *(u16*)(r6 + 0xb8);
    }
}

}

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

extern "C" {

void fn_80019B5C(void) {
    u32 bus_clock = *(volatile u32*)0x800000F8;
    lbl_80320338 = (u32)(((u64)0x51ec851fULL * bus_clock) >> 39);
    lbl_8032033C = 0;

    u8* base = &lbl_802EFB00[0];
    u32* p = (u32*)base;
    for (int i = 0; i < (0x1d8 * 8); ++i) {
        p[i] = 0;
    }

    u32* p2 = (u32*)(base + 0x3b00);
    for (int i = 0; i < (0x80 * 8); ++i) {
        p2[i] = 0;
    }

    u32* p3 = (u32*)(base + 0x10000 - 0x7500);
    for (int i = 0; i < (0x448 * 8); ++i) {
        p3[i] = 0;
    }

    u8* r27 = base + 0x10000 - 0x7500;
    u8* r30 = base;
    u8* r29 = base + 0x3b00;
    u8* r28 = base + 0x4b00;

    for (int ch = 0; ch < 64; ++ch) {
        *(u32*)(r27 + 0x18) = ch;
        *(u32*)(r27 + 0x30) = (u32)(r27 + 0x34);
        *(u32*)(r27 + 0x134) = (u32)r29;
        *(u16*)(r27 + 0x146) = 0;
        *(u16*)(r27 + 0x16e) = 0;
        *(u32*)(r27 + 0x1c) = 0xa4;
        *(u32*)(r27 + 0x28) = 0;
        *(u32*)(r27 + 0x24) = 0;
        *(u16*)(r27 + 0x184) = 0;
        *(u16*)(r27 + 0x182) = 0;
        *(u16*)(r27 + 0x180) = 0;
        *(u16*)(r27 + 0x17e) = 0;
        *(u16*)(r27 + 0x17c) = 0;

        if (ch != 0x3f) {
            u32 next_r30 = (u32)(r30 + 0xec);
            *(u16*)(r27 + 0x138) = (u16)(next_r30 >> 16);
            *(u16*)(r27 + 0x13a) = (u16)next_r30;
            *(u16*)(r30 + 0x00) = (u16)(next_r30 >> 16);
            *(u16*)(r30 + 0x02) = (u16)next_r30;
        } else {
            *(u16*)(r30 + 0x02) = 0;
            *(u16*)(r30 + 0x00) = 0;
            *(u16*)(r27 + 0x13a) = 0;
            *(u16*)(r27 + 0x138) = 0;
        }

        *(u16*)(r27 + 0x13c) = (u16)((u32)r30 >> 16);
        *(u16*)(r27 + 0x13e) = (u16)((u32)r30);
        *(u16*)(r30 + 0x04) = (u16)((u32)r30 >> 16);
        *(u16*)(r30 + 0x06) = (u16)((u32)r30);

        *(u16*)(r27 + 0x170) = (u16)((u32)r29 >> 16);
        *(u16*)(r27 + 0x172) = (u16)((u32)r29);
        *(u16*)(r30 + 0x38) = (u16)((u32)r29 >> 16);
        *(u16*)(r30 + 0x3a) = (u16)((u32)r29);

        *(u16*)(r27 + 0x186) = (u16)((u32)r28 >> 16);
        *(u16*)(r27 + 0x188) = (u16)((u32)r28);
        *(u16*)(r30 + 0x4e) = (u16)((u32)r28 >> 16);
        *(u16*)(r30 + 0x50) = (u16)((u32)r28);

        *(u32*)(r27 + 0x0c) = 1;
        fn_80017788(r27);

        r30 += 0xec;
        r29 += 0x40;
        r28 += 0x100;
        r27 += 0x224;
    }

    fn_80031814(base, 0x3b00);
}

void fn_80019D58(void) {
}

}

extern "C" {

void fn_80019D5C(u8* voice, int mode) {
    int key = fn_80032A14();
    u8* ch = voice + 0x138;

    switch (mode) {
        case 0:
            *(u16*)(ch + 0x8) = 2;
            break;
        case 1:
            *(u16*)(ch + 0x8) = 1;
            break;
        case 2:
            *(u16*)(ch + 0x8) = 0;
            *(u16*)(ch + 0xa) = 0;
            break;
        case 3:
            *(u16*)(ch + 0x8) = 0;
            *(u16*)(ch + 0xa) = 1;
            break;
        case 4:
            *(u16*)(ch + 0x8) = 0;
            *(u16*)(ch + 0xa) = 2;
            break;
        default:
            break;
    }

    *(u32*)(voice + 0x1c) |= 1;
    fn_80032A3C(key);
}

void fn_80019E20(u8* voice, u16 vol) {
    int key = fn_80032A14();
    *(u16*)(voice + 0x146) = vol;
    *(u32*)(voice + 0x1c) |= 4;
    if (vol != 0) {
        *(u32*)(voice + 0x20) = 1;
    }
    fn_80032A3C(key);
}

}

extern "C" {

void fn_80019E7C(u8* voice, u16 pan) {
    int key = fn_80032A14();
    *(u16*)(voice + 0x148) = pan;
    *(u32*)(voice + 0x1c) |= 8;
    fn_80032A3C(key);
}

void fn_80019EC8(u8* voice, const u8* params) {
    u8* dst = voice + 0x1a6;
    int key = fn_80032A14();

    for (int i = 0; i < 16; i += 4) {
        *(u32*)(dst + i) = *(const u32*)(params + i);
    }

    u16 mode = *(const u16*)(params + 2);
    if (mode == 0xa) {
        for (int i = 0x10; i < 0x30; i += 4) {
            *(u32*)(dst + i) = 0;
        }
        *(u32*)(dst + 0x30) = 0x8000000;
        *(u32*)(dst + 0x34) = 0;
    } else if (mode == 0x19) {
        for (int i = 0x10; i < 0x30; i += 4) {
            *(u32*)(dst + i) = 0;
        }
        *(u32*)(dst + 0x30) = 0x1000000;
        *(u32*)(dst + 0x34) = 0;
    }

    u32 flags = *(u32*)(voice + 0x1c);
    flags = (flags & ~0x1e00) | 0x21000;
    *(u32*)(voice + 0x1c) = flags;

    fn_80032A3C(key);
}

void fn_80019FD8(u8* voice, const u8* doppler) {
    u8* dst = voice + 0x1b6;
    int key = fn_80032A14();

    for (int i = 0; i < 40; i += 4) {
        *(u32*)(dst + i) = *(const u32*)(doppler + i);
    }

    *(u32*)(voice + 0x1c) |= 0x20000;
    fn_80032A3C(key);
}

}

extern "C" {

void fn_8001A07C(u8* voice, const u16* params) {
    u8* dst = voice + 0x1de;
    int key = fn_80032A14();

    for (int i = 0; i < 7; ++i) {
        *(u16*)(dst + i * 2) = params[i];
    }

    u32 flags = *(u32*)(voice + 0x1c);
    flags = (flags & ~0x70000) | 0x40000;
    *(u32*)(voice + 0x1c) = flags;

    fn_80032A3C(key);
}

void fn_8001A114(u8* voice, float rate) {
    int key = fn_80032A14();
    float scaled = lbl_80320880 * rate;
    u32 val = (u32)fn_800048A0(scaled);
    if (val > 0x40000) {
        val = 0x40000;
    }
    *(u16*)(voice + 0x1de) = (u16)(val >> 16);
    *(u16*)(voice + 0x1e0) = (u16)val;
    *(u32*)(voice + 0x1c) |= 0x80000;
    fn_80032A3C(key);
}

void fn_8001A1AC(u8* voice, const u16* sends) {
    u8* dst = voice + 0x1ec;
    int key = fn_80032A14();

    for (int i = 0; i < 3; ++i) {
        *(u16*)(dst + i * 2) = sends[i];
    }

    *(u32*)(voice + 0x1c) |= 0x100000;
    fn_80032A3C(key);
}

void* fn_8001A218(void) {
    if (lbl_80320354 == 0) {
        return 0;
    }
    return (void*)(lbl_80320350 + lbl_8032034C * 56);
}

}

extern "C" {

u32 fn_8001A260(void) {
    return 0;
}

void fn_8001A268(u32 val) {
}

u32 fn_8001A270(void) {
    return 0;
}

void fn_8001A278(u32 val) {
}

u32 fn_8001A280(void) {
    return 0;
}

void fn_8001A288(u32 val) {
}

void fn_8001A290(u32 val) {
}

void fn_8001A298(void) {
}

void fn_8001A2A0(void) {
}

u32 Clear__17CRealTimeProfilerFv(void) {
    return 0;
}

void PPCMthid2(u32 val) {
}

u32 fn_8001A2C4(void) {
    return 0;
}

void PPCMtwpar(u32 val) {
}

void fn_8001A2D8(void) {
    u32 hid0 = fn_8001A270();
    fn_8001A278(hid0 | 0x200);
}

void fn_8001A300(void) {
}

void fn_8001A308(void) {
}

}
