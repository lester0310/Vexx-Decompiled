// Vexx (GJXP51) - Dolphin memory card library: directory
// Range: 0x8001B9D8 - 0x8001BC3C
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.

#include "game/platform_card_types.hpp"

extern "C" {
// 0x8001B9D8
// Name from the official library, identified by use; not in the PS2 symbols.
CardEntry* __CARDGetDirBlock(CardControl* card) { return card->currentDir; }

// 0x8001B9E0: a directory was written; switch to the other copy
// Name from the official library, identified by use; not in the PS2 symbols.
static void WriteCallback_8001B9E0(s32 channel, s32 result) {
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
            memcpy(dir1, dir0, 0x2000);
        } else {
            card->currentDir = dir0;
            memcpy(dir0, dir1, 0x2000);
        }
    }
    if (card->apiCallback == 0)
        __CARDPutControlBlock(card, result);
    callback = card->eraseCallback;
    if (callback) {
        card->eraseCallback = 0;
        callback(channel, result);
    }
}

// 0x8001BAB0: the sector is erased; write the directory
// Name from the official library, identified by use; not in the PS2 symbols.
static void EraseCallback_8001BAB0(s32 channel, s32 result) {
    CardControl* card;
    CardCallback callback;
    CardEntry* dir;
    u32 address;
    void* workArea;
    card = &lbl_80300F00[channel];
    if (result < 0)
        goto error;
    dir = __CARDGetDirBlock(card);
    workArea = card->workArea;
    address = ((u32)dir - (u32)workArea) / 0x2000 * card->sectorSize;
    result = __CARDWrite(channel, address, 0x2000, dir, WriteCallback_8001B9E0);
    if (result < 0)
        goto error;
    return;
error:
    if (card->apiCallback == 0)
        __CARDPutControlBlock(card, result);
    callback = card->eraseCallback;
    if (callback) {
        card->eraseCallback = 0;
        callback(channel, result);
    }
}

// 0x8001BB78: stores the directory
// Name from the official library, identified by use; not in the PS2 symbols.
s32 __CARDUpdateDir(s32 channel, CardCallback callback) {
    CardControl* card;
    CardDirCheck* check;
    u32 address;
    CardEntry* dir;
    void* workArea;
    card = &lbl_80300F00[channel];
    if (!card->attached)
        return CARD_NO_CARD;
    dir = __CARDGetDirBlock(card);
    check = (CardDirCheck*)&dir[127];
    ++check->checkCode;
    __CARDCheckSum((u16*)dir, 0x1FFC, &check->checkSum, &check->checkSumInverse);
    DCStoreRange(dir, 0x2000);
    card->eraseCallback = callback;
    workArea = card->workArea;
    address = ((u32)dir - (u32)workArea) / 0x2000 * card->sectorSize;
    return __CARDEraseSector(channel, address, EraseCallback_8001BAB0);
}
}
