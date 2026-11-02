#include "audio_internal.hpp"

extern "C" {

void fn_8001A8B8(void* port) {
    u8* base = &lbl_80300F00[0];
    int ch = 0;
    u8* p = base;

    if (port != base + 0xe0) {
        p = base + 0x110;
        ch = (port == base + 0x1f0) ? 1 : 2;
    }

    if (*(u32*)p != 0) {
        fn_80025CAC(ch, 0);
        void (*cb)(u32, int) = *(void (**)(u32, int))(p + 0xcc);
        if (cb != 0) {
            *(u32*)(p + 0xcc) = 0;
            cb(ch, -5);
        }
    }
}

}
