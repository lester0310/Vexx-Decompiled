// Vexx (GJXP51) - Dolphin SDK: audio mixer channel fades
// Range: 0x80018CE0 - 0x800191A8
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.

#include "game/platform_ax_types.hpp"

extern "C" {
// What stopped voices leave in a channel, faded out over the next frame
struct Fade {
    u16 valueHigh, valueLow;
    s16 step;
};
static Fade studio[9] __attribute__((aligned(32)));
static s32 leftResidue;
static s32 rightResidue;
static s32 surroundResidue;
static s32 leftResidueA;
static s32 rightResidueA;
static s32 surroundResidueA;
static s32 leftResidueB;
static s32 rightResidueB;
static s32 surroundResidueB;

// 0x80018CE0
// Name from the official library, identified by use; not in the PS2 symbols.
u32 __AXGetStudio() { return (u32)studio; }

#define FADE(channel, residue)                    \
    if ((step = residue / FRAME_SAMPLES) != 0) {                                   \
        if (step > 20)                            \
            step = 20;                            \
        if (step < -20)                           \
            step = -20;                           \
        *(s32*)&studio[channel].valueHigh = residue; \
        residue -= step * FRAME_SAMPLES;          \
        studio[channel].step = (s16)-step;        \
    } else {                                      \
        residue = 0;                              \
        *(s32*)&studio[channel].valueHigh = 0;    \
        studio[channel].step = 0;                 \
    }

// 0x80018CEC
// Name from the official library, identified by use; not in the PS2 symbols.
void __AXPrintStudio() {
    s32 step;
    FADE(0, leftResidue)
    FADE(1, rightResidue)
    FADE(2, surroundResidue)
    FADE(3, leftResidueA)
    FADE(4, rightResidueA)
    FADE(5, surroundResidueA)
    FADE(6, leftResidueB)
    FADE(7, rightResidueB)
    FADE(8, surroundResidueB)
    DCFlushRange(studio, sizeof(studio));
}

// 0x800190E4
// Name from the official library, identified by use; not in the PS2 symbols.
void __AXSPBInit() {
    leftResidue = rightResidue = surroundResidue = leftResidueA = rightResidueA = surroundResidueA = leftResidueB = rightResidueB = surroundResidueB = 0;
}

// 0x80019110
// Name from the official library, identified by use; not in the PS2 symbols.
void __AXSPBQuit() {}

// 0x80019114: a voice stops, so its last samples have to fade out
// Name from the official library, identified by use; not in the PS2 symbols.
void __AXDepopVoice(VoiceBlock* block) {
    leftResidue += (s16)block->residue[0];
    leftResidueA += (s16)block->residue[1];
    leftResidueB += (s16)block->residue[2];
    rightResidue += (s16)block->residue[3];
    rightResidueA += (s16)block->residue[4];
    rightResidueB += (s16)block->residue[5];
    surroundResidue += (s16)block->residue[6];
    surroundResidueA += (s16)block->residue[7];
    surroundResidueB += (s16)block->residue[8];
}
}
