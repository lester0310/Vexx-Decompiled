// Vexx (GJXP51) - Dolphin memory card library: shared state, status and erase commands, interrupts
// Range: 0x8001A30C - 0x8001B5D4
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.

#include "game/platform_card_types.hpp"

extern "C" {
CardControl lbl_80300F00[2];
CardDiskId lbl_80301120;

int OnReset_8001B584(int final);
void __CARDUnlockedHandler(s32 channel, Context* context);

// 0x8001A30C: wakes the threads that wait for the card
// Name from the official library, identified by use; not in the PS2 symbols.
void __CARDSyncCallback(s32 channel, s32) {
    CardControl* card = &lbl_80300F00[channel];
    OSWakeupThread(&card->threadQueue);
}

// 0x8001A340: the card was taken out
// Name from the official library, identified by use; not in the PS2 symbols.
void __CARDExtHandler(s32 channel, Context*) {
    CardControl* card;
    CardCallback callback;
    card = &lbl_80300F00[channel];
    if (card->attached) {
        card->attached = 0;
        EXISetExiCallback(channel, 0);
        OSCancelAlarm(&card->alarm);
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

s32 __CARDReadStatus(s32 channel, u8* status);
s32 __CARDClearStatus(s32 channel);
s32 Retry(s32 channel);

// 0x8001A418: the card finished a command
// Name from the official library, identified by use; not in the PS2 symbols.
void __CARDExiHandler(s32 channel, Context*) {
    CardControl* card;
    CardCallback callback;
    u8 status;
    s32 result;
    card = &lbl_80300F00[channel];
    OSCancelAlarm(&card->alarm);
    if (!card->attached)
        return;
    if (!EXILock(channel, 0, 0)) {
        result = CARD_FATAL;
        goto fatal;
    }
    if ((result = __CARDReadStatus(channel, &status)) < 0 || (result = __CARDClearStatus(channel)) < 0)
        goto error;
    if ((result = (status & 0x18) ? CARD_IO_ERROR : CARD_READY) == CARD_IO_ERROR && --card->retry > 0) {
        result = Retry(channel);
        if (result >= 0)
            return;
        goto fatal;
    }
error:
    EXIUnlock(channel);
fatal:
    callback = card->exiCallback;
    if (callback) {
        card->exiCallback = 0;
        callback(channel, result);
    }
}

// 0x8001A530: a transfer ended
// Name from the official library, identified by use; not in the PS2 symbols.
void __CARDTxHandler(s32 channel, Context*) {
    CardControl* card;
    CardCallback callback;
    int error;
    card = &lbl_80300F00[channel];
    error = !EXIDeselect(channel);
    EXIUnlock(channel);
    callback = card->txCallback;
    if (callback) {
        card->txCallback = 0;
        callback(channel, (!error && EXIProbe(channel)) ? CARD_READY : CARD_NO_CARD);
    }
}

// 0x8001A5D8: the channel is free again
// Name from the official library, identified by use; not in the PS2 symbols.
void __CARDUnlockedHandler(s32 channel, Context*) {
    CardControl* card;
    CardCallback callback;
    card = &lbl_80300F00[channel];
    callback = card->unlockCallback;
    if (callback) {
        card->unlockCallback = 0;
        callback(channel, EXIProbe(channel) ? CARD_UNLOCKED : CARD_NO_CARD);
    }
}

// 0x8001A65C: turns the card interrupt on or off
// Name from the official library, identified by use; not in the PS2 symbols.
s32 __CARDEnableInterrupt(s32 channel, int enable) {
    int error;
    u32 command;
    if (!EXISelect(channel, 0, 4))
        return CARD_NO_CARD;
    command = enable ? 0x81010000 : 0x81000000;
    error = 0;
    error |= !EXIImm(channel, &command, 2, 1, 0);
    error |= !EXISync(channel);
    error |= !EXIDeselect(channel);
    return error ? CARD_NO_CARD : CARD_READY;
}

// 0x8001A71C: reads the card status
// Name from the official library, identified by use; not in the PS2 symbols.
s32 __CARDReadStatus(s32 channel, u8* status) {
    int error;
    u32 command;
    if (!EXISelect(channel, 0, 4))
        return CARD_NO_CARD;
    command = 0x83000000;
    error = 0;
    error |= !EXIImm(channel, &command, 2, 1, 0);
    error |= !EXISync(channel);
    error |= !EXIImm(channel, status, 1, 0, 0);
    error |= !EXISync(channel);
    error |= !EXIDeselect(channel);
    return error ? CARD_NO_CARD : CARD_READY;
}

// 0x8001A80C: clears the card status
// Name from the official library, identified by use; not in the PS2 symbols.
s32 __CARDClearStatus(s32 channel) {
    int error;
    u32 command;
    if (!EXISelect(channel, 0, 4))
        return CARD_NO_CARD;
    command = 0x89000000;
    error = 0;
    error |= !EXIImm(channel, &command, 1, 1, 0);
    error |= !EXISync(channel);
    error |= !EXIDeselect(channel);
    return error ? CARD_NO_CARD : CARD_READY;
}

// 0x8001A8B8: the card did not answer in time
// Name from the official library, identified by use; not in the PS2 symbols.
void TimeoutHandler(Alarm* alarm, Context*) {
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
    EXISetExiCallback(channel, 0);
    callback = card->exiCallback;
    if (callback) {
        card->exiCallback = 0;
        callback(channel, CARD_IO_ERROR);
    }
}

static inline void startTimeout(CardControl* card) {
    OSCancelAlarm(&card->alarm);
    switch (card->command[0]) {
    case 0xF2:
        OSSetAlarm(&card->alarm, 100 * ((busClock / 4) / 1000), TimeoutHandler);
        break;
    case 0xF3:
        break;
    case 0xF4:
    case 0xF1:
        OSSetAlarm(&card->alarm, ((s64)2 * (busClock / 4)) * (card->sectorSize / 0x2000), TimeoutHandler);
        break;
    }
}

// 0x8001A95C: sends the last command again
// Name from the official library, identified by use; not in the PS2 symbols.
s32 Retry(s32 channel) {
    CardControl* card;
    card = &lbl_80300F00[channel];
    if (!EXISelect(channel, 0, 4)) {
        EXIUnlock(channel);
        return CARD_NO_CARD;
    }
    startTimeout(card);
    if (!EXIImmEx(channel, card->command, card->commandLength, 1)) {
        EXIDeselect(channel);
        EXIUnlock(channel);
        return CARD_NO_CARD;
    }
    if (card->command[0] == 0x52 && !EXIImmEx(channel, (u8*)card->workArea + sizeof(CardId), card->latency, 1)) {
        EXIDeselect(channel);
        EXIUnlock(channel);
        return CARD_NO_CARD;
    }
    if (card->mode == 0xFFFFFFFF) {
        EXIDeselect(channel);
        EXIUnlock(channel);
        return CARD_READY;
    }
    if (!EXIDma(channel, card->buffer, (card->command[0] == 0x52) ? 512 : 128, card->mode, __CARDTxHandler)) {
        EXIDeselect(channel);
        EXIUnlock(channel);
        return CARD_NO_CARD;
    }
    return CARD_READY;
}

// 0x8001AB88: sends the command that waited for the channel
// Name from the official library, identified by use; not in the PS2 symbols.
void UnlockedCallback(s32 channel, s32 result) {
    CardCallback callback;
    CardControl* card;
    card = &lbl_80300F00[channel];
    if (result >= 0) {
        card->unlockCallback = UnlockedCallback;
        if (!EXILock(channel, 0, __CARDUnlockedHandler)) {
            result = CARD_READY;
        } else {
            card->unlockCallback = 0;
            result = Retry(channel);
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
// Name from the official library, identified by use; not in the PS2 symbols.
s32 __CARDStart(s32 channel, CardCallback txCallback, CardCallback exiCallback) {
    int enabled;
    CardControl* card;
    s32 result;
    enabled = OSDisableInterrupts();
    card = &lbl_80300F00[channel];
    if (!card->attached) {
        result = CARD_NO_CARD;
    } else {
        if (txCallback)
            card->txCallback = txCallback;
        if (exiCallback)
            card->exiCallback = exiCallback;
        card->unlockCallback = UnlockedCallback;
        if (!EXILock(channel, 0, __CARDUnlockedHandler)) {
            result = CARD_BUSY;
        } else {
            card->unlockCallback = 0;
            if (!EXISelect(channel, 0, 4)) {
                EXIUnlock(channel);
                result = CARD_NO_CARD;
            } else {
                startTimeout(card);
                result = CARD_READY;
            }
        }
    }
    OSRestoreInterrupts(enabled);
    return result;
}

#define ADDRESS1(a) (u8)(((a) >> 17) & 0x7F)
#define ADDRESS2(a) (u8)(((a) >> 9) & 0xFF)
#define ADDRESS3(a) (u8)(((a) >> 7) & 0x03)
#define ADDRESS4(a) (u8)((a) & 0x7F)

// 0x8001AE4C: reads 512 bytes
// Name from the official library, identified by use; not in the PS2 symbols.
s32 __CARDReadSegment(s32 channel, CardCallback callback) {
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
    result = __CARDStart(channel, callback, 0);
    if (result == CARD_BUSY) {
        result = CARD_READY;
    } else if (result >= 0) {
        if (!EXIImmEx(channel, card->command, card->commandLength, 1)
            || !EXIImmEx(channel, (u8*)card->workArea + sizeof(CardId), card->latency, 1)
            || !EXIDma(channel, card->buffer, 512, card->mode, __CARDTxHandler)) {
            card->txCallback = 0;
            EXIDeselect(channel);
            EXIUnlock(channel);
            result = CARD_NO_CARD;
        } else {
            result = CARD_READY;
        }
    }
    return result;
}

// 0x8001AF80: writes 128 bytes
// Name from the official library, identified by use; not in the PS2 symbols.
s32 __CARDWritePage(s32 channel, CardCallback callback) {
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
    result = __CARDStart(channel, 0, callback);
    if (result == CARD_BUSY) {
        result = CARD_READY;
    } else if (result >= 0) {
        if (!EXIImmEx(channel, card->command, card->commandLength, 1)
            || !EXIDma(channel, card->buffer, 128, card->mode, __CARDTxHandler)) {
            card->exiCallback = 0;
            EXIDeselect(channel);
            EXIUnlock(channel);
            result = CARD_NO_CARD;
        } else {
            result = CARD_READY;
        }
    }
    return result;
}

// 0x8001B09C: erases a sector
// Name from the official library, identified by use; not in the PS2 symbols.
s32 __CARDEraseSector(s32 channel, u32 address, CardCallback callback) {
    CardControl* card;
    s32 result;
    card = &lbl_80300F00[channel];
    card->command[0] = 0xF1;
    card->command[1] = ADDRESS1(address);
    card->command[2] = ADDRESS2(address);
    card->commandLength = 3;
    card->mode = 0xFFFFFFFF;
    card->retry = 3;
    result = __CARDStart(channel, 0, callback);
    if (result == CARD_BUSY) {
        result = CARD_READY;
    } else if (result >= 0) {
        if (!EXIImmEx(channel, card->command, card->commandLength, 1)) {
            card->exiCallback = 0;
            result = CARD_NO_CARD;
        } else {
            result = CARD_READY;
        }
        EXIDeselect(channel);
        EXIUnlock(channel);
    }
    return result;
}

// Unmounts the cards before a reset.
ResetFunction lbl_802A05C0 = {OnReset_8001B584, 127};

// 0x8001B17C: starts the library
// Name from the official library, identified by use; not in the PS2 symbols.
void CARDInit() {
    CardControl* card;
    s32 channel;
    if (lbl_80300F00[0].diskId && lbl_80300F00[1].diskId)
        return;
    DSPInit();
    OSInitAlarm();
    for (channel = 0; channel < 2; ++channel) {
        card = &lbl_80300F00[channel];
        card->result = CARD_NO_CARD;
        OSInitThreadQueue(&card->threadQueue);
        OSCreateAlarm(&card->alarm);
    }
    __CARDSetDiskID((CardDiskId*)0x80000000);
    OSRegisterResetFunction(&lbl_802A05C0);
}

// 0x8001B218: sets the disc the files belong to
// Name from the official library, identified by use; not in the PS2 symbols.
void __CARDSetDiskID(const CardDiskId* id) {
    lbl_80300F00[0].diskId = id ? id : &lbl_80301120;
    lbl_80300F00[1].diskId = id ? id : &lbl_80301120;
}

// 0x8001B250: reserves a channel for an operation
// Name from the official library, identified by use; not in the PS2 symbols.
s32 __CARDGetControlBlock(s32 channel, CardControl** control) {
    int enabled;
    s32 result;
    CardControl* card;
    card = &lbl_80300F00[channel];
    if (channel < 0 || channel >= 2 || card->diskId == 0)
        return CARD_FATAL;
    enabled = OSDisableInterrupts();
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
    OSRestoreInterrupts(enabled);
    return result;
}

// 0x8001B308: ends an operation
// Name from the official library, identified by use; not in the PS2 symbols.
s32 __CARDPutControlBlock(CardControl* card, s32 result) {
    int enabled;
    enabled = OSDisableInterrupts();
    if (card->attached)
        card->result = result;
    else if (card->result == CARD_BUSY)
        card->result = result;
    OSRestoreInterrupts(enabled);
    return result;
}

// 0x8001B36C
// Name from the official library, identified by use; not in the PS2 symbols.
s32 CARDGetResultCode(s32 channel) {
    CardControl* card;
    if (channel < 0 || channel >= 2)
        return CARD_FATAL;
    card = &lbl_80300F00[channel];
    return card->result;
}

// 0x8001B39C: counts free bytes and directory entries
// Name from the official library, identified by use; not in the PS2 symbols.
s32 CARDFreeBlocks(s32 channel, s32* freeBytes, s32* freeFiles) {
    CardControl* card;
    s32 result;
    u16* fat;
    CardEntry* dir;
    CardEntry* entry;
    u16 file;
    result = __CARDGetControlBlock(channel, &card);
    if (result < 0)
        return result;
    fat = __CARDGetFatBlock(card);
    dir = __CARDGetDirBlock(card);
    if (fat == 0 || dir == 0)
        return __CARDPutControlBlock(card, CARD_BROKEN);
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
    return __CARDPutControlBlock(card, CARD_READY);
}

// 0x8001B4EC: waits for the running operation
// Name from the official library, identified by use; not in the PS2 symbols.
s32 __CARDSync(s32 channel) {
    CardControl* card;
    s32 result;
    int enabled;
    card = &lbl_80300F00[channel];
    enabled = OSDisableInterrupts();
    while ((result = CARDGetResultCode(channel)) == CARD_BUSY)
        OSSleepThread(&card->threadQueue);
    OSRestoreInterrupts(enabled);
    return result;
}

// 0x8001B584: reset function
// Name from the official library, identified by use; not in the PS2 symbols.
int OnReset_8001B584(int final) {
    if (!final) {
        if (CARDUnmount(0) == CARD_BUSY || CARDUnmount(1) == CARD_BUSY)
            return 0;
    }
    return 1;
}
}
