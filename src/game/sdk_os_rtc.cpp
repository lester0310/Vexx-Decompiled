// Vexx (GJXP51) - Dolphin OS settings memory (SRAM)
// Range: 0x80033D08 - 0x8003468C
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.

struct Context;
typedef void (*TransferCallback)(int channel, Context* context);

enum { SRAM_SIZE = 64, EXTENDED_OFFSET = 20 };

// The first 20 bytes of the settings memory.
struct Settings {
    unsigned short checkSum;            // 0
    unsigned short checkSumInverse;     // 2
    unsigned unknown4[2];
    unsigned counterBias;               // 12
    signed char displayOffset;          // 16
    unsigned char bootMode;             // 17
    unsigned char language;             // 18
    unsigned char flags;                // 19
};
// The rest of it.
struct ExtendedSettings {
    unsigned char flashId[2][12];       // 0
    unsigned keyboard;                  // 24
    unsigned short wirelessPad[4];      // 28
    unsigned char unknown36[8];
};

struct SettingsControl {
    unsigned char data[SRAM_SIZE];      // 0
    unsigned offset;                    // 64: first byte not written back
    int interrupts;                     // 68
    int locked;                         // 72
    int synced;                         // 76
    void (*callback)();                 // 80
};

extern "C" {
int fn_80032A14();
int fn_80032A3C(int);
void fn_800317E4(void*, unsigned);
int fn_80026890(int channel, unsigned device, TransferCallback unlocked);
int fn_80026984(int channel);
int fn_80026198(int channel, unsigned device, unsigned frequency);
int fn_800262C4(int channel);
int fn_80025644(int channel, void* data, int length, unsigned type, TransferCallback done);
int fn_80025940(int channel, void* data, int length, unsigned type, TransferCallback done);
int fn_800258A0(int channel, void* data, int length, unsigned type);
int fn_80025A2C(int channel);

SettingsControl lbl_80302A60;

static int fn_80033D68(void* data, unsigned offset, unsigned length);

static void fn_80033D08(int, Context*) {
    lbl_80302A60.synced =
        fn_80033D68(lbl_80302A60.data + lbl_80302A60.offset, lbl_80302A60.offset, SRAM_SIZE - lbl_80302A60.offset);
    if (lbl_80302A60.synced)
        lbl_80302A60.offset = SRAM_SIZE;
}

inline int readSettings(void* data) {
    int failed;
    unsigned command;
    fn_800317E4(data, SRAM_SIZE);
    if (!fn_80026890(0, 1, 0))
        return 0;
    if (!fn_80026198(0, 1, 3)) {
        fn_80026984(0);
        return 0;
    }
    command = 0x20000100;
    failed = 0;
    failed |= !fn_80025644(0, &command, 4, 1, 0);
    failed |= !fn_80025A2C(0);
    failed |= !fn_80025940(0, data, SRAM_SIZE, 0, 0);
    failed |= !fn_80025A2C(0);
    failed |= !fn_800262C4(0);
    fn_80026984(0);
    return !failed;
}

static int fn_80033D68(void* data, unsigned offset, unsigned length) {
    int failed;
    unsigned command;
    if (!fn_80026890(0, 1, fn_80033D08))
        return 0;
    if (!fn_80026198(0, 1, 3)) {
        fn_80026984(0);
        return 0;
    }
    offset <<= 6;
    command = 0xA0000000 | (offset + 0x100);
    failed = 0;
    failed |= !fn_80025644(0, &command, 4, 1, 0);
    failed |= !fn_80025A2C(0);
    failed |= !fn_800258A0(0, data, length, 1);
    failed |= !fn_800262C4(0);
    fn_80026984(0);
    return !failed;
}

void fn_80033E80() {
    lbl_80302A60.locked = lbl_80302A60.interrupts = 0;
    lbl_80302A60.synced = readSettings(lbl_80302A60.data);
    lbl_80302A60.offset = SRAM_SIZE;
}

static inline void* lockSettings(unsigned offset) {
    int enabled = fn_80032A14();
    if (lbl_80302A60.locked) {
        fn_80032A3C(enabled);
        return 0;
    }
    lbl_80302A60.interrupts = enabled;
    lbl_80302A60.locked = 1;
    return lbl_80302A60.data + offset;
}

Settings* fn_80033FB4() { return (Settings*)lockSettings(0); }

ExtendedSettings* fn_80034010() { return (ExtendedSettings*)lockSettings(EXTENDED_OFFSET); }

static int fn_8003406C(int commit, unsigned offset) {
    unsigned short* word;
    if (commit) {
        if (offset == 0) {
            Settings* settings = (Settings*)lbl_80302A60.data;
            if ((settings->flags & 3) > 2u)
                settings->flags &= ~3;
            settings->checkSum = settings->checkSumInverse = 0;
            for (word = (unsigned short*)&settings->counterBias; word < (unsigned short*)(lbl_80302A60.data + EXTENDED_OFFSET); word++) {
                settings->checkSum += *word;
                settings->checkSumInverse += ~*word;
            }
        }
        if (offset < lbl_80302A60.offset)
            lbl_80302A60.offset = offset;
        lbl_80302A60.synced =
            fn_80033D68(lbl_80302A60.data + lbl_80302A60.offset, lbl_80302A60.offset, SRAM_SIZE - lbl_80302A60.offset);
        if (lbl_80302A60.synced)
            lbl_80302A60.offset = SRAM_SIZE;
    }
    lbl_80302A60.locked = 0;
    fn_80032A3C(lbl_80302A60.interrupts);
    return lbl_80302A60.synced;
}

int fn_80034374(int commit) { return fn_8003406C(commit, 0); }

int fn_80034398(int commit) { return fn_8003406C(commit, EXTENDED_OFFSET); }

int fn_800343BC() { return lbl_80302A60.synced; }

unsigned fn_800343CC() {
    Settings* settings = fn_80033FB4();
    unsigned stereo = settings->flags & 4 ? 1 : 0;
    fn_8003406C(0, 0);
    return stereo;
}

void fn_8003444C(unsigned mode) {
    int bits = mode << 2;
    unsigned stereo = bits & 4;
    Settings* settings = fn_80033FB4();
    if (stereo == (settings->flags & 4)) {
        fn_80034374(0);
        return;
    }
    settings->flags &= ~4;
    settings->flags |= stereo;
    fn_80034374(1);
}

unsigned char fn_800344F0() {
    Settings* settings = fn_80033FB4();
    unsigned char language = settings->language;
    fn_8003406C(0, 0);
    return language;
}

unsigned short fn_8003455C(int channel) {
    ExtendedSettings* settings = fn_80034010();
    unsigned short id = settings->wirelessPad[channel];
    fn_8003406C(0, EXTENDED_OFFSET);
    return id;
}

void fn_800345E0(int channel, unsigned short id) {
    ExtendedSettings* settings = fn_80034010();
    if (settings->wirelessPad[channel] != id) {
        settings->wirelessPad[channel] = id;
        fn_8003406C(1, EXTENDED_OFFSET);
        return;
    }
    fn_8003406C(0, EXTENDED_OFFSET);
}
}
