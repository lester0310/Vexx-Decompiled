// Vexx (GJXP51): the THP movie player
// Range: 0x802059C8 - 0x80207100. Owns .rodata 0x80289698-0x802896B8.
// A source file of its own in the original: its constants begin at a multiple of 8, after padding. The file name is INFERRED.
#include "game/enemies_world_combat_tail_types.hpp"

// The original tools aligned each data section to 8 bytes, ours only to 4; the attribute gives the retail address. A port can drop it.
// Volume curve
u16 lbl_802A7FD8[128] __attribute__((aligned(8))) = {
    0, 2, 8, 18, 32, 50, 73, 99, 130, 164, 203, 245, 292, 343, 398, 457,
    520, 587, 658, 733, 812, 895, 983, 1074, 1170, 1269, 1373, 1481, 1592, 1708, 1828, 1952,
    2080, 2212, 2348, 2488, 2632, 2781, 2933, 3090, 3250, 3415, 3583, 3756, 3933, 4114, 4298, 4487,
    4680, 4877, 5079, 5284, 5493, 5706, 5924, 6145, 6371, 6600, 6834, 7072, 7313, 7559, 7809, 8063,
    8321, 8583, 8849, 9119, 9394, 9672, 9954, 10241, 10531, 10826, 11125, 11427, 11734, 12045, 12360, 12679,
    13002, 13329, 13660, 13995, 14335, 14678, 15025, 15377, 15732, 16092, 16456, 16823, 17195, 17571, 17951, 18335,
    18723, 19115, 19511, 19911, 20316, 20724, 21136, 21553, 21974, 22398, 22827, 23260, 23696, 24137, 24582, 25031,
    25484, 25941, 26402, 26868, 27337, 27810, 28288, 28769, 29255, 29744, 30238, 30736, 31238, 31744, 32254, 32768,
};
int s_THPInitialized = 0;          // THPPlayer is initialized
AIDCallback s_pOldAIDCallback = 0;  // the sound callback before
int lbl_802A80E0 = 0;          // sound system
int lbl_802A80E4 = 0;          // file
char lbl_802A80E8[4] = "mmc";  // no code of the game reads it

THPPlayer lbl_8031ED80;                                      // g_Player
u8 s_THPReadBuffer[64] __attribute__((aligned(32)));            // the last bytes that were read
short s_THPSoundBuffers[2][320] __attribute__((aligned(32)));     // sound buffers
int s_THPSoundBufferIndex;                                            // the sound buffer in use
short* lbl_8031F464;                                         // the last sound buffer. INFERRED
short* lbl_8031F468;                                         // the one before it. INFERRED

// 0x802059C8 (308 bytes)
// Name INFERRED (not recovered): describes what the code does.
int THPPlayerInit(int audioSystem) {
    memset_(&g_Player, 0, sizeof(THPPlayer));
    LCEnable();
    if (!THPInit())
        return 0;
    int level = OSDisableInterrupts();
    lbl_802A80E0 = audioSystem;
    s_THPSoundBufferIndex = 0;
    lbl_8031F464 = 0;
    lbl_8031F468 = 0;
    s_pOldAIDCallback = AIRegisterDMACallback(THPPlayerSoundCallback);
    if (s_pOldAIDCallback == 0 && lbl_802A80E0 != 0) {
        AIRegisterDMACallback(0);
        OSRestoreInterrupts(level);
        return 0;
    }
    OSRestoreInterrupts(level);
    if (lbl_802A80E0 == 0) {
        memset_(s_THPSoundBuffers, 0, sizeof(s_THPSoundBuffers));
        DCFlushRange(s_THPSoundBuffers, sizeof(s_THPSoundBuffers));
        AIInitDMA(s_THPSoundBuffers[s_THPSoundBufferIndex], 640);
        AIStartDMA();
    }
    s_THPInitialized = 1;
    return 1;
}

