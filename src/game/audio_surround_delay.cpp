#include "audio_internal.hpp"

extern "C" {

void fn_8001B218(u32 addr) {
    u8* base = &lbl_80300F00[0];
    u32 p1 = (addr != 0) ? addr : (u32)(base + 0x220);
    *(u32*)(base + 0x10c) = p1;
    u32 p2 = (addr != 0) ? addr : (u32)(base + 0x220);
    *(u32*)(base + 0x21c) = p2;
}

}
