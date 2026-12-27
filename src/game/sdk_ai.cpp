// Vexx (GJXP51) - Dolphin SDK: audio interface (AI)
// Range: 0x8014E46C - 0x8014ED48
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.

#include "game/platform_dolphin_sdk_types.hpp"

typedef void (*AudioCallback)();
typedef void (*StreamCallback)(u32 samples);

extern "C" {
StreamCallback __AIS_Callback;     // called when the stream reaches the trigger
AudioCallback __AID_Callback;      // called when the audio DMA ends
u8* __CallbackStack;                // stack of the DMA callback
u8* __OldStack;                // stack pointer saved during the callback
int __AI_init_flag;                // initialized
s64 bound_32KHz;                // length of a 32 kHz sample
s64 bound_48KHz;                // length of a 48 kHz sample
s64 min_wait;                // shortest wait
s64 max_wait;                // longest wait
s64 buffer;                // tolerance
extern u32 busClock : 0x800000F8;

void AISetStreamPlayState(u32 state);
u32 AIGetStreamPlayState();
void AISetDSPSampleRate(u32 rate);
u32 AIGetDSPSampleRate();
void AISetStreamSampleRate(u32 rate);
u32 AIGetStreamSampleRate();
void AISetStreamVolLeft(u8 volume);
u8 AIGetStreamVolLeft();
void AISetStreamVolRight(u8 volume);
u8 AIGetStreamVolRight();
void __AISHandler(s16 interrupt, Context* context);
void __AIDHandler(s16 interrupt, Context* context);
void __AICallbackStackSwitch(void (*callback)());
void __AI_SRC_INIT();

#define NANOSECONDS_TO_TICKS(nanoseconds) ((nanoseconds) * (busClock / 4 / 125000) / 8000)

static inline u32 ReadPlayState() { return audioInterface[0] & 1; }

static inline void WriteLeftVolume(u8 volume) {
    audioInterface[1] = (audioInterface[1] & ~0xFF) | (volume & 0xFF);
}
static inline void WriteRightVolume(u8 volume) {
    audioInterface[1] = (audioInterface[1] & ~0xFF00) | ((volume & 0xFF) << 8);
}

// 0x8014E46C: set the DMA callback
// Name from the official library, identified by use; not in the PS2 symbols.
AudioCallback AIRegisterDMACallback(AudioCallback callback) {
    AudioCallback previous = __AID_Callback;
    int enabled = OSDisableInterrupts();
    __AID_Callback = callback;
    OSRestoreInterrupts(enabled);
    return previous;
}

// 0x8014E4B0: set the DMA buffer
// Name from the official library, identified by use; not in the PS2 symbols.
void AIInitDMA(u32 address, u32 length) {
    int enabled = OSDisableInterrupts();
    dspInterface[24] = (dspInterface[24] & ~0x3FF) | (address >> 16);
    dspInterface[25] = (dspInterface[25] & ~0xFFE0) | (address & 0xFFFF);
    dspInterface[27] = (dspInterface[27] & ~0x7FFF) | (u16)(length >> 5);
    OSRestoreInterrupts(enabled);
}

// 0x8014E538: start the DMA
// Name from the official library, identified by use; not in the PS2 symbols.
void AIStartDMA() { dspInterface[27] |= 0x8000; }

// 0x8014E550: stop the DMA
// Name from the official library, identified by use; not in the PS2 symbols.
void AIStopDMA() { dspInterface[27] &= ~0x8000; }

// 0x8014E568: address of the DMA buffer
// Name from the official library, identified by use; not in the PS2 symbols.
u32 AIGetDMAStartAddr() { return ((dspInterface[24] & 0x3FF) << 16) | (dspInterface[25] & 0xFFE0); }

// 0x8014E584: start or stop the disc stream
// Name from the official library, identified by use; not in the PS2 symbols.
void AISetStreamPlayState(u32 state) {
    if (state == AIGetStreamPlayState())
        return;
    if (AIGetStreamSampleRate() == 0 && state == 1) {
        int enabled;
        u8 right = AIGetStreamVolRight();
        u8 left = AIGetStreamVolLeft();
        AISetStreamVolRight(0);
        AISetStreamVolLeft(0);
        enabled = OSDisableInterrupts();
        __AI_SRC_INIT();
        audioInterface[0] = (audioInterface[0] & ~0x20) | 0x20;
        audioInterface[0] = (audioInterface[0] & ~1) | 1;
        OSRestoreInterrupts(enabled);
        AISetStreamVolLeft(right);
        AISetStreamVolRight(left);
    } else {
        audioInterface[0] = (audioInterface[0] & ~1) | state;
    }
}

// 0x8014E65C
// Name from the official library, identified by use; not in the PS2 symbols.
u32 AIGetStreamPlayState() { return audioInterface[0] & 1; }

// 0x8014E66C: set the sample rate of the DSP
// Name from the official library, identified by use; not in the PS2 symbols.
void AISetDSPSampleRate(u32 rate) {
    if (rate == AIGetDSPSampleRate())
        return;
    audioInterface[0] &= ~0x40;
    if (rate == 0) {
        u32 state;
        u8 left = AIGetStreamVolLeft();
        u8 right = AIGetStreamVolRight();
        u32 streamRate;
        state = audioInterface[0] & 1;
        streamRate = AIGetStreamSampleRate();
        AISetStreamVolLeft(0);
        AISetStreamVolRight(0);
        int enabled = OSDisableInterrupts();
        __AI_SRC_INIT();
        audioInterface[0] = (audioInterface[0] & ~0x20) | 0x20;
        audioInterface[0] = (audioInterface[0] & ~2) | (streamRate << 1);
        audioInterface[0] = (audioInterface[0] & ~1) | state;
        audioInterface[0] |= 0x40;
        OSRestoreInterrupts(enabled);
        AISetStreamVolLeft(left);
        AISetStreamVolRight(right);
    }
}

// 0x8014E74C: sample rate of the DSP
// Name from the official library, identified by use; not in the PS2 symbols.
u32 AIGetDSPSampleRate() { return ((audioInterface[0] >> 6) & 1) ^ 1; }

// 0x8014E760: set the sample rate of the stream
// Name from the official library, identified by use; not in the PS2 symbols.
void AISetStreamSampleRate(u32 rate) {
    if (rate == AIGetStreamSampleRate())
        return;
    int enabled;
    u32 state = ReadPlayState();
    u8 left = AIGetStreamVolLeft();
    u8 right = AIGetStreamVolRight();
    AISetStreamVolRight(0);
    AISetStreamVolLeft(0);
    u32 dspRate = audioInterface[0] & 0x40;
    audioInterface[0] &= ~0x40;
    enabled = OSDisableInterrupts();
    __AI_SRC_INIT();
    audioInterface[0] |= dspRate;
    audioInterface[0] = (audioInterface[0] & ~0x20) | 0x20;
    audioInterface[0] = (audioInterface[0] & ~2) | (rate << 1);
    OSRestoreInterrupts(enabled);
    AISetStreamPlayState(state);
    AISetStreamVolLeft(left);
    AISetStreamVolRight(right);
}

// 0x8014E834: sample rate of the stream
// Name from the official library, identified by use; not in the PS2 symbols.
u32 AIGetStreamSampleRate() { return (audioInterface[0] >> 1) & 1; }

// 0x8014E844: left volume
// Name from the official library, identified by use; not in the PS2 symbols.
void AISetStreamVolLeft(u8 volume) { audioInterface[1] = (audioInterface[1] & ~0xFF) | (volume & 0xFF); }
// Name from the official library, identified by use; not in the PS2 symbols.
u8 AIGetStreamVolLeft() { return audioInterface[1]; }

// 0x8014E870: right volume
// Name from the official library, identified by use; not in the PS2 symbols.
void AISetStreamVolRight(u8 volume) { audioInterface[1] = (audioInterface[1] & ~0xFF00) | ((volume & 0xFF) << 8); }
// Name from the official library, identified by use; not in the PS2 symbols.
u8 AIGetStreamVolRight() { return audioInterface[1] >> 8; }

// 0x8014E89C: start the audio interface
// Name from the official library, identified by use; not in the PS2 symbols.
void AIInit(u8* stack) {
    if (__AI_init_flag == 1)
        return;
    bound_32KHz = NANOSECONDS_TO_TICKS(31524);
    bound_48KHz = NANOSECONDS_TO_TICKS(42024);
    min_wait = NANOSECONDS_TO_TICKS(42000);
    max_wait = NANOSECONDS_TO_TICKS(63000);
    buffer = NANOSECONDS_TO_TICKS(3000);
    WriteRightVolume(0);
    WriteLeftVolume(0);
    audioInterface[0] = (audioInterface[0] & ~0x20) | 0x20;
    audioInterface[3] = 0;
    AISetStreamSampleRate(1);
    AISetDSPSampleRate(0);
    __AIS_Callback = 0;
    __AID_Callback = 0;
    __CallbackStack = stack;
    __OSSetInterruptHandler(5, __AIDHandler);
    __OSUnmaskInterrupts(0x04000000);
    __OSSetInterruptHandler(8, __AISHandler);
    __OSUnmaskInterrupts(0x00800000);
    __AI_init_flag = 1;
}

// 0x8014EA00: the stream reached the trigger
// Name from the official library, identified by use; not in the PS2 symbols.
void __AISHandler(s16, Context* context) {
    Context exceptionContext;
    audioInterface[0] |= 8;
    OSClearContext(&exceptionContext);
    OSSetCurrentContext(&exceptionContext);
    if (__AIS_Callback)
        __AIS_Callback(audioInterface[2]);
    OSClearContext(&exceptionContext);
    OSSetCurrentContext(context);
}

// 0x8014EA7C: the audio DMA ended
// Name from the official library, identified by use; not in the PS2 symbols.
void __AIDHandler(s16, Context* context) {
    Context exceptionContext;
    u16 control = dspInterface[5];
    dspInterface[5] = (control & ~0xA0) | 8;
    OSClearContext(&exceptionContext);
    OSSetCurrentContext(&exceptionContext);
    if (__AID_Callback) {
        if (__CallbackStack)
            __AICallbackStackSwitch(__AID_Callback);
        else
            __AID_Callback();
    }
    OSClearContext(&exceptionContext);
    OSSetCurrentContext(context);
}

// 0x8014EB0C: run a callback on its own stack
// ASM EXCEPTION (docs/asm-exceptions.md): it moves the stack pointer to the callback stack.
// Name from the official library, identified by use; not in the PS2 symbols.
asm void __AICallbackStackSwitch(void (*)()) {
    nofralloc
    mflr r0
    stw r0, 0x4(r1)
    stwu r1, -0x18(r1)
    stw r31, 0x14(r1)
    mr r31, r3
    lis r5, __OldStack@ha
    addi r5, r5, __OldStack@l
    stw r1, 0x0(r5)
    lis r5, __CallbackStack@ha
    addi r5, r5, __CallbackStack@l
    lwz r1, 0x0(r5)
    subi r1, r1, 0x8
    mtlr r31
    blrl
    lis r5, __OldStack@ha
    addi r5, r5, __OldStack@l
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
// Name from the official library, identified by use; not in the PS2 symbols.
void __AI_SRC_INIT() {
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
        if (difference < bound_32KHz - buffer) {
            wait = min_wait;
            done = 1;
        } else if (difference >= bound_32KHz + buffer && difference < bound_48KHz - buffer) {
            wait = max_wait;
            done = 1;
        } else {
            done = 0;
        }
    }
    while (rise48 + wait > OSGetTime())
        ;
}
}

// INFERRED: nothing reads them; retail leaves room for them here
int lbl_80320660;
int lbl_80320664;
int lbl_80320668;
int lbl_8032066C;
