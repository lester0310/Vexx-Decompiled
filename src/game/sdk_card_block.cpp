// Vexx (GJXP51) - Dolphin memory card library: block allocation table
// Range: 0x8001B5D4 - 0x8001B9D8
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.

#include "game/platform_card_types.hpp"

extern "C" {
// 0x8001B5D4
// Name from the official library, identified by use; not in the PS2 symbols.
u16* __CARDGetFatBlock(CardControl* card) {
    u16* fat = card->currentFat;
    return fat;
}

// 0x8001B5DC: a table was written; switch to the other copy
// Name from the official library, identified by use; not in the PS2 symbols.
static void WriteCallback_8001B5DC(s32 channel, s32 result) {
    CardControl* card;
    CardCallback callback;
    u16* fat0;
    u16* fat1;
    card = &lbl_80300F00[channel];
    if (result >= 0) {
        fat0 = (u16*)((u8*)card->workArea + 0x6000);
        fat1 = (u16*)((u8*)card->workArea + 0x8000);
        if (card->currentFat == fat0) {
            card->currentFat = fat1;
            memcpy(fat1, fat0, 0x2000);
        } else {
            card->currentFat = fat0;
            memcpy(fat0, fat1, 0x2000);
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

// 0x8001B6B0: the sector is erased; write the table
// Name from the official library, identified by use; not in the PS2 symbols.
static void EraseCallback_8001B6B0(s32 channel, s32 result) {
    CardControl* card;
    CardCallback callback;
    u32 address;
    u16* fat;
    card = &lbl_80300F00[channel];
    if (result < 0)
        goto error;
    fat = __CARDGetFatBlock(card);
    address = ((u32)fat - (u32)card->workArea) / 0x2000 * card->sectorSize;
    result = __CARDWrite(channel, address, 0x2000, fat, WriteCallback_8001B5DC);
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

// 0x8001B778: takes blocks from the free list
// Name from the official library, identified by use; not in the PS2 symbols.
s32 __CARDAllocBlock(s32 channel, u32 blocks, CardCallback callback) {
    CardControl* card;
    u16* fat;
    u16 block;
    u16 startBlock;
    u16 previousBlock;
    u16 count;
    card = &lbl_80300F00[channel];
    if (!card->attached)
        return CARD_NO_CARD;
    fat = __CARDGetFatBlock(card);
    if (fat[3] < blocks)
        return CARD_NO_SPACE;
    fat[3] -= blocks;
    startBlock = 0xFFFF;
    block = fat[4];
    count = 0;
    while (blocks > 0) {
        if (card->blockCount - 5 < ++count)
            return CARD_BROKEN;
        block++;
        if (!IS_VALID_BLOCK(card, block))
            block = 5;
        if (fat[block] == 0) {
            if (startBlock == 0xFFFF)
                startBlock = block;
            else
                fat[previousBlock] = block;
            previousBlock = block;
            fat[block] = 0xFFFF;
            --blocks;
        }
    }
    fat[4] = block;
    card->startBlock = startBlock;
    return __CARDUpdateFatBlock(channel, fat, callback);
}

// 0x8001B890: returns a chain of blocks
// Name from the official library, identified by use; not in the PS2 symbols.
s32 __CARDFreeBlock(s32 channel, u16 block, CardCallback callback) {
    CardControl* card;
    u16* fat;
    u16 next;
    card = &lbl_80300F00[channel];
    if (!card->attached)
        return CARD_NO_CARD;
    fat = __CARDGetFatBlock(card);
    while (block != 0xFFFF) {
        if (!IS_VALID_BLOCK(card, block))
            return CARD_BROKEN;
        next = fat[block];
        fat[block] = 0;
        block = next;
        ++fat[3];
    }
    return __CARDUpdateFatBlock(channel, fat, callback);
}

// 0x8001B92C: stores the table
// Name from the official library, identified by use; not in the PS2 symbols.
s32 __CARDUpdateFatBlock(s32 channel, u16* fat, CardCallback callback) {
    CardControl* card;
    card = &lbl_80300F00[channel];
    ++fat[2];
    __CARDCheckSum(fat + 2, 0x1FFC, &fat[0], &fat[1]);
    DCStoreRange(fat, 0x2000);
    card->eraseCallback = callback;
    return __CARDEraseSector(channel, ((u32)fat - (u32)card->workArea) / 0x2000 * card->sectorSize, EraseCallback_8001B6B0);
}
}
