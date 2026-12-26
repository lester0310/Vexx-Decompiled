// Vexx (GJXP51) - Dolphin SDK: THP audio decoder (4-bit ADPCM to 16-bit samples)
// Range: 0x80220930 - 0x80220E60
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.
#include "game/platform_dolphin_sdk_types.hpp"

struct THPAudioRecordHeader {
    u32 offsetNextChannel;  // 0: size of one channel; 0 when mono
    u32 sampleSize;         // 4: samples per channel
    s16 coefs[2][8][2];     // 8: by channel and predictor
    s16 history[2][2];      // 72: last two samples of each channel
};

struct THPAudioDecodeInfo {
    u8* encodeData;
    u32 offsetNibbles;
    u8 predictor;
    u8 scale;
    s16 yn1;
    s16 yn2;
};

extern "C" {
u32 THPAudioDecode(s16* audioBuffer, u8* audioFrame, s32 flag);
s32 __THPAudioGetNewSample(THPAudioDecodeInfo* info);
void __THPAudioInitialize(THPAudioDecodeInfo* info, u8* data);

// Name from the official library, identified by use; not in the PS2 symbols.
u32 THPAudioDecode(s16* audioBuffer, u8* audioFrame, s32 flag) {
    THPAudioRecordHeader* header;
    THPAudioDecodeInfo info;
    u8 *left, *right;
    s16 *leftOut, *rightOut;
    s16 yn1, yn2;
    s32 i, step;
    s32 sample;
    s64 yn;

    if (!audioBuffer || !audioFrame)
        return 0;

    header = (THPAudioRecordHeader*)audioFrame;
    left = audioFrame + sizeof(THPAudioRecordHeader);
    right = left + header->offsetNextChannel;

    if (flag == 1) {
        rightOut = audioBuffer;
        leftOut = audioBuffer + header->sampleSize;
        step = 1;
    } else {
        rightOut = audioBuffer;
        leftOut = audioBuffer + 1;
        step = 2;
    }

    if (header->offsetNextChannel == 0) {
        __THPAudioInitialize(&info, left);
        yn1 = header->history[0][0];
        yn2 = header->history[0][1];
        for (i = 0; i < header->sampleSize; i++) {
            sample = __THPAudioGetNewSample(&info);
            yn = header->coefs[0][info.predictor][1] * yn2;
            yn += header->coefs[0][info.predictor][0] * yn1;
            yn += (sample << info.scale) << 11;
            yn <<= 5;
            if ((u16)(yn & 0xFFFF) > 0x8000)
                yn += 0x10000;
            else if ((u16)(yn & 0xFFFF) == 0x8000 && (yn & 0x10000))
                yn += 0x10000;
            if (yn > 0x7FFFFFFFLL)
                yn = 0x7FFFFFFFLL;
            if (yn < -0x80000000LL)
                yn = -0x80000000LL;
            *leftOut = (s16)(yn >> 16);
            leftOut += step;
            *rightOut = (s16)(yn >> 16);
            rightOut += step;
            yn2 = yn1;
            yn1 = (s16)(yn >> 16);
        }
    } else {
        __THPAudioInitialize(&info, left);
        yn1 = header->history[0][0];
        yn2 = header->history[0][1];
        for (i = 0; i < header->sampleSize; i++) {
            sample = __THPAudioGetNewSample(&info);
            yn = header->coefs[0][info.predictor][1] * yn2;
            yn += header->coefs[0][info.predictor][0] * yn1;
            yn += (sample << info.scale) << 11;
            yn <<= 5;
            if ((u16)(yn & 0xFFFF) > 0x8000)
                yn += 0x10000;
            else if ((u16)(yn & 0xFFFF) == 0x8000 && (yn & 0x10000))
                yn += 0x10000;
            if (yn > 0x7FFFFFFFLL)
                yn = 0x7FFFFFFFLL;
            if (yn < -0x80000000LL)
                yn = -0x80000000LL;
            *leftOut = (s16)(yn >> 16);
            leftOut += step;
            yn2 = yn1;
            yn1 = (s16)(yn >> 16);
        }
        __THPAudioInitialize(&info, right);
        yn1 = header->history[1][0];
        yn2 = header->history[1][1];
        for (i = 0; i < header->sampleSize; i++) {
            sample = __THPAudioGetNewSample(&info);
            yn = header->coefs[1][info.predictor][1] * yn2;
            yn += header->coefs[1][info.predictor][0] * yn1;
            yn += (sample << info.scale) << 11;
            yn <<= 5;
            if ((u16)(yn & 0xFFFF) > 0x8000)
                yn += 0x10000;
            else if ((u16)(yn & 0xFFFF) == 0x8000 && (yn & 0x10000))
                yn += 0x10000;
            if (yn > 0x7FFFFFFFLL)
                yn = 0x7FFFFFFFLL;
            if (yn < -0x80000000LL)
                yn = -0x80000000LL;
            *rightOut = (s16)(yn >> 16);
            rightOut += step;
            yn2 = yn1;
            yn1 = (s16)(yn >> 16);
        }
    }
    return header->sampleSize;
}

// Name from the official library, identified by use; not in the PS2 symbols.
s32 __THPAudioGetNewSample(THPAudioDecodeInfo* info) {
    s32 sample;

    if (!(info->offsetNibbles & 15)) {
        info->predictor = (u8)((*info->encodeData & 0x70) >> 4);
        info->scale = (u8)(*info->encodeData & 15);
        info->encodeData++;
        info->offsetNibbles += 2;
    }
    if (info->offsetNibbles & 1) {
        sample = (s32)((*info->encodeData & 15) << 28) >> 28;
        info->encodeData++;
    } else {
        sample = (s32)((*info->encodeData & 0xF0) << 24) >> 28;
    }
    info->offsetNibbles++;
    return sample;
}

// Name from the official library, identified by use; not in the PS2 symbols.
void __THPAudioInitialize(THPAudioDecodeInfo* info, u8* data) {
    info->encodeData = data;
    info->offsetNibbles = 2;
    info->predictor = (u8)((*info->encodeData & 0x70) >> 4);
    info->scale = (u8)(*info->encodeData & 15);
    info->encodeData++;
}
}
