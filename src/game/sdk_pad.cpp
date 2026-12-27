// Vexx (GJXP51) - Dolphin controller library
// Range: 0x800358A0 - 0x80037494
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.

// INFERRED: nothing reads it. It belongs to a source file before this one, whose functions the original linker removed.
int lbl_8031FFA0[2] = {0, 0};

typedef long s32;
typedef unsigned long u32;

struct Context {
    unsigned char data[712];
};
struct PadStatus {
    unsigned short buttons;             // 0
    signed char stickX, stickY;         // 2
    signed char subStickX, subStickY;   // 4
    unsigned char triggerL, triggerR;   // 6
    unsigned char analogA, analogB;     // 8
    signed char error;                  // 10
};
struct ResetFunction {
    int (*function)(int final);
    u32 priority;
    ResetFunction* next;
    ResetFunction* previous;
};
typedef void (*SerialCallback)(s32 channel, u32 status, Context* context);
typedef void (*TypeCallback)(s32 channel, u32 type);
typedef void (*InterruptHandler)(short interrupt, Context* context);
typedef void (*MakeStatus)(s32 channel, PadStatus* status, u32 data[2]);
typedef void (*SamplingCallback)();

enum { CHANNELS = 4, NO_CHANNEL = 32 };
const u32 ALL_CHANNELS = 0xF0000000;
const u32 FIRST_CHANNEL = 0x80000000;
enum { ERROR_NONE = 0, ERROR_NO_CONTROLLER = -1, ERROR_NOT_READY = -2, ERROR_TRANSFER = -3 };
enum { NO_RECALIBRATION = 0x40 };
enum {
    BUTTON_R = 0x20,
    BUTTON_L = 0x40,
    USE_ORIGIN = 0x80,
    BUTTON_A = 0x100,
    BUTTON_B = 0x200,
    BUTTON_X = 0x400,
    BUTTON_Y = 0x800,
    BUTTON_START = 0x1000,
    BUTTON_ORIGIN = 0x2000
};

