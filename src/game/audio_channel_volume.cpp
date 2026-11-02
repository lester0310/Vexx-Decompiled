#include "audio_internal.hpp"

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
