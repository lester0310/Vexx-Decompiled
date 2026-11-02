#include "audio_internal.hpp"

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