static inline int SeekFile(int file, int offset, int origin) { return _STDIO_Seek(file, offset, origin); }
static inline int ReadFile(void* to, int size, int count, int file) {
    return _STDIO_Read(file, to, size * count) / size;
}

// 0x80205AFC (1096 bytes)
// Name INFERRED (not recovered): describes what the code does.
int THPPlayerOpen(const char* name) {
    if (!s_THPInitialized)
        return 0;
    if (g_Player.open)
        return 0;
    memset_(&g_Player.video, 0, sizeof(THPVideoInfo));
    memset_(&g_Player.audio, 0, sizeof(THPAudioInfo));
    lbl_802A80E4 = _STDIO_Open(name, "rb");
    if (!lbl_802A80E4)
        return 0;
    SeekFile(lbl_802A80E4, 0, 0);
    if (ReadFile(s_THPReadBuffer, 64, 1, lbl_802A80E4) < 0) {
        _STDIO_Close(lbl_802A80E4);
        lbl_802A80E4 = 0;
        return 0;
    }
    g_Player.header = *(THPHeader*)s_THPReadBuffer;
    if (strcmp_(g_Player.header.magic, "THP") != 0) {
        _STDIO_Close(lbl_802A80E4);
        lbl_802A80E4 = 0;
        return 0;
    }
    if (g_Player.header.version != 0x11000) {
        _STDIO_Close(lbl_802A80E4);
        lbl_802A80E4 = 0;
        return 0;
    }
    int offset = g_Player.header.componentInfoOffset;
    SeekFile(lbl_802A80E4, offset, 0);
    if (ReadFile(s_THPReadBuffer, 32, 1, lbl_802A80E4) < 0) {
        _STDIO_Close(lbl_802A80E4);
        lbl_802A80E4 = 0;
        return 0;
    }
    g_Player.components = *(THPFrameComponents*)s_THPReadBuffer;
    g_Player.audioExists = 0;
    offset += sizeof(THPFrameComponents);
    for (int i = 0; i < (int)g_Player.components.count; ++i) {
        switch (g_Player.components.type[i]) {
        case 0:
            SeekFile(lbl_802A80E4, offset, 0);
            if (ReadFile(s_THPReadBuffer, 32, 1, lbl_802A80E4) < 0) {
                _STDIO_Close(lbl_802A80E4);
                lbl_802A80E4 = 0;
                return 0;
            }
            g_Player.video = *(THPVideoInfo*)s_THPReadBuffer;
            offset += sizeof(THPVideoInfo);
            break;
        case 1:
            SeekFile(lbl_802A80E4, offset, 0);
            if (ReadFile(s_THPReadBuffer, 32, 1, lbl_802A80E4) < 0) {
                _STDIO_Close(lbl_802A80E4);
                lbl_802A80E4 = 0;
                return 0;
            }
            g_Player.audio = *(THPAudioInfo*)s_THPReadBuffer;
            g_Player.audioExists = 1;
            offset += sizeof(THPAudioInfo);
            break;
        default:
            return 0;
        }
    }
    if (!DVDOpen(name, &g_Player.file)) {
        _STDIO_Close(lbl_802A80E4);
        lbl_802A80E4 = 0;
        return 0;
    }
    g_Player.currentOffset = g_Player.header.movieDataOffset;
    g_Player.readSize = g_Player.header.firstFrameSize;
    g_Player.readIndex = 0;
    g_Player.readFrames = 0;
    g_Player.dvdError = 0;
    g_Player.decodeIndex = 0;
    g_Player.audioDecodeIndex = 0;
    g_Player.audioOutputIndex = 0;
    g_Player.preFetchState = 0;
    g_Player.audioState = 0;
    g_Player.isLoop = 0;
    g_Player.textureFrame = -1;
    g_Player.open = 1;
    g_Player.targetVolume = g_Player.volume = 127.0f;
    g_Player.rampCount = 0;
    return 1;
}

