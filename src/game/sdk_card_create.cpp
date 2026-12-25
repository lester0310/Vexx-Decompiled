// Vexx (GJXP51) - Dolphin memory card library: creating files
// Range: 0x8001E1F8 - 0x8001E590
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.

#include "game/platform_card_types.hpp"

extern "C" {
// 0x8001E1F8: the blocks are taken; fill in the directory entry
// Name from the official library, identified by use; not in the PS2 symbols.
static void CreateCallbackFat(s32 channel, s32 result) {
    CardControl* card;
    CardEntry* dir;
    CardEntry* entry;
    CardCallback callback;
    card = &lbl_80300F00[channel];
    callback = card->apiCallback;
    card->apiCallback = 0;
    if (result < 0)
        goto error;
    dir = __CARDGetDirBlock(card);
    entry = &dir[card->freeNumber];
    memcpy(entry->gameName, card->diskId->gameName, 4);
    memcpy(entry->company, card->diskId->company, 2);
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
    entry->time = (u32)TICKS_TO_SECONDS(OSGetTime());
    result = __CARDUpdateDir(channel, callback);
    if (result < 0)
        goto error;
    return;
error:
    __CARDPutControlBlock(card, result);
    if (callback)
        callback(channel, result);
}

// 0x8001E328
// Name from the official library, identified by use; not in the PS2 symbols.
s32 CARDCreateAsync(s32 channel, const char* name, u32 size, CardFile* file, CardCallback callback) {
    CardControl* card;
    CardEntry* dir;
    CardEntry* entry;
    s32 result;
    u16 number;
    u16 freeNumber;
    u16* fat;
    if (strlen(name) > 32)
        return CARD_NAME_TOO_LONG;
    result = __CARDGetControlBlock(channel, &card);
    if (result < 0)
        return result;
    if (size <= 0 || (size % card->sectorSize) != 0)
        return CARD_FATAL;
    freeNumber = 0xFFFF;
    dir = __CARDGetDirBlock(card);
    for (number = 0; number < 127; number++) {
        entry = &dir[number];
        if (entry->gameName[0] == 0xFF) {
            if (freeNumber == 0xFFFF)
                freeNumber = number;
        } else if (memcmp(entry->gameName, card->diskId->gameName, 4) == 0
                   && memcmp(entry->company, card->diskId->company, 2) == 0 && __CARDCompareFileName(entry, name)) {
            return __CARDPutControlBlock(card, CARD_EXISTS);
        }
    }
    if (freeNumber == 0xFFFF)
        return __CARDPutControlBlock(card, CARD_NO_ENTRY);
    fat = __CARDGetFatBlock(card);
    if (card->sectorSize * fat[3] < size)
        return __CARDPutControlBlock(card, CARD_NO_SPACE);
    card->apiCallback = callback ? callback : __CARDDefaultApiCallback;
    card->freeNumber = freeNumber;
    entry = &dir[freeNumber];
    entry->length = (u16)(size / card->sectorSize);
    strncpy((char*)entry->fileName, name, 32);
    card->fileInfo = file;
    file->channel = channel;
    file->number = freeNumber;
    result = __CARDAllocBlock(channel, size / card->sectorSize, CreateCallbackFat);
    if (result < 0)
        return __CARDPutControlBlock(card, result);
    return result;
}

// 0x8001E548
// Name from the official library, identified by use; not in the PS2 symbols.
s32 CARDCreate(s32 channel, const char* name, u32 size, CardFile* file) {
    s32 result = CARDCreateAsync(channel, name, size, file, __CARDSyncCallback);
    if (result < 0)
        return result;
    return __CARDSync(channel);
}
}
