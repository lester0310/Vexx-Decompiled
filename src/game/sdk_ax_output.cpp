// Vexx (GJXP51) - Dolphin SDK: audio mixer output and DSP program
// Range: 0x80018620 - 0x80018CE0
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.

#include "game/platform_ax_types.hpp"

extern "C" {
extern u16 lbl_8029E6A0[];              // DSP program
u16 lbl_8031FE50 = 0x1F20;              // its length

int DSPCheckInit();
void DSPInit();
void DSPReset();
void DSPHalt();
u32 DSPGetDMAStatus();
DspTask* DSPAddTask(DspTask* task);
DspTask* DSPAssertTask(DspTask* task);
s64 __OSGetSystemTime();
void* AIRegisterDMACallback(void (*callback)());
void AIInitDMA(u32 address, u32 length);
void AIStartDMA();
void AIStopDMA();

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
// Name from the official library, identified by use; not in the PS2 symbols.
void __AXOutNewFrame(u32 lostCycles) {
    u32 commands;
    u8* to;
    u8* from;
    u32 i;
    times.frameStart = OSGetTime();
    __AXSyncPBs(lostCycles);
    __AXPrintStudio();
    commands = __AXGetCommandListAddress();
    DSPSendMailToDSP(0xBABE0180);
    while (DSPCheckMailToDSP())
        ;
    DSPSendMailToDSP(commands);
    while (DSPCheckMailToDSP())
        ;
    __AXServiceCallbackStack();
    times.auxiliaryStart = OSGetTime();
    __AXProcessAux();
    times.auxiliaryEnd = OSGetTime();
    times.userStart = OSGetTime();
    if (userCallback)
        userCallback();
    times.userEnd = OSGetTime();
    __AXNextFrame(surround, stereo[frame]);
    frame++;
    frame &= 1;
    AIInitDMA((u32)stereo[frame], sizeof(stereo[0]));
    times.frameEnd = OSGetTime();
    times.voiceCount = __AXGetNumVoices();
    to = (u8*)__AXGetCurrentProfile();
    if (to) {
        from = (u8*)&times;
        for (i = sizeof(MixerProfile); i; i--)
            *to++ = *from++;
    }
}

// 0x800187A8: the audio interface wants the next frame
// Name from the official library, identified by use; not in the PS2 symbols.
void __AXOutAiCallback() {
    if (dspState == DSP_WAITS)
        lateTime = OSGetTime();
    if (dspState == DSP_FINISHED) {
        dspState = DSP_WAITS;
        __AXOutNewFrame(0);
    } else {
        dspState = DSP_LATE;
        DSPAssertTask(&task);
    }
}

// 0x80018810
// Name from the official library, identified by use; not in the PS2 symbols.
void __AXDSPInitCallback(void*) { isReady = 1; }

// 0x8001881C: the DSP has finished its commands
// Name from the official library, identified by use; not in the PS2 symbols.
void __AXDSPResumeCallback(void*) {
    if (dspState == DSP_LATE) {
        dspState = DSP_WAITS;
        __AXOutNewFrame((u32)(OSGetTime() - lateTime) / 4);
    } else {
        dspState = DSP_FINISHED;
    }
}

// 0x80018874
// Name from the official library, identified by use; not in the PS2 symbols.
void __AXDSPDoneCallback(void*) { isDone = 1; }

// 0x80018880: start the DSP program
// Name from the official library, identified by use; not in the PS2 symbols.
void __AXOutInitDSP() {
    task.programAddress = lbl_8029E6A0;
    task.programLength = lbl_8031FE50;
    task.programTarget = 0;
    task.dataAddress = programData;
    task.dataLength = 0x2000;
    task.dataTarget = 0;
    task.initVector = 16;
    task.resumeVector = 48;
    task.onInit = __AXDSPInitCallback;
    task.onResume = __AXDSPResumeCallback;
    task.onDone = __AXDSPDoneCallback;
    task.onRequest = 0;
    task.priority = 0;
    isReady = 0;
    isDone = 0;
    if (!DSPCheckInit())
        DSPInit();
    DSPAddTask(&task);
    while (!isReady)
        ;
}

// 0x80018944
// Name from the official library, identified by use; not in the PS2 symbols.
void __AXOutInit() {
    u32 i;
    frame = 0;
    isDebugging = 0;
    for (i = 0; i < 2 * FRAME_SAMPLES; i++)
        stereo[0][i] = 0;
    DCFlushRange(stereo, sizeof(stereo));
    for (i = 0; i < FRAME_SAMPLES; i++)
        surround[i] = 0;
    DCFlushRange(surround, sizeof(surround));
    __AXOutInitDSP();
    AIRegisterDMACallback(__AXOutAiCallback);
    __AXNextFrame(surround, stereo[1]);
    dspState = DSP_FINISHED;
    userCallback = 0;
    AIInitDMA((u32)stereo[frame], sizeof(stereo[0]));
    AIStartDMA();
}

// 0x80018C84
// Name from the official library, identified by use; not in the PS2 symbols.
void __AXOutQuit() {
    int enabled;
    enabled = OSDisableInterrupts();
    userCallback = 0;
    AIStopDMA();
    DSPHalt();
    while (DSPGetDMAStatus())
        ;
    DSPReset();
    OSRestoreInterrupts(enabled);
}

// 0x80018CD8
// Name from the official library, identified by use; not in the PS2 symbols.
void AXRegisterCallback(void (*callback)()) { userCallback = callback; }
}
