// Vexx (GJXP51) - Dolphin SDK: debug serial port
// Range: 0x80026E1C - 0x8002708C
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.

#include "game/platform_gx_types.hpp"

extern "C" {
typedef void (*ExiCallback)(s32 channel, Context* context);
int EXIImm(s32 channel, void* buffer, s32 length, u32 type, ExiCallback callback);
int EXISync(s32 channel);
int EXISelect(s32 channel, u32 device, u32 frequency);
int EXIDeselect(s32 channel);
int EXILock(s32 channel, u32 device, ExiCallback unlocked);
int EXIUnlock(s32 channel);

s32 Chan;                // channel
u32 Dev;                // device
u32 Enabled;                // ENABLED after a good setup
u32 BarnacleEnabled;                // ENABLED when another output is in use
#define ENABLED 0xA5FF005A

// 0x80026E1C
// Name from the official library, identified by use; not in the PS2 symbols.
int InitializeUART() {
    if (BarnacleEnabled == ENABLED)
        return 0;
    if ((OSGetConsoleType() & 0x10000000) == 0) {
        Enabled = 0;
        return 2;
    }
    Chan = 0;
    Dev = 1;
    Enabled = ENABLED;
    return 0;
}

static inline int freeSpace() {
    u32 word;
    if (!EXISelect(Chan, Dev, 3))
        return -1;
    word = 0x20010000;
    EXIImm(Chan, &word, 4, 1, 0);
    EXISync(Chan);
    EXIImm(Chan, &word, 1, 0, 0);
    EXISync(Chan);
    EXIDeselect(Chan);
    return 16 - (int)(word >> 24);
}

// 0x80026E8C
// Name from the official library, identified by use; not in the PS2 symbols.
int WriteUARTN(char* text, u32 length) {
    u32 command;
    int room;
    s32 size;
    char* scan;
    int error;
    if (Enabled != ENABLED)
        return 2;
    if (!EXILock(Chan, Dev, 0))
        return 0;
    for (scan = text; (u32)(scan - text) < length; scan++) {
        if (*scan == '\n')
            *scan = '\r';
    }
    error = 0;
    command = 0xA0010000;
    while (length != 0) {
        room = freeSpace();
        if (room < 0) {
            error = 3;
            break;
        }
        if (room < 12 && (u32)room < length)
            continue;
        if (!EXISelect(Chan, Dev, 3)) {
            error = 3;
            break;
        }
        EXIImm(Chan, &command, 4, 1, 0);
        EXISync(Chan);
        while (room != 0 && length != 0) {
            if (room < 4 && (u32)room < length)
                break;
            size = (length < 4) ? (s32)length : 4;
            EXIImm(Chan, text, size, 1, 0);
            text += size;
            length -= size;
            room -= size;
            EXISync(Chan);
        }
        EXIDeselect(Chan);
    }
    EXIUnlock(Chan);
    return error;
}
}
