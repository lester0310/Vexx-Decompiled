// Vexx (GJXP51) - Dolphin memory card library: mounting a card
// Range: 0x8001CB78 - 0x8001D5C0
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.

#include "game/platform_card_types.hpp"

// INFERRED: nothing reads it. It belongs to a source file before this one, whose functions the original linker removed.
int lbl_8031FE58[2] = {4, 0};

extern "C" {
u16 __CARDVendorID = 0xFFFF; // vendor of the cards the game accepts
u32 SectorSizeTable[8] = {0x2000, 0x4000, 0x8000, 0x10000, 0x20000, 0x40000, 0, 0}; // sector sizes
u32 LatencyTable[8] = {4, 8, 16, 32, 64, 128, 256, 512};                          // latencies
void __CARDMountCallback(s32 channel, s32 result);
void DoUnmount(s32 channel, s32 result);

// 0x8001CB78: tells if an expansion device is a memory card
// Name from the official library, identified by use; not in the PS2 symbols.
int IsCard(u32 id) {
    u32 size;
    s32 sectorSize;
    if ((id & 0xFFFF0000) && (id != 0x80000004 || __CARDVendorID == 0xFFFF))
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
    sectorSize = SectorSizeTable[(id & 0x3800) >> 11];
    if (sectorSize == 0)
        return 0;
    if ((size * 1024 * 1024 / 8) / sectorSize < 8)
        return 0;
    return 1;
}

// 0x8001CC44: looks for a card in a slot
// Name from the official library, identified by use; not in the PS2 symbols.
s32 CARDProbeEx(s32 channel, s32* size, s32* sectorSize) {
    u32 id;
    CardControl* card;
    int enabled;
    s32 result;
    int probe;
    if (channel < 0 || channel >= 2)
        return CARD_FATAL;
    if (gameChoice & 0x80)
        return CARD_NO_CARD;
    card = &__CARDBlock[channel];
    enabled = OSDisableInterrupts();
    probe = EXIProbeEx(channel);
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
    } else if (EXIGetState(channel) & 8) {
        result = CARD_WRONG_DEVICE;
    } else if (!EXIGetID(channel, 0, &id)) {
        result = CARD_BUSY;
    } else if (IsCard(id)) {
        if (size)
            *size = (s32)(id & 0xFC);
        if (sectorSize)
            *sectorSize = SectorSizeTable[(id & 0x3800) >> 11];
        result = CARD_READY;
    } else {
        result = CARD_WRONG_DEVICE;
    }
    OSRestoreInterrupts(enabled);
    return result;
}

// 0x8001CDC0: does the next step of a mount
// Name from the official library, identified by use; not in the PS2 symbols.
s32 DoMount(s32 channel) {
    CardControl* card;
    u32 id;
    u8 status;
    s32 result;
    SettingsEx* settings;
    int i;
    u8 checkSum;
    int step;
    u16 vendorId;
    card = &__CARDBlock[channel];
    if (card->mountStep == 0) {
        if (EXIGetID(channel, 0, &id) == 0)
            result = CARD_NO_CARD;
        else if (IsCard(id))
            result = CARD_READY;
        else
            result = CARD_WRONG_DEVICE;
        if (result < 0)
            goto error;
        card->cardId = id;
        card->size = (u16)(id & 0xFC);
        card->sectorSize = SectorSizeTable[(id & 0x3800) >> 11];
        card->blockCount = (u16)((card->size * 1024 * 1024 / 8) / card->sectorSize);
        card->latency = LatencyTable[(id & 0x700) >> 8];
        result = __CARDClearStatus(channel);
        if (result < 0)
            goto error;
        result = __CARDReadStatus(channel, &status);
        if (result < 0)
            goto error;
        if (!EXIProbe(channel)) {
            result = CARD_NO_CARD;
            goto error;
        }
        if (!(status & 0x40)) {
            result = __CARDUnlock(channel, card->id);
            if (result < 0)
                goto error;
            checkSum = 0;
            settings = __OSLockSramEx();
            for (i = 0; i < 12; i++) {
                settings->flashId[channel][i] = card->id[i];
                checkSum += card->id[i];
            }
            settings->flashIdCheckSum[channel] = (u8)~checkSum;
            __OSUnlockSramEx(1);
            return result;
        } else {
            card->mountStep = 1;
            checkSum = 0;
            settings = __OSLockSramEx();
            for (i = 0; i < 12; i++)
                checkSum += settings->flashId[channel][i];
            __OSUnlockSramEx(0);
            if (settings->flashIdCheckSum[channel] != (u8)~checkSum) {
                result = CARD_IO_ERROR;
                goto error;
            }
        }
    }
    if (card->mountStep == 1) {
        if (card->cardId == 0x80000004) {
            settings = __OSLockSramEx();
            vendorId = *(u16*)settings->flashId[channel];
            __OSUnlockSramEx(0);
            if (__CARDVendorID == 0xFFFF || vendorId != __CARDVendorID) {
                result = CARD_WRONG_DEVICE;
                goto error;
            }
        }
        card->mountStep = 2;
        result = __CARDEnableInterrupt(channel, 1);
        if (result < 0)
            goto error;
        EXISetExiCallback(channel, __CARDExiHandler);
        EXIUnlock(channel);
        DCInvalidateRange(card->workArea, 5 * 0x2000);
    }
    step = card->mountStep - 2;
    result = __CARDRead(channel, (u32)card->sectorSize * step, 0x2000, (u8*)card->workArea + 0x2000 * step, __CARDMountCallback);
    if (result < 0)
        __CARDPutControlBlock(card, result);
    return result;
error:
    EXIUnlock(channel);
    DoUnmount(channel, result);
    return result;
}

