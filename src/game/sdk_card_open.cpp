// Vexx (GJXP51) - Dolphin memory card library: opening and closing files
// Range: 0x8001DDA4 - 0x8001E1F8
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.

#include "game/platform_card_types.hpp"

extern "C" {
// 0x8001DDA4: compares a file name with a directory entry
// Name from the official library, identified by use; not in the PS2 symbols.
int __CARDCompareFileName(CardEntry* entry, const char* name) {
    char* entryName;
    char c1;
    char c2;
    int n;
    entryName = (char*)entry->fileName;
    n = 32;
    while (--n >= 0) {
        if ((c1 = *entryName++) != (c2 = *name++))
            return 0;
        else if (c2 == 0)
            return 1;
    }
    if (*name == 0)
        return 1;
    return 0;
}

// 0x8001DE0C: tells if the game owns a file
// Name from the official library, identified by use; not in the PS2 symbols.
s32 __CARDAccess(CardControl* card, CardEntry* entry) {
    if (entry->gameName[0] == 0xFF)
        return CARD_NO_FILE;
    if (card->diskId == &__CARDDiskNone
        || (memcmp(entry->gameName, card->diskId->gameName, 4) == 0
            && memcmp(entry->company, card->diskId->company, 2) == 0))
        return CARD_READY;
    return CARD_NO_PERMISSION;
}

// 0x8001DEA4: tells if every game may read a file
// Name from the official library, identified by use; not in the PS2 symbols.
s32 __CARDIsPublic(CardEntry* entry) {
    if (entry->gameName[0] == 0xFF)
        return CARD_NO_FILE;
    if (entry->permission & 4)
        return CARD_READY;
    return CARD_NO_PERMISSION;
}

// 0x8001DED4: finds a file by name
// Name from the official library, identified by use; not in the PS2 symbols.
s32 __CARDGetFileNo(CardControl* card, const char* name, s32* number) {
    CardEntry* dir;
    CardEntry* entry;
    s32 file;
    s32 result;
    if (!card->attached)
        return CARD_NO_CARD;
    dir = __CARDGetDirBlock(card);
    for (file = 0; file < 127; file++) {
        entry = &dir[file];
        result = __CARDAccess(card, entry);
        if (result < 0)
            continue;
        if (__CARDCompareFileName(entry, name)) {
            *number = file;
            return CARD_READY;
        }
    }
    return CARD_NO_FILE;
}

// 0x8001E024
// Name from the official library, identified by use; not in the PS2 symbols.
s32 CARDOpen(s32 channel, const char* name, CardFile* file) {
    CardControl* card;
    s32 result;
    s32 number;
    CardEntry* dir;
    CardEntry* entry;
    file->channel = -1;
    result = __CARDGetControlBlock(channel, &card);
    if (result < 0)
        return result;
    result = __CARDGetFileNo(card, name, &number);
    if (result >= 0) {
        dir = __CARDGetDirBlock(card);
        entry = &dir[number];
        if (!IS_VALID_BLOCK(card, entry->startBlock)) {
            result = CARD_BROKEN;
        } else {
            file->channel = channel;
            file->number = number;
            file->offset = 0;
            file->block = entry->startBlock;
        }
    }
    return __CARDPutControlBlock(card, result);
}

// 0x8001E19C
// Name from the official library, identified by use; not in the PS2 symbols.
s32 CARDClose(CardFile* file) {
    CardControl* card;
    s32 result;
    result = __CARDGetControlBlock(file->channel, &card);
    if (result < 0)
        return result;
    file->channel = -1;
    return __CARDPutControlBlock(card, CARD_READY);
}

// 0x8001E1F0: the library does not track open files
// Name from the official library, identified by use; not in the PS2 symbols.
int __CARDIsOpened(CardControl*, s32) { return 0; }
}
