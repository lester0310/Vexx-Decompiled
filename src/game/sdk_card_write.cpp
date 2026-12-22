// Vexx (GJXP51) - Dolphin memory card library: writing files
// Range: 0x8001E9C0 - 0x8001ECF4
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.

#include "game/platform_card_types.hpp"

extern "C" {
static void fn_8001EB30(s32 channel, s32 result);

// 0x8001E9C0: a sector was written; erase the next one
static void fn_8001E9C0(s32 channel, s32 result) {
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
        dir = fn_8001B9D8(card);
        entry = &dir[file->number];
        entry->time = (u32)TICKS_TO_SECONDS(x_GetTimerTicks__Fv());
        callback = card->apiCallback;
        card->apiCallback = 0;
        result = fn_8001BB78(channel, callback);
    } else {
        fat = fn_8001B5D4(card);
        file->offset += card->sectorSize;
        file->block = fat[file->block];
        if (!IS_VALID_BLOCK(card, file->block)) {
            result = CARD_BROKEN;
            goto error;
        }
        result = fn_8001B09C(channel, card->sectorSize * (u32)file->block, fn_8001EB30);
    }
    if (result < 0)
        goto error;
    return;
error:
    callback = card->apiCallback;
    card->apiCallback = 0;
    fn_8001B308(card, result);
    callback(channel, result);
}

// 0x8001EB30: a sector was erased; write it
static void fn_8001EB30(s32 channel, s32 result) {
    CardControl* card;
    CardCallback callback;
    CardFile* file;
    card = &lbl_80300F00[channel];
    if (result < 0)
        goto error;
    file = card->fileInfo;
    result = fn_800208C8(channel, card->sectorSize * (u32)file->block, card->sectorSize, card->buffer, fn_8001E9C0);
    if (result < 0)
        goto error;
    return;
error:
    callback = card->apiCallback;
    card->apiCallback = 0;
    fn_8001B308(card, result);
    callback(channel, result);
}

// 0x8001EBE0
s32 fn_8001EBE0(CardFile* file, void* buffer, s32 length, s32 offset, CardCallback callback) {
    CardControl* card;
    s32 result;
    CardEntry* dir;
    CardEntry* entry;
    result = fn_8001E590(file, length, offset, &card);
    if (result < 0)
        return result;
    if (REMAINDER(offset, card->sectorSize) != 0 || REMAINDER(length, card->sectorSize) != 0)
        return fn_8001B308(card, CARD_FATAL);
    dir = fn_8001B9D8(card);
    entry = &dir[file->number];
    result = fn_8001DE0C(card, entry);
    if (result < 0)
        return fn_8001B308(card, result);
    fn_80031848(buffer, (u32)length);
    card->apiCallback = callback ? callback : fn_8001A308;
    card->buffer = buffer;
    result = fn_8001B09C(file->channel, card->sectorSize * (u32)file->block, fn_8001EB30);
    if (result < 0)
        fn_8001B308(card, result);
    return result;
}
}