// 0x8001D1D0: a step of a mount ended
// Name from the official library, identified by use; not in the PS2 symbols.
void __CARDMountCallback(s32 channel, s32 result) {
    CardControl* card;
    CardCallback callback;
    card = &__CARDBlock[channel];
    switch (result) {
    case CARD_READY:
        if (++card->mountStep < 7) {
            result = DoMount(channel);
            if (result >= 0)
                return;
        } else {
            result = __CARDVerify(card);
        }
        break;
    case CARD_UNLOCKED:
        result = DoMount(channel);
        if (result >= 0)
            return;
        break;
    case CARD_IO_ERROR:
    case CARD_NO_CARD:
        DoUnmount(channel, result);
        break;
    }
    callback = card->apiCallback;
    card->apiCallback = 0;
    __CARDPutControlBlock(card, result);
    callback(channel, result);
}

// 0x8001D2D8: starts a mount
// Name from the official library, identified by use; not in the PS2 symbols.
s32 CARDMountAsync(s32 channel, void* workArea, CardCallback detachCallback, CardCallback attachCallback) {
    CardControl* card;
    int enabled;
    if (channel < 0 || channel >= 2)
        return CARD_FATAL;
    if (gameChoice & 0x80)
        return CARD_NO_CARD;
    card = &__CARDBlock[channel];
    enabled = OSDisableInterrupts();
    if (card->result == CARD_BUSY) {
        OSRestoreInterrupts(enabled);
        return CARD_BUSY;
    }
    if (!card->attached && (EXIGetState(channel) & 8)) {
        OSRestoreInterrupts(enabled);
        return CARD_WRONG_DEVICE;
    }
    card->result = CARD_BUSY;
    card->workArea = workArea;
    card->extCallback = detachCallback;
    card->apiCallback = attachCallback ? attachCallback : __CARDDefaultApiCallback;
    card->exiCallback = 0;
    if (!card->attached && !EXIAttach(channel, __CARDExtHandler)) {
        card->result = CARD_NO_CARD;
        OSRestoreInterrupts(enabled);
        return CARD_NO_CARD;
    }
    card->mountStep = 0;
    card->attached = 1;
    EXISetExiCallback(channel, 0);
    OSCancelAlarm(&card->alarm);
    card->currentDir = 0;
    card->currentFat = 0;
    OSRestoreInterrupts(enabled);
    card->unlockCallback = __CARDMountCallback;
    if (!EXILock(channel, 0, __CARDUnlockedHandler))
        return CARD_READY;
    card->unlockCallback = 0;
    return DoMount(channel);
}

// 0x8001D478: detaches a card
// Name from the official library, identified by use; not in the PS2 symbols.
void DoUnmount(s32 channel, s32 result) {
    CardControl* card;
    int enabled;
    card = &__CARDBlock[channel];
    enabled = OSDisableInterrupts();
    if (card->attached) {
        EXISetExiCallback(channel, 0);
        EXIDetach(channel);
        OSCancelAlarm(&card->alarm);
        card->attached = 0;
        card->result = result;
        card->mountStep = 0;
    }
    OSRestoreInterrupts(enabled);
}

// 0x8001D514
// Name from the official library, identified by use; not in the PS2 symbols.
s32 CARDUnmount(s32 channel) {
    CardControl* card;
    s32 result;
    result = __CARDGetControlBlock(channel, &card);
    if (result < 0)
        return result;
    DoUnmount(channel, CARD_NO_CARD);
    return CARD_READY;
}
}
