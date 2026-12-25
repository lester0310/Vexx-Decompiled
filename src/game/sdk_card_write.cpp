// Vexx (GJXP51) - Dolphin memory card library: writing files
// Range: 0x8001E9C0 - 0x8001ECF4
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.

#include "game/platform_card_types.hpp"

extern "C" {
static void EraseCallback_8001EB30(s32 channel, s32 result);

// 0x8001E9C0: a sector was written; erase the next one
// Name from the official library, identified by use; not in the PS2 symbols.
static void WriteCallback_8001E9C0(s32 channel, s32 result) {
    CardControl* card;
    CardCallback callback;
    u16* fat;
    CardEntry* dir;
    CardEntry* entry;
    CardFile* file;
    card = &lbl_80300F00[channel];
    if (result < 0)
        goto error;
    file = card->fileInfo;
    if (file->length < 0) {
        result = CARD_CANCELED;
        goto error;
    }
    file->length -= card->sectorSize;
    if (file->length <= 0) {
        dir = __CARDGetDirBlock(card);
        entry = &dir[file->number];
        entry->time = (u32)TICKS_TO_SECONDS(OSGetTime());
        callback = card->apiCallback;
        card->apiCallback = 0;
        result = __CARDUpdateDir(channel, callback);
    } else {
        fat = __CARDGetFatBlock(card);
        file->offset += card->sectorSize;
        file->block = fat[file->block];
        if (!IS_VALID_BLOCK(card, file->block)) {
            result = CARD_BROKEN;
            goto error;
        }
        result = __CARDEraseSector(channel, card->sectorSize * (u32)file->block, EraseCallback_8001EB30);
    }
    if (result < 0)
        goto error;
    return;
error:
    callback = card->apiCallback;
    card->apiCallback = 0;
    __CARDPutControlBlock(card, result);
    callback(channel, result);
}

// 0x8001EB30: a sector was erased; write it
// Name from the official library, identified by use; not in the PS2 symbols.
static void EraseCallback_8001EB30(s32 channel, s32 result) {
    CardControl* card;
    CardCallback callback;
    CardFile* file;
    card = &lbl_80300F00[channel];
    if (result < 0)
        goto error;
    file = card->fileInfo;
    result = __CARDWrite(channel, card->sectorSize * (u32)file->block, card->sectorSize, card->buffer, WriteCallback_8001E9C0);
    if (result < 0)
        goto error;
    return;
error:
    callback = card->apiCallback;
    card->apiCallback = 0;
    __CARDPutControlBlock(card, result);
    callback(channel, result);
}

// 0x8001EBE0
// Name from the official library, identified by use; not in the PS2 symbols.
s32 CARDWriteAsync(CardFile* file, void* buffer, s32 length, s32 offset, CardCallback callback) {
    CardControl* card;
    s32 result;
    CardEntry* dir;
    CardEntry* entry;
    result = __CARDSeek(file, length, offset, &card);
    if (result < 0)
        return result;
    if (REMAINDER(offset, card->sectorSize) != 0 || REMAINDER(length, card->sectorSize) != 0)
        return __CARDPutControlBlock(card, CARD_FATAL);
    dir = __CARDGetDirBlock(card);
    entry = &dir[file->number];
    result = __CARDAccess(card, entry);
    if (result < 0)
        return __CARDPutControlBlock(card, result);
    DCStoreRange(buffer, (u32)length);
    card->apiCallback = callback ? callback : __CARDDefaultApiCallback;
    card->buffer = buffer;
    result = __CARDEraseSector(file->channel, card->sectorSize * (u32)file->block, EraseCallback_8001EB30);
    if (result < 0)
        __CARDPutControlBlock(card, result);
    return result;
}
}
