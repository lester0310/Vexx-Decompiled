// Vexx (GJXP51) - Dolphin memory card library: block allocation table
// Range: 0x8001B5D4 - 0x8001B9D8
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.

#include "game/platform_card_types.hpp"

extern "C" {
// 0x8001B5D4
u16* fn_8001B5D4(CardControl* card) {
    u16* fat = card->currentFat;
    return fat;
}

// 0x8001B5DC: a table was written; switch to the other copy
static void fn_8001B5DC(s32 channel, s32 result) {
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
            fn_8003C258(fat1, fat0, 0x2000);
        } else {
            card->currentFat = fat0;
            fn_8003C258(fat0, fat1, 0x2000);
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

// 0x8001B6B0: the sector is erased; write the table
static void fn_8001B6B0(s32 channel, s32 result) {
    CardControl* card;
    CardCallback callback;
    u32 address;
    u16* fat;
    card = &lbl_80300F00[channel];
    if (result < 0)
        goto error;
    fat = fn_8001B5D4(card);
    address = ((u32)fat - (u32)card->workArea) / 0x2000 * card->sectorSize;
    result = fn_800208C8(channel, address, 0x2000, fat, fn_8001B5DC);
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

// 0x8001B778: takes blocks from the free list
s32 fn_8001B778(s32 channel, u32 blocks, CardCallback callback) {
    CardControl* card;
    u16* fat;
    u16 block;
    u16 startBlock;
    u16 previousBlock;
    u16 count;
    card = &lbl_80300F00[channel];
    if (!card->attached)
        return CARD_NO_CARD;
    fat = fn_8001B5D4(card);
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
    return fn_8001B92C(channel, fat, callback);
}

// 0x8001B890: returns a chain of blocks
s32 fn_8001B890(s32 channel, u16 block, CardCallback callback) {
    CardControl* card;
    u16* fat;
    u16 next;
    card = &lbl_80300F00[channel];
    if (!card->attached)
        return CARD_NO_CARD;
    fat = fn_8001B5D4(card);
    while (block != 0xFFFF) {
        if (!IS_VALID_BLOCK(card, block))
            return CARD_BROKEN;
        next = fat[block];
        fat[block] = 0;
        block = next;
        ++fat[3];
    }
    return fn_8001B92C(channel, fat, callback);
}

// 0x8001B92C: stores the table
s32 fn_8001B92C(s32 channel, u16* fat, CardCallback callback) {
    CardControl* card;
    card = &lbl_80300F00[channel];
    ++fat[2];
    fn_8001BC3C(fat + 2, 0x1FFC, &fat[0], &fat[1]);
    fn_80031848(fat, 0x2000);
    card->eraseCallback = callback;
    return fn_8001B09C(channel, ((u32)fat - (u32)card->workArea) / 0x2000 * card->sectorSize, fn_8001B6B0);
}
}
