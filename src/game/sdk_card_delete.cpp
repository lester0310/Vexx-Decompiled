// Vexx (GJXP51) - Dolphin memory card library: deleting files
// Range: 0x8001ECF4 - 0x8001EEA8
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.

#include "game/platform_card_types.hpp"

extern "C" {
// 0x8001ECF4: the directory is written; free the blocks
// Name from the official library, identified by use; not in the PS2 symbols.
static void DeleteCallback(s32 channel, s32 result) {
    CardControl* card;
    CardCallback callback;
    card = &lbl_80300F00[channel];
    callback = card->apiCallback;
    card->apiCallback = 0;
    if (result < 0)
        goto error;
    result = __CARDFreeBlock(channel, card->startBlock, callback);
    if (result < 0)
        goto error;
    return;
error:
    __CARDPutControlBlock(card, result);
    if (callback)
        callback(channel, result);
}

// 0x8001ED98
// Name from the official library, identified by use; not in the PS2 symbols.
s32 CARDDeleteAsync(s32 channel, const char* name, CardCallback callback) {
    CardControl* card;
    s32 number;
    s32 result;
    CardEntry* dir;
    CardEntry* entry;
    result = __CARDGetControlBlock(channel, &card);
    if (result < 0)
        return result;
    result = __CARDGetFileNo(card, name, &number);
    if (result < 0)
        return __CARDPutControlBlock(card, result);
    if (__CARDIsOpened(card, number))
        return __CARDPutControlBlock(card, CARD_BUSY);
    dir = __CARDGetDirBlock(card);
    entry = &dir[number];
    card->startBlock = entry->startBlock;
    memset(entry, 0xFF, sizeof(CardEntry));
    card->apiCallback = callback ? callback : __CARDDefaultApiCallback;
    result = __CARDUpdateDir(channel, DeleteCallback);
    if (result < 0)
        __CARDPutControlBlock(card, result);
    return result;
}
}
