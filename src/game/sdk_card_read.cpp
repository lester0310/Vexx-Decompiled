// Vexx (GJXP51) - Dolphin memory card library: reading files
// Range: 0x8001E590 - 0x8001E9C0
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.

#include "game/platform_card_types.hpp"

extern "C" {
// 0x8001E590: moves a file to an offset
s32 fn_8001E590(CardFile* file, s32 length, s32 offset, CardControl** control) {
    CardControl* card;
    CardEntry* dir;
    CardEntry* entry;
    s32 result;
    u16* fat;
    result = fn_8001B250(file->channel, &card);
    if (result < 0)
        return result;
    if (!IS_VALID_BLOCK(card, file->block) || card->blockCount * card->sectorSize <= file->offset)
        return fn_8001B308(card, CARD_FATAL);
    dir = fn_8001B9D8(card);
    entry = &dir[file->number];
    if (entry->length * card->sectorSize <= offset || entry->length * card->sectorSize < offset + length)
        return fn_8001B308(card, CARD_LIMIT);
    card->fileInfo = file;
    file->length = length;
    if (offset < file->offset) {
        file->offset = 0;
        file->block = entry->startBlock;
        if (!IS_VALID_BLOCK(card, file->block))
            return fn_8001B308(card, CARD_BROKEN);
    }
    fat = fn_8001B5D4(card);
    while (file->offset < TRUNCATE(offset, card->sectorSize)) {
        file->offset += card->sectorSize;
        file->block = fat[file->block];
        if (!IS_VALID_BLOCK(card, file->block))
            return fn_8001B308(card, CARD_BROKEN);
    }
    file->offset = offset;
    *control = card;
    return CARD_READY;
}

// 0x8001E748: a part was read; read the next one
static void fn_8001E748(s32 channel, s32 result) {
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
    fat = fn_8001B5D4(card);
    file->offset += length;
    file->block = fat[file->block];
    if (!IS_VALID_BLOCK(card, file->block)) {
        result = CARD_BROKEN;
        goto error;
    }
    result = fn_80020788(channel, card->sectorSize * (u32)file->block,
                         (file->length < card->sectorSize) ? file->length : card->sectorSize, card->buffer, fn_8001E748);
    if (result < 0)
        goto error;
    return;
error:
    callback = card->apiCallback;
    card->apiCallback = 0;
    fn_8001B308(card, result);
    callback(channel, result);
}

// 0x8001E878
s32 fn_8001E878(CardFile* file, void* buffer, s32 length, s32 offset, CardCallback callback) {
    CardControl* card;
    s32 result;
    CardEntry* dir;
    CardEntry* entry;
    if (REMAINDER(offset, 512) != 0 || REMAINDER(length, 512) != 0)
        return CARD_FATAL;
    result = fn_8001E590(file, length, offset, &card);
    if (result < 0)
        return result;
    dir = fn_8001B9D8(card);
    entry = &dir[file->number];
    result = fn_8001DE0C(card, entry);
    if (result == CARD_NO_PERMISSION)
        result = fn_8001DEA4(entry);
    if (result < 0)
        return fn_8001B308(card, result);
    fn_800317E4(buffer, (u32)length);
    card->apiCallback = callback ? callback : fn_8001A308;
    offset = (s32)REMAINDER(file->offset, card->sectorSize);
    length = (length < card->sectorSize - offset) ? length : card->sectorSize - offset;
    result = fn_80020788(file->channel, card->sectorSize * (u32)file->block + offset, length, buffer, fn_8001E748);
    if (result < 0)
        fn_8001B308(card, result);
    return result;
}
}