// 0x80205F44 (172 bytes)
// Name INFERRED (not recovered): describes what the code does.
int THPPlayerClose() {
    if (g_Player.open && g_Player.preFetchState == 0) {
        if (g_Player.audioExists) {
            if (g_Player.audioState == 1)
                return 0;
        } else {
            g_Player.audioState = 0;
        }
        if (g_Player.isReading == 0) {
            g_Player.open = 0;
            DVDClose(&g_Player.file);
            _STDIO_Close(lbl_802A80E4);
            lbl_802A80E4 = 0;
            return 1;
        }
    }
    return 0;
}

static inline uint Align32(uint size) { return (size + 31) & ~31; }

// 0x80205FF0 (136 bytes)
// Name INFERRED (not recovered): describes what the code does.
int THPPlayerMemorySize() {
    if (g_Player.open) {
        uint size = Align32(g_Player.header.bufferSize) * 10;
        size += Align32(g_Player.video.width * g_Player.video.height);
        size += Align32(g_Player.video.width * g_Player.video.height / 4);
        size += Align32(g_Player.video.width * g_Player.video.height / 4);
        if (g_Player.audioExists)
            size += Align32(g_Player.header.audioMaxSamples * 4) * 3;
        return size + 4096;
    }
    return 0;
}

// 0x80206078 (336 bytes)
// Name INFERRED (not recovered): describes what the code does.
int THPPlayerSetBuffer(u8* memory) {
    if (g_Player.open && g_Player.preFetchState == 0) {
        if (g_Player.audioState == 1)
            return 0;
        uint size = g_Player.video.width * g_Player.video.height;
        uint sizeY = Align32(size);
        uint sizeUV = Align32(size / 4);
        u8* p = memory;
        g_Player.textureY = p;
        DCInvalidateRange(p, sizeY);
        p += sizeY;
        g_Player.textureU = p;
        DCInvalidateRange(p, sizeUV);
        p += sizeUV;
        g_Player.textureV = p;
        DCInvalidateRange(p, sizeUV);
        p += sizeUV;
        for (uint i = 0; i < 10; ++i) {
            g_Player.readBuffers[i].data = p;
            p += Align32(g_Player.header.bufferSize);
            g_Player.readBuffers[i].isValid = 0;
        }
        if (g_Player.audioExists) {
            for (uint i = 0; i < 3; ++i) {
                g_Player.audioBuffers[i].buffer = (short*)p;
                g_Player.audioBuffers[i].position = (short*)p;
                g_Player.audioBuffers[i].validSamples = 0;
                p += Align32(g_Player.header.audioMaxSamples * 4);
            }
        }
        g_Player.workBuffer = p;
    }
    return 1;
}

// 0x802061C8 (184 bytes)
// Name INFERRED (not recovered): describes what the code does.
void THPPlayerReadNext() {
    if (g_Player.dvdError == 0 && g_Player.preFetchState == 1) {
        if (g_Player.readFrames > (int)g_Player.header.numFrames - 1) {
            if (g_Player.isLoop != 1)
                return;
            g_Player.readFrames = 0;
            g_Player.currentOffset = g_Player.header.movieDataOffset;
            g_Player.readSize = g_Player.header.firstFrameSize;
        }
        g_Player.isReading = 1;
        if (DVDReadAsyncPrio(&g_Player.file, g_Player.readBuffers[g_Player.readIndex].data, g_Player.readSize,
                             g_Player.currentOffset, THPPlayerReadDone, 2) != 1) {
            g_Player.isReading = 0;
            g_Player.dvdError = 1;
        }
    }
}

