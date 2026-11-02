#include "audio_internal.hpp"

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

void fn_8001A30C(u32 idx) {
    u8* p = &lbl_80300F00[idx * 0x110];
    fn_80035408(p + 0x8c);
}

void fn_8001A340(u32 ch) {
    u8* p = &lbl_80300F00[ch * 0x110];
    if (*(u32*)p != 0) {
        *(u32*)p = 0;
        fn_80025CAC(ch, 0);
        fn_80030E70(p + 0xe0);

        void (*cb)(u32, int) = *(void (**)(u32, int))(p + 0xcc);
        if (cb != 0) {
            *(u32*)(p + 0xcc) = 0;
            cb(ch, -3);
        }

        if (*(s32*)(p + 0x04) != -1) {
            *(s32*)(p + 0x04) = -3;
        }

        void (*cb2)(u32, int) = *(void (**)(u32, int))(p + 0xc4);
        if (cb2 != 0 && *(s32*)(p + 0x24) >= 7) {
            *(u32*)(p + 0xc4) = 0;
            cb2(ch, -3);
        }
    }
}

void fn_8001A418(u32 ch) {
    u8* p = &lbl_80300F00[ch * 0x110];
    fn_80030E70(p + 0xe0);

    if (*(u32*)p == 0) {
        return;
    }

    if (fn_80026890(ch, 0, 0) == 0) {
        s32 r29 = -0x80;
        void (*cb)(u32, int) = *(void (**)(u32, int))(p + 0xcc);
        if (cb != 0) {
            *(u32*)(p + 0xcc) = 0;
            cb(ch, r29);
        }
        return;
    }

    u8 local[16];
    s32 res = fn_8001A71C(ch, local);
    if (res >= 0) {
        res = fn_8001A80C(ch);
        if (res >= 0) {
            s32 r29 = ((local[0] & 0x18) != 0) ? -5 : 0;
            if (r29 == -5) {
                *(s32*)(p + 0xa8) -= 1;
                if (*(s32*)(p + 0xa8) > 0) {
                    res = fn_8001A95C(ch);
                    if (res < 0) {
                        void (*cb)(u32, int) = *(void (**)(u32, int))(p + 0xcc);
                        if (cb != 0) {
                            *(u32*)(p + 0xcc) = 0;
                            cb(ch, res);
                        }
                    }
                    return;
                }
            }
        }
    }

    fn_80026984(ch);

    void (*cb)(u32, int) = *(void (**)(u32, int))(p + 0xcc);
    if (cb != 0) {
        *(u32*)(p + 0xcc) = 0;
        cb(ch, res);
    }
}

void fn_8001A530(u32 ch) {
    u8* p = &lbl_80300F00[ch * 0x110];
    int r31 = (fn_800262C4(ch) == 0);
    fn_80026984(ch);

    void (*cb)(u32, int) = *(void (**)(u32, int))(p + 0xc8);
    if (cb != 0) {
        *(u32*)(p + 0xc8) = 0;
        int status = 0;
        if (r31 == 0 && fn_80025E9C(ch) != 0) {
            status = 1;
        }
        cb(ch, (status != 0) ? 0 : -3);
    }
}

void fn_8001A5D8(u32 ch) {
    u8* p = &lbl_80300F00[ch * 0x110];
    void (*cb)(u32, int) = *(void (**)(u32, int))(p + 0xdc);
    if (cb != 0) {
        *(u32*)(p + 0xdc) = 0;
        int ok = fn_80025E9C(ch);
        cb(ch, ok ? 1 : -3);
    }
}

int fn_8001A65C(u32 ch, int mode) {
    if (fn_80026198(ch, 0, 4) == 0) {
        return -3;
    }

    u32 cmd = (mode != 0) ? 0x81010000 : 0x81000000;
    int err = (fn_80025644(ch, &cmd, 2, 1, 0) == 0);
    err |= (fn_80025A2C(ch) == 0);
    err |= (fn_800262C4(ch) == 0);

    return err ? -3 : 0;
}

int fn_8001A71C(u32 ch, void* params) {
    if (fn_80026198(ch, 0, 4) == 0) {
        return -3;
    }

    u32 cmd = 0x83000000;
    int err = (fn_80025644(ch, &cmd, 2, 1, 0) == 0);
    err |= (fn_80025A2C(ch) == 0);
    err |= (fn_80025644(ch, params, 1, 0, 0) == 0);
    err |= (fn_80025A2C(ch) == 0);
    err |= (fn_800262C4(ch) == 0);

    return err ? -3 : 0;
}

}
