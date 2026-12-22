// Vexx (GJXP51) - Dolphin memory card library: shared state, status and erase commands, interrupts
// Range: 0x8001A30C - 0x8001B5D4
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.

#include "game/platform_card_types.hpp"

extern "C" {
CardControl lbl_80300F00[2];
CardDiskId lbl_80301120;

int fn_8001B584(int final);
void fn_8001A5D8(s32 channel, Context* context);

// 0x8001A30C: wakes the threads that wait for the card
void fn_8001A30C(s32 channel, s32) {
    CardControl* card = &lbl_80300F00[channel];
    fn_80035408(&card->threadQueue);
}

// 0x8001A340: the card was taken out
void fn_8001A340(s32 channel, Context*) {
    CardControl* card;
    CardCallback callback;
    card = &lbl_80300F00[channel];
    if (card->attached) {
        card->attached = 0;
        fn_80025CAC(channel, 0);
        fn_80030E70(&card->alarm);
        callback = card->exiCallback;
        if (callback) {
            card->exiCallback = 0;
            callback(channel, CARD_NO_CARD);
        }
        if (card->result != CARD_BUSY)
            card->result = CARD_NO_CARD;
        callback = card->extCallback;
        if (callback && card->mountStep >= 7) {
            card->extCallback = 0;
            callback(channel, CARD_NO_CARD);
        }
    }
}

s32 fn_8001A71C(s32 channel, u8* status);
s32 fn_8001A80C(s32 channel);
s32 fn_8001A95C(s32 channel);

// 0x8001A418: the card finished a command
void fn_8001A418(s32 channel, Context*) {
    CardControl* card;
    CardCallback callback;
    u8 status;
    s32 result;
    card = &lbl_80300F00[channel];
    fn_80030E70(&card->alarm);
    if (!card->attached)
        return;
    if (!fn_80026890(channel, 0, 0)) {
        result = CARD_FATAL;
        goto fatal;
    }
    if ((result = fn_8001A71C(channel, &status)) < 0 || (result = fn_8001A80C(channel)) < 0)
        goto error;
    if ((result = (status & 0x18) ? CARD_IO_ERROR : CARD_READY) == CARD_IO_ERROR && --card->retry > 0) {
        result = fn_8001A95C(channel);
        if (result >= 0)
            return;
        goto fatal;
    }
error:
    fn_80026984(channel);
fatal:
    callback = card->exiCallback;
    if (callback) {
        card->exiCallback = 0;
        callback(channel, result);
    }
}

// 0x8001A530: a transfer ended
void fn_8001A530(s32 channel, Context*) {
    CardControl* card;
    CardCallback callback;
    int error;
    card = &lbl_80300F00[channel];
    error = !fn_800262C4(channel);
    fn_80026984(channel);
    callback = card->txCallback;
    if (callback) {
        card->txCallback = 0;
        callback(channel, (!error && fn_80025E9C(channel)) ? CARD_READY : CARD_NO_CARD);
    }
}

// 0x8001A5D8: the channel is free again
void fn_8001A5D8(s32 channel, Context*) {
    CardControl* card;
    CardCallback callback;
    card = &lbl_80300F00[channel];
    callback = card->unlockCallback;
    if (callback) {
        card->unlockCallback = 0;
        callback(channel, fn_80025E9C(channel) ? CARD_UNLOCKED : CARD_NO_CARD);
    }
}

// 0x8001A65C: turns the card interrupt on or off
s32 fn_8001A65C(s32 channel, int enable) {
    int error;
    u32 command;
    if (!fn_80026198(channel, 0, 4))
        return CARD_NO_CARD;
    command = enable ? 0x81010000 : 0x81000000;
    error = 0;
    error |= !fn_80025644(channel, &command, 2, 1, 0);
    error |= !fn_80025A2C(channel);
    error |= !fn_800262C4(channel);
    return error ? CARD_NO_CARD : CARD_READY;
}

// 0x8001A71C: reads the card status
s32 fn_8001A71C(s32 channel, u8* status) {
    int error;
    u32 command;
    if (!fn_80026198(channel, 0, 4))
        return CARD_NO_CARD;
    command = 0x83000000;
    error = 0;
    error |= !fn_80025644(channel, &command, 2, 1, 0);
    error |= !fn_80025A2C(channel);
    error |= !fn_80025644(channel, status, 1, 0, 0);
    error |= !fn_80025A2C(channel);
    error |= !fn_800262C4(channel);
    return error ? CARD_NO_CARD : CARD_READY;
}

// 0x8001A80C: clears the card status
s32 fn_8001A80C(s32 channel) {
    int error;
    u32 command;
    if (!fn_80026198(channel, 0, 4))
        return CARD_NO_CARD;
    command = 0x89000000;
    error = 0;
    error |= !fn_80025644(channel, &command, 1, 1, 0);
    error |= !fn_80025A2C(channel);
    error |= !fn_800262C4(channel);
    return error ? CARD_NO_CARD : CARD_READY;
}

// 0x8001A8B8: the card did not answer in time
void fn_8001A8B8(Alarm* alarm, Context*) {
    s32 channel;
    CardControl* card;
    CardCallback callback;
    for (channel = 0; channel < 2; ++channel) {
        card = &lbl_80300F00[channel];
        if (alarm == &card->alarm)
            break;
    }
    if (!card->attached)
        return;
    fn_80025CAC(channel, 0);
    callback = card->exiCallback;
    if (callback) {
        card->exiCallback = 0;
        callback(channel, CARD_IO_ERROR);
    }
}

static inline void startTimeout(CardControl* card) {
    fn_80030E70(&card->alarm);
    switch (card->command[0]) {
    case 0xF2:
        fn_80030E08(&card->alarm, 100 * ((busClock / 4) / 1000), fn_8001A8B8);
        break;
    case 0xF3:
        break;
    case 0xF4:
    case 0xF1:
        fn_80030E08(&card->alarm, ((s64)2 * (busClock / 4)) * (card->sectorSize / 0x2000), fn_8001A8B8);
        break;
    }
}

// 0x8001A95C: sends the last command again
s32 fn_8001A95C(s32 channel) {
    CardControl* card;
    card = &lbl_80300F00[channel];
    if (!fn_80026198(channel, 0, 4)) {
        fn_80026984(channel);
        return CARD_NO_CARD;
    }
    startTimeout(card);
    if (!fn_800258A0(channel, card->command, card->commandLength, 1)) {
        fn_800262C4(channel);
        fn_80026984(channel);
        return CARD_NO_CARD;
    }
    if (card->command[0] == 0x52 && !fn_800258A0(channel, (u8*)card->workArea + sizeof(CardId), card->latency, 1)) {
        fn_800262C4(channel);
        fn_80026984(channel);
        return CARD_NO_CARD;
    }
    if (card->mode == 0xFFFFFFFF) {
        fn_800262C4(channel);
        fn_80026984(channel);
        return CARD_READY;
    }
    if (!fn_80025940(channel, card->buffer, (card->command[0] == 0x52) ? 512 : 128, card->mode, fn_8001A530)) {
        fn_800262C4(channel);
        fn_80026984(channel);
        return CARD_NO_CARD;
    }
    return CARD_READY;
}

// 0x8001AB88: sends the command that waited for the channel
void fn_8001AB88(s32 channel, s32 result) {
    CardCallback callback;
    CardControl* card;
    card = &lbl_80300F00[channel];
    if (result >= 0) {
        card->unlockCallback = fn_8001AB88;
        if (!fn_80026890(channel, 0, fn_8001A5D8)) {
            result = CARD_READY;
        } else {
            card->unlockCallback = 0;
            result = fn_8001A95C(channel);
        }
    }
    if (result < 0) {
        switch (card->command[0]) {
        case 0x52:
            callback = card->txCallback;
            if (callback) {
                card->txCallback = 0;
                callback(channel, result);
            }
            break;
        case 0xF2:
        case 0xF4:
        case 0xF1:
            callback = card->exiCallback;
            if (callback) {
                card->exiCallback = 0;
                callback(channel, result);
            }
            break;
        case 0xF3:
            break;
        }
    }
}

// 0x8001AC98: selects the card for a new command
s32 fn_8001AC98(s32 channel, CardCallback txCallback, CardCallback exiCallback) {
    int enabled;
    CardControl* card;
    s32 result;
    enabled = fn_80032A14();
    card = &lbl_80300F00[channel];
    if (!card->attached) {
        result = CARD_NO_CARD;
    } else {
        if (txCallback)
            card->txCallback = txCallback;
        if (exiCallback)
            card->exiCallback = exiCallback;
        card->unlockCallback = fn_8001AB88;
        if (!fn_80026890(channel, 0, fn_8001A5D8)) {
            result = CARD_BUSY;
        } else {
            card->unlockCallback = 0;
            if (!fn_80026198(channel, 0, 4)) {
                fn_80026984(channel);
                result = CARD_NO_CARD;
            } else {
                startTimeout(card);
                result = CARD_READY;
            }
        }
    }
    fn_80032A3C(enabled);
    return result;
}

#define ADDRESS1(a) (u8)(((a) >> 17) & 0x7F)
#define ADDRESS2(a) (u8)(((a) >> 9) & 0xFF)
#define ADDRESS3(a) (u8)(((a) >> 7) & 0x03)
#define ADDRESS4(a) (u8)((a) & 0x7F)

// 0x8001AE4C: reads 512 bytes
s32 fn_8001AE4C(s32 channel, CardCallback callback) {
    CardControl* card;
    s32 result;
    card = &lbl_80300F00[channel];
    card->command[0] = 0x52;
    card->command[1] = ADDRESS1(card->address);
    card->command[2] = ADDRESS2(card->address);
    card->command[3] = ADDRESS3(card->address);
    card->command[4] = ADDRESS4(card->address);
    card->commandLength = 5;
    card->mode = 0;
    card->retry = 0;
    result = fn_8001AC98(channel, callback, 0);
    if (result == CARD_BUSY) {
        result = CARD_READY;
    } else if (result >= 0) {
        if (!fn_800258A0(channel, card->command, card->commandLength, 1)
            || !fn_800258A0(channel, (u8*)card->workArea + sizeof(CardId), card->latency, 1)
            || !fn_80025940(channel, card->buffer, 512, card->mode, fn_8001A530)) {
            card->txCallback = 0;
            fn_800262C4(channel);
            fn_80026984(channel);
            result = CARD_NO_CARD;
        } else {
            result = CARD_READY;
        }
    }
    return result;
}

// 0x8001AF80: writes 128 bytes
s32 fn_8001AF80(s32 channel, CardCallback callback) {
    CardControl* card;
    s32 result;
    card = &lbl_80300F00[channel];
    card->command[0] = 0xF2;
    card->command[1] = ADDRESS1(card->address);
    card->command[2] = ADDRESS2(card->address);
    card->command[3] = ADDRESS3(card->address);
    card->command[4] = ADDRESS4(card->address);
    card->commandLength = 5;
    card->mode = 1;
    card->retry = 3;
    result = fn_8001AC98(channel, 0, callback);
    if (result == CARD_BUSY) {
        result = CARD_READY;
    } else if (result >= 0) {
        if (!fn_800258A0(channel, card->command, card->commandLength, 1)
            || !fn_80025940(channel, card->buffer, 128, card->mode, fn_8001A530)) {
            card->exiCallback = 0;
            fn_800262C4(channel);
            fn_80026984(channel);
            result = CARD_NO_CARD;
        } else {
            result = CARD_READY;
        }
    }
    return result;
}

// 0x8001B09C: erases a sector
s32 fn_8001B09C(s32 channel, u32 address, CardCallback callback) {
    CardControl* card;
    s32 result;
    card = &lbl_80300F00[channel];
    card->command[0] = 0xF1;
    card->command[1] = ADDRESS1(address);
    card->command[2] = ADDRESS2(address);
    card->commandLength = 3;
    card->mode = 0xFFFFFFFF;
    card->retry = 3;
    result = fn_8001AC98(channel, 0, callback);
    if (result == CARD_BUSY) {
        result = CARD_READY;
    } else if (result >= 0) {
        if (!fn_800258A0(channel, card->command, card->commandLength, 1)) {
            card->exiCallback = 0;
            result = CARD_NO_CARD;
        } else {
            result = CARD_READY;
        }
        fn_800262C4(channel);
        fn_80026984(channel);
    }
    return result;
}

// Unmounts the cards before a reset.
ResetFunction lbl_802A05C0 = {fn_8001B584, 127};

// 0x8001B17C: starts the library
void fn_8001B17C() {
    CardControl* card;
    s32 channel;
    if (lbl_80300F00[0].diskId && lbl_80300F00[1].diskId)
        return;
    fn_80020A64();
    fn_80030B60();
    for (channel = 0; channel < 2; ++channel) {
        card = &lbl_80300F00[channel];
        card->result = CARD_NO_CARD;
        fn_80034838(&card->threadQueue);
        fn_80030BAC(&card->alarm);
    }
    fn_8001B218((CardDiskId*)0x80000000);
    fn_80033578(&lbl_802A05C0);
}

// 0x8001B218: sets the disc the files belong to
void fn_8001B218(const CardDiskId* id) {
    lbl_80300F00[0].diskId = id ? id : &lbl_80301120;
    lbl_80300F00[1].diskId = id ? id : &lbl_80301120;
}

// 0x8001B250: reserves a channel for an operation
s32 fn_8001B250(s32 channel, CardControl** control) {
    int enabled;
    s32 result;
    CardControl* card;
    card = &lbl_80300F00[channel];
    if (channel < 0 || channel >= 2 || card->diskId == 0)
        return CARD_FATAL;
    enabled = fn_80032A14();
    if (!card->attached) {
        result = CARD_NO_CARD;
    } else if (card->result == CARD_BUSY) {
        result = CARD_BUSY;
    } else {
        card->result = CARD_BUSY;
        result = CARD_READY;
        card->apiCallback = 0;
        *control = card;
    }
    fn_80032A3C(enabled);
    return result;
}

// 0x8001B308: ends an operation
s32 fn_8001B308(CardControl* card, s32 result) {
    int enabled;
    enabled = fn_80032A14();
    if (card->attached)
        card->result = result;
    else if (card->result == CARD_BUSY)
        card->result = result;
    fn_80032A3C(enabled);
    return result;
}

// 0x8001B36C
s32 fn_8001B36C(s32 channel) {
    CardControl* card;
    if (channel < 0 || channel >= 2)
        return CARD_FATAL;
    card = &lbl_80300F00[channel];
    return card->result;
}

// 0x8001B39C: counts free bytes and directory entries
s32 fn_8001B39C(s32 channel, s32* freeBytes, s32* freeFiles) {
    CardControl* card;
    s32 result;
    u16* fat;
    CardEntry* dir;
    CardEntry* entry;
    u16 file;
    result = fn_8001B250(channel, &card);
    if (result < 0)
        return result;
    fat = fn_8001B5D4(card);
    dir = fn_8001B9D8(card);
    if (fat == 0 || dir == 0)
        return fn_8001B308(card, CARD_BROKEN);
    if (freeBytes)
        *freeBytes = (s32)(card->sectorSize * fat[3]);
    if (freeFiles) {
        *freeFiles = 0;
        for (file = 0; file < 127; file++) {
            entry = &dir[file];
            if (entry->fileName[0] == 0xFF)
                ++*freeFiles;
        }
    }
    return fn_8001B308(card, CARD_READY);
}

// 0x8001B4EC: waits for the running operation
s32 fn_8001B4EC(s32 channel) {
    CardControl* card;
    s32 result;
    int enabled;
    card = &lbl_80300F00[channel];
    enabled = fn_80032A14();
    while ((result = fn_8001B36C(channel)) == CARD_BUSY)
        fn_8003531C(&card->threadQueue);
    fn_80032A3C(enabled);
    return result;
}

// 0x8001B584: reset function
int fn_8001B584(int final) {
    if (!final) {
        if (fn_8001D514(0) == CARD_BUSY || fn_8001D514(1) == CARD_BUSY)
            return 0;
    }
    return 1;
}
}
