// Vexx (GJXP51) - Dolphin SDK: audio mixer voices
// Range: 0x800191A8 - 0x8001A218
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.

#include "game/platform_ax_types.hpp"

extern "C" {
// What each part of a voice costs the DSP
static u32 rateCycles[5] = {3576, 3960, 5304, 6648, 6648};
static u32 mainMixCycles[16] = {0, 760, 760, 1470, 760, 1520, 1520, 2230, 0, 1265, 1265, 2470, 1265, 2530, 2530, 3735};
static u32 auxiliaryMixCycles[32] = {
    0, 760,  760,  1470, 0,   1265, 1265, 2470, 760,  1520, 1520, 2230, 760,  2025, 2025, 3230,
    0, 760,  760,  1470, 0,   1265, 1265, 2470, 1265, 2025, 2025, 2735, 1265, 2530, 2530, 3735};

enum {
    CHANGE_RATE_TYPE = 1 << 0,
    CHANGE_MIXER = 1 << 1,
    CHANGE_STATE = 1 << 2,
    CHANGE_TYPE = 1 << 3,
    CHANGE_MIX = 1 << 4,
    CHANGE_DELAY = 1 << 5,
    CHANGE_DELAY_TARGET = 1 << 6,
    CHANGE_UPDATE = 1 << 7,
    CHANGE_RESIDUE = 1 << 8,
    CHANGE_ENVELOPE = 1 << 9,
    CHANGE_ENVELOPE_STEP = 1 << 10,
    CHANGE_FILTER = 1 << 11,
    CHANGE_ADDRESS = 1 << 12,
    CHANGE_LOOPS = 1 << 13,
    CHANGE_LOOP_ADDRESS = 1 << 14,
    CHANGE_END_ADDRESS = 1 << 15,
    CHANGE_CURRENT_ADDRESS = 1 << 16,
    CHANGE_ADPCM = 1 << 17,
    CHANGE_RATE = 1 << 18,
    CHANGE_RATIO = 1 << 19,
    CHANGE_ADPCM_LOOP = 1 << 20,
    CHANGE_ALL = 1U << 31
};
enum { STATE_STOPPED = 0, STATE_RUNNING = 1 };
enum { FORMAT_ADPCM = 0, FORMAT_PCM16 = 10, FORMAT_PCM8 = 25 };
enum { RATE_NONE = 2 };

static VoiceBlock blocks[VOICE_COUNT] __attribute__((aligned(32)));
static u32 delays[VOICE_COUNT][16] __attribute__((aligned(32)));
static u16 updates[VOICE_COUNT][128] __attribute__((aligned(32)));
static Voice voices[VOICE_COUNT];
static u32 maximumCycles;
static u32 usedCycles;
static u32 voiceCount;

// 0x800191A8
// Name from the official library, identified by use; not in the PS2 symbols.
u32 __AXGetNumVoices() { return voiceCount; }

// 0x800191B0: exchange a voice with the DSP
// Name from the official library, identified by use; not in the PS2 symbols.
void __AXServiceVPB(Voice* voice) {
    VoiceBlock* to;
    VoiceBlock* from;
    u32 changes;
    u32* delay;
    voiceCount++;
    from = &voice->block;
    to = &blocks[voice->index];
    changes = voice->changes;
    if (changes == 0) {
        from->state = to->state;
        from->envelope.volume = to->envelope.volume;
        from->address.currentHigh = to->address.currentHigh;
        from->address.currentLow = to->address.currentLow;
        return;
    }
    if (changes & CHANGE_ALL) {
        u32* source;
        u32* target;
        u32 count;
        source = (u32*)from;
        target = (u32*)to;
        target[0] = source[0];
        target[1] = source[1];
        target[2] = source[2];
        target[3] = source[3];
        target[4] = source[4];
        target[5] = source[5];
        target[6] = source[6];
        target[7] = source[7];
        target[8] = source[8];
        target[9] = source[9];
        target[10] = source[10];
        target[11] = source[11];
        target[12] = source[12];
        target[13] = source[13];
        target[14] = source[14];
        target[15] = source[15];
        target[16] = source[16];
        target[17] = source[17];
        target[18] = source[18];
        target[19] = source[19];
        target[20] = source[20];
        target[21] = source[21];
        target[22] = source[22];
        target[23] = source[23];
        target[24] = source[24];
        target[25] = source[25];
        target[26] = source[26];
        target[27] = source[27];
        target[28] = source[28];
        target[29] = source[29];
        target[30] = source[30];
        target[31] = source[31];
        target[32] = source[32];
        target[33] = source[33];
        target[34] = source[34];
        target[35] = source[35];
        target[36] = source[36];
        target[37] = source[37];
        target[38] = source[38];
        target[39] = source[39];
        target[40] = source[40];
        target[41] = source[41];
        target[42] = source[42];
        target[43] = source[43];
        target[44] = source[44];
        target[45] = source[45];
        target[46] = source[46];
        target[47] = source[47];
        target[48] = source[48];
        target[49] = source[49];
        target[50] = source[50];
        target[51] = source[51];
        if (voice->updateCount) {
            u32* update;
            u32* waiting;
            waiting = (u32*)voice->updateData;
            update = (u32*)updates[voice->index];
            for (count = voice->updateCount; count; count--)
                *waiting++ = *update++;
        }
        return;
    }
    if (changes & CHANGE_RATE_TYPE) {
        to->rateType = from->rateType;
        to->filterSelect = from->filterSelect;
    }
    if (changes & CHANGE_MIXER) {
        to->mixerControl = from->mixerControl;
    }
    if (changes & CHANGE_STATE) {
        to->state = from->state;
    } else {
        from->state = to->state;
    }
    if (changes & CHANGE_TYPE) {
        to->type = from->type;
    }
    if (changes & CHANGE_MIX) {
        to->mix.volumes[0] = from->mix.volumes[0];
        to->mix.volumes[1] = from->mix.volumes[1];
        to->mix.volumes[2] = from->mix.volumes[2];
        to->mix.volumes[3] = from->mix.volumes[3];
        to->mix.volumes[4] = from->mix.volumes[4];
        to->mix.volumes[5] = from->mix.volumes[5];
        to->mix.volumes[6] = from->mix.volumes[6];
        to->mix.volumes[7] = from->mix.volumes[7];
        to->mix.volumes[8] = from->mix.volumes[8];
        to->mix.volumes[9] = from->mix.volumes[9];
        to->mix.volumes[10] = from->mix.volumes[10];
        to->mix.volumes[11] = from->mix.volumes[11];
        to->mix.volumes[12] = from->mix.volumes[12];
        to->mix.volumes[13] = from->mix.volumes[13];
        to->mix.volumes[14] = from->mix.volumes[14];
        to->mix.volumes[15] = from->mix.volumes[15];
        to->mix.volumes[16] = from->mix.volumes[16];
        to->mix.volumes[17] = from->mix.volumes[17];
    }
    if (changes & CHANGE_DELAY_TARGET) {
        to->delay.targetLeft = from->delay.targetLeft;
        to->delay.targetRight = from->delay.targetRight;
    } else if (changes & CHANGE_DELAY) {
        to->delay.enabled = from->delay.enabled;
        to->delay.bufferHigh = from->delay.bufferHigh;
        to->delay.bufferLow = from->delay.bufferLow;
        to->delay.shiftLeft = from->delay.shiftLeft;
        to->delay.shiftRight = from->delay.shiftRight;
        to->delay.targetLeft = from->delay.targetLeft;
        to->delay.targetRight = from->delay.targetRight;
        delay = voice->delayBuffer;
        *delay++ = 0;
        *delay++ = 0;
        *delay++ = 0;
        *delay++ = 0;
        *delay++ = 0;
        *delay++ = 0;
        *delay++ = 0;
        *delay++ = 0;
        *delay++ = 0;
        *delay++ = 0;
        *delay++ = 0;
        *delay++ = 0;
        *delay++ = 0;
        *delay++ = 0;
        *delay++ = 0;
        *delay++ = 0;
    }
    if (changes & CHANGE_UPDATE) {
        to->update.counts[0] = from->update.counts[0];
        to->update.counts[1] = from->update.counts[1];
        to->update.counts[2] = from->update.counts[2];
        to->update.counts[3] = from->update.counts[3];
        to->update.counts[4] = from->update.counts[4];
        if (voice->updateCount) {
            u32* source;
            u32* target;
            u32 count;
            source = (u32*)voice->updateData;
            target = (u32*)updates[voice->index];
            for (count = voice->updateCount; count; count--)
                *target++ = *source++;
        }
    }
    if (changes & CHANGE_RESIDUE) {
        to->residue[0] = from->residue[0];
        to->residue[1] = from->residue[1];
        to->residue[2] = from->residue[2];
        to->residue[3] = from->residue[3];
        to->residue[4] = from->residue[4];
        to->residue[5] = from->residue[5];
        to->residue[6] = from->residue[6];
        to->residue[7] = from->residue[7];
        to->residue[8] = from->residue[8];
    }
    if (changes & CHANGE_ENVELOPE_STEP) {
        from->envelope.volume = to->envelope.volume;
        to->envelope.step = from->envelope.step;
    } else if (changes & CHANGE_ENVELOPE) {
        to->envelope.volume = from->envelope.volume;
        to->envelope.step = from->envelope.step;
    }
    if (changes & CHANGE_FILTER) {
        to->filter.count = from->filter.count;
        to->filter.coefficientsHigh = from->filter.coefficientsHigh;
        to->filter.coefficientsLow = from->filter.coefficientsLow;
    }
    if (changes & (CHANGE_LOOPS | CHANGE_LOOP_ADDRESS | CHANGE_END_ADDRESS | CHANGE_CURRENT_ADDRESS)) {
        if (changes & CHANGE_LOOPS)
            to->address.loops = from->address.loops;
        if (changes & CHANGE_LOOP_ADDRESS)
            *(u32*)&to->address.loopHigh = *(u32*)&from->address.loopHigh;
        if (changes & CHANGE_END_ADDRESS)
            *(u32*)&to->address.endHigh = *(u32*)&from->address.endHigh;
        if (changes & CHANGE_CURRENT_ADDRESS)
            *(u32*)&to->address.currentHigh = *(u32*)&from->address.currentHigh;
    } else if (changes & CHANGE_ADDRESS) {
        *(u32*)&to->address.loops = *(u32*)&from->address.loops;
        *(u32*)&to->address.loopHigh = *(u32*)&from->address.loopHigh;
        *(u32*)&to->address.endHigh = *(u32*)&from->address.endHigh;
        *(u32*)&to->address.currentHigh = *(u32*)&from->address.currentHigh;
    } else {
        from->address.currentHigh = to->address.currentHigh;
        from->address.currentLow = to->address.currentLow;
    }
    if (changes & CHANGE_ADPCM) {
        *(u32*)&to->adpcm.coefficients[0][0] = *(u32*)&from->adpcm.coefficients[0][0];
        *(u32*)&to->adpcm.coefficients[1][0] = *(u32*)&from->adpcm.coefficients[1][0];
        *(u32*)&to->adpcm.coefficients[2][0] = *(u32*)&from->adpcm.coefficients[2][0];
        *(u32*)&to->adpcm.coefficients[3][0] = *(u32*)&from->adpcm.coefficients[3][0];
        *(u32*)&to->adpcm.coefficients[4][0] = *(u32*)&from->adpcm.coefficients[4][0];
        *(u32*)&to->adpcm.coefficients[5][0] = *(u32*)&from->adpcm.coefficients[5][0];
        *(u32*)&to->adpcm.coefficients[6][0] = *(u32*)&from->adpcm.coefficients[6][0];
        *(u32*)&to->adpcm.coefficients[7][0] = *(u32*)&from->adpcm.coefficients[7][0];
        *(u32*)&to->adpcm.gain = *(u32*)&from->adpcm.gain;
        *(u32*)&to->adpcm.previous1 = *(u32*)&from->adpcm.previous1;
    }
    if (changes & CHANGE_RATIO) {
        to->rate.ratioHigh = from->rate.ratioHigh;
        to->rate.ratioLow = from->rate.ratioLow;
    } else if (changes & CHANGE_RATE) {
        to->rate.ratioHigh = from->rate.ratioHigh;
        to->rate.ratioLow = from->rate.ratioLow;
        to->rate.fraction = from->rate.fraction;
        to->rate.samples[0] = from->rate.samples[0];
        to->rate.samples[1] = from->rate.samples[1];
        to->rate.samples[2] = from->rate.samples[2];
        to->rate.samples[3] = from->rate.samples[3];
    }
    if (changes & CHANGE_ADPCM_LOOP) {
        to->adpcmLoop.scale = from->adpcmLoop.scale;
        to->adpcmLoop.previous1 = from->adpcmLoop.previous1;
        to->adpcmLoop.previous2 = from->adpcmLoop.previous2;
    }
}

// 0x800198AC: prepare the voices for the next frame
// Name from the official library, identified by use; not in the PS2 symbols.
void __AXSyncPBs(u32 lostCycles) {
    u32 cycles;
    u32 priority;
    Voice* voice;
    VoiceBlock* block;
    voiceCount = 0;
    DCInvalidateRange(blocks, sizeof(blocks));
    DCInvalidateRange(delays, sizeof(delays));
    cycles = __AXGetCommandListCycles() + 43536 + lostCycles;
    for (priority = PRIORITY_COUNT - 1; priority; priority--) {
        for (voice = __AXGetStackHead(priority); voice; voice = voice->next) {
            if (voice->leavesResidue)
                __AXDepopVoice(&blocks[voice->index]);
            if (voice->block.state == STATE_RUNNING || voice->updateCount) {
                if (voice->block.rateType != RATE_NONE)
                    cycles += rateCycles[voice->block.rate.ratioHigh];
                cycles += mainMixCycles[voice->block.mixerControl & 15] +
                          auxiliaryMixCycles[(voice->block.mixerControl >> 4) & 31] +
                          auxiliaryMixCycles[(voice->block.mixerControl >> 9) & 31] + 140;
                if (maximumCycles > cycles) {
                    __AXServiceVPB(voice);
                } else {
                    if ((block = &blocks[voice->index])->state == STATE_RUNNING)
                        __AXDepopVoice(block);
                    block->update.counts[0] = block->update.counts[1] = block->update.counts[2] = block->update.counts[3] = block->update.counts[4] = 0;
                    voice->block.state = block->state = STATE_STOPPED;
                    __AXPushCallbackStack(voice);
                }
            } else {
                __AXServiceVPB(voice);
            }
            voice->changes = 0;
            voice->leavesResidue = 0;
            voice->updateCount = 0;
            voice->updateTime = 0;
            voice->updateWrite = voice->updateData;
        }
    }
    usedCycles = cycles;
    for (voice = __AXGetStackHead(0); voice; voice = voice->next) {
        if (voice->leavesResidue)
            __AXDepopVoice(&blocks[voice->index]);
        voice->leavesResidue = 0;
        blocks[voice->index].update.counts[4] = 0;
        blocks[voice->index].update.counts[3] = 0;
        blocks[voice->index].update.counts[2] = 0;
        blocks[voice->index].update.counts[1] = 0;
        blocks[voice->index].update.counts[0] = 0;
        blocks[voice->index].state = STATE_STOPPED;
    }
    DCFlushRange(blocks, sizeof(blocks));
    DCFlushRange(delays, sizeof(delays));
    DCFlushRange(updates, sizeof(updates));
}

// 0x80019B14
// Name from the official library, identified by use; not in the PS2 symbols.
u32 __AXGetPBs() { return (u32)blocks; }

// 0x80019B20: default state of a voice
// Name from the official library, identified by use; not in the PS2 symbols.
void __AXSetPBDefault(Voice* voice) {
    voice->block.state = STATE_STOPPED;
    voice->block.delay.enabled = 0;
    voice->changes = CHANGE_STATE | CHANGE_DELAY | CHANGE_UPDATE;
    voice->updateCount = 0;
    voice->updateTime = 0;
    voice->updateWrite = voice->updateData;
    voice->block.update.counts[0] = voice->block.update.counts[1] = voice->block.update.counts[2] = voice->block.update.counts[3] = voice->block.update.counts[4] = 0;
}

// 0x80019B5C
// Name from the official library, identified by use; not in the PS2 symbols.
void __AXVPBInit() {
    u32 i;
    u32* word;
    VoiceBlock* block;
    u32* delay;
    u16* update;
    Voice* voice;
    maximumCycles = *(u32*)0x800000F8 / 400;
    usedCycles = 0;
    word = (u32*)blocks;
    for (i = sizeof(blocks) / 4; i; i--)
        *word++ = 0;
    word = (u32*)delays;
    for (i = sizeof(delays) / 4; i; i--)
        *word++ = 0;
    word = (u32*)voices;
    for (i = sizeof(voices) / 4; i; i--)
        *word++ = 0;
    for (i = 0; i < VOICE_COUNT; i++) {
        block = &blocks[i];
        delay = delays[i];
        update = updates[i];
        voice = &voices[i];
        voice->index = i;
        voice->updateWrite = voice->updateData;
        voice->delayBuffer = delay;
        __AXSetPBDefault(voice);
        if (i == VOICE_COUNT - 1) {
            block->nextHigh = block->nextLow = 0;
            voice->block.nextHigh = voice->block.nextLow = 0;
        } else {
            voice->block.nextHigh = (u16)((u32)(block + 1) >> 16);
            voice->block.nextLow = (u16)(u32)(block + 1);
            block->nextHigh = (u16)((u32)(block + 1) >> 16);
            block->nextLow = (u16)(u32)(block + 1);
        }
        voice->block.currentHigh = (u16)((u32)block >> 16);
        voice->block.currentLow = (u16)(u32)block;
        block->currentHigh = (u16)((u32)block >> 16);
        block->currentLow = (u16)(u32)block;
        voice->block.delay.bufferHigh = (u16)((u32)delay >> 16);
        voice->block.delay.bufferLow = (u16)(u32)delay;
        block->delay.bufferHigh = (u16)((u32)delay >> 16);
        block->delay.bufferLow = (u16)(u32)delay;
        voice->block.update.dataHigh = (u16)((u32)update >> 16);
        voice->block.update.dataLow = (u16)(u32)update;
        block->update.dataHigh = (u16)((u32)update >> 16);
        block->update.dataLow = (u16)(u32)update;
        voice->priority = 1;
        __AXPushFreeStack(voice);
    }
    DCFlushRange(blocks, sizeof(blocks));
}

// 0x80019D58
// Name from the official library, identified by use; not in the PS2 symbols.
void __AXVPBQuit() {}

// 0x80019D5C
// Name from the official library, identified by use; not in the PS2 symbols.
void AXSetVoiceSrcType(Voice* voice, int type) {
    int enabled;
    VoiceBlock* block;
    enabled = OSDisableInterrupts();
    block = &voice->block;
    switch (type) {
    case 0:
        block->rateType = 2;
        break;
    case 1:
        block->rateType = 1;
        break;
    case 2:
        block->rateType = 0;
        block->filterSelect = 0;
        break;
    case 3:
        block->rateType = 0;
        block->filterSelect = 1;
        break;
    case 4:
        block->rateType = 0;
        block->filterSelect = 2;
        break;
    }
    voice->changes |= CHANGE_RATE_TYPE;
    OSRestoreInterrupts(enabled);
}

// 0x80019E20
// Name from the official library, identified by use; not in the PS2 symbols.
void AXSetVoiceState(Voice* voice, u16 state) {
    int enabled;
    enabled = OSDisableInterrupts();
    voice->block.state = state;
    voice->changes |= CHANGE_STATE;
    if (state == STATE_STOPPED)
        voice->leavesResidue = 1;
    OSRestoreInterrupts(enabled);
}

// 0x80019E7C
// Name from the official library, identified by use; not in the PS2 symbols.
void AXSetVoiceType(Voice* voice, u16 type) {
    int enabled;
    enabled = OSDisableInterrupts();
    voice->block.type = type;
    voice->changes |= CHANGE_TYPE;
    OSRestoreInterrupts(enabled);
}

// 0x80019EC8: samples to play
// Name from the official library, identified by use; not in the PS2 symbols.
void AXSetVoiceAddr(Voice* voice, VoiceAddress* address) {
    u32* from;
    u32* to;
    int enabled;
    from = (u32*)address;
    to = (u32*)&voice->block.address;
    enabled = OSDisableInterrupts();
    to[0] = from[0];
    to[1] = from[1];
    to[2] = from[2];
    to[3] = from[3];
    switch (address->format) {
    case FORMAT_ADPCM:
        break;
    case FORMAT_PCM16:
        to[4] = 0;
        to[5] = 0;
        to[6] = 0;
        to[7] = 0;
        to[8] = 0;
        to[9] = 0;
        to[10] = 0;
        to[11] = 0;
        to[12] = 0x08000000;
        to[13] = 0;
        break;
    case FORMAT_PCM8:
        to[4] = 0;
        to[5] = 0;
        to[6] = 0;
        to[7] = 0;
        to[8] = 0;
        to[9] = 0;
        to[10] = 0;
        to[11] = 0;
        to[12] = 0x01000000;
        to[13] = 0;
        break;
    }
    voice->changes &= ~(CHANGE_LOOPS | CHANGE_LOOP_ADDRESS | CHANGE_END_ADDRESS | CHANGE_CURRENT_ADDRESS);
    voice->changes |= CHANGE_ADDRESS | CHANGE_ADPCM;
    OSRestoreInterrupts(enabled);
}

// 0x80019FD8
// Name from the official library, identified by use; not in the PS2 symbols.
void AXSetVoiceAdpcm(Voice* voice, VoiceAdpcm* adpcm) {
    u32* from;
    u32* to;
    int enabled;
    from = (u32*)adpcm;
    to = (u32*)&voice->block.adpcm;
    enabled = OSDisableInterrupts();
    *to++ = *from++;
    *to++ = *from++;
    *to++ = *from++;
    *to++ = *from++;
    *to++ = *from++;
    *to++ = *from++;
    *to++ = *from++;
    *to++ = *from++;
    *to++ = *from++;
    *to++ = *from++;
    voice->changes |= CHANGE_ADPCM;
    OSRestoreInterrupts(enabled);
}

// 0x8001A07C
// Name from the official library, identified by use; not in the PS2 symbols.
void AXSetVoiceSrc(Voice* voice, VoiceRate* rate) {
    u16* from;
    u16* to;
    int enabled;
    from = (u16*)rate;
    to = (u16*)&voice->block.rate;
    enabled = OSDisableInterrupts();
    *to++ = *from++;
    *to++ = *from++;
    *to++ = *from++;
    *to++ = *from++;
    *to++ = *from++;
    *to++ = *from++;
    *to++ = *from++;
    voice->changes &= ~CHANGE_RATIO;
    voice->changes |= CHANGE_RATE;
    OSRestoreInterrupts(enabled);
}

// 0x8001A114
// Name from the official library, identified by use; not in the PS2 symbols.
void AXSetVoiceSrcRatio(Voice* voice, float ratio) {
    u32 value;
    int enabled;
    enabled = OSDisableInterrupts();
    ratio = 65536.0f * ratio;
    value = (u32)ratio;
    if ((u32)ratio > 0x40000)
        value = 0x40000;
    voice->block.rate.ratioHigh = (u16)(value >> 16);
    voice->block.rate.ratioLow = (u16)value;
    voice->changes |= CHANGE_RATIO;
    OSRestoreInterrupts(enabled);
}

// 0x8001A1AC
// Name from the official library, identified by use; not in the PS2 symbols.
void AXSetVoiceAdpcmLoop(Voice* voice, VoiceAdpcmLoop* loop) {
    u16* from;
    u16* to;
    int enabled;
    from = (u16*)loop;
    to = (u16*)&voice->block.adpcmLoop;
    enabled = OSDisableInterrupts();
    *to++ = *from++;
    *to++ = *from++;
    *to++ = *from++;
    voice->changes |= CHANGE_ADPCM_LOOP;
    OSRestoreInterrupts(enabled);
}
}
