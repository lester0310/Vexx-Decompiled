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

int fn_80032A14();
int fn_80032A3C(int);
InterruptHandler fn_80032A60(short interrupt, InterruptHandler handler);
unsigned fn_80032E64(unsigned mask);
long long fn_8003552C();
void fn_80030E08(Alarm* alarm, long long delay, AlarmHandler handler);
void fn_80030E70(Alarm* alarm);
unsigned fn_8003A524();
unsigned short fn_8003455C(int channel);
void fn_800345E0(int channel, unsigned short id);
void fn_80038B74(unsigned rate);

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

static void fn_800385DC(int channel, unsigned error, Context* context);
int fn_80038470(int channel, void* output, unsigned outputBytes, void* input, unsigned inputBytes,
                SerialCallback callback, long long delay);
unsigned fn_80038038(int channel);
static int fn_8003824C(int channel);
unsigned fn_80038874(int channel);
static int fn_80037E2C(int channel, void* output, unsigned outputBytes, void* input, unsigned inputBytes,
                       SerialCallback callback);

int fn_80037494() { return lbl_802A42B8.channel != NO_CHANNEL ? 1 : 0; }

int fn_800374B4(int channel) {
    return lbl_80303510[channel].channel != NO_CHANNEL || lbl_802A42B8.channel == channel;
}

static unsigned fn_800374F0() {
    unsigned status;
    unsigned i;
    unsigned length;
    unsigned* input;

    status = serialRegisters[SI_STATUS];
    serialRegisters[SI_CONTROL] = (serialRegisters[SI_CONTROL] | 0x80000000) & ~1;
    if (lbl_802A42B8.channel != NO_CHANNEL) {
        lbl_80303650[lbl_802A42B8.channel] = fn_8003552C();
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
            lbl_80303630[lbl_802A42B8.channel] = fn_8003552C();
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
        if (packet->channel != NO_CHANNEL && packet->fire <= fn_8003552C()) {
            if (fn_80037E2C(packet->channel, packet->output, packet->outputBytes, packet->input, packet->inputBytes,
                            packet->callback)) {
                fn_80030E70(&lbl_80303590[channel]);
                packet->channel = NO_CHANNEL;
            }
            break;
        }
    }
}