// 0x80206280 (212 bytes)
// Name INFERRED (not recovered): describes what the code does.
void THPPlayerReadDone(int result, DVDFileInfo*) {
    if (result == -1) {
        g_Player.dvdError = 1;
        return;
    }
    if (result == -3)
        return;
    g_Player.isReading = 0;
    g_Player.readBuffers[g_Player.readIndex].frameNumber = g_Player.readFrames;
    ++g_Player.readFrames;
    g_Player.readBuffers[g_Player.readIndex].isValid = 1;
    g_Player.currentOffset += g_Player.readSize;
    g_Player.readSize = *(int*)g_Player.readBuffers[g_Player.readIndex].data;
    g_Player.readIndex = g_Player.readIndex + 1 >= 10 ? 0 : g_Player.readIndex + 1;
    if (!g_Player.readBuffers[g_Player.readIndex].isValid)
        THPPlayerReadNext();
}

// 0x80206354 (436 bytes)
// Name INFERRED (not recovered): describes what the code does.
int THPPlayerPreload(int loop) {
    if (g_Player.open && g_Player.preFetchState == 0) {
        uint count = 10;
        if (loop == 0 && g_Player.header.numFrames < 10)
            count = g_Player.header.numFrames;
        for (uint i = 0; i < count; ++i) {
            SeekFile(lbl_802A80E4, g_Player.currentOffset, 0);
            if (ReadFile(g_Player.readBuffers[g_Player.readIndex].data, g_Player.readSize, 1, lbl_802A80E4) < 0) {
                g_Player.dvdError = 1;
                return 0;
            }
            g_Player.currentOffset += g_Player.readSize;
            g_Player.readSize = *(int*)g_Player.readBuffers[g_Player.readIndex].data;
            g_Player.readBuffers[g_Player.readIndex].isValid = 1;
            g_Player.readBuffers[g_Player.readIndex].frameNumber = g_Player.readFrames;
            g_Player.readIndex = g_Player.readIndex + 1 >= 10 ? 0 : g_Player.readIndex + 1;
            ++g_Player.readFrames;
            if (g_Player.readFrames > (int)g_Player.header.numFrames - 1 && g_Player.isLoop == 1) {
                g_Player.readFrames = 0;
                g_Player.currentOffset = g_Player.header.movieDataOffset;
                g_Player.readSize = g_Player.header.firstFrameSize;
            }
        }
        g_Player.isLoop = loop;
        g_Player.preFetchState = 1;
        return 1;
    }
    return 0;
}

// 0x80206508 (248 bytes)
// Name INFERRED (not recovered): describes what the code does.
int THPPlayerStop() {
    if (g_Player.open && g_Player.audioState == 0) {
        g_Player.preFetchState = 0;
        if (g_Player.isReading) {
            DVDCancel(&g_Player.file);
            g_Player.isReading = 0;
        }
        int i;
        for (i = 0; i < 10; ++i)
            g_Player.readBuffers[i].isValid = 0;
        for (i = 0; i < 3; ++i)
            g_Player.audioBuffers[i].validSamples = 0;
        g_Player.readIndex = 0;
        g_Player.textureFrame = -1;
        g_Player.readFrames = 0;
        g_Player.currentOffset = g_Player.header.movieDataOffset;
        g_Player.dvdError = 0;
        g_Player.decodeIndex = 0;
        g_Player.readSize = g_Player.header.firstFrameSize;
        g_Player.audioDecodeIndex = 0;
        g_Player.volume = g_Player.targetVolume;
        g_Player.audioOutputIndex = 0;
        g_Player.rampCount = 0;
        return 1;
    }
    return 0;
}

