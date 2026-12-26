// Vexx (GJXP51) - Dolphin serial interface
// Range: 0x80037494 - 0x80038B74
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.

struct Context;
typedef void (*SerialCallback)(int channel, unsigned status, Context* context);
typedef void (*TypeCallback)(int channel, unsigned type);
typedef void (*InterruptHandler)(short interrupt, Context* context);

struct Alarm {
    unsigned char data[40];
};
typedef void (*AlarmHandler)(Alarm* alarm, Context* context);

struct Transfer {
    int channel;                        // 0
    unsigned poll;                      // 4
    unsigned inputBytes;                // 8
    void* input;                        // 12
    SerialCallback callback;            // 16
};
// A transfer that waits for its time or for the bus.
struct Packet {
    int channel;                        // 0
    void* output;                       // 4
    unsigned outputBytes;               // 8
    void* input;                        // 12
    unsigned inputBytes;                // 16
    SerialCallback callback;            // 20
    long long fire;                     // 24
};
union TransferControl {
    unsigned value;
    struct {
        unsigned done : 1;
        unsigned interruptWhenDone : 1;
        unsigned error : 1;
        unsigned responseReady : 1;
        unsigned interruptOnResponse : 1;
        unsigned : 4;
        unsigned outputLength : 7;
        unsigned : 1;
        unsigned inputLength : 7;
        unsigned : 5;
        unsigned channel : 2;
        unsigned start : 1;
    } bits;
};

enum { CHANNELS = 4, NO_CHANNEL = -1 };
enum { SI_POLL = 12, SI_CONTROL = 13, SI_STATUS = 14, SI_BUFFER = 32 };  // registers
enum { NO_RESPONSE = 8, TYPE_BUSY = 0x80 };

