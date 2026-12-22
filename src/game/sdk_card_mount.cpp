// Vexx (GJXP51) - Dolphin memory card library: mounting a card
// Range: 0x8001CB78 - 0x8001D5C0
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.

#include "game/platform_card_types.hpp"

extern "C" {
u16 lbl_8031FE60 = 0xFFFF; // vendor of the cards the game accepts
u32 lbl_802A05D0[8] = {0x2000, 0x4000, 0x8000, 0x10000, 0x20000, 0x40000, 0, 0}; // sector sizes
u32 lbl_802A05F0[8] = {4, 8, 16, 32, 64, 128, 256, 512};                          // latencies
void fn_8001D1D0(s32 channel, s32 result);
void fn_8001D478(s32 channel, s32 result);

// 0x8001CB78: tells if an expansion device is a memory card
int fn_8001CB78(u32 id) {
    u32 size;
    s32 sectorSize;
    if ((id & 0xFFFF0000) && (id != 0x80000004 || lbl_8031FE60 == 0xFFFF))
        return 0;
    if (id & 3)
        return 0;
    size = id & 0xFC;
    switch (size) {
    case 4:
    case 8:
    case 16:
    case 32:
    case 64:
    case 128:
        break;
    default:
        return 0;
    }
    sectorSize = lbl_802A05D0[(id & 0x3800) >> 11];
    if (sectorSize == 0)
        return 0;
    if ((size * 1024 * 1024 / 8) / sectorSize < 8)
        return 0;
    return 1;
}

// 0x8001CC44: looks for a card in a slot
s32 fn_8001CC44(s32 channel, s32* size, s32* sectorSize) {
    u32 id;
    CardControl* card;
    int enabled;
    s32 result;
    int probe;
    if (channel < 0 || channel >= 2)
        return CARD_FATAL;
    if (gameChoice & 0x80)
        return CARD_NO_CARD;
    card = &lbl_80300F00[channel];
    enabled = fn_80032A14();
    probe = fn_80025F1C(channel);
    if (probe == -1) {
        result = CARD_NO_CARD;
    } else if (probe == 0) {
        result = CARD_BUSY;
    } else if (card->attached) {
        if (card->mountStep < 1) {
            result = CARD_BUSY;
        } else {
            if (size)
                *size = card->size;
            if (sectorSize)
                *sectorSize = card->sectorSize;
            result = CARD_READY;
        }
    } else if (fn_80026A60(channel) & 8) {
        result = CARD_WRONG_DEVICE;
    } else if (!fn_80026AA0(channel, 0, &id)) {
        result = CARD_BUSY;
    } else if (fn_8001CB78(id)) {
        if (size)
            *size = (s32)(id & 0xFC);
        if (sectorSize)
            *sectorSize = lbl_802A05D0[(id & 0x3800) >> 11];
        result = CARD_READY;
    } else {
        result = CARD_WRONG_DEVICE;
    }
    fn_80032A3C(enabled);
    return result;
}

// 0x8001CDC0: does the next step of a mount
s32 fn_8001CDC0(s32 channel) {
    CardControl* card;
    u32 id;
    u8 status;
    s32 result;
    SettingsEx* settings;
    int i;
    u8 checkSum;
    int step;
    u16 vendorId;
    card = &lbl_80300F00[channel];
    if (card->mountStep == 0) {
        if (fn_80026AA0(channel, 0, &id) == 0)
            result = CARD_NO_CARD;
        else if (fn_8001CB78(id))
            result = CARD_READY;
        else
            result = CARD_WRONG_DEVICE;
        if (result < 0)
            goto error;
        card->cardId = id;
        card->size = (u16)(id & 0xFC);
        card->sectorSize = lbl_802A05D0[(id & 0x3800) >> 11];
        card->blockCount = (u16)((card->size * 1024 * 1024 / 8) / card->sectorSize);
        card->latency = lbl_802A05F0[(id & 0x700) >> 8];
        result = fn_8001A80C(channel);
        if (result < 0)
            goto error;
        result = fn_8001A71C(channel, &status);
        if (result < 0)
            goto error;
        if (!fn_80025E9C(channel)) {
            result = CARD_NO_CARD;
            goto error;
        }
        if (!(status & 0x40)) {
            result = fn_8001F7C0(channel, card->id);
            if (result < 0)
                goto error;
            checkSum = 0;
            settings = fn_80034010();
            for (i = 0; i < 12; i++) {
                settings->flashId[channel][i] = card->id[i];
                checkSum += card->id[i];
            }
            settings->flashIdCheckSum[channel] = (u8)~checkSum;
            fn_80034398(1);
            return result;
        } else {
            card->mountStep = 1;
            checkSum = 0;
            settings = fn_80034010();
            for (i = 0; i < 12; i++)
                checkSum += settings->flashId[channel][i];
            fn_80034398(0);
            if (settings->flashIdCheckSum[channel] != (u8)~checkSum) {
                result = CARD_IO_ERROR;
                goto error;
            }
        }
    }
    if (card->mountStep == 1) {
        if (card->cardId == 0x80000004) {
            settings = fn_80034010();
            vendorId = *(u16*)settings->flashId[channel];
            fn_80034398(0);
            if (lbl_8031FE60 == 0xFFFF || vendorId != lbl_8031FE60) {
                result = CARD_WRONG_DEVICE;
                goto error;
            }
        }
        card->mountStep = 2;
        result = fn_8001A65C(channel, 1);
        if (result < 0)
            goto error;
        fn_80025CAC(channel, fn_8001A418);
        fn_80026984(channel);
        fn_800317E4(card->workArea, 5 * 0x2000);
    }
    step = card->mountStep - 2;
    result = fn_80020788(channel, (u32)card->sectorSize * step, 0x2000, (u8*)card->workArea + 0x2000 * step, fn_8001D1D0);
    if (result < 0)
        fn_8001B308(card, result);
    return result;
error:
    fn_80026984(channel);
    fn_8001D478(channel, result);
    return result;
}

// 0x8001D1D0: a step of a mount ended
void fn_8001D1D0(s32 channel, s32 result) {
    CardControl* card;
    CardCallback callback;
    card = &lbl_80300F00[channel];
    switch (result) {
    case CARD_READY:
        if (++card->mountStep < 7) {
            result = fn_8001CDC0(channel);
            if (result >= 0)
                return;
        } else {
            result = fn_8001C534(card);
        }
        break;
    case CARD_UNLOCKED:
        result = fn_8001CDC0(channel);
        if (result >= 0)
            return;
        break;
    case CARD_IO_ERROR:
    case CARD_NO_CARD:
        fn_8001D478(channel, result);
        break;
    }
    callback = card->apiCallback;
    card->apiCallback = 0;
    fn_8001B308(card, result);
    callback(channel, result);
}

// 0x8001D2D8: starts a mount
s32 fn_8001D2D8(s32 channel, void* workArea, CardCallback detachCallback, CardCallback attachCallback) {
    CardControl* card;
    int enabled;
    if (channel < 0 || channel >= 2)
        return CARD_FATAL;
    if (gameChoice & 0x80)
        return CARD_NO_CARD;
    card = &lbl_80300F00[channel];
    enabled = fn_80032A14();
    if (card->result == CARD_BUSY) {
        fn_80032A3C(enabled);
        return CARD_BUSY;
    }
    if (!card->attached && (fn_80026A60(channel) & 8)) {
        fn_80032A3C(enabled);
        return CARD_WRONG_DEVICE;
    }
    card->result = CARD_BUSY;
    card->workArea = workArea;
    card->extCallback = detachCallback;
    card->apiCallback = attachCallback ? attachCallback : fn_8001A308;
    card->exiCallback = 0;
    if (!card->attached && !fn_80025FD0(channel, fn_8001A340)) {
        card->result = CARD_NO_CARD;
        fn_80032A3C(enabled);
        return CARD_NO_CARD;
    }
    card->mountStep = 0;
    card->attached = 1;
    fn_80025CAC(channel, 0);
    fn_80030E70(&card->alarm);
    card->currentDir = 0;
    card->currentFat = 0;
    fn_80032A3C(enabled);
    card->unlockCallback = fn_8001D1D0;
    if (!fn_80026890(channel, 0, fn_8001A5D8))
        return CARD_READY;
    card->unlockCallback = 0;
    return fn_8001CDC0(channel);
}

// 0x8001D478: detaches a card
void fn_8001D478(s32 channel, s32 result) {
    CardControl* card;
    int enabled;
    card = &lbl_80300F00[channel];
    enabled = fn_80032A14();
    if (card->attached) {
        fn_80025CAC(channel, 0);
        fn_800260DC(channel);
        fn_80030E70(&card->alarm);
        card->attached = 0;
        card->result = result;
        card->mountStep = 0;
    }
    fn_80032A3C(enabled);
}

// 0x8001D514
s32 fn_8001D514(s32 channel) {
    CardControl* card;
    s32 result;
    result = fn_8001B250(channel, &card);
    if (result < 0)
        return result;
    fn_8001D478(channel, CARD_NO_CARD);
    return CARD_READY;
}
}