// 0x80206600 (616 bytes)
// Name INFERRED (not recovered): describes what the code does.
int THPPlayerDecode(int track) {
    _STDIO_Synchronize();
    if (g_Player.readBuffers[g_Player.decodeIndex].isValid) {
        u8* frame = g_Player.readBuffers[g_Player.decodeIndex].data;
        uint* sizes = ((THPFrameHeader*)frame)->sizes;
        u8* data = frame + g_Player.components.count * 4 + 8;
        uint i;
        if (g_Player.audioExists) {
            if (track < 0 || track >= (int)g_Player.audio.tracks)
                return 4;
            if (g_Player.audioBuffers[g_Player.audioDecodeIndex].validSamples == 0) {
                for (i = 0; i < g_Player.components.count; ++i) {
                    switch (g_Player.components.type[i]) {
                    case 0:
                        if (!THPPlayerDecodeVideo(data))
                            return 1;
                        break;
                    case 1: {
                        uint samples = THPAudioDecode(g_Player.audioBuffers[g_Player.audioDecodeIndex].buffer, data + *sizes * track, 0);
                        int level = OSDisableInterrupts();
                        g_Player.audioBuffers[g_Player.audioDecodeIndex].validSamples = samples;
                        g_Player.audioBuffers[g_Player.audioDecodeIndex].position =
                            g_Player.audioBuffers[g_Player.audioDecodeIndex].buffer;
                        OSRestoreInterrupts(level);
                        ++g_Player.audioDecodeIndex;
                        if (g_Player.audioDecodeIndex >= 3)
                            g_Player.audioDecodeIndex = 0;
                        break;
                    }
                    }
                    data += *sizes;
                    ++sizes;
                }
            } else {
                return 3;
            }
        } else {
            for (i = 0; i < g_Player.components.count; ++i) {
                switch (g_Player.components.type[i]) {
                case 0:
                    if (!THPPlayerDecodeVideo(data))
                        return 1;
                    break;
                }
                data += *sizes;
                ++sizes;
            }
        }
        g_Player.readBuffers[g_Player.decodeIndex].isValid = 0;
        g_Player.decodeIndex = g_Player.decodeIndex + 1 >= 10 ? 0 : g_Player.decodeIndex + 1;
        int level = OSDisableInterrupts();
        if (!g_Player.readBuffers[g_Player.readIndex].isValid && !g_Player.isReading)
            THPPlayerReadNext();
        OSRestoreInterrupts(level);
        return 0;
    }
    if (g_Player.readFrames < (int)g_Player.header.numFrames)
        return 2;
    return 5;
}

