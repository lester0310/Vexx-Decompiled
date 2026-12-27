// Vexx (GJXP51) - Dolphin SDK: standard reverb effect (AXFX)
// Range: 0x8014FC68 - 0x80150864
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.

#include "game/platform_dolphin_sdk_types.hpp"
#include "game/sdk_math.hpp"
#include "game/sdk_leftover_data.hpp"

// INFERRED: nothing reads these. Retail has the 0.5 and 3.0 of sqrtf and sqrt (sdk_math.hpp) twice here, the second time perhaps of a file whose functions the original
// linker removed.
SDK_CONSTANT double lbl_80321438 = 0.5;
SDK_CONSTANT double lbl_80321440 = 3.0;
SDK_CONSTANT double lbl_80321448 = 0.5;
SDK_CONSTANT double lbl_80321450 = 3.0;

struct DelayLine {
    s32 inPoint;                        // 0
    s32 outPoint;                       // 4
    s32 length;                         // 8
    float* inputs;                      // 12
    float lastOutput;                   // 16
};
struct Reverb {
    DelayLine allPass[6];               // 0
    DelayLine comb[6];                  // 120
    float allPassCoefficient;           // 240
    float combCoefficients[6];          // 244
    float lowPassLastOutput[3];         // 268
    float level;                        // 280
    float damping;                      // 284
    s32 preDelayTime;                   // 288
    float* preDelayLine[3];             // 292
    float* preDelayPointer[3];          // 304
};
struct ReverbEffect {
    Reverb reverb;                      // 0
    u8 disabled;                        // 316
    float coloration;                   // 320
    float mix;                          // 324
    float time;                         // 328
    float damping;                      // 332
    float preDelay;                     // 336
};
struct EffectBuffers {
    s32* samples;
};

