// Vexx (GJXP51) - Dolphin memory card library: file status
// Range: 0x8001EEA8 - 0x8001F388
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.

#include "game/platform_card_types.hpp"

extern "C" {
// 0x8001EEA8: works out where the pictures are
static void fn_8001EEA8(CardEntry* entry, CardStatus* status) {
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
s32 fn_8001F0A0(s32 channel, s32 number, CardStatus* status) {
    CardControl* card;
    CardEntry* dir;
    CardEntry* entry;
    s32 result;
    if (number < 0 || number >= 127)
        return CARD_FATAL;
    result = fn_8001B250(channel, &card);
    if (result < 0)
        return result;
    dir = fn_8001B9D8(card);
    entry = &dir[number];
    result = fn_8001DE0C(card, entry);
    if (result == CARD_NO_PERMISSION)
        result = fn_8001DEA4(entry);
    if (result >= 0) {
        fn_8003C258(status->gameName, entry->gameName, 4);
        fn_8003C258(status->company, entry->company, 2);
        status->length = (u32)entry->length * card->sectorSize;
        fn_8003C258(status->fileName, entry->fileName, 32);
        status->time = entry->time;
        status->bannerFormat = entry->bannerFormat;
        status->iconAddress = entry->iconAddress;
        status->iconFormat = entry->iconFormat;
        status->iconSpeed = entry->iconSpeed;
        status->commentAddress = entry->commentAddress;
        fn_8001EEA8(entry, status);
    }
    return fn_8001B308(card, result);
}

// 0x8001F1CC
s32 fn_8001F1CC(s32 channel, s32 number, CardStatus* status, CardCallback callback) {
    CardControl* card;
    CardEntry* dir;
    CardEntry* entry;
    s32 result;
    if (number < 0 || number >= 127 || (status->iconAddress != 0xFFFFFFFF && status->iconAddress >= 512)
        || (status->commentAddress != 0xFFFFFFFF && status->commentAddress % 0x2000 > 0x2000 - 64))
        return CARD_FATAL;
    result = fn_8001B250(channel, &card);
    if (result < 0)
        return result;
    dir = fn_8001B9D8(card);
    entry = &dir[number];
    result = fn_8001DE0C(card, entry);
    if (result < 0)
        return fn_8001B308(card, result);
    entry->bannerFormat = status->bannerFormat;
    entry->iconAddress = status->iconAddress;
    entry->iconFormat = status->iconFormat;
    entry->iconSpeed = status->iconSpeed;
    entry->commentAddress = status->commentAddress;
    fn_8001EEA8(entry, status);
    if (entry->iconAddress == 0xFFFFFFFF)
        SET_ICON_SPEED(entry, 0, 1);
    entry->time = (u32)TICKS_TO_SECONDS(x_GetTimerTicks__Fv());
    result = fn_8001BB78(channel, callback);
    if (result < 0)
        fn_8001B308(card, result);
    return result;
}

// 0x8001F340
s32 fn_8001F340(s32 channel, s32 number, CardStatus* status) {
    s32 result = fn_8001F1CC(channel, number, status, fn_8001A30C);
    if (result < 0)
        return result;
    return fn_8001B4EC(channel);
}
}