// 0x80206868 (900 bytes)
// Name INFERRED (not recovered): describes what the code does.
void THPPlayerMix(short* to, short* from, uint samples) {
    uint count, i;
    int scale, mix;
    short* sound;
    if (from) {
        if (g_Player.open && g_Player.audioState == 1 && g_Player.audioExists) {
            for (;;) {
                if (g_Player.audioBuffers[g_Player.audioOutputIndex].validSamples) {
                    if (g_Player.audioBuffers[g_Player.audioOutputIndex].validSamples >= samples)
                        count = samples;
                    else
                        count = g_Player.audioBuffers[g_Player.audioOutputIndex].validSamples;
                    sound = g_Player.audioBuffers[g_Player.audioOutputIndex].position;
                    for (i = 0; i < count; ++i) {
                        if (g_Player.rampCount) {
                            --g_Player.rampCount;
                            g_Player.volume += g_Player.deltaVolume;
                        } else {
                            g_Player.volume = g_Player.targetVolume;
                        }
                        scale = lbl_802A7FD8[(int)g_Player.volume];
                        mix = *from + (scale * *sound >> 15);
                        if (mix < -32768)
                            mix = -32768;
                        if (mix > 32767)
                            mix = 32767;
                        *to = mix;
                        ++to;
                        ++from;
                        ++sound;
                        mix = *from + (scale * *sound >> 15);
                        if (mix < -32768)
                            mix = -32768;
                        if (mix > 32767)
                            mix = 32767;
                        *to = mix;
                        ++to;
                        ++from;
                        ++sound;
                    }
                    samples -= count;
                    g_Player.audioBuffers[g_Player.audioOutputIndex].validSamples -= count;
                    g_Player.audioBuffers[g_Player.audioOutputIndex].position = sound;
                    if (!g_Player.audioBuffers[g_Player.audioOutputIndex].validSamples) {
                        ++g_Player.audioOutputIndex;
                        if (g_Player.audioOutputIndex >= 3)
                            g_Player.audioOutputIndex = 0;
                    }
                    if (!samples)
                        break;
                } else {
                    memcpy(to, from, samples << 2);
                    break;
                }
            }
        } else {
            memcpy(to, from, samples << 2);
        }
    } else {
        if (g_Player.open && g_Player.audioState == 1 && g_Player.audioExists) {
            for (;;) {
                if (g_Player.audioBuffers[g_Player.audioOutputIndex].validSamples) {
                    if (g_Player.audioBuffers[g_Player.audioOutputIndex].validSamples >= samples)
                        count = samples;
                    else
                        count = g_Player.audioBuffers[g_Player.audioOutputIndex].validSamples;
                    sound = g_Player.audioBuffers[g_Player.audioOutputIndex].position;
                    for (i = 0; i < count; ++i) {
                        if (g_Player.rampCount) {
                            --g_Player.rampCount;
                            g_Player.volume += g_Player.deltaVolume;
                        } else {
                            g_Player.volume = g_Player.targetVolume;
                        }
                        scale = lbl_802A7FD8[(int)g_Player.volume];
                        mix = scale * *sound >> 15;
                        if (mix < -32768)
                            mix = -32768;
                        if (mix > 32767)
                            mix = 32767;
                        *to = mix;
                        ++to;
                        ++sound;
                        mix = scale * *sound >> 15;
                        if (mix < -32768)
                            mix = -32768;
                        if (mix > 32767)
                            mix = 32767;
                        *to = mix;
                        ++to;
                        ++sound;
                    }
                    samples -= count;
                    g_Player.audioBuffers[g_Player.audioOutputIndex].validSamples -= count;
                    g_Player.audioBuffers[g_Player.audioOutputIndex].position = sound;
                    if (!g_Player.audioBuffers[g_Player.audioOutputIndex].validSamples) {
                        ++g_Player.audioOutputIndex;
                        if (g_Player.audioOutputIndex >= 3)
                            g_Player.audioOutputIndex = 0;
                    }
                    if (!samples)
                        break;
                } else {
                    memset_(to, 0, samples << 2);
                    break;
                }
            }
        } else {
            memset_(to, 0, samples << 2);
        }
    }
}

// 0x80206BEC (428 bytes)
// Name INFERRED (not recovered): describes what the code does.
void THPPlayerSoundCallback() {
    int level;
    if (lbl_802A80E0 == 0) {
        s_THPSoundBufferIndex ^= 1;
        AIInitDMA(s_THPSoundBuffers[s_THPSoundBufferIndex], 640);
        level = OSEnableInterrupts();
        THPPlayerMix(s_THPSoundBuffers[s_THPSoundBufferIndex], 0, 160);
        DCFlushRange(s_THPSoundBuffers[s_THPSoundBufferIndex], 640);
        OSRestoreInterrupts(level);
    } else {
        if (lbl_802A80E0 == 1) {
            if (lbl_8031F464)
                lbl_8031F468 = lbl_8031F464;
            s_pOldAIDCallback();
            lbl_8031F464 = (short*)(AIGetDMAStartAddr() + 0x80000000);
        } else {
            s_pOldAIDCallback();
            lbl_8031F468 = (short*)(AIGetDMAStartAddr() + 0x80000000);
        }
        s_THPSoundBufferIndex ^= 1;
        AIInitDMA(s_THPSoundBuffers[s_THPSoundBufferIndex], 640);
        level = OSEnableInterrupts();
        if (lbl_8031F468)
            DCInvalidateRange(lbl_8031F468, 640);
        THPPlayerMix(s_THPSoundBuffers[s_THPSoundBufferIndex], lbl_8031F468, 160);
        DCFlushRange(s_THPSoundBuffers[s_THPSoundBufferIndex], 640);
        OSRestoreInterrupts(level);
    }
}