static void fn_800377EC(short interrupt, Context* context) {
    unsigned control = serialRegisters[SI_CONTROL];
    if ((control & 0xC0000000) == 0xC0000000) {
        int channel = lbl_802A42B8.channel;
        unsigned status = fn_800374F0();
        SerialCallback callback = lbl_802A42B8.callback;
        lbl_802A42B8.callback = 0;
        startNext(channel);
        if (callback)
            callback(channel, status, context);
        status = serialRegisters[SI_STATUS];
        status &= 0x0F000000 >> (channel * 8);
        serialRegisters[SI_STATUS] = status;
        if (lbl_802A42CC[channel] == TYPE_BUSY && !fn_800374B4(channel)) {
            static unsigned lbl_803205B0;
            fn_80038470(channel, &lbl_803205B0, 1, &lbl_802A42CC[channel], 3, fn_800385DC, MICROSECONDS(65));
        }
    }
    if ((control & 0x18000000) == 0x18000000) {
        int i;
        unsigned line = fn_8003A524() + 1;
        unsigned lines = (lbl_802A42B8.poll & 0x03FF0000) >> 16;
        for (i = 0; i < CHANNELS; i++)
            if (fn_8003824C(i))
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

static int fn_80037B30(int enable) {
    int enabled = fn_80032A14();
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
    fn_80032A3C(enabled);
    return previous;
}

int fn_80037BC8(InterruptHandler handler) {
    int i;
    int enabled = fn_80032A14();
    for (i = 0; i < 4; i++) {
        if (lbl_803036B0[i] == handler) {
            fn_80032A3C(enabled);
            return 1;
        }
    }
    for (i = 0; i < 4; i++) {
        if (lbl_803036B0[i] == 0) {
            lbl_803036B0[i] = handler;
            fn_80037B30(1);
            fn_80032A3C(enabled);
            return 1;
        }
    }
    fn_80032A3C(enabled);
    return 0;
}

int fn_80037C94(InterruptHandler handler) {
    int i;
    int enabled = fn_80032A14();
    for (i = 0; i < 4; i++) {
        if (lbl_803036B0[i] == handler) {
            lbl_803036B0[i] = 0;
            for (i = 0; i < 4; i++)
                if (lbl_803036B0[i])
                    break;
            if (i == 4)
                fn_80037B30(0);
            fn_80032A3C(enabled);
            return 1;
        }
    }
    fn_80032A3C(enabled);
    return 0;
}

void fn_80037D88() {
    lbl_80303510[0].channel = lbl_80303510[1].channel = lbl_80303510[2].channel = lbl_80303510[3].channel = NO_CHANNEL;
    lbl_802A42B8.poll = 0;
    fn_80038B74(0);
    while (serialRegisters[SI_CONTROL] & 1)
        ;
    serialRegisters[SI_CONTROL] = 0x80000000;
    fn_80032A60(20, fn_800377EC);
    fn_80032E64(0x800);
    fn_80038874(0);
    fn_80038874(1);
    fn_80038874(2);
    fn_80038874(3);
}

static int fn_80037E2C(int channel, void* output, unsigned outputBytes, void* input, unsigned inputBytes,
                       SerialCallback callback) {
    unsigned length;
    unsigned i;
    unsigned status;
    TransferControl control;
    int enabled = fn_80032A14();
    if (lbl_802A42B8.channel != NO_CHANNEL) {
        fn_80032A3C(enabled);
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
    fn_80032A3C(enabled);
    return 1;
}

unsigned fn_80038038(int channel) {
    int enabled;
    int shift;
    unsigned status;
    enabled = fn_80032A14();
    status = serialRegisters[SI_STATUS];
    shift = (3 - channel) * 8;
    status >>= shift;
    if (status & NO_RESPONSE) {
        if (!(lbl_802A42CC[channel] & TYPE_BUSY))
            lbl_802A42CC[channel] = NO_RESPONSE;
    }
    fn_80032A3C(enabled);
    return status;
}

void fn_800380B4(int channel, unsigned command) { serialRegisters[channel * 3] = command; }

void fn_800380C8() { serialRegisters[SI_STATUS] = 0x80000000; }

unsigned fn_800380D8(unsigned lines, unsigned count) {
    unsigned poll;
    int enabled;
    poll = lines << 16;
    poll |= count << 8;
    enabled = fn_80032A14();
    lbl_802A42B8.poll &= ~0x03FFFF00;
    lbl_802A42B8.poll |= poll;
    poll = lbl_802A42B8.poll;
    serialRegisters[SI_POLL] = poll;
    fn_80032A3C(enabled);
    return poll;
}

unsigned fn_80038144(unsigned poll) {
    int enabled;
    unsigned enable;
    if (poll == 0)
        return lbl_802A42B8.poll;
    enabled = fn_80032A14();
    poll >>= 24;
    enable = poll & 0xF0;
    lbl_802A42B8.poll &= ~(enable >> 4);
    poll &= 0x03FFFFF0 | (enable >> 4);
    poll &= ~0x03FFFF00;
    lbl_802A42B8.poll |= poll;
    poll = lbl_802A42B8.poll;
    serialRegisters[SI_STATUS] = 0x80000000;
    serialRegisters[SI_POLL] = poll;
    fn_80032A3C(enabled);
    return poll;
}

unsigned fn_800381E0(unsigned poll) {
    int enabled;
    if (poll == 0)
        return lbl_802A42B8.poll;
    enabled = fn_80032A14();
    poll >>= 24;
    poll &= 0xF0;
    poll = lbl_802A42B8.poll & ~poll;
    serialRegisters[SI_POLL] = poll;
    lbl_802A42B8.poll = poll;
    fn_80032A3C(enabled);
    return poll;
}

static int fn_8003824C(int channel) {
    unsigned status = fn_80038038(channel);
    if (status & 0x20) {
        inputBuffer[channel][0] = serialRegisters[channel * 3 + 1];
        inputBuffer[channel][1] = serialRegisters[channel * 3 + 2];
        inputValid[channel] = 1;
        return 1;
    }
    return 0;
}

int fn_80038320(int channel, void* data) {
    int valid;
    int enabled = fn_80032A14();
    fn_8003824C(channel);
    valid = inputValid[channel];
    inputValid[channel] = 0;
    if (valid) {
        ((unsigned*)data)[0] = inputBuffer[channel][0];
        ((unsigned*)data)[1] = inputBuffer[channel][1];
    }
    fn_80032A3C(enabled);
    return valid;
}

static void fn_800383E4(Alarm* alarm, Context*) {
    int channel = alarm - lbl_80303590;
    Packet* packet = &lbl_80303510[channel];
    if (packet->channel != NO_CHANNEL) {
        if (fn_80037E2C(packet->channel, packet->output, packet->outputBytes, packet->input, packet->inputBytes,
                        packet->callback))
            packet->channel = NO_CHANNEL;
    }
}

int fn_80038470(int channel, void* output, unsigned outputBytes, void* input, unsigned inputBytes,
                SerialCallback callback, long long delay) {
    int enabled;
    Packet* packet = &lbl_80303510[channel];
    long long now;
    long long fire;
    enabled = fn_80032A14();
    if (packet->channel != NO_CHANNEL || lbl_802A42B8.channel == channel) {
        fn_80032A3C(enabled);
        return 0;
    }
    now = fn_8003552C();
    if (delay == 0)
        fire = now;
    else
        fire = lbl_80303650[channel] + delay;
    if (now < fire) {
        delay = fire - now;
        fn_80030E08(&lbl_80303590[channel], delay, fn_800383E4);
    } else if (fn_80037E2C(channel, output, outputBytes, input, inputBytes, callback)) {
        fn_80032A3C(enabled);
        return 1;
    }
    packet->channel = channel;
    packet->output = output;
    packet->outputBytes = outputBytes;
    packet->input = input;
    packet->inputBytes = inputBytes;
    packet->callback = callback;
    packet->fire = fire;
    fn_80032A3C(enabled);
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

static void fn_800385DC(int channel, unsigned error, Context*) {
    static unsigned fixCommand[CHANNELS];
    unsigned type;
    unsigned bit;
    int fix;
    unsigned id;
    lbl_802A42CC[channel] &= ~TYPE_BUSY;
    lbl_802A42CC[channel] |= error;
    lbl_80303630[channel] = fn_8003552C();
    type = lbl_802A42CC[channel];
    bit = 0x80000000 >> channel;
    fix = lbl_803205B8 & bit;
    lbl_803205B8 &= ~bit;
    if (error & 15 || (type & 0x18000000) != 0x08000000 || !(type & 0x80000000) || type & 0x04000000) {
        fn_800345E0(channel, 0);
        callTypeCallbacks(channel, lbl_802A42CC[channel]);
        return;
    }
    id = fn_8003455C(channel) << 8;
    if (fix && id & 0x00100000) {
        fixCommand[channel] = 0x4E000000 | (id & 0x00CFFF00) | 0x00100000;
        lbl_802A42CC[channel] = TYPE_BUSY;
        fn_80038470(channel, &fixCommand[channel], 3, &lbl_802A42CC[channel], 3, fn_800385DC, 0);
        return;
    }
    if (type & 0x00100000) {
        if ((id & 0x00CFFF00) != (type & 0x00CFFF00)) {
            if (!(id & 0x00100000)) {
                id = type & 0x00CFFF00;
                id |= 0x00100000;
                fn_800345E0(channel, id >> 8);
            }
            fixCommand[channel] = 0x4E000000 | id;
            lbl_802A42CC[channel] = TYPE_BUSY;
            fn_80038470(channel, &fixCommand[channel], 3, &lbl_802A42CC[channel], 3, fn_800385DC, 0);
            return;
        }
    } else if (type & 0x40000000) {
        id = type & 0x00CFFF00;
        id |= 0x00100000;
        fn_800345E0(channel, id >> 8);
        fixCommand[channel] = 0x4E000000 | id;
        lbl_802A42CC[channel] = TYPE_BUSY;
        fn_80038470(channel, &fixCommand[channel], 3, &lbl_802A42CC[channel], 3, fn_800385DC, 0);
        return;
    } else {
        fn_800345E0(channel, 0);
    }
    callTypeCallbacks(channel, lbl_802A42CC[channel]);
}

unsigned fn_80038874(int channel) {
    static unsigned lbl_803205B4;
    int enabled;
    unsigned type;
    long long elapsed;
    enabled = fn_80032A14();
    type = lbl_802A42CC[channel];
    elapsed = fn_8003552C() - lbl_80303630[channel];
    if (lbl_802A42B8.poll & (0x80 >> channel)) {
        if (type != NO_RESPONSE) {
            lbl_80303630[channel] = fn_8003552C();
            fn_80032A3C(enabled);
            return type;
        }
        type = lbl_802A42CC[channel] = TYPE_BUSY;
    } else if (elapsed <= MILLISECONDS(50) && type != NO_RESPONSE) {
        fn_80032A3C(enabled);
        return type;
    } else if (elapsed <= MILLISECONDS(75)) {
        lbl_802A42CC[channel] = TYPE_BUSY;
    } else {
        type = lbl_802A42CC[channel] = TYPE_BUSY;
    }
    lbl_80303630[channel] = fn_8003552C();
    fn_80038470(channel, &lbl_803205B4, 1, &lbl_802A42CC[channel], 3, fn_800385DC, MICROSECONDS(65));
    fn_80032A3C(enabled);
    return type;
}

unsigned lbl_803205B8;                              // wireless pads to pair again

unsigned fn_80038A38(int channel, TypeCallback callback) {
    int enabled = fn_80032A14();
    unsigned type = fn_80038874(channel);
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
    fn_80032A3C(enabled);
    return type;
}
}
