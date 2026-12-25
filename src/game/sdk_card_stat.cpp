// Vexx (GJXP51) - Dolphin memory card library: file status
// Range: 0x8001EEA8 - 0x8001F388
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.

#include "game/platform_card_types.hpp"

extern "C" {
// 0x8001EEA8: works out where the pictures are
// Name from the official library, identified by use; not in the PS2 symbols.
static void UpdateIconOffsets(CardEntry* entry, CardStatus* status) {
    u32 offset;
    int hasPalette;
    int i;
    offset = entry->iconAddress;
    if (offset == 0xFFFFFFFF) {
        status->bannerFormat = 0;
        status->iconFormat = 0;
        status->iconSpeed = 0;
        offset = 0;
    }
    hasPalette = 0;
    switch (entry->bannerFormat & 3) {
    case 1:
        status->offsetBanner = offset;
        offset += 96 * 32;
        status->offsetBannerPalette = offset;
        offset += 512;
        break;
    case 2:
        status->offsetBanner = offset;
        offset += 2 * 96 * 32;
        status->offsetBannerPalette = 0xFFFFFFFF;
        break;
    default:
        status->offsetBanner = 0xFFFFFFFF;
        status->offsetBannerPalette = 0xFFFFFFFF;
        break;
    }
    for (i = 0; i < 8; ++i) {
        switch ((entry->iconFormat >> (2 * i)) & 3) {
        case 1:
            status->offsetIcon[i] = offset;
            offset += 32 * 32;
            hasPalette = 1;
            break;
        case 2:
            status->offsetIcon[i] = offset;
            offset += 2 * 32 * 32;
            break;
        default:
            status->offsetIcon[i] = 0xFFFFFFFF;
            break;
        }
    }
    if (hasPalette) {
        status->offsetIconPalette = offset;
        offset += 512;
    } else {
        status->offsetIconPalette = 0xFFFFFFFF;
    }
    status->offsetData = offset;
}

// 0x8001F0A0
// Name from the official library, identified by use; not in the PS2 symbols.
s32 CARDGetStatus(s32 channel, s32 number, CardStatus* status) {
    CardControl* card;
    CardEntry* dir;
    CardEntry* entry;
    s32 result;
    if (number < 0 || number >= 127)
        return CARD_FATAL;
    result = __CARDGetControlBlock(channel, &card);
    if (result < 0)
        return result;
    dir = __CARDGetDirBlock(card);
    entry = &dir[number];
    result = __CARDAccess(card, entry);
    if (result == CARD_NO_PERMISSION)
        result = __CARDIsPublic(entry);
    if (result >= 0) {
        memcpy(status->gameName, entry->gameName, 4);
        memcpy(status->company, entry->company, 2);
        status->length = (u32)entry->length * card->sectorSize;
        memcpy(status->fileName, entry->fileName, 32);
        status->time = entry->time;
        status->bannerFormat = entry->bannerFormat;
        status->iconAddress = entry->iconAddress;
        status->iconFormat = entry->iconFormat;
        status->iconSpeed = entry->iconSpeed;
        status->commentAddress = entry->commentAddress;
        UpdateIconOffsets(entry, status);
    }
    return __CARDPutControlBlock(card, result);
}

// 0x8001F1CC
// Name from the official library, identified by use; not in the PS2 symbols.
s32 CARDSetStatusAsync(s32 channel, s32 number, CardStatus* status, CardCallback callback) {
    CardControl* card;
    CardEntry* dir;
    CardEntry* entry;
    s32 result;
    if (number < 0 || number >= 127 || (status->iconAddress != 0xFFFFFFFF && status->iconAddress >= 512)
        || (status->commentAddress != 0xFFFFFFFF && status->commentAddress % 0x2000 > 0x2000 - 64))
        return CARD_FATAL;
    result = __CARDGetControlBlock(channel, &card);
    if (result < 0)
        return result;
    dir = __CARDGetDirBlock(card);
    entry = &dir[number];
    result = __CARDAccess(card, entry);
    if (result < 0)
        return __CARDPutControlBlock(card, result);
    entry->bannerFormat = status->bannerFormat;
    entry->iconAddress = status->iconAddress;
    entry->iconFormat = status->iconFormat;
    entry->iconSpeed = status->iconSpeed;
    entry->commentAddress = status->commentAddress;
    UpdateIconOffsets(entry, status);
    if (entry->iconAddress == 0xFFFFFFFF)
        SET_ICON_SPEED(entry, 0, 1);
    entry->time = (u32)TICKS_TO_SECONDS(OSGetTime());
    result = __CARDUpdateDir(channel, callback);
    if (result < 0)
        __CARDPutControlBlock(card, result);
    return result;
}

// 0x8001F340
// Name from the official library, identified by use; not in the PS2 symbols.
s32 CARDSetStatus(s32 channel, s32 number, CardStatus* status) {
    s32 result = CARDSetStatusAsync(channel, number, status, __CARDSyncCallback);
    if (result < 0)
        return result;
    return __CARDSync(channel);
}
}