// 0x80206D98 (284 bytes)
// Name INFERRED (not recovered): describes what the code does.
int THPPlayerSetVolume(int volume, int time) {
    if (g_Player.open && g_Player.audioExists) {
        int samplesPerMs = 48;
        if (AIGetDSPSampleRate() == 0)
            samplesPerMs = 32;
        if (volume > 127)
            volume = 127;
        if (volume < 0)
            volume = 0;
        if (time > 60000)
            time = 60000;
        if (time < 0)
            time = 0;
        int level = OSDisableInterrupts();
        g_Player.targetVolume = volume;
        if (time) {
            g_Player.rampCount = samplesPerMs * time;
            g_Player.deltaVolume = (g_Player.targetVolume - g_Player.volume) / g_Player.rampCount;
        } else {
            g_Player.rampCount = 0;
            g_Player.volume = g_Player.targetVolume;
        }
        OSRestoreInterrupts(level);
        return 1;
    }
    return 0;
}

// 0x80206EB4 (88 bytes)
// Name INFERRED (not recovered): describes what the code does.
void THPPlayerQuit() {
    LCDisable();
    int level = OSDisableInterrupts();
    if (s_pOldAIDCallback)
        AIRegisterDMACallback(s_pOldAIDCallback);
    OSRestoreInterrupts(level);
    s_THPInitialized = 0;
}

// 0x80206F0C (16 bytes)
// Name INFERRED (not recovered): describes what the code does.
void THPPlayerStartSound() { g_Player.audioState = 1; }

// 0x80206F1C (16 bytes)
// Name INFERRED (not recovered): describes what the code does.
void THPPlayerStopSound() { g_Player.audioState = 0; }

// 0x80206F2C (104 bytes)
// Name INFERRED (not recovered): describes what the code does.
int THPPlayerDecodeVideo(void* data) {
    int done;
    if (THPVideoDecode(data, g_Player.textureY, g_Player.textureU, g_Player.textureV, g_Player.workBuffer)) {
        done = 0;
    } else {
        g_Player.textureFrame = g_Player.readBuffers[g_Player.decodeIndex].frameNumber;
        done = 1;
    }
    return done;
}

// 0x80206F94 (148 bytes)
// Name INFERRED (not recovered): describes what the code does.
int THPPlayerDraw(GXRenderModeObj* mode, int x, int y, int width, int height) {
    if (g_Player.textureFrame >= 0) {
        THPDrawBegin(mode);
        THPDrawFrame(g_Player.textureY, g_Player.textureU, g_Player.textureV, x, y, g_Player.video.width, g_Player.video.height,
                     width, height);
        THPDrawEnd();
        ENG_SendConstantColors__Fi(1);
        return g_Player.textureFrame;
    }
    return -1;
}

// 0x80207028 (68 bytes)
// Name INFERRED (not recovered): describes what the code does.
int THPPlayerGetVideoInfo(THPVideoInfo* info) {
    if (g_Player.open) {
        *info = g_Player.video;
        return 1;
    }
    return 0;
}

// 0x8020706C (76 bytes)
// Name INFERRED (not recovered): describes what the code does.
int THPPlayerGetAudioInfo(THPAudioInfo* info) {
    if (g_Player.open) {
        *info = g_Player.audio;
        return 1;
    }
    return 0;
}

// 0x802070B8 (40 bytes)
// Name INFERRED (not recovered): describes what the code does.
float THPPlayerGetFrameRate() {
    if (g_Player.open)
        return g_Player.header.frameRate;
    return 0.0f;
}

// 0x802070E0 (32 bytes)
// Name INFERRED (not recovered): describes what the code does.
int THPPlayerGetFrameCount() {
    if (!g_Player.open)
        return 0;
    return g_Player.header.numFrames;
}
