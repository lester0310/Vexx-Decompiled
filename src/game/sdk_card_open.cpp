// Vexx (GJXP51) - Dolphin memory card library: opening and closing files
// Range: 0x8001DDA4 - 0x8001E1F8
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.

#include "game/platform_card_types.hpp"

extern "C" {
// 0x8001DDA4: compares a file name with a directory entry
int fn_8001DDA4(CardEntry* entry, const char* name) {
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
s32 fn_8001DE0C(CardControl* card, CardEntry* entry) {
    if (entry->gameName[0] == 0xFF)
        return CARD_NO_FILE;
    if (card->diskId == &lbl_80301120
        || (fn_8003C1C8(entry->gameName, card->diskId->gameName, 4) == 0
            && fn_8003C1C8(entry->company, card->diskId->company, 2) == 0))
        return CARD_READY;
    return CARD_NO_PERMISSION;
}

// 0x8001DEA4: tells if every game may read a file
s32 fn_8001DEA4(CardEntry* entry) {
    if (entry->gameName[0] == 0xFF)
        return CARD_NO_FILE;
    if (entry->permission & 4)
        return CARD_READY;
    return CARD_NO_PERMISSION;
}

// 0x8001DED4: finds a file by name
s32 fn_8001DED4(CardControl* card, const char* name, s32* number) {
    CardEntry* dir;
    CardEntry* entry;
    s32 file;
    s32 result;
    if (!card->attached)
        return CARD_NO_CARD;
    dir = fn_8001B9D8(card);
    for (file = 0; file < 127; file++) {
        entry = &dir[file];
        result = fn_8001DE0C(card, entry);
        if (result < 0)
            continue;
        if (fn_8001DDA4(entry, name)) {
            *number = file;
            return CARD_READY;
        }
    }
    return CARD_NO_FILE;
}

// 0x8001E024
s32 fn_8001E024(s32 channel, const char* name, CardFile* file) {
    CardControl* card;
    s32 result;
    s32 number;
    CardEntry* dir;
    CardEntry* entry;
    file->channel = -1;
    result = fn_8001B250(channel, &card);
    if (result < 0)
        return result;
    result = fn_8001DED4(card, name, &number);
    if (result >= 0) {
        dir = fn_8001B9D8(card);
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
    return fn_8001B308(card, result);
}

// 0x8001E19C
s32 fn_8001E19C(CardFile* file) {
    CardControl* card;
    s32 result;
    result = fn_8001B250(file->channel, &card);
    if (result < 0)
        return result;
    file->channel = -1;
    return fn_8001B308(card, CARD_READY);
}

// 0x8001E1F0: the library does not track open files
int fn_8001E1F0(CardControl*, s32) { return 0; }
}
