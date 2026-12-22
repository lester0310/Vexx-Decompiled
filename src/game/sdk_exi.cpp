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
u32 fn_80030B4C();
u32 fn_80030204();
void* fn_8003C2FC(void*, const void*, u32);

#define EXI_REGISTER(channel, index) externalInterface[(channel)*5 + (index)]
#define TICKS_TO_MILLISECONDS(ticks) ((ticks) / ((busClock / 4) / 1000))

ExiControl lbl_80302378[3];

int fn_80025644(s32 channel, void* buffer, s32 length, u32 type, ExiCallback callback);
int fn_80025A2C(s32 channel);
u32 fn_80025C64(s32 channel, int interrupt, int transfer, int removed);
int fn_80025D28(s32 channel);
int fn_80026198(s32 channel, u32 device, u32 frequency);
int fn_800262C4(s32 channel);
int fn_80026890(s32 channel, u32 device, ExiCallback callback);
s32 fn_80026AA0(s32 channel, u32 device, u32* id);

// 0x80025550
static void fn_80025550(s32 channel, ExiControl* control) {
    ExiControl* third;
    third = &lbl_80302378[2];
    switch (channel) {
    case 0:
        if ((control->interruptCallback == 0 && third->interruptCallback == 0) || (control->state & STATE_LOCKED))
            fn_80032DDC(0x410000);
        else
            fn_80032E64(0x410000);
        break;
    case 1:
        if (control->interruptCallback == 0 || (control->state & STATE_LOCKED))
            fn_80032DDC(0x80000);
        else
            fn_80032E64(0x80000);
        break;
    case 2:
        if (fn_80032A7C(25) == 0 || (control->state & STATE_LOCKED))
            fn_80032DDC(0x40);
        else
            fn_80032E64(0x40);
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
int fn_80025644(s32 channel, void* buffer, s32 length, u32 type, ExiCallback callback) {
    ExiControl* control = &lbl_80302378[channel];
    int enabled;
    u32 data;
    int i;
    enabled = fn_80032A14();
    if ((control->state & STATE_BUSY) || !(control->state & STATE_SELECTED)) {
        fn_80032A3C(enabled);
        return 0;
    }
    control->transferCallback = callback;
    if (control->transferCallback) {
        fn_80025C64(channel, 0, 1, 0);
        fn_80032E64(0x200000u >> (3 * channel));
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
    fn_80032A3C(enabled);
    return 1;
}

// 0x800258A0: transfers any number of bytes, four at a time
int fn_800258A0(s32 channel, void* buffer, s32 length, u32 type) {
    s32 part;
    while (length) {
        part = (length < 4) ? length : 4;
        if (!fn_80025644(channel, buffer, part, type, 0))
            return 0;
        if (!fn_80025A2C(channel))
            return 0;
        buffer = (u8*)buffer + part;
        length -= part;
    }
    return 1;
}

// 0x80025940
int fn_80025940(s32 channel, void* buffer, s32 length, u32 type, ExiCallback callback) {
    ExiControl* control = &lbl_80302378[channel];
    int enabled;
    enabled = fn_80032A14();
    if ((control->state & STATE_BUSY) || !(control->state & STATE_SELECTED)) {
        fn_80032A3C(enabled);
        return 0;
    }
    control->transferCallback = callback;
    if (control->transferCallback) {
        fn_80025C64(channel, 0, 1, 0);
        fn_80032E64(0x200000u >> (3 * channel));
    }
    control->state |= STATE_DMA;
    EXI_REGISTER(channel, 1) = (u32)buffer & 0x03FFFFE0;
    EXI_REGISTER(channel, 2) = (u32)length;
    EXI_REGISTER(channel, 3) = (type << 2) | 3;
    fn_80032A3C(enabled);
    return 1;
}

// 0x80025A2C: waits for a transfer
int fn_80025A2C(s32 channel) {
    ExiControl* control = &lbl_80302378[channel];
    int done;
    int enabled;
    done = 0;
    while (control->state & STATE_SELECTED) {
        if ((EXI_REGISTER(channel, 3) & 1) == 0) {
            enabled = fn_80032A14();
            if (control->state & STATE_SELECTED) {
                completeTransfer(channel);
                if (fn_80030B4C() != 0xFF || control->length != 4 || (EXI_REGISTER(channel, 0) & 0x70)
                    || (EXI_REGISTER(channel, 4) != 0x01010000 && EXI_REGISTER(channel, 4) != 0x05070000
                        && EXI_REGISTER(channel, 4) != 0x04220001)
                    || deviceCode == 0x8200)
                    done = 1;
            }
            fn_80032A3C(enabled);
            break;
        }
    }
    return done;
}

// 0x80025C64
u32 fn_80025C64(s32 channel, int interrupt, int transfer, int removed) {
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
ExiCallback fn_80025CAC(s32 channel, ExiCallback callback) {
    ExiControl* control = &lbl_80302378[channel];
    ExiCallback previous;
    int enabled;
    enabled = fn_80032A14();
    previous = control->interruptCallback;
    control->interruptCallback = callback;
    if (channel != 2)
        fn_80025550(channel, control);
    else
        fn_80025550(0, &lbl_80302378[0]);
    fn_80032A3C(enabled);
    return previous;
}

// 0x80025D28: tells if a device has been in the slot for 0.3 seconds
int fn_80025D28(s32 channel) {
    ExiControl* control = &lbl_80302378[channel];
    int enabled;
    int found;
    u32 status;
    s32 time;
    if (channel == 2)
        return 1;
    found = 1;
    enabled = fn_80032A14();
    status = EXI_REGISTER(channel, 0);
    if (!(control->state & STATE_ATTACHED)) {
        if (status & 0x800) {
            fn_80025C64(channel, 0, 0, 1);
            control->idTime = 0;
            probeStartTime[channel] = 0;
        }
        if (status & 0x1000) {
            time = (s32)(TICKS_TO_MILLISECONDS(x_GetTimerTicks__Fv()) / 100) + 1;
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
    fn_80032A3C(enabled);
    return found;
}

// 0x80025E9C
int fn_80025E9C(s32 channel) {
    ExiControl* control = &lbl_80302378[channel];
    int found;
    u32 id;
    found = fn_80025D28(channel);
    if (found && control->idTime == 0)
        found = fn_80026AA0(channel, 0, &id) ? 1 : 0;
    return found;
}

// 0x80025F1C: 1 ready, 0 still settling, -1 empty
s32 fn_80025F1C(s32 channel) {
    if (fn_80025E9C(channel))
        return 1;
    else if (probeStartTime[channel] != 0)
        return 0;
    else
        return -1;
}

static inline int attach(s32 channel, ExiCallback callback) {
    ExiControl* control = &lbl_80302378[channel];
    int enabled;
    enabled = fn_80032A14();
    if ((control->state & STATE_ATTACHED) || fn_80025D28(channel) == 0) {
        fn_80032A3C(enabled);
        return 0;
    }
    fn_80025C64(channel, 1, 0, 0);
    control->removeCallback = callback;
    fn_80032E64(0x100000u >> (3 * channel));
    control->state |= STATE_ATTACHED;
    fn_80032A3C(enabled);
    return 1;
}

// 0x80025FD0
int fn_80025FD0(s32 channel, ExiCallback callback) {
    ExiControl* control = &lbl_80302378[channel];
    int enabled;
    int attached;
    fn_80025E9C(channel);
    enabled = fn_80032A14();
    if (control->idTime == 0) {
        fn_80032A3C(enabled);
        return 0;
    }
    attached = attach(channel, callback);
    fn_80032A3C(enabled);
    return attached;
}

// 0x800260DC
int fn_800260DC(s32 channel) {
    ExiControl* control = &lbl_80302378[channel];
    int enabled;
    enabled = fn_80032A14();
    if (!(control->state & STATE_ATTACHED)) {
        fn_80032A3C(enabled);
        return 1;
    }
    if ((control->state & STATE_LOCKED) && control->device == 0) {
        fn_80032A3C(enabled);
        return 0;
    }
    control->state &= ~STATE_ATTACHED;
    fn_80032DDC(0x700000u >> (3 * channel));
    fn_80032A3C(enabled);
    return 1;
}

// 0x80026198
int fn_80026198(s32 channel, u32 device, u32 frequency) {
    ExiControl* control = &lbl_80302378[channel];
    u32 status;
    int enabled;
    enabled = fn_80032A14();
    if ((control->state & STATE_SELECTED)
        || (channel != 2
            && ((device == 0 && !(control->state & STATE_ATTACHED) && !fn_80025D28(channel))
                || !(control->state & STATE_LOCKED) || control->device != device))) {
        fn_80032A3C(enabled);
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
            fn_80032DDC(0x100000);
            break;
        case 1:
            fn_80032DDC(0x20000);
            break;
        }
    }
    fn_80032A3C(enabled);
    return 1;
}

// 0x800262C4
int fn_800262C4(s32 channel) {
    ExiControl* control = &lbl_80302378[channel];
    u32 status;
    int enabled;
    enabled = fn_80032A14();
    if (!(control->state & STATE_SELECTED)) {
        fn_80032A3C(enabled);
        return 0;
    }
    control->state &= ~STATE_SELECTED;
    status = EXI_REGISTER(channel, 0);
    EXI_REGISTER(channel, 0) = status & 0x405;
    if (control->state & STATE_ATTACHED) {
        switch (channel) {
        case 0:
            fn_80032E64(0x100000);
            break;
        case 1:
            fn_80032E64(0x20000);
            break;
        }
    }
    fn_80032A3C(enabled);
    if (channel != 2 && (status & 0x80))
        return fn_80025D28(channel) ? 1 : 0;
    return 1;
}

// 0x800263D4
static void fn_800263D4(s16 interrupt, Context* context) {
    s32 channel;
    ExiControl* control;
    ExiCallback callback;
    channel = (interrupt - 9) / 3;
    control = &lbl_80302378[channel];
    fn_80025C64(channel, 1, 0, 0);
    callback = control->interruptCallback;
    if (callback) {
        Context exceptionContext;
        fn_8003225C(&exceptionContext);
        fn_80032094(&exceptionContext);
        callback(channel, context);
        fn_8003225C(&exceptionContext);
        fn_80032094(context);
    }
}

// 0x8002649C
static void fn_8002649C(s16 interrupt, Context* context) {
    Context exceptionContext;
    s32 channel;
    ExiControl* control;
    ExiCallback callback;
    channel = (interrupt - 10) / 3;
    control = &lbl_80302378[channel];
    fn_80032DDC(0x80000000u >> interrupt);
    fn_80025C64(channel, 0, 1, 0);
    callback = control->transferCallback;
    if (callback) {
        control->transferCallback = 0;
        completeTransfer(channel);
        fn_8003225C(&exceptionContext);
        fn_80032094(&exceptionContext);
        callback(channel, context);
        fn_8003225C(&exceptionContext);
        fn_80032094(context);
    }
}

// 0x800266B4
static void fn_800266B4(s16 interrupt, Context* context) {
    s32 channel;
    ExiControl* control;
    ExiCallback callback;
    channel = (interrupt - 11) / 3;
    fn_80032DDC(0x700000u >> (3 * channel));
    EXI_REGISTER(channel, 0) = 0;
    control = &lbl_80302378[channel];
    callback = control->removeCallback;
    control->state &= ~STATE_ATTACHED;
    if (callback) {
        Context exceptionContext;
        fn_8003225C(&exceptionContext);
        fn_80032094(&exceptionContext);
        control->removeCallback = 0;
        callback(channel, context);
        fn_8003225C(&exceptionContext);
        fn_80032094(context);
    }
}

// 0x8002677C
void fn_8002677C() {
    fn_80032DDC(0x7F8000);
    EXI_REGISTER(0, 0) = 0;
    EXI_REGISTER(1, 0) = 0;
    EXI_REGISTER(2, 0) = 0;
    EXI_REGISTER(0, 0) = 0x2000;
    fn_80032A60(9, fn_800263D4);
    fn_80032A60(10, fn_8002649C);
    fn_80032A60(11, fn_800266B4);
    fn_80032A60(12, fn_800263D4);
    fn_80032A60(13, fn_8002649C);
    fn_80032A60(14, fn_800266B4);
    fn_80032A60(15, fn_800263D4);
    fn_80032A60(16, fn_8002649C);
    if (fn_80030204() & 0x10000000) {
        probeStartTime[0] = probeStartTime[1] = 0;
        lbl_80302378[0].idTime = lbl_80302378[1].idTime = 0;
        fn_80025D28(0);
        fn_80025D28(1);
    }
}

// 0x80026890
int fn_80026890(s32 channel, u32 device, ExiCallback callback) {
    ExiControl* control = &lbl_80302378[channel];
    int enabled;
    int i;
    enabled = fn_80032A14();
    if (control->state & STATE_LOCKED) {
        if (callback) {
            for (i = 0; i < control->waiterCount; i++) {
                if (control->waiters[i].device == device) {
                    fn_80032A3C(enabled);
                    return 0;
                }
            }
            control->waiters[control->waiterCount].callback = callback;
            control->waiters[control->waiterCount].device = device;
            control->waiterCount++;
        }
        fn_80032A3C(enabled);
        return 0;
    }
    control->state |= STATE_LOCKED;
    control->device = device;
    fn_80025550(channel, control);
    fn_80032A3C(enabled);
    return 1;
}

// 0x80026984
int fn_80026984(s32 channel) {
    ExiControl* control = &lbl_80302378[channel];
    int enabled;
    ExiCallback callback;
    enabled = fn_80032A14();
    if (!(control->state & STATE_LOCKED)) {
        fn_80032A3C(enabled);
        return 0;
    }
    control->state &= ~STATE_LOCKED;
    fn_80025550(channel, control);
    if (control->waiterCount > 0) {
        callback = control->waiters[0].callback;
        if (--control->waiterCount > 0)
            fn_8003C2FC(&control->waiters[0], &control->waiters[1], sizeof(ExiWaiter) * control->waiterCount);
        callback(channel, 0);
    }
    fn_80032A3C(enabled);
    return 1;
}

// 0x80026A60
u32 fn_80026A60(s32 channel) {
    ExiControl* control = &lbl_80302378[channel];
    return control->state;
}

// 0x80026A78
static void fn_80026A78(s32 channel, Context*) {
    u32 id;
    fn_80026AA0(channel, 0, &id);
}

// 0x80026AA0: reads what kind of device is in the slot
s32 fn_80026AA0(s32 channel, u32 device, u32* id) {
    ExiControl* control = &lbl_80302378[channel];
    int error;
    u32 command;
    s32 startTime;
    int enabled;
    if (channel < 2 && device == 0) {
        if (!fn_80025D28(channel))
            return 0;
        if (control->idTime == probeStartTime[channel]) {
            *id = control->id;
            return control->idTime;
        }
        if (!attach(channel, 0))
            return 0;
        startTime = probeStartTime[channel];
    }
    error = !fn_80026890(channel, device, (channel < 2 && device == 0) ? fn_80026A78 : 0);
    if (!error) {
        error = !fn_80026198(channel, device, 0);
        if (!error) {
            command = 0;
            error |= !fn_80025644(channel, &command, 2, 1, 0);
            error |= !fn_80025A2C(channel);
            error |= !fn_80025644(channel, id, 4, 0, 0);
            error |= !fn_80025A2C(channel);
            error |= !fn_800262C4(channel);
        }
        fn_80026984(channel);
    }
    if (channel < 2 && device == 0) {
        fn_800260DC(channel);
        enabled = fn_80032A14();
        error |= probeStartTime[channel] != startTime;
        if (!error) {
            control->id = *id;
            control->idTime = startTime;
        }
        fn_80032A3C(enabled);
        return error ? 0 : control->idTime;
    }
    return error ? 0 : 1;
}
}
