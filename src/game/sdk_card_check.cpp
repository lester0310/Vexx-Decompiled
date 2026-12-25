// Vexx (GJXP51) - Dolphin memory card library: checksums and repair
// Range: 0x8001BC3C - 0x8001CB78
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.

#include "game/platform_card_types.hpp"

extern "C" {
// 0x8001BC3C: sums 16-bit words and their complements
// Name from the official library, identified by use; not in the PS2 symbols.
void __CARDCheckSum(u16* data, int length, u16* checkSum, u16* checkSumInverse) {
    int i;
    length /= sizeof(u16);
    *checkSum = *checkSumInverse = 0;
    for (i = 0; i < length; i++, data++) {
        *checkSum += *data;
        *checkSumInverse += ~*data;
    }
    if (*checkSum == 0xFFFF)
        *checkSum = 0;
    if (*checkSumInverse == 0xFFFF)
        *checkSumInverse = 0;
}

// 0x8001BDEC: compares the first sector with the card's identity
// Name from the official library, identified by use; not in the PS2 symbols.
s32 VerifyID(CardControl* card) {
    CardId* id;
    u16 checkSum;
    u16 checkSumInverse;
    SettingsEx* settings;
    s64 random;
    int i;
    s32 channel;
    id = (CardId*)card->workArea;
    if (id->deviceId != 0 || id->size != card->size)
        return CARD_BROKEN;
    __CARDCheckSum((u16*)id, sizeof(CardId) - 4, &checkSum, &checkSumInverse);
    if (id->checkSum != checkSum || id->checkSumInverse != checkSumInverse)
        return CARD_BROKEN;
    if (id->encoding != OSGetFontEncode())
        return CARD_WRONG_ENCODING;
    random = *(s64*)&id->serial[12];
    settings = __OSLockSramEx();
    channel = card - lbl_80300F00;
    for (i = 0; i < 12; i++) {
        random = (random * 1103515245 + 12345) >> 16;
        if (id->serial[i] != (u8)(settings->flashId[channel][i] + random)) {
            __OSUnlockSramEx(0);
            return CARD_BROKEN;
        }
        random = ((random * 1103515245 + 12345) >> 16) & 0x7FFF;
    }
    __OSUnlockSramEx(0);
    return CARD_READY;
}

// 0x8001C070: checks both directories, returns the number of broken ones
// Name from the official library, identified by use; not in the PS2 symbols.
s32 VerifyDir(CardControl* card, int* outCurrent) {
    CardEntry* dir[2];
    CardDirCheck* check[2];
    u16 checkSum;
    u16 checkSumInverse;
    int i;
    int errors;
    int current;
    int difference;
    current = errors = 0;
    for (i = 0; i < 2; i++) {
        dir[i] = (CardEntry*)((u8*)card->workArea + (1 + i) * 0x2000);
        check[i] = (CardDirCheck*)&dir[i][127];
        __CARDCheckSum((u16*)dir[i], 0x2000 - 4, &checkSum, &checkSumInverse);
        if (checkSum != check[i]->checkSum || checkSumInverse != check[i]->checkSumInverse) {
            ++errors;
            current = i;
            card->currentDir = 0;
        }
    }
    if (errors == 0) {
        if (card->currentDir == 0) {
            difference = check[0]->checkCode - check[1]->checkCode;
            if (difference < 0)
                current = 0;
            else
                current = 1;
            card->currentDir = dir[current];
            memcpy(dir[current], dir[current ^ 1], 0x2000);
        } else {
            current = (card->currentDir == dir[0]) ? 0 : 1;
        }
    }
    if (outCurrent)
        *outCurrent = current;
    return errors;
}

// 0x8001C2B0: checks both allocation tables, returns the number of broken ones
// Name from the official library, identified by use; not in the PS2 symbols.
s32 VerifyFAT(CardControl* card, int* outCurrent) {
    u16* fat[2];
    u16* table;
    u16 block;
    u16 freeBlocks;
    int i;
    u16 checkSum;
    u16 checkSumInverse;
    int errors;
    int current;
    current = errors = 0;
    for (i = 0; i < 2; i++) {
        table = fat[i] = (u16*)((u8*)card->workArea + (3 + i) * 0x2000);
        __CARDCheckSum(&table[2], 0x2000 - 4, &checkSum, &checkSumInverse);
        if (table[0] != checkSum || table[1] != checkSumInverse) {
            ++errors;
            current = i;
            card->currentFat = 0;
            continue;
        }
        freeBlocks = 0;
        for (block = 5; block < card->blockCount; block++) {
            if (table[block] == 0)
                freeBlocks++;
        }
        if (freeBlocks != table[3]) {
            ++errors;
            current = i;
            card->currentFat = 0;
            continue;
        }
    }
    if (errors == 0) {
        if (card->currentFat == 0) {
            if ((s16)fat[0][2] - (s16)fat[1][2] < 0)
                current = 0;
            else
                current = 1;
            card->currentFat = fat[current];
            memcpy(fat[current], fat[current ^ 1], 0x2000);
        } else {
            current = (card->currentFat == fat[0]) ? 0 : 1;
        }
    }
    if (outCurrent)
        *outCurrent = current;
    return errors;
}

// 0x8001C534
// Name from the official library, identified by use; not in the PS2 symbols.
s32 __CARDVerify(CardControl* card) {
    s32 result;
    int errors;
    result = VerifyID(card);
    if (result < 0)
        return result;
    errors = VerifyDir(card, 0);
    errors += VerifyFAT(card, 0);
    switch (errors) {
    case 0:
        return CARD_READY;
    case 1:
        return CARD_BROKEN;
    default:
        return CARD_BROKEN;
    }
}

// 0x8001C5C0: checks a card and repairs the broken copies
// Name from the official library, identified by use; not in the PS2 symbols.
s32 CARDCheckExAsync(s32 channel, s32* transferBytes, CardCallback callback) {
    CardControl* card;
    CardEntry* dir[2];
    u16* fat[2];
    u16* map;
    s32 result;
    int errors;
    int currentFat;
    int currentDir;
    s32 file;
    u16 block;
    u16 nextBlock;
    u16 count;
    u16 freeBlocks;
    int updateFat = 0;
    int updateDir = 0;
    int updateOrphan = 0;
    int enabled;
    CardEntry* entry;
    int changed;
    if (transferBytes)
        *transferBytes = 0;
    result = __CARDGetControlBlock(channel, &card);
    if (result < 0)
        return result;
    result = VerifyID(card);
    if (result < 0)
        return __CARDPutControlBlock(card, result);
    errors = VerifyDir(card, &currentDir);
    errors += VerifyFAT(card, &currentFat);
    if (errors > 1)
        return __CARDPutControlBlock(card, CARD_BROKEN);
    dir[0] = (CardEntry*)((u8*)card->workArea + 0x2000);
    dir[1] = (CardEntry*)((u8*)card->workArea + 0x4000);
    fat[0] = (u16*)((u8*)card->workArea + 0x6000);
    fat[1] = (u16*)((u8*)card->workArea + 0x8000);
    switch (errors) {
    case 0:
        break;
    case 1:
        if (!card->currentDir) {
            card->currentDir = dir[currentDir];
            memcpy(dir[currentDir], dir[currentDir ^ 1], 0x2000);
            updateDir = 1;
        } else {
            card->currentFat = fat[currentFat];
            memcpy(fat[currentFat], fat[currentFat ^ 1], 0x2000);
            updateFat = 1;
        }
        break;
    }
    map = fat[currentFat ^ 1];
    memset(map, 0, 0x2000);
    for (file = 0; file < 127; file++) {
        entry = &card->currentDir[file];
        if (entry->gameName[0] == 0xFF)
            continue;
        for (block = entry->startBlock, count = 0; block != 0xFFFF && count < entry->length;
             block = card->currentFat[block], ++count) {
            if (!IS_VALID_BLOCK(card, block) || 1 < ++map[block])
                return __CARDPutControlBlock(card, CARD_BROKEN);
        }
        if (count != entry->length || block != 0xFFFF)
            return __CARDPutControlBlock(card, CARD_BROKEN);
    }
    freeBlocks = 0;
    for (block = 5; block < card->blockCount; block++) {
        nextBlock = card->currentFat[block];
        if (map[block] == 0) {
            if (nextBlock != 0) {
                card->currentFat[block] = 0;
                updateOrphan = 1;
            }
            freeBlocks++;
        } else if (!IS_VALID_BLOCK(card, nextBlock) && nextBlock != 0xFFFF) {
            return __CARDPutControlBlock(card, CARD_BROKEN);
        }
    }
    if (freeBlocks != card->currentFat[3]) {
        card->currentFat[3] = freeBlocks;
        updateOrphan = 1;
    }
    if (updateOrphan)
        __CARDCheckSum(&card->currentFat[2], 0x2000 - 4, &card->currentFat[0], &card->currentFat[1]);
    memcpy(fat[currentFat ^ 1], fat[currentFat], 0x2000);
    if (updateDir) {
        if (transferBytes)
            *transferBytes = 0x2000;
        return __CARDUpdateDir(channel, callback);
    }
    changed = updateFat | updateOrphan;
    if (changed) {
        if (transferBytes)
            *transferBytes = 0x2000;
        return __CARDUpdateFatBlock(channel, card->currentFat, callback);
    }
    __CARDPutControlBlock(card, CARD_READY);
    if (callback) {
        enabled = OSDisableInterrupts();
        callback(channel, CARD_READY);
        OSRestoreInterrupts(enabled);
    }
    return CARD_READY;
}

// 0x8001CB50
// Name from the official library, identified by use; not in the PS2 symbols.
s32 CARDCheckAsync(s32 channel, CardCallback callback) {
    s32 transferBytes;
    return CARDCheckExAsync(channel, &transferBytes, callback);
}
}