extern "C" {
extern unsigned short wirelessFixMode : 0x800030E0;
extern unsigned char resetSetting : 0x800030E3;

int OSDisableInterrupts();
int OSRestoreInterrupts(int);
void OSRegisterResetFunction(ResetFunction* function);
long long OSGetTime();
void OSSetWirelessID(s32 channel, unsigned short id);
void OSSetCurrentContext(Context*);
void OSClearContext(Context*);
void* memset(void* destination, int value, u32 size);
int SIBusy();
int SIIsChanBusy(s32 channel);
int SIRegisterPollingHandler(InterruptHandler handler);
int SIUnregisterPollingHandler(InterruptHandler handler);
u32 SIGetStatus(s32 channel);
void SISetCommand(s32 channel, u32 command);
void SITransferCommands();
u32 SIEnablePolling(u32 poll);
u32 SIDisablePolling(u32 poll);
int SIGetResponse(s32 channel, void* data);
int SITransfer(s32 channel, void* output, u32 outputBytes, void* input, u32 inputBytes,
                SerialCallback callback, long long delay);
u32 SIGetType(s32 channel);
u32 SIGetTypeAsync(s32 channel, TypeCallback callback);
void SIRefreshSamplingRate();
extern u32 __PADFixBits;                       // wireless pads to pair again

static void SPEC0_MakeStatus(s32 channel, PadStatus* status, u32 data[2]);
static void SPEC1_MakeStatus(s32 channel, PadStatus* status, u32 data[2]);
static void SPEC2_MakeStatus(s32 channel, PadStatus* status, u32 data[2]);
static int OnReset_800371D0(int final);
static void PADTypeAndStatusCallback(s32 channel, u32 type);
SamplingCallback PADSetSamplingCallback(SamplingCallback callback);
void PADSetSpec(u32 spec);

int lbl_80320580;                                   // started
u32 EnabledBits;                              // one bit for each channel in use
u32 ResettingBits;                              // channels that wait for a reset
u32 RecalibrateBits;                              // channels to calibrate
u32 WaitingBits;                              // channels that wait for a wireless pad
u32 CheckingBits;                              // channels being checked
u32 PendingBits;                              // channels to reset later
s32 ResettingChan = NO_CHANNEL;                      // channel being reset
u32 XPatchBits = ALL_CHANNELS;               // channels whose stick origin may be wrong
u32 AnalogMode = 0x300;                      // analog mode
u32 Spec = 5;                          // controller specification
MakeStatus lbl_8031FFB8 = SPEC2_MakeStatus;
u32 CmdReadOrigin = 0x41000000;                 // command: read origin
u32 CmdCalibrate = 0x42000000;                 // command: calibrate
u32 lbl_803034C0[CHANNELS];                    // device types
PadStatus Origin[CHANNELS];                   // origins
u32 probeCommand[CHANNELS];
ResetFunction lbl_802A42A8 = {OnReset_800371D0, 127, 0, 0};

static inline void enableChannel(s32 channel) {
    u32 bit;
    u32 data[2];
    bit = FIRST_CHANNEL >> channel;
    EnabledBits |= bit;
    SIGetResponse(channel, data);
    SISetCommand(channel, 0x400000 | AnalogMode);
    SIEnablePolling(EnabledBits);
}

static inline void disableChannel(s32 channel) {
    int enabled;
    u32 bit;
    enabled = OSDisableInterrupts();
    bit = FIRST_CHANNEL >> channel;
    SIDisablePolling(bit);
    EnabledBits &= ~bit;
    WaitingBits &= ~bit;
    CheckingBits &= ~bit;
    PendingBits &= ~bit;
    OSSetWirelessID(channel, 0);
    OSRestoreInterrupts(enabled);
}

static inline void resetNext() {
    u32 bit;
    ResettingChan = __cntlzw(ResettingBits);
    if (ResettingChan == NO_CHANNEL)
        return;
    bit = FIRST_CHANNEL >> ResettingChan;
    ResettingBits &= ~bit;
    memset(&Origin[ResettingChan], 0, sizeof(PadStatus));
    SIGetTypeAsync(ResettingChan, PADTypeAndStatusCallback);
}

// Name from the official library, identified by use; not in the PS2 symbols.
static void UpdateOrigin(s32 channel) {
    PadStatus* origin;
    u32 bit = FIRST_CHANNEL >> channel;
    origin = &Origin[channel];
    switch (AnalogMode & 0x700) {
    case 0x000:
    case 0x500:
    case 0x600:
    case 0x700:
        origin->triggerL &= ~15;
        origin->triggerR &= ~15;
        origin->analogA &= ~15;
        origin->analogB &= ~15;
        break;
    case 0x100:
        origin->subStickX &= ~15;
        origin->subStickY &= ~15;
        origin->analogA &= ~15;
        origin->analogB &= ~15;
        break;
    case 0x200:
        origin->subStickX &= ~15;
        origin->subStickY &= ~15;
        origin->triggerL &= ~15;
        origin->triggerR &= ~15;
        break;
    case 0x300:
        break;
    case 0x400:
        break;
    }
    origin->stickX -= 128;
    origin->stickY -= 128;
    origin->subStickX -= 128;
    origin->subStickY -= 128;
    if (XPatchBits & bit) {
        if (origin->stickX > 64 && (SIGetType(channel) & 0xFFFF0000) == 0x09000000)
            origin->stickX = 0;
    }
}

// Name from the official library, identified by use; not in the PS2 symbols.
static void PADOriginCallback(s32, u32 error, Context*) {
    if (!(error & 15)) {
        UpdateOrigin(ResettingChan);
        enableChannel(ResettingChan);
    }
    resetNext();
}

// Name from the official library, identified by use; not in the PS2 symbols.
static void PADOriginUpdateCallback(s32 channel, u32 error, Context*) {
    if (!(EnabledBits & (FIRST_CHANNEL >> channel)))
        return;
    if (!(error & 15))
        UpdateOrigin(channel);
    if (error & 8)
        disableChannel(channel);
}

// Name from the official library, identified by use; not in the PS2 symbols.
static void PADProbeCallback(s32, u32 error, Context*) {
    if (!(error & 15)) {
        enableChannel(ResettingChan);
        WaitingBits |= FIRST_CHANNEL >> ResettingChan;
    }
    resetNext();
}

// Name from the official library, identified by use; not in the PS2 symbols.
static void PADTypeAndStatusCallback(s32, u32 type) {
    u32 bit;
    u32 calibrate;
    int started = 1;
    u32 error;
    bit = FIRST_CHANNEL >> ResettingChan;
    error = type & 255;
    calibrate = RecalibrateBits & bit;
    RecalibrateBits &= ~bit;
    if (error & 15) {
        resetNext();
        return;
    }
    type &= ~255;
    lbl_803034C0[ResettingChan] = type;
    if ((type & 0x18000000) != 0x08000000 || !(type & 0x01000000)) {
        resetNext();
        return;
    }
    if (Spec < 2) {
        enableChannel(ResettingChan);
        resetNext();
        return;
    }
    if (!(type & 0x80000000) || type & 0x04000000) {
        if (calibrate)
            started = SITransfer(ResettingChan, &CmdCalibrate, 3, &Origin[ResettingChan], 10, PADOriginCallback, 0);
        else
            started = SITransfer(ResettingChan, &CmdReadOrigin, 1, &Origin[ResettingChan], 10, PADOriginCallback, 0);
    } else if (type & 0x00100000 && !(type & 0x00080000) && !(type & 0x00040000)) {
        if (type & 0x40000000)
            started = SITransfer(ResettingChan, &CmdReadOrigin, 1, &Origin[ResettingChan], 10, PADOriginCallback, 0);
        else
            started = SITransfer(ResettingChan, &probeCommand[ResettingChan], 3, &Origin[ResettingChan], 8, PADProbeCallback, 0);
    }
    if (!started) {
        PendingBits |= bit;
        resetNext();
        return;
    }
}

// Name from the official library, identified by use; not in the PS2 symbols.
static void PADReceiveCheckCallback(s32 channel, u32 type) {
    u32 error;
    u32 bit;
    bit = FIRST_CHANNEL >> channel;
    if (!(EnabledBits & bit))
        return;
    error = type & 255;
    type &= ~255;
    WaitingBits &= ~bit;
    CheckingBits &= ~bit;
    if (!(error & 15) && type & 0x80000000 && type & 0x00100000 && type & 0x40000000 && !(type & 0x04000000) &&
        !(type & 0x00080000) && !(type & 0x00040000))
        SITransfer(channel, &CmdReadOrigin, 1, &Origin[channel], 10, PADOriginUpdateCallback, 0);
    else
        disableChannel(channel);
}

// Name from the official library, identified by use; not in the PS2 symbols.
int PADReset(u32 mask) {
    int enabled;
    u32 disabled;
    enabled = OSDisableInterrupts();
    mask |= PendingBits;
    PendingBits = 0;
    mask &= ~(WaitingBits | CheckingBits);
    ResettingBits |= mask;
    disabled = ResettingBits & EnabledBits;
    EnabledBits &= ~mask;
    if (Spec == 4)
        RecalibrateBits |= mask;
    SIDisablePolling(disabled);
    if (ResettingChan == NO_CHANNEL)
        resetNext();
    OSRestoreInterrupts(enabled);
    return 1;
}

// Name from the official library, identified by use; not in the PS2 symbols.
int PADRecalibrate(u32 mask) {
    int enabled;
    u32 disabled;
    enabled = OSDisableInterrupts();
    mask |= PendingBits;
    PendingBits = 0;
    mask &= ~(WaitingBits | CheckingBits);
    ResettingBits |= mask;
    disabled = ResettingBits & EnabledBits;
    EnabledBits &= ~mask;
    if (!(resetSetting & NO_RECALIBRATION))
        RecalibrateBits |= mask;
    SIDisablePolling(disabled);
    if (ResettingChan == NO_CHANNEL)
        resetNext();
    OSRestoreInterrupts(enabled);
    return 1;
}

extern u32 __PADSpec;

// Name from the official library, identified by use; not in the PS2 symbols.
int PADInit() {
    s32 channel;
    if (lbl_80320580)
        return 1;
    if (__PADSpec)
        PADSetSpec(__PADSpec);
    lbl_80320580 = 1;
    if (__PADFixBits) {
        long long time = OSGetTime();
        wirelessFixMode = ((time & 0xFFFF) + (time >> 16 & 0xFFFF) + (time >> 32 & 0xFFFF) + (time >> 48 & 0xFFFF)) & 0x3FFF;
        RecalibrateBits = ALL_CHANNELS;
    }
    for (channel = 0; channel < CHANNELS; channel++)
        probeCommand[channel] = 0x4D000000 | channel << 22 | (wirelessFixMode & 0x3FFF) << 8;
    SIRefreshSamplingRate();
    OSRegisterResetFunction(&lbl_802A42A8);
    return PADReset(ALL_CHANNELS);
}

// Name from the official library, identified by use; not in the PS2 symbols.
u32 PADRead(PadStatus* status) {
    int enabled;
    s32 channel;
    u32 data[2];
    u32 bit;
    u32 motors;
    u32 response;
    enabled = OSDisableInterrupts();
    motors = 0;
    for (channel = 0; channel < CHANNELS; channel++, status++) {
        bit = FIRST_CHANNEL >> channel;
        if (PendingBits & bit) {
            PADReset(0);
            status->error = ERROR_NOT_READY;
            memset(status, 0, 10);
            continue;
        }
        if (ResettingBits & bit || ResettingChan == channel) {
            status->error = ERROR_NOT_READY;
            memset(status, 0, 10);
            continue;
        }
        if (!(EnabledBits & bit)) {
            status->error = ERROR_NO_CONTROLLER;
            memset(status, 0, 10);
            continue;
        }
        if (SIIsChanBusy(channel)) {
            status->error = ERROR_TRANSFER;
            memset(status, 0, 10);
            continue;
        }
        if (SIGetStatus(channel) & 8) {
            SIGetResponse(channel, data);
            if (WaitingBits & bit) {
                status->error = ERROR_NONE;
                memset(status, 0, 10);
                if (!(CheckingBits & bit)) {
                    CheckingBits |= bit;
                    SIGetTypeAsync(channel, PADReceiveCheckCallback);
                }
                continue;
            }
            disableChannel(channel);
            status->error = ERROR_NO_CONTROLLER;
            memset(status, 0, 10);
            continue;
        }
        if (!(SIGetType(channel) & 0x20000000))
            motors |= bit;
        if (!SIGetResponse(channel, data)) {
            status->error = ERROR_TRANSFER;
            memset(status, 0, 10);
            continue;
        }
        response = data[0];
        if (response & 0x80000000) {
            status->error = ERROR_TRANSFER;
            memset(status, 0, 10);
            continue;
        }
        lbl_8031FFB8(channel, status, data);
        if (status->buttons & BUTTON_ORIGIN) {
            status->error = ERROR_TRANSFER;
            memset(status, 0, 10);
            SITransfer(channel, &CmdReadOrigin, 1, &Origin[channel], 10, PADOriginUpdateCallback, 0);
            continue;
        }
        status->error = ERROR_NONE;
        status->buttons &= ~USE_ORIGIN;
    }
    OSRestoreInterrupts(enabled);
    return motors;
}

// Name from the official library, identified by use; not in the PS2 symbols.
void PADControlAllMotors(const u32* commands) {
    int enabled;
    s32 channel;
    u32 command;
    int changed;
    u32 bit;
    enabled = OSDisableInterrupts();
    changed = 0;
    for (channel = 0; channel < CHANNELS; channel++, commands++) {
        bit = FIRST_CHANNEL >> channel;
        if (EnabledBits & bit && !(SIGetType(channel) & 0x20000000)) {
            command = *commands;
            if (Spec < 2 && command == 2)
                command = 0;
            SISetCommand(channel, 0x400000 | AnalogMode | (command & 3));
            changed = 1;
        }
    }
    if (changed)
        SITransferCommands();
    OSRestoreInterrupts(enabled);
}

// Name from the official library, identified by use; not in the PS2 symbols.
void PADControlMotor(s32 channel, u32 command) {
    int enabled;
    u32 bit;
    enabled = OSDisableInterrupts();
    bit = FIRST_CHANNEL >> channel;
    if (EnabledBits & bit && !(SIGetType(channel) & 0x20000000)) {
        if (Spec < 2 && command == 2)
            command = 0;
        SISetCommand(channel, 0x400000 | AnalogMode | (command & 3));
        SITransferCommands();
    }
    OSRestoreInterrupts(enabled);
}

// Name from the official library, identified by use; not in the PS2 symbols.
void PADSetSpec(u32 spec) {
    __PADSpec = 0;
    switch (spec) {
    case 0:
        lbl_8031FFB8 = SPEC0_MakeStatus;
        break;
    case 1:
        lbl_8031FFB8 = SPEC1_MakeStatus;
        break;
    case 2:
    case 3:
    case 4:
    case 5:
        lbl_8031FFB8 = SPEC2_MakeStatus;
        break;
    }
    Spec = spec;
}

// Name from the official library, identified by use; not in the PS2 symbols.
static void SPEC0_MakeStatus(s32, PadStatus* status, u32 data[2]) {
    status->buttons = 0;
    status->buttons |= (data[0] >> 16) & 0x0008 ? BUTTON_A : 0;
    status->buttons |= (data[0] >> 16) & 0x0020 ? BUTTON_B : 0;
    status->buttons |= (data[0] >> 16) & 0x0100 ? BUTTON_X : 0;
    status->buttons |= (data[0] >> 16) & 0x0001 ? BUTTON_Y : 0;
    status->buttons |= (data[0] >> 16) & 0x0010 ? BUTTON_START : 0;
    status->stickX = (signed char)(data[1] >> 16);
    status->stickY = (signed char)(data[1] >> 24);
    status->subStickX = (signed char)data[1];
    status->subStickY = (signed char)(data[1] >> 8);
    status->triggerL = (unsigned char)(data[0] >> 8);
    status->triggerR = (unsigned char)data[0];
    status->analogA = 0;
    status->analogB = 0;
    if (status->triggerL >= 170)
        status->buttons |= BUTTON_L;
    if (status->triggerR >= 170)
        status->buttons |= BUTTON_R;
    status->stickX -= 128;
    status->stickY -= 128;
    status->subStickX -= 128;
    status->subStickY -= 128;
}

// Name from the official library, identified by use; not in the PS2 symbols.
static void SPEC1_MakeStatus(s32, PadStatus* status, u32 data[2]) {
    status->buttons = 0;
    status->buttons |= (data[0] >> 16) & 0x0080 ? BUTTON_A : 0;
    status->buttons |= (data[0] >> 16) & 0x0100 ? BUTTON_B : 0;
    status->buttons |= (data[0] >> 16) & 0x0020 ? BUTTON_X : 0;
    status->buttons |= (data[0] >> 16) & 0x0010 ? BUTTON_Y : 0;
    status->buttons |= (data[0] >> 16) & 0x0200 ? BUTTON_START : 0;
    status->stickX = (signed char)(data[1] >> 16);
    status->stickY = (signed char)(data[1] >> 24);
    status->subStickX = (signed char)data[1];
    status->subStickY = (signed char)(data[1] >> 8);
    status->triggerL = (unsigned char)(data[0] >> 8);
    status->triggerR = (unsigned char)data[0];
    status->analogA = 0;
    status->analogB = 0;
    if (status->triggerL >= 170)
        status->buttons |= BUTTON_L;
    if (status->triggerR >= 170)
        status->buttons |= BUTTON_R;
    status->stickX -= 128;
    status->stickY -= 128;
    status->subStickX -= 128;
    status->subStickY -= 128;
}

static inline signed char fromOrigin(signed char value, signed char origin) {
    if (origin > 0) {
        signed char least = origin - 128;
        if (value < least)
            value = least;
    } else if (origin < 0) {
        signed char most = origin + 127;
        if (most < value)
            value = most;
    }
    return value -= origin;
}

static inline unsigned char triggerFromOrigin(unsigned char value, unsigned char origin) {
    if (value < origin)
        value = origin;
    return value -= origin;
}

// Name from the official library, identified by use; not in the PS2 symbols.
static void SPEC2_MakeStatus(s32 channel, PadStatus* status, u32 data[2]) {
    PadStatus* origin;
    status->buttons = (unsigned short)((data[0] >> 16) & 0x3FFF);
    status->stickX = (signed char)(data[0] >> 8);
    status->stickY = (signed char)data[0];
    switch (AnalogMode & 0x700) {
    case 0x000:
    case 0x500:
    case 0x600:
    case 0x700:
        status->subStickX = (signed char)(data[1] >> 24);
        status->subStickY = (signed char)(data[1] >> 16);
        status->triggerL = (unsigned char)((data[1] >> 12 & 15) << 4);
        status->triggerR = (unsigned char)((data[1] >> 8 & 15) << 4);
        status->analogA = (unsigned char)((data[1] >> 4 & 15) << 4);
        status->analogB = (unsigned char)((data[1] >> 0 & 15) << 4);
        break;
    case 0x100:
        status->subStickX = (signed char)((data[1] >> 28 & 15) << 4);
        status->subStickY = (signed char)((data[1] >> 24 & 15) << 4);
        status->triggerL = (unsigned char)(data[1] >> 16);
        status->triggerR = (unsigned char)(data[1] >> 8);
        status->analogA = (unsigned char)((data[1] >> 4 & 15) << 4);
        status->analogB = (unsigned char)((data[1] >> 0 & 15) << 4);
        break;
    case 0x200:
        status->subStickX = (signed char)((data[1] >> 28 & 15) << 4);
        status->subStickY = (signed char)((data[1] >> 24 & 15) << 4);
        status->triggerL = (unsigned char)((data[1] >> 20 & 15) << 4);
        status->triggerR = (unsigned char)((data[1] >> 16 & 15) << 4);
        status->analogA = (unsigned char)(data[1] >> 8);
        status->analogB = (unsigned char)data[1];
        break;
    case 0x300:
        status->subStickX = (signed char)(data[1] >> 24);
        status->subStickY = (signed char)(data[1] >> 16);
        status->triggerL = (unsigned char)(data[1] >> 8);
        status->triggerR = (unsigned char)data[1];
        status->analogA = 0;
        status->analogB = 0;
        break;
    case 0x400:
        status->subStickX = (signed char)(data[1] >> 24);
        status->subStickY = (signed char)(data[1] >> 16);
        status->triggerL = 0;
        status->triggerR = 0;
        status->analogA = (unsigned char)(data[1] >> 8);
        status->analogB = (unsigned char)data[1];
        break;
    }
    status->stickX -= 128;
    status->stickY -= 128;
    status->subStickX -= 128;
    status->subStickY -= 128;
    origin = &Origin[channel];
    status->stickX = fromOrigin(status->stickX, origin->stickX);
    status->stickY = fromOrigin(status->stickY, origin->stickY);
    status->subStickX = fromOrigin(status->subStickX, origin->subStickX);
    status->subStickY = fromOrigin(status->subStickY, origin->subStickY);
    status->triggerL = triggerFromOrigin(status->triggerL, origin->triggerL);
    status->triggerR = triggerFromOrigin(status->triggerR, origin->triggerR);
}

// Name from the official library, identified by use; not in the PS2 symbols.
void PADSetAnalogMode(u32 mode) {
    int enabled;
    u32 mask;
    enabled = OSDisableInterrupts();
    AnalogMode = mode << 8;
    mask = EnabledBits;
    EnabledBits &= ~mask;
    WaitingBits &= ~mask;
    CheckingBits &= ~mask;
    SIDisablePolling(mask);
    OSRestoreInterrupts(enabled);
}

static inline int idle() { return ResettingBits == 0 && ResettingChan == NO_CHANNEL && !SIBusy(); }

u32 lbl_8032059C;                              // only used by a function the linker removed
SamplingCallback lbl_803205A0;

// Name from the official library, identified by use; not in the PS2 symbols.
static int OnReset_800371D0(int final) {
    static int lbl_803205A4;                        // calibration asked for
    int ready;
    if (lbl_803205A0)
        PADSetSamplingCallback(0);
    if (!final) {
        ready = idle();
        if (!lbl_803205A4 && ready) {
            lbl_803205A4 = PADRecalibrate(ALL_CHANNELS);
            return 0;
        }
        return ready;
    }
    lbl_803205A4 = 0;
    return 1;
}

u32 __PADSpec;                              // specification asked for before the start

// Name from the official library, identified by use; not in the PS2 symbols.
static void SamplingHandler(short, Context* context) {
    Context temporary;
    if (lbl_803205A0) {
        OSClearContext(&temporary);
        OSSetCurrentContext(&temporary);
        lbl_803205A0();
        OSClearContext(&temporary);
        OSSetCurrentContext(context);
    }
}

// Name from the official library, identified by use; not in the PS2 symbols.
SamplingCallback PADSetSamplingCallback(SamplingCallback callback) {
    SamplingCallback previous;
    previous = lbl_803205A0;
    lbl_803205A0 = callback;
    if (callback)
        SIRegisterPollingHandler(SamplingHandler);
    else
        SIUnregisterPollingHandler(SamplingHandler);
    return previous;
}

// Name from the official library, identified by use; not in the PS2 symbols.
int __PADDisableRecalibration(int disable) {
    int enabled;
    int previous;
    enabled = OSDisableInterrupts();
    previous = resetSetting & NO_RECALIBRATION ? 1 : 0;
    resetSetting &= (unsigned char)~NO_RECALIBRATION;
    if (disable)
        resetSetting |= NO_RECALIBRATION;
    OSRestoreInterrupts(enabled);
    return previous;
}
}
