// Vexx (GJXP51) - Dolphin memory card library: reading files
// Range: 0x8001E590 - 0x8001E9C0
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.

#include "game/platform_card_types.hpp"

extern "C" {
// 0x8001E590: moves a file to an offset
// Name from the official library, identified by use; not in the PS2 symbols.
s32 __CARDSeek(CardFile* file, s32 length, s32 offset, CardControl** control) {
    CardControl* card;
    CardEntry* dir;
    CardEntry* entry;
    s32 result;
    u16* fat;
    result = __CARDGetControlBlock(file->channel, &card);
    if (result < 0)
        return result;
    if (!IS_VALID_BLOCK(card, file->block) || card->blockCount * card->sectorSize <= file->offset)
        return __CARDPutControlBlock(card, CARD_FATAL);
    dir = __CARDGetDirBlock(card);
    entry = &dir[file->number];
    if (entry->length * card->sectorSize <= offset || entry->length * card->sectorSize < offset + length)
        return __CARDPutControlBlock(card, CARD_LIMIT);
    card->fileInfo = file;
    file->length = length;
    if (offset < file->offset) {
        file->offset = 0;
        file->block = entry->startBlock;
        if (!IS_VALID_BLOCK(card, file->block))
            return __CARDPutControlBlock(card, CARD_BROKEN);
    }
    fat = __CARDGetFatBlock(card);
    while (file->offset < TRUNCATE(offset, card->sectorSize)) {
        file->offset += card->sectorSize;
        file->block = fat[file->block];
        if (!IS_VALID_BLOCK(card, file->block))
            return __CARDPutControlBlock(card, CARD_BROKEN);
    }
    file->offset = offset;
    *control = card;
    return CARD_READY;
}

// 0x8001E748: a part was read; read the next one
// Name from the official library, identified by use; not in the PS2 symbols.
static void ReadCallback_8001E748(s32 channel, s32 result) {
    CardControl* card;
    CardCallback callback;
    u16* fat;
    CardFile* file;
    s32 length;
    card = &lbl_80300F00[channel];
    if (result < 0)
        goto error;
    file = card->fileInfo;
    if (file->length < 0) {
        result = CARD_CANCELED;
        goto error;
    }
    length = (s32)TRUNCATE(file->offset + card->sectorSize, card->sectorSize) - file->offset;
    file->length -= length;
    if (file->length <= 0)
        goto error;
    fat = __CARDGetFatBlock(card);
    file->offset += length;
    file->block = fat[file->block];
    if (!IS_VALID_BLOCK(card, file->block)) {
        result = CARD_BROKEN;
        goto error;
    }
    result = __CARDRead(channel, card->sectorSize * (u32)file->block,
                         (file->length < card->sectorSize) ? file->length : card->sectorSize, card->buffer, ReadCallback_8001E748);
    if (result < 0)
        goto error;
    return;
error:
    callback = card->apiCallback;
    card->apiCallback = 0;
    __CARDPutControlBlock(card, result);
    callback(channel, result);
}

// 0x8001E878
// Name from the official library, identified by use; not in the PS2 symbols.
s32 CARDReadAsync(CardFile* file, void* buffer, s32 length, s32 offset, CardCallback callback) {
    CardControl* card;
    s32 result;
    CardEntry* dir;
    CardEntry* entry;
    if (REMAINDER(offset, 512) != 0 || REMAINDER(length, 512) != 0)
        return CARD_FATAL;
    result = __CARDSeek(file, length, offset, &card);
    if (result < 0)
        return result;
    dir = __CARDGetDirBlock(card);
    entry = &dir[file->number];
    result = __CARDAccess(card, entry);
    if (result == CARD_NO_PERMISSION)
        result = __CARDIsPublic(entry);
    if (result < 0)
        return __CARDPutControlBlock(card, result);
    DCInvalidateRange(buffer, (u32)length);
    card->apiCallback = callback ? callback : __CARDDefaultApiCallback;
    offset = (s32)REMAINDER(file->offset, card->sectorSize);
    length = (length < card->sectorSize - offset) ? length : card->sectorSize - offset;
    result = __CARDRead(file->channel, card->sectorSize * (u32)file->block + offset, length, buffer, ReadCallback_8001E748);
    if (result < 0)
        __CARDPutControlBlock(card, result);
    return result;
}
}
