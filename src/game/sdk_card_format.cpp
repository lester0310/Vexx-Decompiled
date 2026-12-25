// Vexx (GJXP51) - Dolphin memory card library: formatting a card
// Range: 0x8001D5C0 - 0x8001DDA4
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.

#include "game/platform_card_types.hpp"

extern "C" {
// 0x8001D5C0: a step of a format ended
// Name from the official library, identified by use; not in the PS2 symbols.
void FormatCallback(s32 channel, s32 result) {
    CardControl* card;
    CardCallback callback;
    int step;
    card = &lbl_80300F00[channel];
    if (result < 0)
        goto error;
    ++card->formatStep;
    if (card->formatStep < 5) {
        result = __CARDEraseSector(channel, (u32)card->sectorSize * card->formatStep, FormatCallback);
        if (result >= 0)
            return;
    } else if (card->formatStep < 10) {
        step = card->formatStep - 5;
        result = __CARDWrite(channel, (u32)card->sectorSize * step, 0x2000, (u8*)card->workArea + 0x2000 * step, FormatCallback);
        if (result >= 0)
            return;
    } else {
        card->currentDir = (CardEntry*)((u8*)card->workArea + 0x2000);
        memcpy(card->currentDir, (u8*)card->workArea + 0x4000, 0x2000);
        card->currentFat = (u16*)((u8*)card->workArea + 0x6000);
        memcpy(card->currentFat, (u8*)card->workArea + 0x8000, 0x2000);
    }
error:
    callback = card->apiCallback;
    card->apiCallback = 0;
    __CARDPutControlBlock(card, result);
    callback(channel, result);
}

// 0x8001D704: starts a format
// Name from the official library, identified by use; not in the PS2 symbols.
s32 __CARDFormatRegionAsync(s32 channel, u16 encoding, CardCallback callback) {
    CardControl* card;
    CardId* id;
    CardEntry* dir;
    u16* fat;
    s16 i;
    s32 result;
    Settings* settings;
    SettingsEx* settingsEx;
    u16 videoStatus;
    s64 time;
    s64 random;
    CardDirCheck* check;
    result = __CARDGetControlBlock(channel, &card);
    if (result < 0)
        return result;
    id = (CardId*)card->workArea;
    memset(id, 0xFF, 0x2000);
    videoStatus = videoInterface[55];
    id->encoding = encoding;
    settings = __OSLockSram();
    *(u32*)&id->serial[20] = settings->counterBias;
    *(u32*)&id->serial[24] = settings->language;
    __OSUnlockSram(0);
    random = time = OSGetTime();
    settingsEx = __OSLockSramEx();
    for (i = 0; i < 12; i++) {
        random = (random * 1103515245 + 12345) >> 16;
        id->serial[i] = (u8)(settingsEx->flashId[channel][i] + random);
        random = ((random * 1103515245 + 12345) >> 16) & 0x7FFF;
    }
    __OSUnlockSramEx(0);
    *(u32*)&id->serial[28] = videoStatus;
    *(s64*)&id->serial[12] = time;
    id->deviceId = 0;
    id->size = card->size;
    __CARDCheckSum((u16*)id, sizeof(CardId) - 4, &id->checkSum, &id->checkSumInverse);
    for (i = 0; i < 2; i++) {
        dir = (CardEntry*)((u8*)card->workArea + (1 + i) * 0x2000);
        memset(dir, 0xFF, 0x2000);
        check = (CardDirCheck*)&dir[127];
        check->checkCode = i;
        __CARDCheckSum((u16*)dir, 0x2000 - 4, &check->checkSum, &check->checkSumInverse);
    }
    for (i = 0; i < 2; i++) {
        fat = (u16*)((u8*)card->workArea + (3 + i) * 0x2000);
        memset(fat, 0, 0x2000);
        fat[2] = i;
        fat[3] = (u16)(card->blockCount - 5);
        fat[4] = 4;
        __CARDCheckSum(&fat[2], 0x2000 - 4, &fat[0], &fat[1]);
    }
    card->apiCallback = callback ? callback : __CARDDefaultApiCallback;
    DCStoreRange(card->workArea, 5 * 0x2000);
    card->formatStep = 0;
    result = __CARDEraseSector(channel, (u32)card->sectorSize * card->formatStep, FormatCallback);
    if (result < 0)
        __CARDPutControlBlock(card, result);
    return result;
}

// 0x8001DD5C
// Name from the official library, identified by use; not in the PS2 symbols.
s32 CARDFormatAsync(s32 channel, CardCallback callback) { return __CARDFormatRegionAsync(channel, OSGetFontEncode(), callback); }
}
