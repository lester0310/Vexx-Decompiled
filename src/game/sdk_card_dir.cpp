// Vexx (GJXP51) - Dolphin memory card library: directory
// Range: 0x8001B9D8 - 0x8001BC3C
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.

#include "game/platform_card_types.hpp"

extern "C" {
// 0x8001B9D8
CardEntry* fn_8001B9D8(CardControl* card) { return card->currentDir; }

// 0x8001B9E0: a directory was written; switch to the other copy
static void fn_8001B9E0(s32 channel, s32 result) {
    CardControl* card;
    CardCallback callback;
    CardEntry* dir0;
    CardEntry* dir1;
    card = &lbl_80300F00[channel];
    if (result >= 0) {
        dir0 = (CardEntry*)((u8*)card->workArea + 0x2000);
        dir1 = (CardEntry*)((u8*)card->workArea + 0x4000);
        if (card->currentDir == dir0) {
            card->currentDir = dir1;
            fn_8003C258(dir1, dir0, 0x2000);
        } else {
            card->currentDir = dir0;
            fn_8003C258(dir0, dir1, 0x2000);
        }
    }
    if (card->apiCallback == 0)
        fn_8001B308(card, result);
    callback = card->eraseCallback;
    if (callback) {
        card->eraseCallback = 0;
        callback(channel, result);
    }
}

// 0x8001BAB0: the sector is erased; write the directory
static void fn_8001BAB0(s32 channel, s32 result) {
    CardControl* card;
    CardCallback callback;
    CardEntry* dir;
    u32 address;
    void* workArea;
    card = &lbl_80300F00[channel];
    if (result < 0)
        goto error;
    dir = fn_8001B9D8(card);
    workArea = card->workArea;
    address = ((u32)dir - (u32)workArea) / 0x2000 * card->sectorSize;
    result = fn_800208C8(channel, address, 0x2000, dir, fn_8001B9E0);
    if (result < 0)
        goto error;
    return;
error:
    if (card->apiCallback == 0)
        fn_8001B308(card, result);
    callback = card->eraseCallback;
    if (callback) {
        card->eraseCallback = 0;
        callback(channel, result);
    }
}

// 0x8001BB78: stores the directory
s32 fn_8001BB78(s32 channel, CardCallback callback) {
    CardControl* card;
    CardDirCheck* check;
    u32 address;
    CardEntry* dir;
    void* workArea;
    card = &lbl_80300F00[channel];
    if (!card->attached)
        return CARD_NO_CARD;
    dir = fn_8001B9D8(card);
    check = (CardDirCheck*)&dir[127];
    ++check->checkCode;
    fn_8001BC3C((u16*)dir, 0x1FFC, &check->checkSum, &check->checkSumInverse);
    fn_80031848(dir, 0x2000);
    card->eraseCallback = callback;
    workArea = card->workArea;
    address = ((u32)dir - (u32)workArea) / 0x2000 * card->sectorSize;
    return fn_8001B09C(channel, address, fn_8001BAB0);
}
}
