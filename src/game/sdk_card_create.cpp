// Vexx (GJXP51) - Dolphin memory card library: creating files
// Range: 0x8001E1F8 - 0x8001E590
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.

#include "game/platform_card_types.hpp"

extern "C" {
// 0x8001E1F8: the blocks are taken; fill in the directory entry
static void fn_8001E1F8(s32 channel, s32 result) {
    CardControl* card;
    CardEntry* dir;
    CardEntry* entry;
    CardCallback callback;
    card = &lbl_80300F00[channel];
    callback = card->apiCallback;
    card->apiCallback = 0;
    if (result < 0)
        goto error;
    dir = fn_8001B9D8(card);
    entry = &dir[card->freeNumber];
    fn_8003C258(entry->gameName, card->diskId->gameName, 4);
    fn_8003C258(entry->company, card->diskId->company, 2);
    entry->permission = 4;
    entry->copyTimes = 0;
    entry->startBlock = card->startBlock;
    entry->bannerFormat = 0;
    entry->iconAddress = 0xFFFFFFFF;
    entry->iconFormat = 0;
    entry->iconSpeed = 0;
    entry->commentAddress = 0xFFFFFFFF;
    SET_ICON_SPEED(entry, 0, 1);
    card->fileInfo->offset = 0;
    card->fileInfo->block = entry->startBlock;
    entry->time = (u32)TICKS_TO_SECONDS(x_GetTimerTicks__Fv());
    result = fn_8001BB78(channel, callback);
    if (result < 0)
        goto error;
    return;
error:
    fn_8001B308(card, result);
    if (callback)
        callback(channel, result);
}

// 0x8001E328
s32 fn_8001E328(s32 channel, const char* name, u32 size, CardFile* file, CardCallback callback) {
    CardControl* card;
    CardEntry* dir;
    CardEntry* entry;
    s32 result;
    u16 number;
    u16 freeNumber;
    u16* fat;
    if (fn_8003C47C(name) > 32)
        return CARD_NAME_TOO_LONG;
    result = fn_8001B250(channel, &card);
    if (result < 0)
        return result;
    if (size <= 0 || (size % card->sectorSize) != 0)
        return CARD_FATAL;
    freeNumber = 0xFFFF;
    dir = fn_8001B9D8(card);
    for (number = 0; number < 127; number++) {
        entry = &dir[number];
        if (entry->gameName[0] == 0xFF) {
            if (freeNumber == 0xFFFF)
                freeNumber = number;
        } else if (fn_8003C1C8(entry->gameName, card->diskId->gameName, 4) == 0
                   && fn_8003C1C8(entry->company, card->diskId->company, 2) == 0 && fn_8001DDA4(entry, name)) {
            return fn_8001B308(card, CARD_EXISTS);
        }
    }
    if (freeNumber == 0xFFFF)
        return fn_8001B308(card, CARD_NO_ENTRY);
    fat = fn_8001B5D4(card);
    if (card->sectorSize * fat[3] < size)
        return fn_8001B308(card, CARD_NO_SPACE);
    card->apiCallback = callback ? callback : fn_8001A308;
    card->freeNumber = freeNumber;
    entry = &dir[freeNumber];
    entry->length = (u16)(size / card->sectorSize);
    fn_8003C4E8((char*)entry->fileName, name, 32);
    card->fileInfo = file;
    file->channel = channel;
    file->number = freeNumber;
    result = fn_8001B778(channel, size / card->sectorSize, fn_8001E1F8);
    if (result < 0)
        return fn_8001B308(card, result);
    return result;
}

// 0x8001E548
s32 fn_8001E548(s32 channel, const char* name, u32 size, CardFile* file) {
    s32 result = fn_8001E328(channel, name, size, file, fn_8001A30C);
    if (result < 0)
        return result;
    return fn_8001B4EC(channel);
}
}
