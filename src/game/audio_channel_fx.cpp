#include "audio_internal.hpp"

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
