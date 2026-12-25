// Vexx (GJXP51) - types and functions shared by the Dolphin audio mixer (AX) files
#pragma once
#include "game/platform_dsp_types.hpp"

// One voice as the DSP program reads it
struct VoiceMix {
    u16 volumes[18];
};
struct VoiceDelay {
    u16 enabled;
    u16 bufferHigh, bufferLow;
    u16 shiftLeft, shiftRight;
    u16 targetLeft, targetRight;
};
struct VoiceUpdate {
    u16 counts[5];
    u16 dataHigh, dataLow;
};
struct VoiceEnvelope {
    u16 volume;
    s16 step;
};
struct VoiceFilter {
    u16 count;
    u16 coefficientsHigh, coefficientsLow;
};
struct VoiceAddress {
    u16 loops, format;
    u16 loopHigh, loopLow;
    u16 endHigh, endLow;
    u16 currentHigh, currentLow;
};
struct VoiceAdpcm {
    u16 coefficients[8][2];
    u16 gain, scale;
    u16 previous1, previous2;
};
struct VoiceRate {
    u16 ratioHigh, ratioLow;
    u16 fraction;
    u16 samples[4];
};
struct VoiceAdpcmLoop {
    u16 scale;
    u16 previous1, previous2;
};
struct VoiceBlock {
    u16 nextHigh, nextLow;              // 0
    u16 currentHigh, currentLow;        // 4
    u16 rateType;                       // 8
    u16 filterSelect;                   // 10
    u16 mixerControl;                   // 12
    u16 state;                          // 14
    u16 type;                           // 16
    VoiceMix mix;                       // 18
    VoiceDelay delay;                   // 54
    VoiceUpdate update;                 // 68
    u16 residue[9];                     // 82
    VoiceEnvelope envelope;             // 100
    VoiceFilter filter;                 // 104
    VoiceAddress address;               // 110
    VoiceAdpcm adpcm;                   // 126
    VoiceRate rate;                     // 166
    VoiceAdpcmLoop adpcmLoop;           // 180
    u16 reserved[25];                   // 186
};
struct Voice;
typedef void (*VoiceCallback)(Voice* voice);
struct Voice {
    Voice* next;                        // 0
    Voice* previous;                    // 4
    Voice* nextStolen;                  // 8
    u32 priority;                       // 12
    VoiceCallback callback;             // 16
    u32 userData;                       // 20
    u32 index;                          // 24
    u32 changes;                        // 28
    u32 leavesResidue;                  // 32
    u32 updateTime;                     // 36
    u32 updateCount;                    // 40
    u32 updateTotal;                    // 44
    u16* updateWrite;                   // 48
    u16 updateData[128];                // 52
    u32* delayBuffer;                   // 308
    VoiceBlock block;                   // 312
};
enum { VOICE_COUNT = 64, PRIORITY_COUNT = 32, FRAME_SAMPLES = 160 };

struct MixerProfile {
    s64 frameStart;                     // 0
    s64 auxiliaryStart;                 // 8
    s64 auxiliaryEnd;                   // 16
    s64 userStart;                      // 24
    s64 userEnd;                        // 32
    s64 frameEnd;                       // 40
    u32 voiceCount;                     // 48
};
typedef void (*AuxiliaryCallback)(void* channels, void* context);

extern "C" {
// Voice allocation
Voice* __AXGetStackHead(u32 priority);
void __AXServiceCallbackStack();
void __AXAllocQuit();
void __AXPushFreeStack(Voice* voice);
void __AXPushCallbackStack(Voice* voice);
Voice* __AXPopCallbackStack();
void __AXRemoveFromStack(Voice* voice);

// Auxiliary buffers
void __AXAuxQuit();
void __AXGetAuxAInput(u32* address);
void __AXGetAuxAInputDpl2(u32* address);
void __AXGetAuxAOutput(u32* address);
void __AXGetAuxAOutputDpl2R(u32* address);
void __AXGetAuxAOutputDpl2Ls(u32* address);
void __AXGetAuxAOutputDpl2Rs(u32* address);
void __AXGetAuxBInput(u32* address);
void __AXGetAuxBOutput(u32* address);
void __AXGetAuxBForDPL2(u32* address);
void __AXGetAuxBOutputDPL2(u32* address);
void __AXProcessAux();

// Command list
extern u32 lbl_803202E8;                // output mode
u32 __AXGetCommandListCycles();
u32 __AXGetCommandListAddress();
void __AXNextFrame(void* surround, void* stereo);
void __AXClQuit();

// Output
void __AXOutQuit();

// Studio
u32 __AXGetStudio();
void __AXPrintStudio();
void __AXSPBQuit();
void __AXDepopVoice(VoiceBlock* block);

// Voices
u32 __AXGetNumVoices();
void __AXSyncPBs(u32 cycles);
u32 __AXGetPBs();
void __AXSetPBDefault(Voice* voice);
void __AXVPBQuit();

// Profile
MixerProfile* __AXGetCurrentProfile();
}
