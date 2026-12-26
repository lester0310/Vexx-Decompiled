// Vexx (GJXP51) - Dolphin SDK: external interface (EXI)
// Range: 0x80025550 - 0x80026E1C
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.

#include "game/platform_dolphin_sdk_types.hpp"

typedef void (*ExiCallback)(s32 channel, Context* context);

struct ExiWaiter {
    u32 device;
    ExiCallback callback;
};
struct ExiControl {
    ExiCallback interruptCallback;      // 0
    ExiCallback transferCallback;       // 4
    ExiCallback removeCallback;         // 8
    volatile u32 state;                 // 12
    int length;                         // 16
    u8* buffer;                         // 20
    u32 device;                         // 24
    u32 id;                             // 28
    s32 idTime;                         // 32
    int waiterCount;                    // 36
    ExiWaiter waiters[3];               // 40
};
enum { STATE_DMA = 1, STATE_IMMEDIATE = 2, STATE_BUSY = 3, STATE_SELECTED = 4, STATE_ATTACHED = 8, STATE_LOCKED = 16 };

extern "C" {
extern s32 probeStartTime[2] : 0x800030C0;
extern u16 deviceCode : 0x800030E6;
extern u32 busClock : 0x800000F8;
u32 __OSGetDIConfig();
u32 OSGetConsoleType();
void* memmove(void*, const void*, u32);

#define EXI_REGISTER(channel, index) externalInterface[(channel)*5 + (index)]
#define TICKS_TO_MILLISECONDS(ticks) ((ticks) / ((busClock / 4) / 1000))

ExiControl lbl_80302378[3];

int EXIImm(s32 channel, void* buffer, s32 length, u32 type, ExiCallback callback);
int EXISync(s32 channel);
u32 EXIClearInterrupts(s32 channel, int interrupt, int transfer, int removed);
int __EXIProbe(s32 channel);
int EXISelect(s32 channel, u32 device, u32 frequency);
int EXIDeselect(s32 channel);
int EXILock(s32 channel, u32 device, ExiCallback callback);
s32 EXIGetID(s32 channel, u32 device, u32* id);

// 0x80025550
// Name from the official library, identified by use; not in the PS2 symbols.
static void SetExiInterruptMask(s32 channel, ExiControl* control) {
    ExiControl* third;
    third = &lbl_80302378[2];
    switch (channel) {
    case 0:
        if ((control->interruptCallback == 0 && third->interruptCallback == 0) || (control->state & STATE_LOCKED))
            __OSMaskInterrupts(0x410000);
        else
            __OSUnmaskInterrupts(0x410000);
        break;
    case 1:
        if (control->interruptCallback == 0 || (control->state & STATE_LOCKED))
            __OSMaskInterrupts(0x80000);
        else
            __OSUnmaskInterrupts(0x80000);
        break;
    case 2:
        if (__OSGetInterruptHandler(25) == 0 || (control->state & STATE_LOCKED))
            __OSMaskInterrupts(0x40);
        else
            __OSUnmaskInterrupts(0x40);
        break;
    }
}

static inline void completeTransfer(s32 channel) {
    ExiControl* control = &lbl_80302378[channel];
    u8* buffer;
    u32 data;
    int i;
    int length;
    if (control->state & STATE_BUSY) {
        if ((control->state & STATE_IMMEDIATE) && (length = control->length)) {
            buffer = control->buffer;
            data = EXI_REGISTER(channel, 4);
            for (i = 0; i < length; i++)
                *buffer++ = (u8)((data >> ((3 - i) * 8)) & 0xFF);
        }
        control->state &= ~STATE_BUSY;
    }
}

// 0x80025644: transfers up to four bytes
// Name from the official library, identified by use; not in the PS2 symbols.
int EXIImm(s32 channel, void* buffer, s32 length, u32 type, ExiCallback callback) {
    ExiControl* control = &lbl_80302378[channel];
    int enabled;
    u32 data;
    int i;
    enabled = OSDisableInterrupts();
    if ((control->state & STATE_BUSY) || !(control->state & STATE_SELECTED)) {
        OSRestoreInterrupts(enabled);
        return 0;
    }
    control->transferCallback = callback;
    if (control->transferCallback) {
        EXIClearInterrupts(channel, 0, 1, 0);
        __OSUnmaskInterrupts(0x200000u >> (3 * channel));
    }
    control->state |= STATE_IMMEDIATE;
    if (type != 0) {
        data = 0;
        for (i = 0; i < length; i++)
            data |= ((u8*)buffer)[i] << ((3 - i) * 8);
        EXI_REGISTER(channel, 4) = data;
    }
    control->buffer = (u8*)buffer;
    control->length = (type != 1) ? length : 0;
    EXI_REGISTER(channel, 3) = (type << 2) | 1 | ((length - 1) << 4);
    OSRestoreInterrupts(enabled);
    return 1;
}

// 0x800258A0: transfers any number of bytes, four at a time
// Name from the official library, identified by use; not in the PS2 symbols.
int EXIImmEx(s32 channel, void* buffer, s32 length, u32 type) {
    s32 part;
    while (length) {
        part = (length < 4) ? length : 4;
        if (!EXIImm(channel, buffer, part, type, 0))
            return 0;
        if (!EXISync(channel))
            return 0;
        buffer = (u8*)buffer + part;
        length -= part;
    }
    return 1;
}

// 0x80025940
// Name from the official library, identified by use; not in the PS2 symbols.
int EXIDma(s32 channel, void* buffer, s32 length, u32 type, ExiCallback callback) {
    ExiControl* control = &lbl_80302378[channel];
    int enabled;
    enabled = OSDisableInterrupts();
    if ((control->state & STATE_BUSY) || !(control->state & STATE_SELECTED)) {
        OSRestoreInterrupts(enabled);
        return 0;
    }
    control->transferCallback = callback;
    if (control->transferCallback) {
        EXIClearInterrupts(channel, 0, 1, 0);
        __OSUnmaskInterrupts(0x200000u >> (3 * channel));
    }
    control->state |= STATE_DMA;
    EXI_REGISTER(channel, 1) = (u32)buffer & 0x03FFFFE0;
    EXI_REGISTER(channel, 2) = (u32)length;
    EXI_REGISTER(channel, 3) = (type << 2) | 3;
    OSRestoreInterrupts(enabled);
    return 1;
}

// 0x80025A2C: waits for a transfer
// Name from the official library, identified by use; not in the PS2 symbols.
int EXISync(s32 channel) {
    ExiControl* control = &lbl_80302378[channel];
    int done;
    int enabled;
    done = 0;
    while (control->state & STATE_SELECTED) {
        if ((EXI_REGISTER(channel, 3) & 1) == 0) {
            enabled = OSDisableInterrupts();
            if (control->state & STATE_SELECTED) {
                completeTransfer(channel);
                if (__OSGetDIConfig() != 0xFF || control->length != 4 || (EXI_REGISTER(channel, 0) & 0x70)
                    || (EXI_REGISTER(channel, 4) != 0x01010000 && EXI_REGISTER(channel, 4) != 0x05070000
                        && EXI_REGISTER(channel, 4) != 0x04220001)
                    || deviceCode == 0x8200)
                    done = 1;
            }
            OSRestoreInterrupts(enabled);
            break;
        }
    }
    return done;
}

// 0x80025C64
// Name from the official library, identified by use; not in the PS2 symbols.
u32 EXIClearInterrupts(s32 channel, int interrupt, int transfer, int removed) {
    u32 previous;
    u32 status;
    previous = status = EXI_REGISTER(channel, 0);
    status &= 0x7F5;
    if (interrupt)
        status |= 2;
    if (transfer)
        status |= 8;
    if (removed)
        status |= 0x800;
    EXI_REGISTER(channel, 0) = status;
    return previous;
}

// 0x80025CAC
// Name from the official library, identified by use; not in the PS2 symbols.
ExiCallback EXISetExiCallback(s32 channel, ExiCallback callback) {
    ExiControl* control = &lbl_80302378[channel];
    ExiCallback previous;
    int enabled;
    enabled = OSDisableInterrupts();
    previous = control->interruptCallback;
    control->interruptCallback = callback;
    if (channel != 2)
        SetExiInterruptMask(channel, control);
    else
        SetExiInterruptMask(0, &lbl_80302378[0]);
    OSRestoreInterrupts(enabled);
    return previous;
}

// 0x80025D28: tells if a device has been in the slot for 0.3 seconds
// Name from the official library, identified by use; not in the PS2 symbols.
int __EXIProbe(s32 channel) {
    ExiControl* control = &lbl_80302378[channel];
    int enabled;
    int found;
    u32 status;
    s32 time;
    if (channel == 2)
        return 1;
    found = 1;
    enabled = OSDisableInterrupts();
    status = EXI_REGISTER(channel, 0);
    if (!(control->state & STATE_ATTACHED)) {
        if (status & 0x800) {
            EXIClearInterrupts(channel, 0, 0, 1);
            control->idTime = 0;
            probeStartTime[channel] = 0;
        }
        if (status & 0x1000) {
            time = (s32)(TICKS_TO_MILLISECONDS(OSGetTime()) / 100) + 1;
            if (probeStartTime[channel] == 0)
                probeStartTime[channel] = time;
            if (time - probeStartTime[channel] < 3)
                found = 0;
        } else {
            control->idTime = 0;
            probeStartTime[channel] = 0;
            found = 0;
        }
    } else if (!(status & 0x1000) || (status & 0x800)) {
        control->idTime = 0;
        probeStartTime[channel] = 0;
        found = 0;
    }
    OSRestoreInterrupts(enabled);
    return found;
}

// 0x80025E9C
// Name from the official library, identified by use; not in the PS2 symbols.
int EXIProbe(s32 channel) {
    ExiControl* control = &lbl_80302378[channel];
    int found;
    u32 id;
    found = __EXIProbe(channel);
    if (found && control->idTime == 0)
        found = EXIGetID(channel, 0, &id) ? 1 : 0;
    return found;
}

// 0x80025F1C: 1 ready, 0 still settling, -1 empty
// Name from the official library, identified by use; not in the PS2 symbols.
s32 EXIProbeEx(s32 channel) {
    if (EXIProbe(channel))
        return 1;
    else if (probeStartTime[channel] != 0)
        return 0;
    else
        return -1;
}

static inline int attach(s32 channel, ExiCallback callback) {
    ExiControl* control = &lbl_80302378[channel];
    int enabled;
    enabled = OSDisableInterrupts();
    if ((control->state & STATE_ATTACHED) || __EXIProbe(channel) == 0) {
        OSRestoreInterrupts(enabled);
        return 0;
    }
    EXIClearInterrupts(channel, 1, 0, 0);
    control->removeCallback = callback;
    __OSUnmaskInterrupts(0x100000u >> (3 * channel));
    control->state |= STATE_ATTACHED;
    OSRestoreInterrupts(enabled);
    return 1;
}

// 0x80025FD0
// Name from the official library, identified by use; not in the PS2 symbols.
int EXIAttach(s32 channel, ExiCallback callback) {
    ExiControl* control = &lbl_80302378[channel];
    int enabled;
    int attached;
    EXIProbe(channel);
    enabled = OSDisableInterrupts();
    if (control->idTime == 0) {
        OSRestoreInterrupts(enabled);
        return 0;
    }
    attached = attach(channel, callback);
    OSRestoreInterrupts(enabled);
    return attached;
}

// 0x800260DC
// Name from the official library, identified by use; not in the PS2 symbols.
int EXIDetach(s32 channel) {
    ExiControl* control = &lbl_80302378[channel];
    int enabled;
    enabled = OSDisableInterrupts();
    if (!(control->state & STATE_ATTACHED)) {
        OSRestoreInterrupts(enabled);
        return 1;
    }
    if ((control->state & STATE_LOCKED) && control->device == 0) {
        OSRestoreInterrupts(enabled);
        return 0;
    }
    control->state &= ~STATE_ATTACHED;
    __OSMaskInterrupts(0x700000u >> (3 * channel));
    OSRestoreInterrupts(enabled);
    return 1;
}

// 0x80026198
// Name from the official library, identified by use; not in the PS2 symbols.
int EXISelect(s32 channel, u32 device, u32 frequency) {
    ExiControl* control = &lbl_80302378[channel];
    u32 status;
    int enabled;
    enabled = OSDisableInterrupts();
    if ((control->state & STATE_SELECTED)
        || (channel != 2
            && ((device == 0 && !(control->state & STATE_ATTACHED) && !__EXIProbe(channel))
                || !(control->state & STATE_LOCKED) || control->device != device))) {
        OSRestoreInterrupts(enabled);
        return 0;
    }
    control->state |= STATE_SELECTED;
    status = EXI_REGISTER(channel, 0);
    status &= 0x405;
    status |= ((1 << device) << 7) | (frequency << 4);
    EXI_REGISTER(channel, 0) = status;
    if (control->state & STATE_ATTACHED) {
        switch (channel) {
        case 0:
            __OSMaskInterrupts(0x100000);
            break;
        case 1:
            __OSMaskInterrupts(0x20000);
            break;
        }
    }
    OSRestoreInterrupts(enabled);
    return 1;
}

// 0x800262C4
// Name from the official library, identified by use; not in the PS2 symbols.
int EXIDeselect(s32 channel) {
    ExiControl* control = &lbl_80302378[channel];
    u32 status;
    int enabled;
    enabled = OSDisableInterrupts();
    if (!(control->state & STATE_SELECTED)) {
        OSRestoreInterrupts(enabled);
        return 0;
    }
    control->state &= ~STATE_SELECTED;
    status = EXI_REGISTER(channel, 0);
    EXI_REGISTER(channel, 0) = status & 0x405;
    if (control->state & STATE_ATTACHED) {
        switch (channel) {
        case 0:
            __OSUnmaskInterrupts(0x100000);
            break;
        case 1:
            __OSUnmaskInterrupts(0x20000);
            break;
        }
    }
    OSRestoreInterrupts(enabled);
    if (channel != 2 && (status & 0x80))
        return __EXIProbe(channel) ? 1 : 0;
    return 1;
}

// 0x800263D4
// Name from the official library, identified by use; not in the PS2 symbols.
static void EXIIntrruptHandler(s16 interrupt, Context* context) {
    s32 channel;
    ExiControl* control;
    ExiCallback callback;
    channel = (interrupt - 9) / 3;
    control = &lbl_80302378[channel];
    EXIClearInterrupts(channel, 1, 0, 0);
    callback = control->interruptCallback;
    if (callback) {
        Context exceptionContext;
        OSClearContext(&exceptionContext);
        OSSetCurrentContext(&exceptionContext);
        callback(channel, context);
        OSClearContext(&exceptionContext);
        OSSetCurrentContext(context);
    }
}

// 0x8002649C
// Name from the official library, identified by use; not in the PS2 symbols.
static void TCIntrruptHandler(s16 interrupt, Context* context) {
    Context exceptionContext;
    s32 channel;
    ExiControl* control;
    ExiCallback callback;
    channel = (interrupt - 10) / 3;
    control = &lbl_80302378[channel];
    __OSMaskInterrupts(0x80000000u >> interrupt);
    EXIClearInterrupts(channel, 0, 1, 0);
    callback = control->transferCallback;
    if (callback) {
        control->transferCallback = 0;
        completeTransfer(channel);
        OSClearContext(&exceptionContext);
        OSSetCurrentContext(&exceptionContext);
        callback(channel, context);
        OSClearContext(&exceptionContext);
        OSSetCurrentContext(context);
    }
}

// 0x800266B4
// Name from the official library, identified by use; not in the PS2 symbols.
static void EXTIntrruptHandler(s16 interrupt, Context* context) {
    s32 channel;
    ExiControl* control;
    ExiCallback callback;
    channel = (interrupt - 11) / 3;
    __OSMaskInterrupts(0x700000u >> (3 * channel));
    EXI_REGISTER(channel, 0) = 0;
    control = &lbl_80302378[channel];
    callback = control->removeCallback;
    control->state &= ~STATE_ATTACHED;
    if (callback) {
        Context exceptionContext;
        OSClearContext(&exceptionContext);
        OSSetCurrentContext(&exceptionContext);
        control->removeCallback = 0;
        callback(channel, context);
        OSClearContext(&exceptionContext);
        OSSetCurrentContext(context);
    }
}

// 0x8002677C
// Name from the official library, identified by use; not in the PS2 symbols.
void EXIInit() {
    __OSMaskInterrupts(0x7F8000);
    EXI_REGISTER(0, 0) = 0;
    EXI_REGISTER(1, 0) = 0;
    EXI_REGISTER(2, 0) = 0;
    EXI_REGISTER(0, 0) = 0x2000;
    __OSSetInterruptHandler(9, EXIIntrruptHandler);
    __OSSetInterruptHandler(10, TCIntrruptHandler);
    __OSSetInterruptHandler(11, EXTIntrruptHandler);
    __OSSetInterruptHandler(12, EXIIntrruptHandler);
    __OSSetInterruptHandler(13, TCIntrruptHandler);
    __OSSetInterruptHandler(14, EXTIntrruptHandler);
    __OSSetInterruptHandler(15, EXIIntrruptHandler);
    __OSSetInterruptHandler(16, TCIntrruptHandler);
    if (OSGetConsoleType() & 0x10000000) {
        probeStartTime[0] = probeStartTime[1] = 0;
        lbl_80302378[0].idTime = lbl_80302378[1].idTime = 0;
        __EXIProbe(0);
        __EXIProbe(1);
    }
}

// 0x80026890
// Name from the official library, identified by use; not in the PS2 symbols.
int EXILock(s32 channel, u32 device, ExiCallback callback) {
    ExiControl* control = &lbl_80302378[channel];
    int enabled;
    int i;
    enabled = OSDisableInterrupts();
    if (control->state & STATE_LOCKED) {
        if (callback) {
            for (i = 0; i < control->waiterCount; i++) {
                if (control->waiters[i].device == device) {
                    OSRestoreInterrupts(enabled);
                    return 0;
                }
            }
            control->waiters[control->waiterCount].callback = callback;
            control->waiters[control->waiterCount].device = device;
            control->waiterCount++;
        }
        OSRestoreInterrupts(enabled);
        return 0;
    }
    control->state |= STATE_LOCKED;
    control->device = device;
    SetExiInterruptMask(channel, control);
    OSRestoreInterrupts(enabled);
    return 1;
}

// 0x80026984
// Name from the official library, identified by use; not in the PS2 symbols.
int EXIUnlock(s32 channel) {
    ExiControl* control = &lbl_80302378[channel];
    int enabled;
    ExiCallback callback;
    enabled = OSDisableInterrupts();
    if (!(control->state & STATE_LOCKED)) {
        OSRestoreInterrupts(enabled);
        return 0;
    }
    control->state &= ~STATE_LOCKED;
    SetExiInterruptMask(channel, control);
    if (control->waiterCount > 0) {
        callback = control->waiters[0].callback;
        if (--control->waiterCount > 0)
            memmove(&control->waiters[0], &control->waiters[1], sizeof(ExiWaiter) * control->waiterCount);
        callback(channel, 0);
    }
    OSRestoreInterrupts(enabled);
    return 1;
}

// 0x80026A60
// Name from the official library, identified by use; not in the PS2 symbols.
u32 EXIGetState(s32 channel) {
    ExiControl* control = &lbl_80302378[channel];
    return control->state;
}

// 0x80026A78
// Name from the official library, identified by use; not in the PS2 symbols.
static void UnlockedHandler(s32 channel, Context*) {
    u32 id;
    EXIGetID(channel, 0, &id);
}

// 0x80026AA0: reads what kind of device is in the slot
// Name from the official library, identified by use; not in the PS2 symbols.
s32 EXIGetID(s32 channel, u32 device, u32* id) {
    ExiControl* control = &lbl_80302378[channel];
    int error;
    u32 command;
    s32 startTime;
    int enabled;
    if (channel < 2 && device == 0) {
        if (!__EXIProbe(channel))
            return 0;
        if (control->idTime == probeStartTime[channel]) {
            *id = control->id;
            return control->idTime;
        }
        if (!attach(channel, 0))
            return 0;
        startTime = probeStartTime[channel];
    }
    error = !EXILock(channel, device, (channel < 2 && device == 0) ? UnlockedHandler : 0);
    if (!error) {
        error = !EXISelect(channel, device, 0);
        if (!error) {
            command = 0;
            error |= !EXIImm(channel, &command, 2, 1, 0);
            error |= !EXISync(channel);
            error |= !EXIImm(channel, id, 4, 0, 0);
            error |= !EXISync(channel);
            error |= !EXIDeselect(channel);
        }
        EXIUnlock(channel);
    }
    if (channel < 2 && device == 0) {
        EXIDetach(channel);
        enabled = OSDisableInterrupts();
        error |= probeStartTime[channel] != startTime;
        if (!error) {
            control->id = *id;
            control->idTime = startTime;
        }
        OSRestoreInterrupts(enabled);
        return error ? 0 : control->idTime;
    }
    return error ? 0 : 1;
}
}

// Texts of a function that the original linker removed. Nothing reads them, and a port can drop them.
extern "C" {
char lbl_802A1038[] = "Memory Card 59";
char lbl_802A1048[] = "Memory Card 123";
char lbl_802A1058[] = "Memory Card 251";
char lbl_802A1068[] = "Memory Card 507";
char lbl_802A1078[] = "USB Adapter";
char lbl_802A1084[] = "Net Card";
char lbl_802A1090[] = "Artist Ether";
char lbl_802A10A0[] = "Stream Hanger";
char lbl_802A10B0[] = "IS Viewer";
}
