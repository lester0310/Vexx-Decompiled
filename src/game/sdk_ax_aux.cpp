// Vexx (GJXP51) - Dolphin SDK: audio mixer auxiliary buses
// Range: 0x80017A5C - 0x80017EF0
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.

#include "game/platform_ax_types.hpp"

extern "C" {
// Three frames of left, right and surround samples for each auxiliary bus
static s32 samplesA[3][3][FRAME_SAMPLES] __attribute__((aligned(32)));
static s32 samplesB[3][3][FRAME_SAMPLES] __attribute__((aligned(32)));
static AuxiliaryCallback callbackA;
static AuxiliaryCallback callbackB;
static void* contextA;
static void* contextB;
static s32* writeA;
static s32* readA;
static s32* writeB;
static s32* readB;
static u32 writeFrame;
static u32 readFrame;
static u32 surroundWriteFrame;
static u32 surroundReadFrame;
static u32 userFrame;

// 0x80017A5C
// Name from the official library, identified by use; not in the PS2 symbols.
void __AXAuxInit() {
    u32 i;
    s32* a;
    s32* b;
    callbackA = 0;
    callbackB = 0;
    contextA = 0;
    contextB = 0;
    writeFrame = 0;
    readFrame = 1;
    surroundWriteFrame = 0;
    surroundReadFrame = 1;
    userFrame = 2;
    a = samplesA[0][0];
    b = samplesB[0][0];
    for (i = 0; i < 3 * FRAME_SAMPLES; i++) {
        *a++ = 0;
        *b++ = 0;
    }
}

// 0x80017B40
// Name from the official library, identified by use; not in the PS2 symbols.
void __AXAuxQuit() {
    callbackA = 0;
    callbackB = 0;
}

// 0x80017B50
// Name from the official library, identified by use; not in the PS2 symbols.
void __AXGetAuxAInput(u32* address) {
    if (callbackA)
        *address = (u32)samplesA[writeFrame][0];
    else
        *address = 0;
}

// 0x80017B84
// Name from the official library, identified by use; not in the PS2 symbols.
void __AXGetAuxAInputDpl2(u32* address) { *address = (u32)samplesB[writeFrame][2]; }

// 0x80017BA4
// Name from the official library, identified by use; not in the PS2 symbols.
void __AXGetAuxAOutput(u32* address) { *address = (u32)samplesA[readFrame][0]; }

// 0x80017BC0
// Name from the official library, identified by use; not in the PS2 symbols.
void __AXGetAuxAOutputDpl2R(u32* address) { *address = (u32)samplesA[readFrame][1]; }

// 0x80017BE0
// Name from the official library, identified by use; not in the PS2 symbols.
void __AXGetAuxAOutputDpl2Ls(u32* address) { *address = (u32)samplesA[readFrame][2]; }

// 0x80017C00
// Name from the official library, identified by use; not in the PS2 symbols.
void __AXGetAuxAOutputDpl2Rs(u32* address) { *address = (u32)samplesB[readFrame][2]; }

// 0x80017C20
// Name from the official library, identified by use; not in the PS2 symbols.
void __AXGetAuxBInput(u32* address) {
    if (callbackB)
        *address = (u32)samplesB[writeFrame][0];
    else
        *address = 0;
}

// 0x80017C54
// Name from the official library, identified by use; not in the PS2 symbols.
void __AXGetAuxBOutput(u32* address) { *address = (u32)samplesB[readFrame][0]; }

// 0x80017C70
// Name from the official library, identified by use; not in the PS2 symbols.
void __AXGetAuxBForDPL2(u32* address) { *address = (u32)samplesB[surroundWriteFrame][0]; }

// 0x80017C8C
// Name from the official library, identified by use; not in the PS2 symbols.
void __AXGetAuxBOutputDPL2(u32* address) { *address = (u32)samplesB[surroundReadFrame][0]; }

// 0x80017CA8: let the user process a frame of each bus
// Name from the official library, identified by use; not in the PS2 symbols.
void __AXProcessAux() {
    writeA = samplesA[writeFrame][0];
    readA = samplesA[readFrame][0];
    writeB = samplesB[writeFrame][0];
    readB = samplesB[readFrame][0];
    if (callbackA) {
        if (lbl_803202E8 == 2) {
            s32* channels[4];
            channels[0] = samplesA[userFrame][0];
            channels[1] = samplesA[userFrame][1];
            channels[2] = samplesA[userFrame][2];
            channels[3] = samplesB[userFrame][2];
            DCInvalidateRange(channels[0], sizeof(samplesA[0]));
            DCInvalidateRange(channels[3], sizeof(samplesA[0][0]));
            callbackA(channels, contextA);
            DCFlushRangeNoSync(channels[0], sizeof(samplesA[0]));
            DCFlushRangeNoSync(channels[3], sizeof(samplesA[0][0]));
        } else {
            s32* channels[3];
            channels[0] = samplesA[userFrame][0];
            channels[1] = samplesA[userFrame][1];
            channels[2] = samplesA[userFrame][2];
            DCInvalidateRange(channels[0], sizeof(samplesA[0]));
            callbackA(channels, contextA);
            DCFlushRangeNoSync(channels[0], sizeof(samplesA[0]));
        }
    }
    if (callbackB && lbl_803202E8 != 2) {
        s32* channels[3];
        channels[0] = samplesB[userFrame][0];
        channels[1] = samplesB[userFrame][1];
        channels[2] = samplesB[userFrame][2];
        DCInvalidateRange(channels[0], sizeof(samplesB[0]));
        callbackB(channels, contextB);
        DCFlushRangeNoSync(channels[0], sizeof(samplesB[0]));
    }
    writeFrame++;
    writeFrame %= 3;
    readFrame++;
    readFrame %= 3;
    surroundWriteFrame++;
    surroundWriteFrame %= 2;
    surroundReadFrame++;
    surroundReadFrame %= 2;
    userFrame++;
    userFrame %= 3;
}

// 0x80017EE4
// Name from the official library, identified by use; not in the PS2 symbols.
void AXRegisterAuxACallback(AuxiliaryCallback callback, void* context) {
    callbackA = callback;
    contextA = context;
}
}
