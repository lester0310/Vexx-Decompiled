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
int OSDisableInterrupts();
int OSRestoreInterrupts(int);
void DCInvalidateRange(void*, unsigned);
int EXILock(int channel, unsigned device, TransferCallback unlocked);
int EXIUnlock(int channel);
int EXISelect(int channel, unsigned device, unsigned frequency);
int EXIDeselect(int channel);
int EXIImm(int channel, void* data, int length, unsigned type, TransferCallback done);
int EXIDma(int channel, void* data, int length, unsigned type, TransferCallback done);
int EXIImmEx(int channel, void* data, int length, unsigned type);
int EXISync(int channel);

SettingsControl Scb;

static int WriteSram(void* data, unsigned offset, unsigned length);

// Name from the official library, identified by use; not in the PS2 symbols.
static void WriteSramCallback(int, Context*) {
    Scb.synced =
        WriteSram(Scb.data + Scb.offset, Scb.offset, SRAM_SIZE - Scb.offset);
    if (Scb.synced)
        Scb.offset = SRAM_SIZE;
}

inline int readSettings(void* data) {
    int failed;
    unsigned command;
    DCInvalidateRange(data, SRAM_SIZE);
    if (!EXILock(0, 1, 0))
        return 0;
    if (!EXISelect(0, 1, 3)) {
        EXIUnlock(0);
        return 0;
    }
    command = 0x20000100;
    failed = 0;
    failed |= !EXIImm(0, &command, 4, 1, 0);
    failed |= !EXISync(0);
    failed |= !EXIDma(0, data, SRAM_SIZE, 0, 0);
    failed |= !EXISync(0);
    failed |= !EXIDeselect(0);
    EXIUnlock(0);
    return !failed;
}

// Name from the official library, identified by use; not in the PS2 symbols.
static int WriteSram(void* data, unsigned offset, unsigned length) {
    int failed;
    unsigned command;
    if (!EXILock(0, 1, WriteSramCallback))
        return 0;
    if (!EXISelect(0, 1, 3)) {
        EXIUnlock(0);
        return 0;
    }
    offset <<= 6;
    command = 0xA0000000 | (offset + 0x100);
    failed = 0;
    failed |= !EXIImm(0, &command, 4, 1, 0);
    failed |= !EXISync(0);
    failed |= !EXIImmEx(0, data, length, 1);
    failed |= !EXIDeselect(0);
    EXIUnlock(0);
    return !failed;
}

// Name from the official library, identified by use; not in the PS2 symbols.
void __OSInitSram() {
    Scb.locked = Scb.interrupts = 0;
    Scb.synced = readSettings(Scb.data);
    Scb.offset = SRAM_SIZE;
}

static inline void* lockSettings(unsigned offset) {
    int enabled = OSDisableInterrupts();
    if (Scb.locked) {
        OSRestoreInterrupts(enabled);
        return 0;
    }
    Scb.interrupts = enabled;
    Scb.locked = 1;
    return Scb.data + offset;
}

// Name from the official library, identified by use; not in the PS2 symbols.
Settings* __OSLockSram() { return (Settings*)lockSettings(0); }

// Name from the official library, identified by use; not in the PS2 symbols.
ExtendedSettings* __OSLockSramEx() { return (ExtendedSettings*)lockSettings(EXTENDED_OFFSET); }

// Name from the official library, identified by use; not in the PS2 symbols.
static int UnlockSram(int commit, unsigned offset) {
    unsigned short* word;
    if (commit) {
        if (offset == 0) {
            Settings* settings = (Settings*)Scb.data;
            if ((settings->flags & 3) > 2u)
                settings->flags &= ~3;
            settings->checkSum = settings->checkSumInverse = 0;
            for (word = (unsigned short*)&settings->counterBias; word < (unsigned short*)(Scb.data + EXTENDED_OFFSET); word++) {
                settings->checkSum += *word;
                settings->checkSumInverse += ~*word;
            }
        }
        if (offset < Scb.offset)
            Scb.offset = offset;
        Scb.synced =
            WriteSram(Scb.data + Scb.offset, Scb.offset, SRAM_SIZE - Scb.offset);
        if (Scb.synced)
            Scb.offset = SRAM_SIZE;
    }
    Scb.locked = 0;
    OSRestoreInterrupts(Scb.interrupts);
    return Scb.synced;
}

// Name from the official library, identified by use; not in the PS2 symbols.
int __OSUnlockSram(int commit) { return UnlockSram(commit, 0); }

// Name from the official library, identified by use; not in the PS2 symbols.
int __OSUnlockSramEx(int commit) { return UnlockSram(commit, EXTENDED_OFFSET); }

// Name from the official library, identified by use; not in the PS2 symbols.
int __OSSyncSram() { return Scb.synced; }

// Name from the official library, identified by use; not in the PS2 symbols.
unsigned OSGetSoundMode() {
    Settings* settings = __OSLockSram();
    unsigned stereo = settings->flags & 4 ? 1 : 0;
    UnlockSram(0, 0);
    return stereo;
}

// Name from the official library, identified by use; not in the PS2 symbols.
void OSSetSoundMode(unsigned mode) {
    int bits = mode << 2;
    unsigned stereo = bits & 4;
    Settings* settings = __OSLockSram();
    if (stereo == (settings->flags & 4)) {
        __OSUnlockSram(0);
        return;
    }
    settings->flags &= ~4;
    settings->flags |= stereo;
    __OSUnlockSram(1);
}

// Name from the official library, identified by use; not in the PS2 symbols.
unsigned char OSGetLanguage() {
    Settings* settings = __OSLockSram();
    unsigned char language = settings->language;
    UnlockSram(0, 0);
    return language;
}

// Name from the official library, identified by use; not in the PS2 symbols.
unsigned short OSGetWirelessID(int channel) {
    ExtendedSettings* settings = __OSLockSramEx();
    unsigned short id = settings->wirelessPad[channel];
    UnlockSram(0, EXTENDED_OFFSET);
    return id;
}

// Name from the official library, identified by use; not in the PS2 symbols.
void OSSetWirelessID(int channel, unsigned short id) {
    ExtendedSettings* settings = __OSLockSramEx();
    if (settings->wirelessPad[channel] != id) {
        settings->wirelessPad[channel] = id;
        UnlockSram(1, EXTENDED_OFFSET);
        return;
    }
    UnlockSram(0, EXTENDED_OFFSET);
}
}