extern "C" {
extern volatile unsigned serialRegisters[64] : 0xCC006400;
extern unsigned busClock : 0x800000F8;
#define TICKS_PER_SECOND (busClock / 4)
#define MILLISECONDS(n) ((n) * (TICKS_PER_SECOND / 1000))
#define MICROSECONDS(n) ((n) * (TICKS_PER_SECOND / 125000) / 8)

int OSDisableInterrupts();
int OSRestoreInterrupts(int);
InterruptHandler __OSSetInterruptHandler(short interrupt, InterruptHandler handler);
unsigned __OSUnmaskInterrupts(unsigned mask);
long long __OSGetSystemTime();
void OSSetAlarm(Alarm* alarm, long long delay, AlarmHandler handler);
void OSCancelAlarm(Alarm* alarm);
unsigned VIGetCurrentLine();
unsigned short OSGetWirelessID(int channel);
void OSSetWirelessID(int channel, unsigned short id);
void SISetSamplingRate(unsigned rate);

Transfer lbl_802A42B8 = {NO_CHANNEL, 0, 0, 0, 0};
unsigned lbl_802A42CC[CHANNELS] = {NO_RESPONSE, NO_RESPONSE, NO_RESPONSE, NO_RESPONSE};  // device types

Packet lbl_80303510[CHANNELS];
Alarm lbl_80303590[CHANNELS];
long long lbl_80303630[CHANNELS];                   // when each type was read
long long lbl_80303650[CHANNELS];                   // when each channel was last used
TypeCallback lbl_80303670[CHANNELS][4];
InterruptHandler lbl_803036B0[4];                   // polling handlers
int inputValid[CHANNELS];
unsigned inputBuffer[CHANNELS][2];
volatile unsigned inputLine[CHANNELS];

static void GetTypeCallback(int channel, unsigned error, Context* context);
int SITransfer(int channel, void* output, unsigned outputBytes, void* input, unsigned inputBytes,
                SerialCallback callback, long long delay);
unsigned SIGetStatus(int channel);
static int SIGetResponseRaw(int channel);
unsigned SIGetType(int channel);
static int __SITransfer(int channel, void* output, unsigned outputBytes, void* input, unsigned inputBytes,
                       SerialCallback callback);

// Name from the official library, identified by use; not in the PS2 symbols.
int SIBusy() { return lbl_802A42B8.channel != NO_CHANNEL ? 1 : 0; }

// Name from the official library, identified by use; not in the PS2 symbols.
int SIIsChanBusy(int channel) {
    return lbl_80303510[channel].channel != NO_CHANNEL || lbl_802A42B8.channel == channel;
}

// Name from the official library, identified by use; not in the PS2 symbols.
static unsigned CompleteTransfer() {
    unsigned status;
    unsigned i;
    unsigned length;
    unsigned* input;

    status = serialRegisters[SI_STATUS];
    serialRegisters[SI_CONTROL] = (serialRegisters[SI_CONTROL] | 0x80000000) & ~1;
    if (lbl_802A42B8.channel != NO_CHANNEL) {
        lbl_80303650[lbl_802A42B8.channel] = __OSGetSystemTime();
        input = (unsigned*)lbl_802A42B8.input;
        length = lbl_802A42B8.inputBytes / 4;
        for (i = 0; i < length; i++)
            *input++ = serialRegisters[SI_BUFFER + i];
        length = lbl_802A42B8.inputBytes & 3;
        if (length) {
            unsigned word = serialRegisters[SI_BUFFER + i];
            unsigned char* bytes = (unsigned char*)input;
            for (i = 0; i < length; i++)
                *bytes++ = word >> ((3 - i) * 8);
        }
        if (serialRegisters[SI_CONTROL] & 0x20000000) {
            status >>= (3 - lbl_802A42B8.channel) * 8;
            status &= 15;
            if (status & NO_RESPONSE && !(lbl_802A42CC[lbl_802A42B8.channel] & TYPE_BUSY))
                lbl_802A42CC[lbl_802A42B8.channel] = NO_RESPONSE;
            if (status == 0)
                status = 4;
        } else {
            lbl_80303630[lbl_802A42B8.channel] = __OSGetSystemTime();
            status = 0;
        }
        lbl_802A42B8.channel = NO_CHANNEL;
    }
    return status;
}

static inline void startNext(int channel) {
    for (int i = 0; i < CHANNELS; i++) {
        channel++;
        channel %= CHANNELS;
        Packet* packet = &lbl_80303510[channel];
        if (packet->channel != NO_CHANNEL && packet->fire <= __OSGetSystemTime()) {
            if (__SITransfer(packet->channel, packet->output, packet->outputBytes, packet->input, packet->inputBytes,
                            packet->callback)) {
                OSCancelAlarm(&lbl_80303590[channel]);
                packet->channel = NO_CHANNEL;
            }
            break;
        }
    }
}

// Name from the official library, identified by use; not in the PS2 symbols.
static void SIInterruptHandler(short interrupt, Context* context) {
    unsigned control = serialRegisters[SI_CONTROL];
    if ((control & 0xC0000000) == 0xC0000000) {
        int channel = lbl_802A42B8.channel;
        unsigned status = CompleteTransfer();
        SerialCallback callback = lbl_802A42B8.callback;
        lbl_802A42B8.callback = 0;
        startNext(channel);
        if (callback)
            callback(channel, status, context);
        status = serialRegisters[SI_STATUS];
        status &= 0x0F000000 >> (channel * 8);
        serialRegisters[SI_STATUS] = status;
        if (lbl_802A42CC[channel] == TYPE_BUSY && !SIIsChanBusy(channel)) {
            static unsigned lbl_803205B0;
            SITransfer(channel, &lbl_803205B0, 1, &lbl_802A42CC[channel], 3, GetTypeCallback, MICROSECONDS(65));
        }
    }
    if ((control & 0x18000000) == 0x18000000) {
        int i;
        unsigned line = VIGetCurrentLine() + 1;
        unsigned lines = (lbl_802A42B8.poll & 0x03FF0000) >> 16;
        for (i = 0; i < CHANNELS; i++)
            if (SIGetResponseRaw(i))
                inputLine[i] = line;
        for (i = 0; i < CHANNELS; i++) {
            if (!(lbl_802A42B8.poll & (0x80000000 >> (24 + i))))
                continue;
            if (inputLine[i] == 0 || inputLine[i] + lines / 2 < line)
                return;
        }
        for (i = 0; i < CHANNELS; i++)
            inputLine[i] = 0;
        for (i = 0; i < 4; i++)
            if (lbl_803036B0[i])
                lbl_803036B0[i](interrupt, context);
    }
}

// Name from the official library, identified by use; not in the PS2 symbols.
static int SIEnablePollingInterrupt(int enable) {
    int enabled = OSDisableInterrupts();
    unsigned control = serialRegisters[SI_CONTROL];
    int previous = control & 0x08000000 ? 1 : 0;
    if (enable) {
        control |= 0x08000000;
        for (int i = 0; i < CHANNELS; i++)
            inputLine[i] = 0;
    } else {
        control &= ~0x08000000;
    }
    control &= ~0x80000001;
    serialRegisters[SI_CONTROL] = control;
    OSRestoreInterrupts(enabled);
    return previous;
}

// Name from the official library, identified by use; not in the PS2 symbols.
int SIRegisterPollingHandler(InterruptHandler handler) {
    int i;
    int enabled = OSDisableInterrupts();
    for (i = 0; i < 4; i++) {
        if (lbl_803036B0[i] == handler) {
            OSRestoreInterrupts(enabled);
            return 1;
        }
    }
    for (i = 0; i < 4; i++) {
        if (lbl_803036B0[i] == 0) {
            lbl_803036B0[i] = handler;
            SIEnablePollingInterrupt(1);
            OSRestoreInterrupts(enabled);
            return 1;
        }
    }
    OSRestoreInterrupts(enabled);
    return 0;
}

// Name from the official library, identified by use; not in the PS2 symbols.
int SIUnregisterPollingHandler(InterruptHandler handler) {
    int i;
    int enabled = OSDisableInterrupts();
    for (i = 0; i < 4; i++) {
        if (lbl_803036B0[i] == handler) {
            lbl_803036B0[i] = 0;
            for (i = 0; i < 4; i++)
                if (lbl_803036B0[i])
                    break;
            if (i == 4)
                SIEnablePollingInterrupt(0);
            OSRestoreInterrupts(enabled);
            return 1;
        }
    }
    OSRestoreInterrupts(enabled);
    return 0;
}

// Name from the official library, identified by use; not in the PS2 symbols.
void SIInit() {
    lbl_80303510[0].channel = lbl_80303510[1].channel = lbl_80303510[2].channel = lbl_80303510[3].channel = NO_CHANNEL;
    lbl_802A42B8.poll = 0;
    SISetSamplingRate(0);
    while (serialRegisters[SI_CONTROL] & 1)
        ;
    serialRegisters[SI_CONTROL] = 0x80000000;
    __OSSetInterruptHandler(20, SIInterruptHandler);
    __OSUnmaskInterrupts(0x800);
    SIGetType(0);
    SIGetType(1);
    SIGetType(2);
    SIGetType(3);
}

// Name from the official library, identified by use; not in the PS2 symbols.
static int __SITransfer(int channel, void* output, unsigned outputBytes, void* input, unsigned inputBytes,
                       SerialCallback callback) {
    unsigned length;
    unsigned i;
    unsigned status;
    TransferControl control;
    int enabled = OSDisableInterrupts();
    if (lbl_802A42B8.channel != NO_CHANNEL) {
        OSRestoreInterrupts(enabled);
        return 0;
    }
    status = serialRegisters[SI_STATUS];
    status &= 0x0F000000 >> (channel * 8);
    serialRegisters[SI_STATUS] = status;
    lbl_802A42B8.channel = channel;
    lbl_802A42B8.callback = callback;
    lbl_802A42B8.inputBytes = inputBytes;
    lbl_802A42B8.input = input;
    length = (outputBytes + 3) / 4;
    for (i = 0; i < length; i++)
        serialRegisters[SI_BUFFER + i] = ((unsigned*)output)[i];
    control.value = serialRegisters[SI_CONTROL];
    control.bits.done = 1;
    control.bits.interruptWhenDone = callback ? 1 : 0;
    control.bits.outputLength = outputBytes == 128 ? 0 : outputBytes;
    control.bits.inputLength = inputBytes == 128 ? 0 : inputBytes;
    control.bits.channel = channel;
    control.bits.start = 1;
    serialRegisters[SI_CONTROL] = control.value;
    OSRestoreInterrupts(enabled);
    return 1;
}

// Name from the official library, identified by use; not in the PS2 symbols.
unsigned SIGetStatus(int channel) {
    int enabled;
    int shift;
    unsigned status;
    enabled = OSDisableInterrupts();
    status = serialRegisters[SI_STATUS];
    shift = (3 - channel) * 8;
    status >>= shift;
    if (status & NO_RESPONSE) {
        if (!(lbl_802A42CC[channel] & TYPE_BUSY))
            lbl_802A42CC[channel] = NO_RESPONSE;
    }
    OSRestoreInterrupts(enabled);
    return status;
}

// Name from the official library, identified by use; not in the PS2 symbols.
void SISetCommand(int channel, unsigned command) { serialRegisters[channel * 3] = command; }

// Name from the official library, identified by use; not in the PS2 symbols.
void SITransferCommands() { serialRegisters[SI_STATUS] = 0x80000000; }

// Name from the official library, identified by use; not in the PS2 symbols.
unsigned SISetXY(unsigned lines, unsigned count) {
    unsigned poll;
    int enabled;
    poll = lines << 16;
    poll |= count << 8;
    enabled = OSDisableInterrupts();
    lbl_802A42B8.poll &= ~0x03FFFF00;
    lbl_802A42B8.poll |= poll;
    poll = lbl_802A42B8.poll;
    serialRegisters[SI_POLL] = poll;
    OSRestoreInterrupts(enabled);
    return poll;
}

// Name from the official library, identified by use; not in the PS2 symbols.
unsigned SIEnablePolling(unsigned poll) {
    int enabled;
    unsigned enable;
    if (poll == 0)
        return lbl_802A42B8.poll;
    enabled = OSDisableInterrupts();
    poll >>= 24;
    enable = poll & 0xF0;
    lbl_802A42B8.poll &= ~(enable >> 4);
    poll &= 0x03FFFFF0 | (enable >> 4);
    poll &= ~0x03FFFF00;
    lbl_802A42B8.poll |= poll;
    poll = lbl_802A42B8.poll;
    serialRegisters[SI_STATUS] = 0x80000000;
    serialRegisters[SI_POLL] = poll;
    OSRestoreInterrupts(enabled);
    return poll;
}

// Name from the official library, identified by use; not in the PS2 symbols.
unsigned SIDisablePolling(unsigned poll) {
    int enabled;
    if (poll == 0)
        return lbl_802A42B8.poll;
    enabled = OSDisableInterrupts();
    poll >>= 24;
    poll &= 0xF0;
    poll = lbl_802A42B8.poll & ~poll;
    serialRegisters[SI_POLL] = poll;
    lbl_802A42B8.poll = poll;
    OSRestoreInterrupts(enabled);
    return poll;
}

// Name from the official library, identified by use; not in the PS2 symbols.
static int SIGetResponseRaw(int channel) {
    unsigned status = SIGetStatus(channel);
    if (status & 0x20) {
        inputBuffer[channel][0] = serialRegisters[channel * 3 + 1];
        inputBuffer[channel][1] = serialRegisters[channel * 3 + 2];
        inputValid[channel] = 1;
        return 1;
    }
    return 0;
}

// Name from the official library, identified by use; not in the PS2 symbols.
int SIGetResponse(int channel, void* data) {
    int valid;
    int enabled = OSDisableInterrupts();
    SIGetResponseRaw(channel);
    valid = inputValid[channel];
    inputValid[channel] = 0;
    if (valid) {
        ((unsigned*)data)[0] = inputBuffer[channel][0];
        ((unsigned*)data)[1] = inputBuffer[channel][1];
    }
    OSRestoreInterrupts(enabled);
    return valid;
}

// Name from the official library, identified by use; not in the PS2 symbols.
static void AlarmHandler_800383E4(Alarm* alarm, Context*) {
    int channel = alarm - lbl_80303590;
    Packet* packet = &lbl_80303510[channel];
    if (packet->channel != NO_CHANNEL) {
        if (__SITransfer(packet->channel, packet->output, packet->outputBytes, packet->input, packet->inputBytes,
                        packet->callback))
            packet->channel = NO_CHANNEL;
    }
}

// Name from the official library, identified by use; not in the PS2 symbols.
int SITransfer(int channel, void* output, unsigned outputBytes, void* input, unsigned inputBytes,
                SerialCallback callback, long long delay) {
    int enabled;
    Packet* packet = &lbl_80303510[channel];
    long long now;
    long long fire;
    enabled = OSDisableInterrupts();
    if (packet->channel != NO_CHANNEL || lbl_802A42B8.channel == channel) {
        OSRestoreInterrupts(enabled);
        return 0;
    }
    now = __OSGetSystemTime();
    if (delay == 0)
        fire = now;
    else
        fire = lbl_80303650[channel] + delay;
    if (now < fire) {
        delay = fire - now;
        OSSetAlarm(&lbl_80303590[channel], delay, AlarmHandler_800383E4);
    } else if (__SITransfer(channel, output, outputBytes, input, inputBytes, callback)) {
        OSRestoreInterrupts(enabled);
        return 1;
    }
    packet->channel = channel;
    packet->output = output;
    packet->outputBytes = outputBytes;
    packet->input = input;
    packet->inputBytes = inputBytes;
    packet->callback = callback;
    packet->fire = fire;
    OSRestoreInterrupts(enabled);
    return 1;
}

static inline void callTypeCallbacks(int channel, unsigned type) {
    for (int i = 0; i < 4; i++) {
        TypeCallback callback = lbl_80303670[channel][i];
        if (callback) {
            lbl_80303670[channel][i] = 0;
            callback(channel, type);
        }
    }
}

extern unsigned lbl_803205B8;

// Name from the official library, identified by use; not in the PS2 symbols.
static void GetTypeCallback(int channel, unsigned error, Context*) {
    static unsigned fixCommand[CHANNELS];
    unsigned type;
    unsigned bit;
    int fix;
    unsigned id;
    lbl_802A42CC[channel] &= ~TYPE_BUSY;
    lbl_802A42CC[channel] |= error;
    lbl_80303630[channel] = __OSGetSystemTime();
    type = lbl_802A42CC[channel];
    bit = 0x80000000 >> channel;
    fix = lbl_803205B8 & bit;
    lbl_803205B8 &= ~bit;
    if (error & 15 || (type & 0x18000000) != 0x08000000 || !(type & 0x80000000) || type & 0x04000000) {
        OSSetWirelessID(channel, 0);
        callTypeCallbacks(channel, lbl_802A42CC[channel]);
        return;
    }
    id = OSGetWirelessID(channel) << 8;
    if (fix && id & 0x00100000) {
        fixCommand[channel] = 0x4E000000 | (id & 0x00CFFF00) | 0x00100000;
        lbl_802A42CC[channel] = TYPE_BUSY;
        SITransfer(channel, &fixCommand[channel], 3, &lbl_802A42CC[channel], 3, GetTypeCallback, 0);
        return;
    }
    if (type & 0x00100000) {
        if ((id & 0x00CFFF00) != (type & 0x00CFFF00)) {
            if (!(id & 0x00100000)) {
                id = type & 0x00CFFF00;
                id |= 0x00100000;
                OSSetWirelessID(channel, id >> 8);
            }
            fixCommand[channel] = 0x4E000000 | id;
            lbl_802A42CC[channel] = TYPE_BUSY;
            SITransfer(channel, &fixCommand[channel], 3, &lbl_802A42CC[channel], 3, GetTypeCallback, 0);
            return;
        }
    } else if (type & 0x40000000) {
        id = type & 0x00CFFF00;
        id |= 0x00100000;
        OSSetWirelessID(channel, id >> 8);
        fixCommand[channel] = 0x4E000000 | id;
        lbl_802A42CC[channel] = TYPE_BUSY;
        SITransfer(channel, &fixCommand[channel], 3, &lbl_802A42CC[channel], 3, GetTypeCallback, 0);
        return;
    } else {
        OSSetWirelessID(channel, 0);
    }
    callTypeCallbacks(channel, lbl_802A42CC[channel]);
}

// Name from the official library, identified by use; not in the PS2 symbols.
unsigned SIGetType(int channel) {
    static unsigned lbl_803205B4;
    int enabled;
    unsigned type;
    long long elapsed;
    enabled = OSDisableInterrupts();
    type = lbl_802A42CC[channel];
    elapsed = __OSGetSystemTime() - lbl_80303630[channel];
    if (lbl_802A42B8.poll & (0x80 >> channel)) {
        if (type != NO_RESPONSE) {
            lbl_80303630[channel] = __OSGetSystemTime();
            OSRestoreInterrupts(enabled);
            return type;
        }
        type = lbl_802A42CC[channel] = TYPE_BUSY;
    } else if (elapsed <= MILLISECONDS(50) && type != NO_RESPONSE) {
        OSRestoreInterrupts(enabled);
        return type;
    } else if (elapsed <= MILLISECONDS(75)) {
        lbl_802A42CC[channel] = TYPE_BUSY;
    } else {
        type = lbl_802A42CC[channel] = TYPE_BUSY;
    }
    lbl_80303630[channel] = __OSGetSystemTime();
    SITransfer(channel, &lbl_803205B4, 1, &lbl_802A42CC[channel], 3, GetTypeCallback, MICROSECONDS(65));
    OSRestoreInterrupts(enabled);
    return type;
}

unsigned lbl_803205B8;                              // wireless pads to pair again

// Name from the official library, identified by use; not in the PS2 symbols.
unsigned SIGetTypeAsync(int channel, TypeCallback callback) {
    int enabled = OSDisableInterrupts();
    unsigned type = SIGetType(channel);
    if (lbl_802A42CC[channel] & TYPE_BUSY) {
        for (int i = 0; i < 4; i++) {
            if (lbl_80303670[channel][i] == callback)
                break;
            if (lbl_80303670[channel][i] == 0) {
                lbl_80303670[channel][i] = callback;
                break;
            }
        }
    } else {
        callback(channel, type);
    }
    OSRestoreInterrupts(enabled);
    return type;
}
}

// Texts of a function that the original linker removed. Nothing reads them, and a port can drop them.
extern "C" {
char lbl_802A42DC[] = "No response";
char lbl_802A42E8[] = "N64 controller";
char lbl_802A42F8[] = "N64 microphone";
char lbl_802A4308[] = "N64 keyboard";
char lbl_802A4318[] = "N64 mouse";
char lbl_802A4324[] = "GameBoy Advance";
char lbl_802A4334[] = "Standard controller";
char lbl_802A4348[] = "Wireless receiver";
char lbl_802A435C[] = "WaveBird controller";
char lbl_802A4370[] = "Keyboard";
char lbl_802A437C[] = "Steering";
}
