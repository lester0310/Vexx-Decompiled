#include "audio_internal.hpp"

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
