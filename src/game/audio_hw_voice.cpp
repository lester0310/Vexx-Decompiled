#include "audio_internal.hpp"

extern "C" {

void fn_8001BC3C(const u16* src, int count, u16* sum1, u16* sum2) {
    u16 s1 = 0;
    u16 s2 = 0;
    int half = count >> 1;

    for (int i = 0; i < half; ++i) {
        s1 += src[i];
        s2 += ~src[i];
    }

    if (s1 == 0xffff) s1 = 0;
    if (s2 == 0xffff) s2 = 0;

    *sum1 = s1;
    *sum2 = s2;
}

int fn_8001B92C(u32 ch, void* r4_in) {
    u8* r4 = (u8*)r4_in;
    u8* p = &lbl_80300F00[ch * 0x110];
    *(u16*)(r4 + 4) += 1;

    fn_8001BC3C((const u16*)(r4 + 4), 0x1ffc, (u16*)(r4 + 2), (u16*)r4);
    fn_80031848(r4, 0x2000);

    u8* base = *(u8**)(p + 0x80);
    u32 offset = ((u32)(r4 - base)) >> 13;
    u32 sz = *(u32*)(p + 0xc) * offset;

    return fn_8001B09C(ch, sz);
}

int fn_8001B9D8(void* p) {
    return *(int*)((u8*)p + 0x84);
}

void fn_8001B9E0(u32 ch, int val) {
    u8* p = &lbl_80300F00[ch * 0x110];
    u8* r3 = *(u8**)(p + 0x80);
    u8* r0 = *(u8**)(p + 0x84);
    u8* r4 = r3 + 0x2000;
    u8* r5 = r3 + 0x4000;

    if (r0 != r4) {
        *(u8**)(p + 0x84) = r5;
        fn_8003C258(r5, (void*)0, 0x2000);
    } else {
        *(u8**)(p + 0x84) = r4;
        fn_8003C258(r4, r5, 0x2000);
    }

    if (*(u32*)(p + 0xd0) == 0) {
        fn_8001B308(p, val);
    }

    void (*cb)(u32, int) = *(void (**)(u32, int))(p + 0xd8);
    if (cb != 0) {
        *(u32*)(p + 0xd8) = 0;
        cb(ch, val);
    }
}

int fn_8001BAB0(u32 ch, int val) {
    u8* p = &lbl_80300F00[ch * 0x110];
    u8* r5 = *(u8**)(p + 0x84);
    u8* r0 = *(u8**)(p + 0x80);
    u32 offset = ((u32)(r5 - r0)) >> 13;
    u32 sz = *(u32*)(p + 0xc) * offset;

    int res = fn_800208C8(ch, sz, 0x2000, r5, (void*)fn_8001B9E0);
    if (res >= 0) {
        return res;
    }

    if (*(u32*)(p + 0xd0) == 0) {
        fn_8001B308(p, res);
    }

    void (*cb)(u32, int) = *(void (**)(u32, int))(p + 0xd8);
    if (cb != 0) {
        *(u32*)(p + 0xd8) = 0;
        cb(ch, res);
    }

    return res;
}

int fn_8001BB78(u32 ch, void* cb) {
    u8* p = &lbl_80300F00[ch * 0x110];
    if (*(u32*)p == 0) {
        return -3;
    }

    u8* r31 = *(u8**)(p + 0x84);
    *(u16*)(r31 + 0x1ffa) += 1;
    fn_8001BC3C((const u16*)r31, 0x1ffc, (u16*)(r31 + 0x1ffc), (u16*)(r31 + 0x1ffe));
    fn_80031848(r31, 0x2000);

    *(void**)(p + 0xd8) = cb;

    u8* base = *(u8**)(p + 0x80);
    u32 offset = ((u32)(r31 - base)) >> 13;
    u32 sz = *(u32*)(p + 0xc) * offset;

    return fn_8001B09C(ch, sz);
}

int fn_8001BDEC(u8* voice) {
    u8* p = *(u8**)(voice + 0x80);
    if (*(u16*)(p + 0x20) == 0) {
        if (*(u16*)(p + 0x22) >= *(u16*)(voice + 8)) {
            return 0;
        }
    }
    return -1;
}

}
