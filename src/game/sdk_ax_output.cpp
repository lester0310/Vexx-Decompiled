// Vexx (GJXP51) - Dolphin SDK: audio mixer output and DSP program
// Range: 0x80018620 - 0x80018CE0
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.

#include "game/platform_ax_types.hpp"

extern "C" {
extern u16 lbl_8029E6A0[];              // DSP program
extern u16 lbl_8031FE50;                // its length

int fn_80020B1C();
void fn_80020A64();
void fn_80020B24();
void fn_80020B6C();
u32 fn_80020BAC();
DspTask* fn_80020BBC(DspTask* task);
DspTask* fn_80020C2C(DspTask* task);
s64 fn_8003552C();
void* fn_8014E46C(void (*callback)());
void fn_8014E4B0(u32 address, u32 length);
void fn_8014E538();
void fn_8014E550();

enum { DSP_WAITS = 0, DSP_FINISHED = 1, DSP_LATE = 2 };

static s32 stereo[2][FRAME_SAMPLES] __attribute__((aligned(32)));    // left and right in each word
static s32 surround[FRAME_SAMPLES] __attribute__((aligned(32)));
static MixerProfile times;
static DspTask task;
static u16 programData[8192];
static volatile u32 frame;
static volatile u32 dspState;
static volatile s64 lateTime;
static void (*userCallback)();
static volatile int isReady;
static volatile int isDone;
static volatile u32 isDebugging;

// 0x80018620: mix a frame
void fn_80018620(u32 lostCycles) {
    u32 commands;
    u8* to;
    u8* from;
    u32 i;
    times.frameStart = x_GetTimerTicks__Fv();
    fn_800198AC(lostCycles);
    fn_80018CEC();
    commands = fn_80017EF8();
    fn_80020A50(0xBABE0180);
    while (fn_80020A18())
        ;
    fn_80020A50(commands);
    while (fn_80020A18())
        ;
    fn_800175AC();
    times.auxiliaryStart = x_GetTimerTicks__Fv();
    fn_80017CA8();
    times.auxiliaryEnd = x_GetTimerTicks__Fv();
    times.userStart = x_GetTimerTicks__Fv();
    if (userCallback)
        userCallback();
    times.userEnd = x_GetTimerTicks__Fv();
    fn_80017F34(surround, stereo[frame]);
    frame++;
    frame &= 1;
    fn_8014E4B0((u32)stereo[frame], sizeof(stereo[0]));
    times.frameEnd = x_GetTimerTicks__Fv();
    times.voiceCount = fn_800191A8();
    to = (u8*)fn_8001A218();
    if (to) {
        from = (u8*)&times;
        for (i = sizeof(MixerProfile); i; i--)
            *to++ = *from++;
    }
}

// 0x800187A8: the audio interface wants the next frame
void fn_800187A8() {
    if (dspState == DSP_WAITS)
        lateTime = x_GetTimerTicks__Fv();
    if (dspState == DSP_FINISHED) {
        dspState = DSP_WAITS;
        fn_80018620(0);
    } else {
        dspState = DSP_LATE;
        fn_80020C2C(&task);
    }
}

// 0x80018810
void fn_80018810(void*) { isReady = 1; }

// 0x8001881C: the DSP has finished its commands
void fn_8001881C(void*) {
    if (dspState == DSP_LATE) {
        dspState = DSP_WAITS;
        fn_80018620((u32)(x_GetTimerTicks__Fv() - lateTime) / 4);
    } else {
        dspState = DSP_FINISHED;
    }
}

// 0x80018874
void fn_80018874(void*) { isDone = 1; }

// 0x80018880: start the DSP program
void fn_80018880() {
    task.programAddress = lbl_8029E6A0;
    task.programLength = lbl_8031FE50;
    task.programTarget = 0;
    task.dataAddress = programData;
    task.dataLength = 0x2000;
    task.dataTarget = 0;
    task.initVector = 16;
    task.resumeVector = 48;
    task.onInit = fn_80018810;
    task.onResume = fn_8001881C;
    task.onDone = fn_80018874;
    task.onRequest = 0;
    task.priority = 0;
    isReady = 0;
    isDone = 0;
    if (!fn_80020B1C())
        fn_80020A64();
    fn_80020BBC(&task);
    while (!isReady)
        ;
}

// 0x80018944
void fn_80018944() {
    u32 i;
    frame = 0;
    isDebugging = 0;
    for (i = 0; i < 2 * FRAME_SAMPLES; i++)
        stereo[0][i] = 0;
    fn_80031814(stereo, sizeof(stereo));
    for (i = 0; i < FRAME_SAMPLES; i++)
        surround[i] = 0;
    fn_80031814(surround, sizeof(surround));
    fn_80018880();
    fn_8014E46C(fn_800187A8);
    fn_80017F34(surround, stereo[1]);
    dspState = DSP_FINISHED;
    userCallback = 0;
    fn_8014E4B0((u32)stereo[frame], sizeof(stereo[0]));
    fn_8014E538();
}

// 0x80018C84
void fn_80018C84() {
    int enabled;
    enabled = fn_80032A14();
    userCallback = 0;
    fn_8014E550();
    fn_80020B6C();
    while (fn_80020BAC())
        ;
    fn_80020B24();
    fn_80032A3C(enabled);
}

// 0x80018CD8
void fn_80018CD8(void (*callback)()) { userCallback = callback; }
}
