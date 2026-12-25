// Vexx (GJXP51) - Dolphin SDK: audio interface (AI)
// Range: 0x8014E46C - 0x8014ED48
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.

#include "game/platform_dolphin_sdk_types.hpp"

typedef void (*AudioCallback)();
typedef void (*StreamCallback)(u32 samples);

extern "C" {
extern StreamCallback lbl_80320620;     // called when the stream reaches the trigger
extern AudioCallback lbl_80320624;      // called when the audio DMA ends
extern u8* lbl_80320628;                // stack of the DMA callback
extern u8* lbl_8032062C;                // stack pointer saved during the callback
extern int lbl_80320630;                // initialized
extern s64 lbl_80320638;                // length of a 32 kHz sample
extern s64 lbl_80320640;                // length of a 48 kHz sample
extern s64 lbl_80320648;                // shortest wait
extern s64 lbl_80320650;                // longest wait
extern s64 lbl_80320658;                // tolerance
extern u32 busClock : 0x800000F8;

void fn_8014E584(u32 state);
u32 fn_8014E65C();
void fn_8014E66C(u32 rate);
u32 fn_8014E74C();
void fn_8014E760(u32 rate);
u32 fn_8014E834();
void fn_8014E844(u8 volume);
u8 fn_8014E860();
void fn_8014E870(u8 volume);
u8 fn_8014E88C();
void fn_8014EA00(s16 interrupt, Context* context);
void fn_8014EA7C(s16 interrupt, Context* context);
void fn_8014EB0C(void (*callback)());
void fn_8014EB64();

#define NANOSECONDS_TO_TICKS(nanoseconds) ((nanoseconds) * (busClock / 4 / 125000) / 8000)

static inline u32 ReadPlayState() { return audioInterface[0] & 1; }

static inline void WriteLeftVolume(u8 volume) {
    audioInterface[1] = (audioInterface[1] & ~0xFF) | (volume & 0xFF);
}
static inline void WriteRightVolume(u8 volume) {
    audioInterface[1] = (audioInterface[1] & ~0xFF00) | ((volume & 0xFF) << 8);
}

// 0x8014E46C: set the DMA callback
AudioCallback fn_8014E46C(AudioCallback callback) {
    AudioCallback previous = lbl_80320624;
    int enabled = OSDisableInterrupts();
    lbl_80320624 = callback;
    OSRestoreInterrupts(enabled);
    return previous;
}

// 0x8014E4B0: set the DMA buffer
void fn_8014E4B0(u32 address, u32 length) {
    int enabled = OSDisableInterrupts();
    dspInterface[24] = (dspInterface[24] & ~0x3FF) | (address >> 16);
    dspInterface[25] = (dspInterface[25] & ~0xFFE0) | (address & 0xFFFF);
    dspInterface[27] = (dspInterface[27] & ~0x7FFF) | (u16)(length >> 5);
    OSRestoreInterrupts(enabled);
}

// 0x8014E538: start the DMA
void fn_8014E538() { dspInterface[27] |= 0x8000; }

// 0x8014E550: stop the DMA
void fn_8014E550() { dspInterface[27] &= ~0x8000; }

// 0x8014E568: address of the DMA buffer
u32 fn_8014E568() { return ((dspInterface[24] & 0x3FF) << 16) | (dspInterface[25] & 0xFFE0); }

// 0x8014E584: start or stop the disc stream
void fn_8014E584(u32 state) {
    if (state == fn_8014E65C())
        return;
    if (fn_8014E834() == 0 && state == 1) {
        int enabled;
        u8 right = fn_8014E88C();
        u8 left = fn_8014E860();
        fn_8014E870(0);
        fn_8014E844(0);
        enabled = OSDisableInterrupts();
        fn_8014EB64();
        audioInterface[0] = (audioInterface[0] & ~0x20) | 0x20;
        audioInterface[0] = (audioInterface[0] & ~1) | 1;
        OSRestoreInterrupts(enabled);
        fn_8014E844(right);
        fn_8014E870(left);
    } else {
        audioInterface[0] = (audioInterface[0] & ~1) | state;
    }
}

// 0x8014E65C
u32 fn_8014E65C() { return audioInterface[0] & 1; }

// 0x8014E66C: set the sample rate of the DSP
void fn_8014E66C(u32 rate) {
    if (rate == fn_8014E74C())
        return;
    audioInterface[0] &= ~0x40;
    if (rate == 0) {
        u32 state;
        u8 left = fn_8014E860();
        u8 right = fn_8014E88C();
        u32 streamRate;
        state = audioInterface[0] & 1;
        streamRate = fn_8014E834();
        fn_8014E844(0);
        fn_8014E870(0);
        int enabled = OSDisableInterrupts();
        fn_8014EB64();
        audioInterface[0] = (audioInterface[0] & ~0x20) | 0x20;
        audioInterface[0] = (audioInterface[0] & ~2) | (streamRate << 1);
        audioInterface[0] = (audioInterface[0] & ~1) | state;
        audioInterface[0] |= 0x40;
        OSRestoreInterrupts(enabled);
        fn_8014E844(left);
        fn_8014E870(right);
    }
}

// 0x8014E74C: sample rate of the DSP
u32 fn_8014E74C() { return ((audioInterface[0] >> 6) & 1) ^ 1; }

// 0x8014E760: set the sample rate of the stream
void fn_8014E760(u32 rate) {
    if (rate == fn_8014E834())
        return;
    int enabled;
    u32 state = ReadPlayState();
    u8 left = fn_8014E860();
    u8 right = fn_8014E88C();
    fn_8014E870(0);
    fn_8014E844(0);
    u32 dspRate = audioInterface[0] & 0x40;
    audioInterface[0] &= ~0x40;
    enabled = OSDisableInterrupts();
    fn_8014EB64();
    audioInterface[0] |= dspRate;
    audioInterface[0] = (audioInterface[0] & ~0x20) | 0x20;
    audioInterface[0] = (audioInterface[0] & ~2) | (rate << 1);
    OSRestoreInterrupts(enabled);
    fn_8014E584(state);
    fn_8014E844(left);
    fn_8014E870(right);
}

// 0x8014E834: sample rate of the stream
u32 fn_8014E834() { return (audioInterface[0] >> 1) & 1; }

// 0x8014E844: left volume
void fn_8014E844(u8 volume) { audioInterface[1] = (audioInterface[1] & ~0xFF) | (volume & 0xFF); }
u8 fn_8014E860() { return audioInterface[1]; }

// 0x8014E870: right volume
void fn_8014E870(u8 volume) { audioInterface[1] = (audioInterface[1] & ~0xFF00) | ((volume & 0xFF) << 8); }
u8 fn_8014E88C() { return audioInterface[1] >> 8; }

// 0x8014E89C: start the audio interface
void fn_8014E89C(u8* stack) {
    if (lbl_80320630 == 1)
        return;
    lbl_80320638 = NANOSECONDS_TO_TICKS(31524);
    lbl_80320640 = NANOSECONDS_TO_TICKS(42024);
    lbl_80320648 = NANOSECONDS_TO_TICKS(42000);
    lbl_80320650 = NANOSECONDS_TO_TICKS(63000);
    lbl_80320658 = NANOSECONDS_TO_TICKS(3000);
    WriteRightVolume(0);
    WriteLeftVolume(0);
    audioInterface[0] = (audioInterface[0] & ~0x20) | 0x20;
    audioInterface[3] = 0;
    fn_8014E760(1);
    fn_8014E66C(0);
    lbl_80320620 = 0;
    lbl_80320624 = 0;
    lbl_80320628 = stack;
    __OSSetInterruptHandler(5, fn_8014EA7C);
    __OSUnmaskInterrupts(0x04000000);
    __OSSetInterruptHandler(8, fn_8014EA00);
    __OSUnmaskInterrupts(0x00800000);
    lbl_80320630 = 1;
}

// 0x8014EA00: the stream reached the trigger
void fn_8014EA00(s16, Context* context) {
    Context exceptionContext;
    audioInterface[0] |= 8;
    OSClearContext(&exceptionContext);
    OSSetCurrentContext(&exceptionContext);
    if (lbl_80320620)
        lbl_80320620(audioInterface[2]);
    OSClearContext(&exceptionContext);
    OSSetCurrentContext(context);
}

// 0x8014EA7C: the audio DMA ended
void fn_8014EA7C(s16, Context* context) {
    Context exceptionContext;
    u16 control = dspInterface[5];
    dspInterface[5] = (control & ~0xA0) | 8;
    OSClearContext(&exceptionContext);
    OSSetCurrentContext(&exceptionContext);
    if (lbl_80320624) {
        if (lbl_80320628)
            fn_8014EB0C(lbl_80320624);
        else
            lbl_80320624();
    }
    OSClearContext(&exceptionContext);
    OSSetCurrentContext(context);
}

// 0x8014EB0C: run a callback on its own stack
// ASM EXCEPTION (docs/asm-exceptions.md): it moves the stack pointer to the callback stack.
asm void fn_8014EB0C(void (*)()) {
    nofralloc
    mflr r0
    stw r0, 0x4(r1)
    stwu r1, -0x18(r1)
    stw r31, 0x14(r1)
    mr r31, r3
    lis r5, lbl_8032062C@ha
    addi r5, r5, lbl_8032062C@l
    stw r1, 0x0(r5)
    lis r5, lbl_80320628@ha
    addi r5, r5, lbl_80320628@l
    lwz r1, 0x0(r5)
    subi r1, r1, 0x8
    mtlr r31
    blrl
    lis r5, lbl_8032062C@ha
    addi r5, r5, lbl_8032062C@l
    lwz r1, 0x0(r5)
    lwz r0, 0x1c(r1)
    lwz r31, 0x14(r1)
    addi r1, r1, 0x18
    mtlr r0
    blr
}

static inline u32 ReadSampleCount() {
    u32 samples = audioInterface[2];
    return samples;
}

// 0x8014EB64: wait until the sample rate converter is in step
void fn_8014EB64() {
    s64 rise32 = 0;
    s64 rise48 = 0;
    s64 difference = 0;
    u32 done = 0;
    s64 wait = 0;
    u32 samples = 0;
    while (!done) {
        audioInterface[0] = (audioInterface[0] & ~0x20) | 0x20;
        audioInterface[0] &= ~2;
        audioInterface[0] = (audioInterface[0] & ~1) | 1;
        samples = ReadSampleCount();
        while (samples == audioInterface[2])
            ;
        rise32 = OSGetTime();
        audioInterface[0] = (audioInterface[0] & ~2) | 2;
        audioInterface[0] = (audioInterface[0] & ~1) | 1;
        samples = ReadSampleCount();
        while (samples == audioInterface[2])
            ;
        rise48 = OSGetTime();
        difference = rise48 - rise32;
        audioInterface[0] &= ~2;
        audioInterface[0] &= ~1;
        if (difference < lbl_80320638 - lbl_80320658) {
            wait = lbl_80320648;
            done = 1;
        } else if (difference >= lbl_80320638 + lbl_80320658 && difference < lbl_80320640 - lbl_80320658) {
            wait = lbl_80320650;
            done = 1;
        } else {
            done = 0;
        }
    }
    while (rise48 + wait > OSGetTime())
        ;
}
}