extern "C" {
s32 lbl_802A68D8[4] = {1789, 1999, 433, 149};             // delay line lengths
extern void* (*lbl_803201B8)(u32 size); // allocate
extern void (*lbl_803201BC)(void*);     // free

void* memset(void* destination, int value, u32 length);
float powf(float base, float exponent);

static inline void SetDelay(DelayLine* line, s32 lag) {
    line->outPoint = line->inPoint - lag * 4;
    while (line->outPoint < 0)
        line->outPoint += line->length;
}

static inline void CreateDelay(DelayLine* line, s32 length) {
    line->length = length * 4;
    line->inputs = (float*)lbl_803201B8(length * 4);
    memset(line->inputs, 0, length * 4);
    line->lastOutput = 0.0f;
    SetDelay(line, length >> 1);
    line->inPoint = 0;
    line->outPoint = 0;
}

static inline void DeleteDelay(DelayLine* line) { lbl_803201BC(line->inputs); }

// 0x8014FC68: allocate the delay lines
// Name from the official library, identified by use; not in the PS2 symbols.
int ReverbSTDCreate(Reverb* reverb, float coloration, float time, float mix, float damping, float preDelay) {
    u8 i;
    u8 k;
    if (coloration < 0.0f || coloration > 1.0f || time < 0.01f || time > 10.0f || mix < 0.0f || mix > 1.0f ||
        damping < 0.0f || damping > 1.0f || preDelay < 0.0f || preDelay > 0.1f)
        return 0;
    memset(reverb, 0, sizeof(Reverb));
    for (k = 0; k < 3; k++) {
        for (i = 0; i < 2; i++) {
            CreateDelay(&reverb->comb[i + k * 2], lbl_802A68D8[i] + 2);
            SetDelay(&reverb->comb[i + k * 2], lbl_802A68D8[i]);
            reverb->combCoefficients[i + k * 2] = powf(10.0f, (float)(lbl_802A68D8[i] * -3) / (32000.0f * time));
        }
        for (i = 0; i < 2; i++) {
            CreateDelay(&reverb->allPass[i + k * 2], lbl_802A68D8[i + 2] + 2);
            SetDelay(&reverb->allPass[i + k * 2], lbl_802A68D8[i + 2]);
        }
        reverb->lowPassLastOutput[k] = 0.0f;
    }
    reverb->allPassCoefficient = coloration;
    reverb->level = mix;
    reverb->damping = damping;
    if (reverb->damping < 0.05f)
        reverb->damping = 0.05f;
    reverb->damping = 1.0f - (0.05f + 0.8f * reverb->damping);
    if (preDelay != 0.0f) {
        reverb->preDelayTime = 32000.0f * preDelay;
        for (i = 0; i < 3; i++) {
            reverb->preDelayLine[i] = (float*)lbl_803201B8(reverb->preDelayTime * 4);
            memset(reverb->preDelayLine[i], 0, reverb->preDelayTime * 4);
            reverb->preDelayPointer[i] = reverb->preDelayLine[i];
        }
    } else {
        reverb->preDelayTime = 0;
        for (i = 0; i < 3; i++) {
            reverb->preDelayPointer[i] = 0;
            reverb->preDelayLine[i] = 0;
        }
    }
    return 1;
}

// 0x80150074: change the settings
// Name from the official library, identified by use; not in the PS2 symbols.
int ReverbSTDModify(Reverb* reverb, float coloration, float time, float mix, float damping, float preDelay) {
    u8 i;
    if (coloration < 0.0f || coloration > 1.0f || time < 0.01f || time > 10.0f || mix < 0.0f || mix > 1.0f ||
        damping < 0.0f || damping > 1.0f || preDelay < 0.0f || preDelay > 100.0f)
        return 0;
    reverb->allPassCoefficient = coloration;
    reverb->level = mix;
    reverb->damping = damping;
    if (reverb->damping < 0.05f)
        reverb->damping = 0.05f;
    reverb->damping = 1.0f - (0.05f + 0.8f * reverb->damping);
    for (i = 0; i < 6; i++)
        DeleteDelay(&reverb->allPass[i]);
    for (i = 0; i < 6; i++)
        DeleteDelay(&reverb->comb[i]);
    if (reverb->preDelayTime) {
        for (i = 0; i < 3; i++)
            lbl_803201BC(reverb->preDelayLine[i]);
    }
    return ReverbSTDCreate(reverb, coloration, time, mix, damping, preDelay);
}

static const float lowPassFactor = 0.3f;
static const float outputFactor = 0.6f;
static const double integerBias = 4503601774854144.0;

// 0x8015025C: process a buffer
// ASM EXCEPTION (docs/asm-exceptions.md): register-scheduled filter loop: saves f14-f20 itself, `stfiwx`, `bdnz`, predicted branches.
// Name from the official library, identified by use; not in the PS2 symbols.
asm void HandleReverb(s32*, Reverb*) {
    nofralloc
    stwu r1, -0x90(r1)
    stmw r17, 0x8(r1)
    stfd f14, 0x58(r1)
    stfd f15, 0x60(r1)
    stfd f16, 0x68(r1)
    stfd f17, 0x70(r1)
    stfd f18, 0x78(r1)
    stfd f19, 0x80(r1)
    stfd f20, 0x88(r1)
    lis r31, lowPassFactor@ha
    lfs f6, lowPassFactor@l(r31)
    lis r31, outputFactor@ha
    lfs f9, outputFactor@l(r31)
    lis r31, integerBias@ha
    lfd f5, integerBias@l(r31)
    lfs f2, 0xf0(r4)
    lfs f11, 0x11c(r4)
    lfs f8, 0x118(r4)
    fmuls f3, f8, f9
    fsubs f4, f9, f3
    lis r30, 0x4330
    stw r30, 0x50(r1)
    li r5, 0x0
at_801502B8:
    slwi r31, r5, 3
    add r31, r31, r4
    lfs f19, 0xf4(r31)
    lfs f20, 0xf8(r31)
    slwi r31, r5, 2
    add r31, r31, r4
    lfs f7, 0x10c(r31)
    lwz r27, 0x124(r31)
    lwz r28, 0x130(r31)
    lwz r31, 0x120(r4)
    subi r22, r31, 0x1
    slwi r22, r22, 2
    add r22, r22, r27
    cmpwi cr7, r31, 0x0
    mulli r31, r5, 0x28
    addi r29, r4, 0x78
    add r29, r29, r31
    addi r30, r4, 0x0
    add r30, r30, r31
    lwz r21, 0x0(r29)
    lwz r20, 0x4(r29)
    lwz r19, 0x14(r29)
    lwz r18, 0x18(r29)
    lfs f15, 0x10(r29)
    lfs f16, 0x24(r29)
    lwz r26, 0x8(r29)
    lwz r25, 0x1c(r29)
    lwz r7, 0xc(r29)
    lwz r8, 0x20(r29)
    lwz r12, 0x0(r30)
    lwz r11, 0x4(r30)
    lwz r10, 0x14(r30)
    lwz r9, 0x18(r30)
    lfs f17, 0x10(r30)
    lfs f18, 0x24(r30)
    lwz r24, 0x8(r30)
    lwz r23, 0x1c(r30)
    lwz r17, 0xc(r30)
    lwz r6, 0x20(r30)
    lwz r30, 0x0(r3)
    xoris r30, r30, 0x8000
    stw r30, 0x54(r1)
    lfd f12, 0x50(r1)
    fsubs f12, f12, f5
    li r31, 0x9f
    mtctr r31
at_80150370:
    fmr f13, f12
    beq cr7, at_80150390
    lfs f13, 0x0(r28)
    addi r28, r28, 0x4
    cmpw r28, r22
    stfs f12, -0x4(r28)
    bne+ at_80150390
    mr r28, r27
at_80150390:
    fmadds f8, f19, f15, f13
    lwzu r29, 0x4(r3)
    fmadds f9, f20, f16, f13
    stfsx f8, r7, r21
    addi r21, r21, 0x4
    stfsx f9, r8, r19
    lfsx f14, r7, r20
    addi r20, r20, 0x4
    lfsx f16, r8, r18
    cmpw r21, r26
    cmpw cr1, r20, r26
    addi r19, r19, 0x4
    addi r18, r18, 0x4
    fmr f15, f14
    cmpw cr5, r19, r25
    fadds f14, f14, f16
    cmpw cr6, r18, r25
    bne+ at_801503DC
    li r21, 0x0
at_801503DC:
    xoris r29, r29, 0x8000
    fmadds f9, f2, f17, f14
    bne+ cr1, at_801503EC
    li r20, 0x0
at_801503EC:
    stw r29, 0x54(r1)
    bne+ cr5, at_801503F8
    li r19, 0x0
at_801503F8:
    stfsx f9, r17, r12
    fnmsubs f14, f2, f9, f17
    addi r12, r12, 0x4
    bne+ cr6, at_8015040C
    li r18, 0x0
at_8015040C:
    lfsx f17, r17, r11
    cmpw cr5, r12, r24
    addi r11, r11, 0x4
    cmpw cr6, r11, r24
    bne+ cr5, at_80150424
    li r12, 0x0
at_80150424:
    bne+ cr6, at_8015042C
    li r11, 0x0
at_8015042C:
    fmuls f14, f14, f6
    lfd f10, 0x50(r1)
    fmadds f14, f11, f7, f14
    fmadds f9, f2, f18, f14
    fmr f7, f14
    stfsx f9, r6, r10
    fnmsubs f14, f2, f9, f18
    fmuls f8, f4, f12
    lfsx f18, r6, r9
    addi r10, r10, 0x4
    addi r9, r9, 0x4
    fmadds f14, f3, f14, f8
    cmpw cr5, r10, r23
    cmpw cr6, r9, r23
    fctiwz f14, f14
    bne+ cr5, at_80150470
    li r10, 0x0
at_80150470:
    bne+ cr6, at_80150478
    li r9, 0x0
at_80150478:
    li r31, -0x4
    fsubs f12, f10, f5
    stfiwx f14, r3, r31
    bdnz at_80150370
    fmr f13, f12
    beq cr7, at_801504A8
    lfs f13, 0x0(r28)
    addi r28, r28, 0x4
    cmpw r28, r22
    stfs f12, -0x4(r28)
    bne+ at_801504A8
    mr r28, r27
at_801504A8:
    fmadds f8, f19, f15, f13
    fmadds f9, f20, f16, f13
    stfsx f8, r7, r21
    addi r21, r21, 0x4
    stfsx f9, r8, r19
    lfsx f14, r7, r20
    addi r20, r20, 0x4
    lfsx f16, r8, r18
    cmpw r21, r26
    cmpw cr1, r20, r26
    addi r19, r19, 0x4
    addi r18, r18, 0x4
    fmr f15, f14
    cmpw cr5, r19, r25
    fadds f14, f14, f16
    cmpw cr6, r18, r25
    bne+ at_801504F0
    li r21, 0x0
at_801504F0:
    fmadds f9, f2, f17, f14
    bne+ cr1, at_801504FC
    li r20, 0x0
at_801504FC:
    bne+ cr5, at_80150504
    li r19, 0x0
at_80150504:
    stfsx f9, r17, r12
    fnmsubs f14, f2, f9, f17
    addi r12, r12, 0x4
    bne+ cr6, at_80150518
    li r18, 0x0
at_80150518:
    lfsx f17, r17, r11
    cmpw cr5, r12, r24
    addi r11, r11, 0x4
    cmpw cr6, r11, r24
    bne+ cr5, at_80150530
    li r12, 0x0
at_80150530:
    bne+ cr6, at_80150538
    li r11, 0x0
at_80150538:
    fmuls f14, f14, f6
    fmadds f14, f11, f7, f14
    mulli r31, r5, 0x28
    fmadds f9, f2, f18, f14
    fmr f7, f14
    addi r29, r4, 0x78
    add r29, r29, r31
    stfsx f9, r6, r10
    fnmsubs f14, f2, f9, f18
    fmuls f8, f4, f12
    lfsx f18, r6, r9
    addi r10, r10, 0x4
    addi r9, r9, 0x4
    fmadds f14, f3, f14, f8
    cmpw cr5, r10, r23
    cmpw cr6, r9, r23
    fctiwz f14, f14
    bne+ cr5, at_80150584
    li r10, 0x0
at_80150584:
    bne+ cr6, at_8015058C
    li r9, 0x0
at_8015058C:
    addi r30, r4, 0x0
    add r30, r30, r31
    stfiwx f14, r0, r3
    stw r21, 0x0(r29)
    stw r20, 0x4(r29)
    stw r19, 0x14(r29)
    stw r18, 0x18(r29)
    addi r3, r3, 0x4
    stfs f15, 0x10(r29)
    stfs f16, 0x24(r29)
    slwi r31, r5, 2
    add r31, r31, r4
    addi r5, r5, 0x1
    stw r12, 0x0(r30)
    stw r11, 0x4(r30)
    stw r10, 0x14(r30)
    stw r9, 0x18(r30)
    cmpwi r5, 0x3
    stfs f17, 0x10(r30)
    stfs f18, 0x24(r30)
    stfs f7, 0x10c(r31)
    stw r28, 0x130(r31)
    bne at_801502B8
    lfd f14, 0x58(r1)
    lfd f15, 0x60(r1)
    lfd f16, 0x68(r1)
    lfd f17, 0x70(r1)
    lfd f18, 0x78(r1)
    lfd f19, 0x80(r1)
    lfd f20, 0x88(r1)
    lmw r17, 0x8(r1)
    addi r1, r1, 0x90
    blr
}

// 0x80150610: free the delay lines
// Name from the official library, identified by use; not in the PS2 symbols.
void ReverbSTDFree(Reverb* reverb) {
    u8 i;
    for (i = 0; i < 6; i++)
        DeleteDelay(&reverb->allPass[i]);
    for (i = 0; i < 6; i++)
        DeleteDelay(&reverb->comb[i]);
    if (reverb->preDelayTime) {
        for (i = 0; i < 3; i++)
            lbl_803201BC(reverb->preDelayLine[i]);
    }
}

// 0x8015070C: create the effect
// Name from the official library, identified by use; not in the PS2 symbols.
int AXFXReverbStdInit(ReverbEffect* effect) {
    int result;
    int enabled = OSDisableInterrupts();
    effect->disabled = 0;
    result = ReverbSTDCreate(&effect->reverb, effect->coloration, effect->time, effect->mix, effect->damping,
                             effect->preDelay);
    OSRestoreInterrupts(enabled);
    return result;
}

// 0x80150778: remove the effect
// Name from the official library, identified by use; not in the PS2 symbols.
int AXFXReverbStdShutdown(ReverbEffect* effect) {
    int enabled = OSDisableInterrupts();
    ReverbSTDFree(&effect->reverb);
    OSRestoreInterrupts(enabled);
    return 1;
}

// 0x801507C4: apply changed settings
// Name from the official library, identified by use; not in the PS2 symbols.
int AXFXReverbStdSettings(ReverbEffect* effect) {
    int enabled = OSDisableInterrupts();
    effect->disabled = 1;
    ReverbSTDModify(&effect->reverb, effect->coloration, effect->time, effect->mix, effect->damping, effect->preDelay);
    effect->disabled = 0;
    OSRestoreInterrupts(enabled);
    return 1;
}

// 0x80150834: auxiliary bus callback
// Name from the official library, identified by use; not in the PS2 symbols.
void AXFXReverbStdCallback(EffectBuffers* buffers, ReverbEffect* effect) {
    if (effect->disabled == 0)
        HandleReverb(buffers->samples, &effect->reverb);
}
}
