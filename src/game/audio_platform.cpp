// Vexx (GJXP51) - audio platform layer: plays the sounds with the GameCube sound hardware
// Range: 0x80147D84 - 0x8014E178 (25588 bytes, 80 functions)

#include "game/audio_driver.hpp"

enum { STEREO_BUFFER_SIZE = 0x10000, MONO_BUFFER_SIZE = 0x8000, LARGEST_STREAM_HALF = 0x8000, LARGEST_NUMBER_OF_CHANNELS = 16 };
enum { PLAY_ANY_COPY = -200 };
enum { SILENCE = -960 };  // in tenths of a decibel
enum { STREAM_NEEDS_DATA = 12 };
enum SegmentState { SEGMENT_EMPTY = 0, SEGMENT_FILLED = 1, SEGMENT_PLAYING = 2, SEGMENT_PLAYED = 3 };
enum StreamMode { STREAM_START = 0, STREAM_PLAYING = 1, STREAM_ENDING = 2, STREAM_ENDED = 3 };

// The parameters of the hardware voices (AXPBADDR, AXPBADPCM, AXPBADPCMLOOP and AXPBSRC of the Dolphin SDK).
struct VoiceAddress {
    unsigned short loopFlag;
    unsigned short format;
    unsigned short loopAddressHigh;
    unsigned short loopAddressLow;
    unsigned short endAddressHigh;
    unsigned short endAddressLow;
    unsigned short currentAddressHigh;
    unsigned short currentAddressLow;
};
struct VoiceAdpcm {
    unsigned short coefficients[16];
    unsigned short gain;
    unsigned short predictorScale;
    unsigned short history1;
    unsigned short history2;
};
struct VoiceAdpcmLoop {
    unsigned short predictorScale;
    unsigned short history1;
    unsigned short history2;
};
struct VoiceRate {
    unsigned short ratioHigh;
    unsigned short ratioLow;
    unsigned short fraction;
    unsigned short lastSamples[4];
};

// The reverb of the hardware library (AXFX_REVERBSTD).
struct Reverb {
    char work[316];
    unsigned char disabled;
    float coloration;  // 320
    float mix;
    float time;
    float damping;
    float preDelay;
};

extern "C" {
extern const char lbl_802728E8[];  // ""
extern const char lbl_802728EC[];  // "\n*** Stereo stream overflow trying to play sound: %i! ***"
extern const char lbl_80272928[];  // "*** Stereo stream 1: %s ***"
extern const char lbl_80272944[];  // "Used"
extern const char lbl_8027294C[];  // "Empty"
extern const char lbl_80272954[];  // "*** Stereo stream 2: %s ***"
extern const char lbl_80272970[];  // "*** Stereo stream 1 IID: %i ***"
extern const char lbl_80272990[];  // "*** Stereo stream 2 IID: %i ***\n"
extern const char lbl_802729B4[];  // "\n*** Mono stream overflow trying to play sound: %i! ***"
extern const char lbl_802729EC[];  // "*** Mono stream 1: %s ***"
extern const char lbl_80272A08[];  // "*** Mono stream 2: %s ***"
extern const char lbl_80272A24[];  // "*** Mono stream 3: %s ***"
extern const char lbl_80272A40[];  // "*** Mono stream 1 IID: %i ***"
extern const char lbl_80272A60[];  // "*** Mono stream 2 IID: %i ***"
extern const char lbl_80272A80[];  // "*** Mono stream 3 IID: %i ***\n"
extern const float lbl_80272B1C;   // 0.00001
extern const float lbl_80272B20;   // 1.0
extern const float lbl_80272B24;   // 20.0
extern const float lbl_80272B28;   // 10.0
extern const float lbl_80272B38;   // 0.0
extern const float lbl_80272BAC;   // 0.0
extern const float lbl_80272BB0;   // 0.0
extern const float lbl_80272BB4;   // 0.00001
extern const float lbl_80272BB8;   // 1.0
extern const float lbl_80272BBC;   // 20.0
extern const float lbl_80272BC0;   // 10.0
extern const double lbl_80272BD0;  // 0.0
extern const float lbl_80272BD8;   // 0.3
extern const float lbl_80272BDC;   // 0.7
extern const float lbl_80272BE0;   // 64.0
extern const float lbl_80272BE4;   // 1200.0
extern const float lbl_80272BE8;   // 2.0
extern const float lbl_80272BF8;   // 32000.0
extern const float lbl_80272BFC;   // 65535.0
extern const float lbl_80272C00;   // 0.0
extern const float lbl_80272C04;   // 1.0
extern const float lbl_80272C08;   // 1.0
extern const float lbl_80272C24;   // 6.0
extern const float lbl_80272C30;   // 1000.0

extern void* _g_Game;
extern char* lbl_802A68A0;         // buffers of the stereo streams
extern char* lbl_802A68A4;         // buffers of the mono streams
extern unsigned int lbl_802A68A8;  // stereo buffers in use, one bit for each
extern unsigned int lbl_802A68AC;  // mono buffers in use
extern unsigned int lbl_802A68B0;  // number of stereo buffers
extern unsigned int lbl_802A68B4;  // number of mono buffers
extern int lbl_802A68B8;           // is the sound hardware started?
extern int lbl_802A68C0;           // largest pan value of the hardware
extern int lbl_802A68C4;           // smallest pan value
extern int lbl_8030B500[5];        // the objects that own the stream buffers
extern unsigned int lbl_8030B5A4;  // a silent block of sound memory
extern Reverb lbl_8030B5C0;
extern char lbl_8030B720[0x8000];  // the data of the even channels of a stream
extern char lbl_80313740[0x8000];  // the data of the odd channels

void LogWarning__5CGameFPCce(void* game, const char* text, ...);
float x_log10__Ff(float);
float x_pow__Fff(float, float);

int fn_80032A14();         // OSDisableInterrupts
int fn_80032A28();         // OSEnableInterrupts
void fn_80032A3C(int);     // OSRestoreInterrupts
void fn_8014E89C(int);     // the audio interface
void fn_8001752C();        // AXInit
void fn_8015097C();        // MIXInit
void fn_801508B4(void* (*allocate)(int), void (*release)(void*));
void fn_80018CD8(void (*callback)());
HardwareVoice* fn_800178E8(int priority, void (*callback)(HardwareVoice*), Voice* owner);  // AXAcquireVoice
void fn_80017868(HardwareVoice*);                                                          // AXFreeVoice
void fn_80019D5C(HardwareVoice*, int);                                                     // AXSetVoiceSrcType
void fn_80019E20(HardwareVoice*, int);                                                     // AXSetVoiceState
void fn_80019E7C(HardwareVoice*, int);                                                     // AXSetVoiceType
void fn_80019EC8(HardwareVoice*, VoiceAddress*);                                           // AXSetVoiceAddr
void fn_80019FD8(HardwareVoice*, VoiceAdpcm*);                                             // AXSetVoiceAdpcm
void fn_8001A07C(HardwareVoice*, VoiceRate*);                                              // AXSetVoiceSrc
void fn_8001A114(HardwareVoice*, float);                                                   // AXSetVoiceSrcRatio
void fn_8001A1AC(HardwareVoice*, VoiceAdpcmLoop*);                                         // AXSetVoiceAdpcmLoop
void fn_80150A50(HardwareVoice*, int mode, int input, int auxA, int auxB, int pan, int surround, int fader);  // MIXInitChannel
void fn_801518C4(HardwareVoice*);       // MIXReleaseChannel
void fn_801518E4(HardwareVoice*, int);  // MIXSetInput
void fn_8015190C(HardwareVoice*);       // MIXAuxAPostFader
void fn_8015193C(HardwareVoice*, int);  // MIXSetAuxA
void fn_80151964(HardwareVoice*);       // MIXAuxBPostFader
void fn_80151994(HardwareVoice*, int);  // MIXSetAuxB
void fn_801519C8(HardwareVoice*, int);  // MIXSetPan
void fn_80151A34(HardwareVoice*, int);  // MIXSetSPan
void fn_80151AA0(HardwareVoice*, int);  // MIXSetFader

void fn_8014358C(int);
unsigned int fn_80143708(unsigned int size, int, const char* file, int line);
void fn_801439DC(const void* source, unsigned int address, unsigned int size, int wait);  // copies to sound memory
void fn_80143B34(unsigned int address, int value, unsigned int size);                     // fills sound memory
void GCNFreeSPUMemory__FP6VAGMEM(unsigned int);

int PS2_GetWritePointers(ChannelData*, unsigned int offset, unsigned int size, unsigned int* first, unsigned int* firstSize, unsigned int* second,
                         unsigned int* secondSize);
void PlatformSet3DSampleModulatorValue__FP13AudioInstance15AAA_3DPARM_NAMEPv(AudioInstance*, int, void*);
void PlatformSwapStreamSegments__FP13AudioInstanceP13AudioInstance(AudioInstance*, AudioInstance*);
void PlatformStreamFreeBuffer__FPv(unsigned int);
void PlatformFreeStreamCaches__FP13AudioInstance(AudioInstance*);
int fn_8014CB94(AudioInstance*);  // the volume
int fn_8014CC9C(AudioInstance*);  // the pan
int fn_8014CD38(AudioInstance*);  // the surround pan
void* fn_8014D284(int);
void fn_8014D2EC(void*);
void fn_8014D318(HardwareVoice*);
void fn_8014D36C();
unsigned int fn_8014DF40(int, int);
void fn_8014E0F0(AudioInstance*);
int fn_8014E0F4(AudioInstance*);  // the first auxiliary channel
void fn_8014E174(AudioInstance*);

int fn_801486CC(StreamInterface*);
int fn_80149028(AudioInstance*, int);
void PlatformSetSampleModulatorValue__FP13AudioInstance13AAA_PARM_NAMEfb(AudioInstance*, AAA_PARM_NAME, float, bool);
int PlatformPumpStreamingSound__FP13AudioInstance(AudioInstance*);

// A volume in tenths of a decibel.
inline int VolumeToDecibels(float volume) {
    if (volume < lbl_80272B1C) return SILENCE;
    if (volume >= lbl_80272B20) return 0;
    int decibels = static_cast<int>(x_log10__Ff(volume) * lbl_80272B24 * lbl_80272B28);
    if (decibels > 0) decibels = 0;
    if (decibels < SILENCE) decibels = SILENCE;
    return decibels;
}

inline unsigned int RoundUp32(unsigned int size) { return (size + 31) & ~31; }

// The history of the decoder is empty when a stream begins again at the start of its buffer.
inline void SetStreamLoop(HardwareVoice* hardware, unsigned char predictorScale) {
    VoiceAdpcmLoop loop;
    loop.predictorScale = predictorScale;
    loop.history1 = 0;
    loop.history2 = 0;
    if (hardware) fn_8001A1AC(hardware, &loop);
}


inline float VoiceVolumeToDecibels(float volume) {
    if (volume < lbl_80272BB4) return SILENCE;
    if (volume >= lbl_80272BB8) return 0;
    int decibels = static_cast<int>(x_log10__Ff(volume) * lbl_80272BBC * lbl_80272BC0);
    if (decibels > 0) decibels = 0;
    if (decibels < SILENCE) decibels = SILENCE;
    return decibels;
}

// The pan of the hardware for a pan value from -1 to 1.
inline int HardwarePan(float pan) {
    int position = static_cast<int>(pan * lbl_80272BE0 + lbl_80272BE0);
    if (position < lbl_802A68C4) position = lbl_802A68C4;
    if (position > lbl_802A68C0) position = lbl_802A68C0;
    return position;
}

// The volumes of the left and the right channel of a stereo sound.
inline void PanVolume(float volume, float* pan, float* left, float* right) {
    if (*pan > lbl_80272BD0) {
        *pan = lbl_80272BB8 - *pan;
        *right = volume * (lbl_80272BB8 - *pan * lbl_80272BD8);
        *left = volume * *pan;
    } else if (*pan < lbl_80272BD0) {
        *pan = *pan + lbl_80272BB8;
        *left = volume * (lbl_80272BB8 - *pan * lbl_80272BD8);
        *right = volume * *pan;
    } else {
        *right = volume * lbl_80272BDC;
        *left = *right;
    }
}

inline HardwareVoice* AcquireVoice(AudioInstance* instance, Voice* voice) {
    int priority = static_cast<unsigned int>(instance->object->parms->priority) * 31 / 99;
    if (priority > 31) priority = 31;
    return fn_800178E8(priority, fn_8014D318, voice);
}
inline void ReleaseVoice(Voice* voice) {
    fn_801518C4(voice->hardware);
    fn_80017868(voice->hardware);
    AudioDriver::DriverPointer->voicesUsed--;
    voice->hardware = 0;
}
inline void ResumeVoice(HardwareVoice* hardware) {
    if (hardware->loopFlag == 1)
        fn_80019E20(hardware, 1);
    else if (hardware->loopAddressHigh != hardware->currentAddressHigh || hardware->loopAddressLow != hardware->currentAddressLow)
        fn_80019E20(hardware, 1);
}

inline void RequestStreamData(AudioInstance* instance) {
    StreamInterface* stream = instance->stream;
    stream->status = STREAM_NEEDS_DATA;
    stream->buffered = 0;
    stream->chunkReady = 0;
}

// The header of a stream file with more than one channel.
struct StreamHeader {
    int field0;
    unsigned short interleave;
    unsigned short field6;
    SampleHeader headers[1];
};

// 0x80147D84 (828 bytes): takes a free stream buffer for an object
char* fn_80147D84(int size, int channels, int id) {
    char* buffer = 0;
    if (size > LARGEST_STREAM_HALF) return 0;
    if (channels == 2) {
        for (unsigned int i = 0; i < lbl_802A68B0 && !buffer; i++) {
            if (!(lbl_802A68A8 & (1 << i))) {
                lbl_8030B500[i] = id;
                lbl_802A68A8 |= 1 << i;
                buffer = lbl_802A68A0 + i * STEREO_BUFFER_SIZE;
            }
        }
        if (!buffer) {
            LogWarning__5CGameFPCce(_g_Game, lbl_802728EC);
            LogWarning__5CGameFPCce(_g_Game, lbl_80272928, lbl_802A68A8 & 1 ? lbl_80272944 : lbl_8027294C);
            LogWarning__5CGameFPCce(_g_Game, lbl_80272954, lbl_802A68A8 & 2 ? lbl_80272944 : lbl_8027294C);
            LogWarning__5CGameFPCce(_g_Game, lbl_80272970, lbl_8030B500[0]);
            LogWarning__5CGameFPCce(_g_Game, lbl_80272990, lbl_8030B500[1]);
        }
    } else if (channels == 1) {
        for (unsigned int i = 0; i < lbl_802A68B4 && !buffer; i++) {
            if (!(lbl_802A68AC & (1 << i))) {
                lbl_8030B500[lbl_802A68B0 + i] = id;
                lbl_802A68AC |= 1 << i;
                buffer = lbl_802A68A4 + i * MONO_BUFFER_SIZE;
            }
        }
        if (!buffer) {
            LogWarning__5CGameFPCce(_g_Game, lbl_802729B4);
            LogWarning__5CGameFPCce(_g_Game, lbl_802729EC, lbl_802A68AC & 1 ? lbl_80272944 : lbl_8027294C);
            LogWarning__5CGameFPCce(_g_Game, lbl_80272A08, lbl_802A68AC & 2 ? lbl_80272944 : lbl_8027294C);
            LogWarning__5CGameFPCce(_g_Game, lbl_80272A24, lbl_802A68AC & 4 ? lbl_80272944 : lbl_8027294C);
            LogWarning__5CGameFPCce(_g_Game, lbl_80272A40, lbl_8030B500[2]);
            LogWarning__5CGameFPCce(_g_Game, lbl_80272A60, lbl_8030B500[3]);
            LogWarning__5CGameFPCce(_g_Game, lbl_80272A80, lbl_8030B500[4]);
        }
    }
    return buffer;
}

// 0x801480C0 (332 bytes): gives a stream buffer back
void fn_801480C0(char* buffer) {
    if (buffer >= lbl_802A68A0 && buffer < lbl_802A68A0 + lbl_802A68B0 * STEREO_BUFFER_SIZE) {
        for (unsigned int i = 0; i < lbl_802A68B0; i++) {
            if (buffer >= lbl_802A68A0 + i * STEREO_BUFFER_SIZE && buffer < lbl_802A68A0 + (i + 1) * STEREO_BUFFER_SIZE) {
                lbl_802A68A8 &= ~(1 << i);
                lbl_8030B500[i] = -1;
            }
        }
    } else if (buffer >= lbl_802A68A4 && buffer < lbl_802A68A4 + lbl_802A68B4 * MONO_BUFFER_SIZE) {
        for (unsigned int i = 0; i < lbl_802A68B4; i++) {
            if (buffer >= lbl_802A68A4 + i * MONO_BUFFER_SIZE && buffer < lbl_802A68A4 + (i + 1) * MONO_BUFFER_SIZE) {
                lbl_802A68AC &= ~(1 << i);
                lbl_8030B500[lbl_802A68B0 + i] = -1;
            }
        }
    }
}

// 0x8014820C (272 bytes): the first copy of an instance that does not play, or else the oldest one
int fn_8014820C(AudioInstance* instance) {
    int found = -1;
    int copies = instance->copies;
    ItemHeader* header = &instance->object->header;
    int channels = header->NumberOfChannels();
    Voice* voices = instance->voices->voices;
    if (copies == 0 || copies == 1 || header->type != ITEM_SAMPLE) return 0;
    for (int i = 0; i < copies && found == -1; i++) {
        bool free = true;
        for (int j = 0; j < channels; j++) {
            if (voices[i * channels + j].state) free = false;
        }
        if (free) found = i;
    }
    if (found == -1) {
        found = 0;
        unsigned int seconds = voices->time.seconds;
        short milliseconds = voices->time.milliseconds;
        for (int i = 0; i < copies; i++) {
            Voice* voice = &voices[i * channels];
            if (voice->time.seconds < seconds || (voice->time.seconds == seconds && voice->time.milliseconds < milliseconds)) {
                milliseconds = voice->time.milliseconds;
                seconds = voice->time.seconds;
                found = i;
            }
        }
    }
    return found;
}

// 0x8014831C (388 bytes): sets the volume of the voices of a sound
void fn_8014831C(AudioInstance* instance, Voice* voice, VoiceInterface* voices, int, float volume) {
    ItemHeader* header = &instance->object->header;
    int channels = header->NumberOfChannels();
    if (voice->state) {
        float categoryVolume;
        AudioDriver::DriverPointer->CategoryGetModulatorValue(header->category, PARM_VOLUME, &categoryVolume);
        volume = instance->volume * categoryVolume * volume;
        if (instance->object->header.Is3D()) volume *= voices->pan->volume;
        float decibels = VolumeToDecibels(volume);
        bool enabled = fn_80032A14();
        for (int i = 0; i < channels; i++) {
            if (voice[i].hardware) fn_80151AA0(voice[i].hardware, static_cast<int>(decibels));
        }
        fn_80032A3C(enabled);
    }
}

// 0x801484A0 (556 bytes): finds the half of the buffer of a stream that needs new data, or -1
int fn_801484A0(StreamInterface* stream) {
    bool inside = false;
    int result = -1;
    int segment = stream->segment;
    if (!stream->voices->voices) return -1;
    ChannelData* channel = stream->instance->object->channels;
    if (!channel) return -1;
    if (segment == -1) return 0;
    if (stream->instance->playState == PLAY_STATE_3) return -1;
    int next = (segment + 1) % 2;
    if (stream->segments[next].state == SEGMENT_EMPTY) return next;
    if (stream->segments[next].state == SEGMENT_PLAYED) {
        result = next;
        if (stream->mode != STREAM_ENDED) return result;
        next = (result + 1) % 2;
    }
    int enabled = fn_80032A28();
    HardwareVoice* hardware = stream->voices->voices->hardware;
    if (!hardware) return -1;
    unsigned int position = *reinterpret_cast<unsigned int*>(&hardware->currentAddressHigh);
    position -= channel->nibbleAddress;
    fn_80032A3C(enabled);
    position /= 2;
    stream->position = position;
    if (stream->segments[next].start < stream->segments[next].end) {
        if (position >= stream->segments[next].start && position <= stream->segments[next].end) inside = true;
    } else {
        if (position >= stream->segments[next].start || position <= stream->segments[next].end) inside = true;
    }
    if (inside) {
        if (stream->segments[next].state == SEGMENT_FILLED) stream->segments[next].state = SEGMENT_PLAYING;
        if (stream->mode == STREAM_ENDED && stream->lastPosition < stream->segments[next].end && position < stream->lastPosition)
            stream->segments[next].state = SEGMENT_PLAYED;
    } else {
        if (stream->segments[next].state == SEGMENT_PLAYING) {
            stream->segments[next].state = SEGMENT_PLAYED;
            position = stream->segments[next].end;
        } else if (stream->segments[next].state == SEGMENT_FILLED) {
            if (stream->lastPosition < position) {
                if (stream->lastPosition <= stream->segments[next].start && position >= stream->segments[next].end)
                    stream->segments[next].state = SEGMENT_PLAYED;
            } else {
                if ((stream->segments[next].start < stream->segments[next].end || stream->lastPosition <= stream->segments[next].start) &&
                    position >= stream->segments[next].end)
                    stream->segments[next].state = SEGMENT_PLAYED;
            }
        }
        if (stream->segments[next].state == SEGMENT_PLAYED && result == -1) result = next;
    }
    stream->lastPosition = position;
    return result;
}

// 0x801486CC (2036 bytes): copies the data of a stream to a half of its buffer in sound memory
int fn_801486CC(StreamInterface* stream) {
    int result = 1;
    stream->time.Set(AudioDriver::m_FrameTime.seconds, AudioDriver::m_FrameTime.milliseconds);
    int segment = stream->segment;
    int next = (segment + 1) % 2;
    ItemObject* object = stream->instance->object;
    ChannelData* channels = object->channels;
    int count = object->header.NumberOfChannels();
    unsigned int first;
    unsigned int firstSize;
    unsigned int second;
    unsigned int secondSize;
    if (stream->segments[next].state == SEGMENT_EMPTY) {
        for (int i = 0; i < count; i++) {
            unsigned int size = stream->mode == STREAM_ENDING ? stream->halfSize / (count * 2) : stream->buffered / count;
            PS2_GetWritePointers(&channels[i], 0, size, &first, &firstSize, &second, &secondSize);
            if (!second) {
                if (count == 1) {
                    unsigned int length = RoundUp32(stream->buffered);
                    unsigned int filled = length;
                    if (length < stream->halfSize / 4) filled = RoundUp32(stream->halfSize / 4);
                    if (filled > stream->buffered) x_memset__FPvii(stream->buffer + stream->buffered, 0, filled - stream->buffered);
                    fn_801439DC(stream->buffer, first, filled, 1);
                    stream->chunkReady = 0;
                    bool enabled = fn_80032A14();
                    SetStreamLoop(stream->voices->voices[0].hardware, stream->buffer[0]);
                    fn_80032A3C(enabled);
                    stream->segments[segment].start = 0;
                    stream->segments[segment].end = length;
                    stream->segments[segment].state = SEGMENT_FILLED;
                    stream->segments[segment].offset = stream->readPosition - stream->buffered;
                    stream->segment = segment;
                    stream->mode = STREAM_PLAYING;
                } else {
                    unsigned int interleave = stream->instance->object->parms->InterleaveSize();
                    int blocks = stream->buffered / count / interleave;
                    char* source = stream->buffer + interleave * i;
                    char* data = i & 1 ? lbl_80313740 : lbl_8030B720;
                    for (int j = 0; j < blocks; j++) {
                        x_memcpy_pointer(data, source, interleave);
                        data += interleave;
                        source += interleave * count;
                    }
                    data = i & 1 ? lbl_80313740 : lbl_8030B720;
                    unsigned int length = RoundUp32(firstSize);
                    if (length > stream->buffered / count) x_memset__FPvii(data + stream->buffered / count, 0, length - stream->buffered / count);
                    fn_801439DC(data, first, length, 1);
                    stream->chunkReady = 0;
                    bool enabled = fn_80032A14();
                    SetStreamLoop(stream->voices->voices[i].hardware, data[0]);
                    fn_80032A3C(enabled);
                    stream->segments[segment].start = 0;
                    stream->segments[segment].end = length;
                    stream->segments[segment].state = SEGMENT_FILLED;
                    stream->segments[segment].offset = stream->readPosition - stream->buffered;
                    stream->segment = segment;
                    stream->mode = STREAM_PLAYING;
                }
            } else {
                result = 0;
            }
        }
    } else {
        unsigned int start = stream->segments[next].end;
        if (start >= stream->halfSize * 2) start = 0;
        stream->segments[segment].start = start;
        stream->segments[segment].state = SEGMENT_FILLED;
        for (int i = 0; i < count; i++) {
            unsigned int size = stream->mode == STREAM_ENDING ? stream->halfSize / (count * 2) : stream->buffered / count;
            PS2_GetWritePointers(&channels[i], start, size, &first, &firstSize, &second, &secondSize);
            if (stream->mode == STREAM_ENDING) {
                unsigned int length = RoundUp32(firstSize);
                fn_80143B34(first, 0, length);
                if (!second) {
                    stream->segments[segment].end = start + length;
                } else {
                    length = RoundUp32(secondSize);
                    fn_80143B34(second, 0, length);
                    stream->segments[segment].end = length;
                }
                stream->mode = STREAM_ENDED;
                stream->segment = segment;
            } else if (count == 1) {
                unsigned int length = RoundUp32(firstSize);
                if (length > firstSize) x_memset__FPvii(stream->buffer + firstSize, 0, length - firstSize);
                fn_801439DC(stream->buffer, first, length, 1);
                stream->chunkReady = 0;
                stream->segments[segment].offset = stream->readPosition - stream->buffered;
                if (!second) {
                    stream->segments[segment].end = start + length;
                    if (first == channels->address) {
                        bool enabled = fn_80032A14();
                        SetStreamLoop(stream->voices->voices[0].hardware, stream->buffer[0]);
                        fn_80032A3C(enabled);
                    }
                } else {
                    char* data = stream->buffer + firstSize;
                    length = RoundUp32(secondSize);
                    if (length > secondSize) x_memset__FPvii(data + secondSize, 0, length - secondSize);
                    fn_801439DC(data, second, length, 1);
                    bool enabled = fn_80032A14();
                    SetStreamLoop(stream->voices->voices[0].hardware, data[0]);
                    fn_80032A3C(enabled);
                }
            } else {
                unsigned int interleave = stream->instance->object->parms->InterleaveSize();
                int blocks = stream->buffered / count / interleave;
                char* source = stream->buffer + interleave * i;
                char* data = i & 1 ? lbl_80313740 : lbl_8030B720;
                for (int j = 0; j < blocks; j++) {
                    x_memcpy_pointer(data, source, interleave);
                    data += interleave;
                    source += interleave * count;
                }
                data = i & 1 ? lbl_80313740 : lbl_8030B720;
                unsigned int length = RoundUp32(firstSize);
                if (length > stream->buffered / count) x_memset__FPvii(data + stream->buffered / count, 0, length - stream->buffered / count);
                fn_801439DC(data, first, length, 1);
                stream->chunkReady = 0;
                stream->segments[segment].offset = stream->readPosition - stream->buffered;
                if (!second) {
                    stream->segments[segment].end = start + length;
                    if (first == channels->address) {
                        bool enabled = fn_80032A14();
                        SetStreamLoop(stream->voices->voices[i].hardware, data[0]);
                        fn_80032A3C(enabled);
                    }
                } else {
                    data += firstSize;
                    length = RoundUp32(secondSize);
                    stream->segments[segment].end = length;
                    if (length > secondSize) x_memset__FPvii(data + secondSize, 0, length - secondSize);
                    fn_801439DC(data, second, length, 1);
                    bool enabled = fn_80032A14();
                    SetStreamLoop(stream->voices->voices[i].hardware, data[0]);
                    fn_80032A3C(enabled);
                }
            }
        }
        stream->segment = segment;
    }
    return result;
}

// 0x80148EC0 (360 bytes): starts the sound hardware
int fn_80148EC0(int, const char*) {
    if (!lbl_802A68B8) {
        lbl_802A68B8 = 1;
        for (unsigned int i = 0; i < lbl_802A68B0 + lbl_802A68B4; i++) lbl_8030B500[i] = -1;
        lbl_802A68A8 = 0;
        lbl_802A68AC = 0;
        lbl_802A68A0 = static_cast<char*>(fn_801386E4(lbl_802A68B0 * STEREO_BUFFER_SIZE, lbl_802728E8, 0));
        lbl_802A68A4 = static_cast<char*>(fn_801386E4(lbl_802A68B4 * MONO_BUFFER_SIZE, lbl_802728E8, 0));
        fn_8014E89C(0);
        fn_8001752C();
        fn_8015097C();
        fn_8014358C(0);
        fn_80143B34(lbl_8030B5A4 = fn_80143708(1280, 0, lbl_802728E8, 0), 0, 1280);
        fn_801508B4(fn_8014D284, fn_8014D2EC);
        fn_80018CD8(fn_8014D36C);
        lbl_8030B5C0.disabled = 0;
        lbl_8030B5C0.coloration = lbl_80272B38;
        lbl_8030B5C0.mix = lbl_80272B38;
        lbl_8030B5C0.time = lbl_80272B38;
        lbl_8030B5C0.damping = lbl_80272B38;
        lbl_8030B5C0.preDelay = lbl_80272B38;
        fn_8014E078(2);
    }
    return -1;
}

// 0x80149028 (2144 bytes): starts the voices of one copy of a sound. PLAY_ANY_COPY uses the best copy.
int fn_80149028(AudioInstance* instance, int copy) {
    int index = copy;
    if (!instance->voices) return AUDIO_FAILED;
    if (instance->object->parms->slot34() && instance->object->users >= instance->object->parms->slot34() + 1) return AUDIO_TOO_MANY_USERS;
    if (index == PLAY_ANY_COPY) index = fn_8014820C(instance);
    ItemHeader* header = &instance->object->header;
    ChannelData* channels = instance->object->channels;
    int count = header->NumberOfChannels();
    if (!channels) return AUDIO_FAILED;
    switch (header->type) {
    case ITEM_SAMPLE: {
        if (!instance->voices) return AUDIO_FAILED;
        Voice* voices = &instance->voices->voices[index * count];
        if (!voices) return AUDIO_FAILED;
        if (voices->state) {
            if (voices->state == VOICE_PLAYING) voices->state = VOICE_RESTART;
            return AUDIO_OK;
        }
        bool enabled = fn_80032A14();
        for (int i = 0; i < count; i++) {
            Voice* voice = &voices[i];
            if (!voice->hardware) {
                voice->hardware = AcquireVoice(instance, voice);
                if (!voice->hardware) {
                    if (i > 0) {
                        fn_801518C4(voices->hardware);
                        fn_80017868(voices->hardware);
                        AudioDriver::DriverPointer->voicesUsed--;
                        voices->hardware = 0;
                    }
                    fn_80032A3C(enabled);
                    return AUDIO_FAILED;
                }
                AudioDriver::DriverPointer->voicesUsed++;
            }
            fn_80019E7C(voice->hardware, 0);
            if (voice->hardware->state == 1) fn_80019E20(voice->hardware, 0);
            fn_80150A50(voice->hardware, 0, 0, fn_8014E0F4(instance), SILENCE, fn_8014CC9C(instance), fn_8014CD38(instance), fn_8014CB94(instance));
            fn_8015190C(voice->hardware);
            fn_80151964(voice->hardware);
        }
        fn_80032A3C(enabled);
        for (int i = 0; i < count; i++) {
            VoiceAddress address;
            x_memset__FPvii(&address, 0, sizeof(address));
            address.format = 0;
            if (instance->loops == 0) {
                address.loopFlag = 1;
                address.loopAddressHigh = (channels[i].nibbleAddress + 2) >> 16;
                address.loopAddressLow = channels[i].nibbleAddress + 2;
            } else {
                address.loopFlag = 0;
                address.loopAddressHigh = (lbl_8030B5A4 * 2 + 2) >> 16;
                address.loopAddressLow = lbl_8030B5A4 * 2 + 2;
            }
            address.endAddressHigh = (channels[i].nibbleAddress + channels[i].header.loopEnd) >> 16;
            address.endAddressLow = channels[i].nibbleAddress + channels[i].header.loopEnd;
            address.currentAddressHigh = (channels[i].nibbleAddress + 2) >> 16;
            address.currentAddressLow = channels[i].nibbleAddress + 2;
            VoiceAdpcm adpcm;
            x_memcpy_pointer(&adpcm, channels[i].header.coefficients, sizeof(adpcm));
            VoiceAdpcmLoop loop;
            loop.predictorScale = channels[i].header.predictorScale;
            loop.history1 = channels[i].header.loopHistory1;
            loop.history2 = channels[i].header.loopHistory2;
            bool enabled = fn_80032A14();
            if (voices[i].hardware) {
                fn_80019EC8(voices[i].hardware, &address);
                fn_80019FD8(voices[i].hardware, &adpcm);
                fn_8001A1AC(voices[i].hardware, &loop);
            }
            fn_80032A3C(enabled);
            voices[i].state = VOICE_PLAYING;
        }
        if (instance->playState == PLAY_FADING) instance->SetModulatorValue(PARM_VOLUME, instance->startVolume, true);
        instance->playState = PLAY_PLAYING;
        PlatformSetSampleModulatorValue__FP13AudioInstance13AAA_PARM_NAMEfb(instance, PARM_PITCH, instance->pitch, false);
        if (instance->object->header.Is3D()) {
            PlatformSet3DSampleModulatorValue__FP13AudioInstance15AAA_3DPARM_NAMEPv(instance, 7, instance->parms3D);
            Platform_Cheap3DUpdate__FP13AudioInstance(instance);
        } else {
            if (instance->object->header.flags & ITEM_HAS_PAN)
                PlatformSetSampleModulatorValue__FP13AudioInstance13AAA_PARM_NAMEfb(instance, PARM_2, lbl_80272BAC, false);
            PlatformSetSampleModulatorValue__FP13AudioInstance13AAA_PARM_NAMEfb(instance, PARM_VOLUME, instance->volume, false);
            PlatformSetSampleModulatorValue__FP13AudioInstance13AAA_PARM_NAMEfb(instance, PARM_PAN, instance->pan, false);
        }
        enabled = fn_80032A14();
        for (int i = 0; i < count; i++) {
            if (voices[i].hardware) fn_80019E20(voices[i].hardware, 1);
        }
        fn_80032A3C(enabled);
        voices->time = AudioDriver::m_FrameTime;
        break;
    }
    case ITEM_STREAM: {
        StreamInterface* stream = instance->stream;
        Voice* voices = stream->voices->voices;
        if (!stream->voices || !voices) return AUDIO_FAILED;
        bool enabled = fn_80032A14();
        for (int i = 0; i < count; i++) {
            if (!voices[i].hardware) {
                voices[i].hardware = AcquireVoice(instance, &voices[i]);
                if (!voices[i].hardware) {
                    while (i) {
                        i--;
                        fn_80017868(voices[i].hardware);
                        AudioDriver::DriverPointer->voicesUsed--;
                    }
                    fn_80032A3C(enabled);
                    return AUDIO_FAILED;
                }
                AudioDriver::DriverPointer->voicesUsed++;
            }
            if (voices[i].hardware->state == 1) fn_80019E20(voices[i].hardware, 0);
            fn_80019E7C(voices[i].hardware, 1);
            VoiceAddress address;
            x_memset__FPvii(&address, 0, sizeof(address));
            address.loopFlag = 1;
            address.format = 0;
            address.loopAddressHigh = (channels[i].nibbleAddress + 2) >> 16;
            address.loopAddressLow = channels[i].nibbleAddress + 2;
            address.endAddressHigh = (channels[i].nibbleAddress + stream->halfSize * 4 - 1) >> 16;
            address.endAddressLow = channels[i].nibbleAddress + stream->halfSize * 4 - 1;
            address.currentAddressHigh = (channels[i].nibbleAddress + 2) >> 16;
            address.currentAddressLow = channels[i].nibbleAddress + 2;
            VoiceAdpcm adpcm;
            x_memcpy_pointer(&adpcm, channels[i].header.coefficients, sizeof(adpcm));
            fn_80019EC8(voices[i].hardware, &address);
            fn_80019FD8(voices[i].hardware, &adpcm);
            fn_80150A50(voices[i].hardware, 0, 0, fn_8014E0F4(instance), SILENCE, fn_8014CC9C(instance), fn_8014CD38(instance), fn_8014CB94(instance));
            fn_8015190C(voices[i].hardware);
            fn_80151964(voices[i].hardware);
            voices[i].state = VOICE_PLAYING;
        }
        fn_80032A3C(enabled);
        PlatformPumpStreamingSound__FP13AudioInstance(instance);
        instance->playState = PLAY_PLAYING;
        PlatformSetSampleModulatorValue__FP13AudioInstance13AAA_PARM_NAMEfb(instance, PARM_PITCH, instance->pitch, false);
        if (instance->object->header.flags & ITEM_HAS_PAN)
            PlatformSetSampleModulatorValue__FP13AudioInstance13AAA_PARM_NAMEfb(instance, PARM_PITCH, instance->parms3D->position.y, false);
        if (instance->object->header.Is3D()) {
            PlatformSet3DSampleModulatorValue__FP13AudioInstance15AAA_3DPARM_NAMEPv(instance, 7, instance->parms3D);
            Platform_Cheap3DUpdate__FP13AudioInstance(instance);
        } else {
            PlatformSetSampleModulatorValue__FP13AudioInstance13AAA_PARM_NAMEfb(instance, PARM_VOLUME, instance->volume, false);
            PlatformSetSampleModulatorValue__FP13AudioInstance13AAA_PARM_NAMEfb(instance, PARM_PAN, instance->pan, false);
        }
        enabled = fn_80032A14();
        for (int i = 0; i < count; i++) {
            if (voices[i].hardware) {
                fn_80019E20(voices[i].hardware, 1);
                voices[i].time = AudioDriver::m_FrameTime;
            }
        }
        fn_80032A3C(enabled);
        break;
    }
    }
    return AUDIO_OK;
}

// 0x80149888 (2504 bytes): changes the volume, the pan or the pitch of the voices of a sound
void PlatformSetSampleModulatorValue__FP13AudioInstance13AAA_PARM_NAMEfb(AudioInstance* instance, AAA_PARM_NAME parm, float value, bool) {
    VoiceInterface* voices = 0;
    ItemHeader* header = &instance->object->header;
    int count = header->NumberOfChannels();
    switch (header->type) {
    case ITEM_SAMPLE: voices = instance->voices; break;
    case ITEM_STREAM: voices = instance->stream->voices; break;
    }
    int copies = instance->NumberOfCopies();
    if (!voices) return;
    float pan = lbl_80272BB0;
    float categoryVolume;
    for (int i = 0; i < copies; i++) {
        Voice* voice = &voices->voices[i];
        if (!voice) return;
        ItemHeader* header = &instance->object->header;
        if (header->type != ITEM_SAMPLE && header->type != ITEM_STREAM) continue;
        if (!voice->hardware) continue;
        switch (parm) {
        case PARM_VOLUME:
            if (voice->state == VOICE_PLAYING) {
                AudioDriver::DriverPointer->CategoryGetModulatorValue(header->category, PARM_VOLUME, &categoryVolume);
                float volume = instance->volume * categoryVolume;
                if (instance->object->header.Is3D()) volume *= voices->pan->volume;
                if (count == 1) {
                    float decibels = VoiceVolumeToDecibels(volume);
                    bool enabled = fn_80032A14();
                    if (voice->hardware) fn_80151AA0(voice->hardware, static_cast<int>(decibels));
                    fn_80032A3C(enabled);
                } else {
                    float left;
                    float right;
                    instance->GetModulatorValue(PARM_PAN, &pan);
                    PanVolume(volume, &pan, &left, &right);
                    bool enabled = fn_80032A14();
                    for (int j = 0; j < count; j += 2) {
                        if (voice[j].hardware) {
                            float decibels = VoiceVolumeToDecibels(left);
                            fn_80151AA0(voice[j].hardware, static_cast<int>(decibels));
                            decibels = VoiceVolumeToDecibels(right);
                            fn_80151AA0(voice[j + 1].hardware, static_cast<int>(decibels));
                        }
                    }
                    fn_80032A3C(enabled);
                }
            }
            break;
        case PARM_PAN:
            if (voice->state == VOICE_PLAYING) {
                value = instance->pan;
                if (count == 1) {
                    if (header->Is3D()) value += voices->pan->side;
                    int position = HardwarePan(value);
                    bool enabled = fn_80032A14();
                    if (voice->hardware) fn_801519C8(voice->hardware, position);
                    fn_80032A3C(enabled);
                } else {
                    float left;
                    float right;
                    pan = value;
                    AudioDriver::DriverPointer->CategoryGetModulatorValue(header->category, PARM_VOLUME, &categoryVolume);
                    float volume = instance->volume * categoryVolume;
                    PanVolume(volume, &pan, &left, &right);
                    bool enabled = fn_80032A14();
                    for (int j = 0; j < count; j += 2) {
                        if (voice[j].hardware) {
                            fn_801519C8(voice[j].hardware, 0);
                            float decibels = VoiceVolumeToDecibels(left);
                            fn_80151AA0(voice[j].hardware, static_cast<int>(decibels));
                        }
                        if (voice[j + 1].hardware) {
                            fn_801519C8(voice[j + 1].hardware, 127);
                            float decibels = VoiceVolumeToDecibels(right);
                            fn_80151AA0(voice[j + 1].hardware, static_cast<int>(decibels));
                        }
                    }
                    fn_80032A3C(enabled);
                }
            }
            break;
        case PARM_2:
            if (voice->state == VOICE_PLAYING) {
                value = lbl_80272BB8;
                if (header->flags & ITEM_HAS_PAN) value = instance->parms3D->position.y;
                if (header->Is3D()) value = voices->pan->front;
                int position = HardwarePan(value);
                if (AudioDriver::DriverPointer->speakers <= 1) position = lbl_802A68C0;
                bool enabled = fn_80032A14();
                for (int j = 0; j < count; j++) {
                    if (voice[j].hardware) fn_80151A34(voice[j].hardware, position);
                }
                fn_80032A3C(enabled);
            }
            break;
        case PARM_PITCH:
            if (voice->state == VOICE_PLAYING) {
                float categoryPitch;
                float rate = value;
                AudioDriver::DriverPointer->CategoryGetModulatorValue(header->category, PARM_PITCH, &categoryPitch);
                rate += categoryPitch;
                rate = x_pow__Fff(lbl_80272BE8, rate / lbl_80272BE4);
                rate *= static_cast<unsigned int>(instance->object->parms->SampleRate());
                VoiceRate source;
                source.ratioHigh = static_cast<int>(rate / lbl_80272BF8);
                source.ratioLow = static_cast<int>((rate / lbl_80272BF8 - source.ratioHigh) * lbl_80272BFC);
                source.fraction = 0;
                source.lastSamples[0] = 0;
                source.lastSamples[1] = 0;
                source.lastSamples[2] = 0;
                source.lastSamples[3] = 0;
                bool enabled = fn_80032A14();
                for (int j = 0; j < count; j++) {
                    if (voice[j].hardware) {
                        if (voice[j].hardware->state != 1) {
                            fn_80019D5C(voice[j].hardware, 1);
                            fn_8001A07C(voice[j].hardware, &source);
                        } else {
                            fn_8001A114(voice[j].hardware, rate / lbl_80272BF8);
                        }
                    }
                }
                fn_80032A3C(enabled);
            }
            break;
        }
    }
}

// 0x8014A250 (700 bytes): does a sound play? Starts the copies again that ended while they must play.
int fn_8014A250(AudioInstance* instance) {
    int result = 0;
    int copies = instance->NumberOfCopies();
    StreamInterface* stream = 0;
    VoiceInterface* voices = 0;
    if (instance->object->state == ITEM_NOT_LOADED) return 0;
    ItemHeader* header = &instance->object->header;
    int count = header->NumberOfChannels();
    if (instance->playState == PLAY_PAUSED) {
        result = 1;
    } else if (instance->flags & INSTANCE_PAUSED) {
        instance->flags &= ~INSTANCE_PAUSED;
        result = 1;
    } else {
        switch (header->type) {
        case ITEM_SAMPLE: voices = instance->voices; break;
        case ITEM_STREAM:
            stream = instance->stream;
            voices = stream->voices;
            break;
        }
        for (int i = 0; i < copies; i++) {
            Voice* voice = &voices->voices[i * count];
            if (voice->state) {
                switch (instance->object->header.type) {
                case ITEM_SAMPLE: {
                    bool enabled = fn_80032A14();
                    if (voice->hardware && voice->hardware->state == 1) {
                        result = 1;
                    } else if (voice->state == VOICE_PLAYING) {
                        voice->state = VOICE_FREE;
                    } else {
                        for (int j = 0; j < count; j++) voice[j].state = VOICE_FREE;
                        fn_80149028(instance, i);
                        result = 1;
                    }
                    fn_80032A3C(enabled);
                    break;
                }
                case ITEM_STREAM: {
                    bool enabled = fn_80032A14();
                    if (voice->hardware && voice->hardware->state == 1) {
                        if (stream->mode == STREAM_ENDED && stream->segments[(stream->segment + 1) % 2].state == SEGMENT_PLAYED) {
                            for (int j = 0; j < count; j++) {
                                if (voice[j].hardware) {
                                    fn_80151AA0(voice[j].hardware, SILENCE);
                                    fn_801518E4(voice[j].hardware, SILENCE);
                                    fn_8015193C(voice[j].hardware, SILENCE);
                                    fn_80151994(voice[j].hardware, SILENCE);
                                }
                                voice[j].state = VOICE_FREE;
                            }
                        } else {
                            result = 1;
                        }
                    }
                    fn_80032A3C(enabled);
                    break;
                }
                }
            }
            if (voice->state == VOICE_RESTART) {
                fn_8014831C(instance, voice, voices, 0, lbl_80272C00);
                voice->state = VOICE_FADED;
            } else if (voice->state == VOICE_FADED) {
                voice->state = VOICE_FREE;
                fn_80149028(instance, i);
            }
        }
    }
    return result;
}

// 0x8014A50C (404 bytes): makes the voices of a sample
int fn_8014A50C(AudioInstance* instance) {
    int copies = instance->NumberOfCopies();
    ItemHeader* header = &instance->object->header;
    int count = header->NumberOfChannels();
    if (!(header->format & 0x3000000) && !instance->voices) {
        if (count < 1 || count > LARGEST_NUMBER_OF_CHANNELS) {
            count = 1;
            header->format = (header->format & ~0xFF) | 1;
        }
        VoiceInterface* voices = static_cast<VoiceInterface*>(GAME_NEW_BYTES(sizeof(VoiceInterface)));
        x_memset__FPvii(voices, 0, sizeof(VoiceInterface));
        if (header->Is3D()) {
            voices->pan = static_cast<PAN3D*>(GAME_NEW_BYTES(sizeof(PAN3D)));
            x_memset__FPvii(voices->pan, 0, sizeof(PAN3D));
            voices->pan->volume = lbl_80272C04;
        }
        voices->voices = static_cast<Voice*>(GAME_NEW_BYTES(copies * (count * sizeof(Voice))));
        x_memset__FPvii(voices->voices, 0, copies * (count * sizeof(Voice)));
        instance->voices = voices;
    }
    return 0;
}

// 0x8014A6A0 (1416 bytes): makes a stream and its buffers from the header of its file
int fn_8014A6A0(AudioInstance* instance, const void* data, int) {
    const StreamHeader* file = static_cast<const StreamHeader*>(data);
    int count = instance->object->header.NumberOfChannels();
    AudioInstance* proxy = instance->GetProxyInstance();
    if (count < 1 || count > LARGEST_NUMBER_OF_CHANNELS) {
        count = 1;
        ItemHeader* header = &instance->object->header;
        header->format = (header->format & ~0xFF) | 1;
    }
    VoiceInterface* voices = static_cast<VoiceInterface*>(GAME_NEW_BYTES(sizeof(VoiceInterface)));
    x_memset__FPvii(voices, 0, sizeof(VoiceInterface));
    if (instance->object->header.Is3D()) {
        voices->pan = static_cast<PAN3D*>(GAME_NEW_BYTES(sizeof(PAN3D)));
        x_memset__FPvii(voices->pan, 0, sizeof(PAN3D));
        voices->pan->volume = lbl_80272C08;
    }
    int halfSize = LARGEST_STREAM_HALF;
    if (count > 1) {
        instance->object->parms->SetInterleaveSize(file->interleave);
        unsigned int interleave = instance->object->parms->InterleaveSize();
        if (interleave <= LARGEST_STREAM_HALF) {
            if (interleave * 2 > LARGEST_STREAM_HALF) {
                halfSize = interleave;
            } else {
                halfSize = LARGEST_STREAM_HALF / interleave * interleave;
                while (halfSize > 0 && (halfSize & 31)) halfSize -= interleave;
            }
        }
    }
    StreamInterface* stream = static_cast<StreamInterface*>(GAME_NEW_BYTES(sizeof(StreamInterface)));
    x_memset__FPvii(stream, 0, sizeof(StreamInterface));
    stream->segment = -1;
    stream->mode = STREAM_START;
    stream->voices = voices;
    stream->halfSize = halfSize;
    if (!proxy || proxy == instance) {
        stream->buffer = fn_80147D84(halfSize, count, instance->object->id);
        if (!stream->buffer) {
            GAME_DELETE_BYTES(stream);
            instance->stream = 0;
            return 0;
        }
        x_memset__FPvii(stream->buffer, 0, stream->halfSize * count);
        AudioDriver::DriverPointer->soundMemoryUsed += stream->halfSize * count;
    }
    stream->bufferSize = halfSize * count;
    instance->stream = stream;
    stream->instance = instance;
    voices->voices = static_cast<Voice*>(GAME_NEW_BYTES(count * sizeof(Voice)));
    x_memset__FPvii(voices->voices, 0, count * sizeof(Voice));
    if (instance->object->channels) GAME_DELETE_BYTES(instance->object->channels);
    ChannelData* channels = static_cast<ChannelData*>(GAME_NEW_BYTES(count * sizeof(ChannelData)));
    if (count == 1) x_memcpy_pointer(&channels->header, data, sizeof(SampleHeader));
    for (int i = 0; i < count; i++) {
        unsigned int size = stream->halfSize * 2;
        channels[i].size = size;
        if (count > 1) x_memcpy_pointer(&channels[i].header, &file->headers[i], sizeof(SampleHeader));
        channels[i].address = fn_8014DF40(size + 128, 0);
        if (!channels[i].address) {
            if (i > 0) PlatformStreamFreeBuffer__FPv(channels->address);
            GAME_DELETE_BYTES(channels);
            GAME_DELETE_BYTES(voices->voices);
            fn_801480C0(stream->buffer);
            GAME_DELETE_BYTES(stream);
            instance->stream = 0;
            return 0;
        }
        channels[i].nibbleAddress = channels[i].address * 2;
    }
    instance->object->parms->SetSampleRate(channels->header.sampleRate);
    instance->object->channels = channels;
    return 1;
}

// 0x8014AC28 (172 bytes): the stream begins again with an empty buffer
void PlatformResetStreamState__FP13AudioInstance(AudioInstance* instance) {
    StreamInterface* stream = instance->stream;
    stream->buffered = 0;
    stream->readPosition = 0;
    RequestStreamData(instance);
    x_memset__FPvii(&stream->segments[0], 0, sizeof(stream->segments[0]));
    x_memset__FPvii(&stream->segments[1], 0, sizeof(stream->segments[1]));
    stream->segment = -1;
    stream->status = STREAM_NEEDS_DATA;
    stream->time.Set(0, 0);
    stream->position = 0;
    stream->lastPosition = 0;
    stream->mode = STREAM_START;
    AudioDriver::DriverPointer->AudioInstance_RequestPriorityService(DiskRequest(instance));
}

// 0x8014ACD4 (660 bytes): gives new data to a playing stream. Returns true while it plays.
int PlatformPumpStreamingSound__FP13AudioInstance(AudioInstance* instance) {
    int result = 1;
    StreamInterface* stream = instance->stream;
    if (!stream) return 1;
    int segment = fn_801484A0(stream);
    if (stream->mode == STREAM_ENDED) {
        stream->time.Set(AudioDriver::m_FrameTime.seconds, AudioDriver::m_FrameTime.milliseconds);
        return 1;
    }
    if (segment != -1) {
        if (stream->chunkReady || stream->mode == STREAM_ENDING) {
            stream->segment = segment;
            fn_801486CC(stream);
        }
    } else if (instance->playState == PLAY_STATE_5) {
        if (AudioDriver::m_FrameTime - stream->time > 6.0f) {
            stream->time.Set(AudioDriver::m_FrameTime.seconds, AudioDriver::m_FrameTime.milliseconds);
            fn_8014E0F0(instance);
            return 1;
        }
    }
    if (stream->status != STREAM_NEEDS_DATA && !stream->chunkReady) {
        if (instance->stream->readPosition < instance->stream->voices->size) {
            RequestStreamData(instance);
            AudioDriver::DriverPointer->AudioInstance_RequestPriorityService(DiskRequest(instance));
        } else {
            result = 0;
        }
    }
    return result;
}

// 0x8014AF68 (584 bytes): the last data of a stream is in its buffer: goes on with the next stream of its list, or ends it
void PlatformEndStream__FP13AudioInstance(AudioInstance* instance) {
    StreamInterface* stream = instance->stream;
    if (stream->mode == STREAM_ENDING || stream->mode == STREAM_ENDED) return;
    unsigned int buffered = 0;
    unsigned int halfSize = 0;
    AudioInstance* list = instance->list;
    if (list) {
        SequencePosition* position = list->sequence;
        SequenceEntry* entry = reinterpret_cast<SequenceEntry*>(list->list);
        int size = list->object->parms->NumberOfVariances();
        entry = reinterpret_cast<SequenceEntry*>(reinterpret_cast<char*>(entry) + size * 8 + (size + 2) * 4 * position->next);
        AudioInstance* next = entry->instance;
        position->instance = next;
        next->loopsLeft = next->loops;
        position->next = entry->next;
        if (next != instance) {
            PlatformSwapStreamSegments__FP13AudioInstanceP13AudioInstance(instance, next);
        } else {
            StreamInterface* own = instance->stream;
            fn_8014E174(own->instance);
            own->readPosition = 0;
        }
        RequestStreamData(next);
        AudioDriver::DriverPointer->AudioInstance_RequestPriorityService(DiskRequest(entry->instance));
        return;
    }
    if (instance->flags & INSTANCE_IN_STREAM_LIST) {
        InstanceList* children = instance->BaseParentInstance()->children;
        if (children->size() > 1) {
            children->erase(children->begin());
            if (!children->empty()) {
                InstanceList::iterator first = children->begin();
                AudioInstance* next = *first;
                halfSize = stream->halfSize;
                buffered = stream->buffered;
                PlatformSwapStreamSegments__FP13AudioInstanceP13AudioInstance(instance, next);
                instance = next;
                instance->flags |= INSTANCE_FLAG_8;
                RequestStreamData(instance);
                AudioDriver::DriverPointer->AudioInstance_RequestPriorityService(DiskRequest(instance));
            }
        }
    }
    stream = instance->stream;
    if (stream->mode != STREAM_ENDED && !stream->chunkReady) {
        if (!halfSize) {
            buffered = stream->buffered;
            halfSize = stream->halfSize;
        }
        stream->mode = STREAM_ENDING;
        if (buffered < halfSize / 4) {
            stream->segment = (stream->segment + 1) % 2;
            fn_801486CC(stream);
        }
    }
}

// 0x8014B1B0 (324 bytes): stops the voices of a sound, but keeps their positions
int fn_8014B1B0(AudioInstance* instance) {
    int copies = instance->NumberOfCopies();
    ItemHeader* header = &instance->object->header;
    int count = header->NumberOfChannels();
    switch (header->type) {
    case ITEM_SAMPLE: {
        Voice* voice = instance->voices->voices;
        bool enabled = fn_80032A14();
        for (int i = 0; i < copies; i++) {
            for (int j = 0; j < count; j++, voice++) {
                if (voice->state && voice->hardware && voice->hardware->state == 1) fn_80019E20(voice->hardware, 0);
            }
        }
        fn_80032A3C(enabled);
        break;
    }
    case ITEM_STREAM: {
        Voice* voice = instance->stream->voices->voices;
        bool enabled = fn_80032A14();
        for (int j = 0; j < count; j++, voice++) {
            if (voice->hardware && voice->hardware->state == 1) fn_80019E20(voice->hardware, 0);
        }
        fn_80032A3C(enabled);
        break;
    }
    }
    return 0;
}

// 0x8014B2F4 (456 bytes): starts the voices of a stopped sound again
int fn_8014B2F4(AudioInstance* instance) {
    int copies = instance->NumberOfCopies();
    ItemHeader* header = &instance->object->header;
    int count = header->NumberOfChannels();
    switch (header->type) {
    case ITEM_SAMPLE: {
        Voice* voice = instance->voices->voices;
        bool enabled = fn_80032A14();
        for (int i = 0; i < copies; i++) {
            for (int j = 0; j < count; j++, voice++) {
                if (voice->state && voice->hardware) ResumeVoice(voice->hardware);
            }
        }
        fn_80032A3C(enabled);
        break;
    }
    case ITEM_STREAM: {
        StreamInterface* stream = instance->stream;
        Voice* voice = stream->voices->voices;
        bool enabled = fn_80032A14();
        for (int j = 0; j < count; j++, voice++) {
            if (voice->hardware) ResumeVoice(voice->hardware);
        }
        fn_80032A3C(enabled);
        stream->time.Set(AudioDriver::m_FrameTime.seconds, AudioDriver::m_FrameTime.milliseconds);
        break;
    }
    }
    instance->flags |= INSTANCE_PAUSED;
    return 0;
}

// 0x8014B4BC (696 bytes): stops a sound and gives its voices back
int PlatformAbortPlayBack__FP13AudioInstance(AudioInstance* instance) {
    int copies = instance->NumberOfCopies();
    int count = instance->object->header.NumberOfChannels();
    switch (instance->object->header.type) {
    case ITEM_SAMPLE:
        if (instance->voices) {
            Voice* voice = instance->voices->voices;
            if (voice) {
                bool enabled = fn_80032A14();
                for (int i = 0; i < copies; i++) {
                    for (int j = 0; j < count; j++, voice++) {
                        if (voice->hardware) {
                            if (voice->hardware->state == 1) fn_80019E20(voice->hardware, 0);
                            ReleaseVoice(voice);
                        }
                        voice->state = VOICE_FREE;
                    }
                }
                fn_80032A3C(enabled);
            }
        }
        break;
    case ITEM_STREAM:
        if (instance->stream->voices) {
            Voice* voice = instance->stream->voices->voices;
            if (voice) {
                bool enabled = fn_80032A14();
                for (int j = 0; j < count; j++, voice++) {
                    if (voice->hardware) {
                        if (voice->hardware->state == 1) {
                            fn_80151AA0(voice->hardware, SILENCE);
                            fn_80019E20(voice->hardware, 0);
                        }
                        ReleaseVoice(voice);
                    }
                    voice->state = VOICE_FREE;
                }
                fn_80032A3C(enabled);
                if (!(instance->flags & INSTANCE_IN_STREAM_LIST)) {
                    AudioDriver::DriverPointer->AudioInstance_CancelPendingDiskTransactions(instance);
                    if (!(instance->flags & INSTANCE_DESTROY_AT_END) && !(instance->object->header.flags & ITEM_FLAG_2))
                        PlatformResetStreamState__FP13AudioInstance(instance);
                }
            }
        }
        break;
    }
    if (instance->object->header.type == ITEM_STREAM && (instance->object->header.flags & ITEM_FLAG_2)) {
        PlatformFreeStreamCaches__FP13AudioInstance(instance);
        PlatformReleaseInstanceInterface__FP13AudioInstance(instance, 1);
        PlatformReleaseSoundMemory__FP10ItemObject(instance->object);
        delete[] instance->object->data;
        instance->object->data = 0;
        GAME_DELETE_BYTES(instance->stream);
        instance->stream = 0;
        instance->object->state = ITEM_NOT_LOADED;
    }
    return 0;
}

// 0x8014B774 (556 bytes): releases the voices and the stream buffer of an instance
int PlatformReleaseInstanceInterface__FP13AudioInstance(AudioInstance* instance, int stopped) {
    switch (instance->object->header.type) {
    case ITEM_SAMPLE: {
        VoiceInterface* voices = instance->voices;
        if (voices) {
            Voice* items = voices->voices;
            if (items) {
                if (!stopped) PlatformAbortPlayBack__FP13AudioInstance(instance);
                GAME_DELETE_BYTES(items);
                voices->voices = 0;
            }
            if (voices->pan) {
                GAME_DELETE_BYTES(voices->pan);
                voices->pan = 0;
            }
        }
        break;
    }
    case ITEM_STREAM: {
        StreamInterface* stream = instance->stream;
        if (stream) {
            VoiceInterface* voices = stream->voices;
            if (voices) {
                Voice* items = voices->voices;
                if (items) {
                    if (!stopped) {
                        PlatformAbortPlayBack__FP13AudioInstance(instance);
                        if (!instance->stream) break;
                    }
                    GAME_DELETE_BYTES(items);
                    voices->voices = 0;
                }
                if (voices->pan) {
                    GAME_DELETE_BYTES(voices->pan);
                    voices->pan = 0;
                }
                GAME_DELETE_BYTES(voices);
                stream->voices = 0;
            }
            if (stream->buffer) fn_801480C0(stream->buffer);
            stream->buffer = 0;
        }
        break;
    }
    }
    return 0;
}

// 0x8014B9A0 (288 bytes): releases the sound memory of an object when no other object uses it
void PlatformReleaseSoundMemory__FP10ItemObject(ItemObject* object) {
    ChannelData* channels = object->channels;
    int release = 1;
    if (channels) {
        if (object->Info()->type == ITEM_SAMPLE) release = AudioDriver::DriverPointer->samples.UnlockSample(object->header.linkedID);
        if (release) {
            int count = object->Info()->NumberOfChannels();
            for (int i = 0; i < count; i++) {
                if (object->Info()->type == ITEM_STREAM)
                    PlatformStreamFreeBuffer__FPv(channels[i].address);
                else
                    GCNFreeSPUMemory__FP6VAGMEM(channels[i].address);
            }
            GAME_DELETE_BYTES(channels);
            if (release) AudioDriver::DriverPointer->soundMemoryUsed -= object->soundMemorySize;
        }
        object->channels = 0;
        object->soundMemorySize = 0;
    }
}
}

enum StreamStatus { STREAM_STATUS_10 = 10, STREAM_STATUS_12 = 12, STREAM_NOT_READY = 14 };

// What fn_8014D05C reports about a stream.
struct StreamPosition {
    unsigned int size;
    int position;
    float sampleRate;
};

// The buffers for streams in sound memory.
struct StreamBuffer {
    unsigned int address;
    int used;
};
struct StreamPool {
    int count;
    int bufferSize;
    StreamBuffer buffers[1];
};

// A listener preset of the game: the last 15 values of AAA_THREE_D_LISTENER.
struct ListenerPreset {
    float fields0[3];
    float reverb[12];
};
struct ListenerSource {
    char unknown0[48];
    ListenerPreset* preset;
};

struct MicMatrix {
    vector3 right;
    vector3 top;
    vector3 front;
};

extern "C" {
// The file functions of the game.
extern void* (*_STDIO_Open)(const char*, const char*);
extern int (*_STDIO_Close)(void*);
extern int (*_STDIO_Seek)(void*, int, int);
extern int (*lbl_802A6738)(void*, void*, int);                                              // read
extern int (*lbl_802A6748)(void*);                                                          // tell
extern int (*lbl_802A6754)(const char*, int (*)(void*, int, int), int, unsigned int, unsigned int);  // starts a read
extern int (*lbl_802A6758)();                                                               // services the reads

extern int lbl_802A6890;             // the number of the last asynchronous read
extern int lbl_802A68C8;             // the reverb is running
extern int lbl_8030AA00;             // shows the streams on the screen
extern MicMatrix lbl_8030B580;
extern volatile int lbl_8031FF80;           // the heap of the operating system
extern AAA_THREE_D_LISTENER _g3DListener;
extern int gbListenerChanged;
extern StreamPool* _gStreamPool;

unsigned int PlatformReturnFreeAudioMem__Fv(int region);
void fn_8024E544(AudioTime*, int seconds);
void fn_8024E54C(AudioTime*, int milliseconds);

void* fn_800312B8(int, unsigned int);    // OSAllocFromHeap
void fn_800313B4(int, void*);            // OSFreeToHeap
void _InitSys();
void fn_80017EE4(void (*)(void*, void*), void*);  // AXRegisterAuxACallback
void fn_8001860C(int);                   // AXSetMode
int fn_8015070C(Reverb*);        // starts the reverb
int fn_80150778(Reverb*);        // stops the reverb
int fn_801507C4(Reverb*);        // changes the reverb
void fn_80150834(void*, void*);          // the reverb callback
void fn_80150A44();                      // MIXQuit
void fn_80150A48(int);                   // MIXSetSoundMode
void fn_80151AC8();

int fn_8013A210(int, int, const char*, ...);  // text on the screen
int x_sprintf__FPcPCce(char*, const char*, ...);
char* x_strncpy__FPcPCcUi(char*, const char*, unsigned int);
double x_GetTime__Fv();
void x_srand(unsigned int);
float x_sqrt__Ff(float);

char* BuildFileName__FiPc(int id, const char* name);
int PlatformGetFileHandleAndBaseOffsetByName__FPcPPvPi(const char*, void**, int*);
void Cheap3DCalcMicMatrix();
int Cheap3DCalc3DEffects__FP13AudioInstanceP5PAN3D(AudioInstance*, PAN3D*);
void fn_8014CF08(AudioInstance*, AudioInstance*);
}

static inline bool DisableInterrupts() {
    bool enabled = true;
    if (!fn_80032A14()) enabled = false;
    return enabled;
}
static inline VoiceInterface* Voices(AudioInstance* instance) {
    VoiceInterface* voices = 0;
    switch (instance->object->header.type) {
    case ITEM_SAMPLE: voices = instance->voices; break;
    case ITEM_STREAM: voices = instance->stream->voices; break;
    }
    return voices;
}
// A volume of 0 to 1 in tenths of a decibel.
static inline int ToDecibels(float volume) {
    if (volume < 0.00001f) return -960;
    if (volume >= 1.0f) return 0;
    int decibels = int(x_log10__Ff(volume) * 20.0f * 10.0f);
    if (decibels > 0) decibels = 0;
    if (decibels < -960) decibels = -960;
    return decibels;
}
// Takes the stream of the instance that owns this object.
static inline void ShareStream(AudioInstance* instance) {
    AudioInstance* owner = AudioDriver::DriverPointer->items.FindInstancePtrByID(instance->object->id);
    if (owner && owner != instance) fn_8014CF08(owner, instance);
}

extern "C" {

// 0x8014BAC0: PlatformGetSoundMemHeader: moves the data of a sample to sound memory
int fn_8014BAC0(ItemObject* object) {
    int result = 0;
    ItemHeader* info = object->Info();
    if (info->type == ITEM_SAMPLE) {
        int count = info->NumberOfChannels();
        if (count < 1 || count > 16) {
            count = 1;
            info->format = (info->format & ~0xFF) | 1;
        }
        ChannelData* channels = object->channels;
        char* source = object->data;
        if (!channels) {
            channels = static_cast<ChannelData*>(!_g_GameAllocator ? new char[count * sizeof(ChannelData)]
                                                                   : _g_GameAllocator->allocate(count * sizeof(ChannelData)));
            if (count == 1) {
                int size = (object->header.size + 63) & ~31;
                source += 96;
                x_memcpy_pointer(&channels->header, object->data, 96);
                channels->address = fn_80143708(size, 0, "", 0);
                if (!channels->address) {
                    GameRelease(channels);
                    result = -1;
                    goto done;
                }
                channels->size = size;
                fn_801439DC(source, channels->address, size, 0);
                channels->nibbleAddress = channels->address * 2;
            } else {
                source += 4;
                unsigned short interleave = *reinterpret_cast<unsigned short*>(source);
                source += 4;
                source += count * 96;
                unsigned int size = object->header.size - (8 + count * 96);
                size /= count;
                unsigned int roundedSize = (size + 31) & ~31;
                char* buffer = new char[roundedSize];
                ChannelData* channel = channels;
                for (int i = 0; i < count; ++i, ++channel) {
                    unsigned int done = 0;
                    char* to = buffer;
                    x_memcpy_pointer(&channel->header, object->data + 8 + i * 96, 96);
                    const char* from = source + i * interleave;
                    do {
                        x_memcpy_pointer(to, from, interleave);
                        done += interleave;
                        to += interleave;
                        from += interleave * count;
                    } while (done < size);
                    if (roundedSize > size) x_memset__FPvii(buffer + size, 0, roundedSize - size);
                    channel->address = fn_80143708(roundedSize, 0, "", 0);
                    channel->size = roundedSize;
                    fn_801439DC(buffer, channel->address, roundedSize, 0);
                    channel->nibbleAddress = channel->address * 2;
                }
                delete[] buffer;
            }
            source = object->data;
            delete[] source;
            object->data = 0;
            object->channels = channels;
            if (AudioDriver::DriverPointer->samples.PreInsertTest())
                AudioDriver::DriverPointer->samples.InsertSample(object->header.linkedID, channels);
        }
        object->parms->SetSampleRate(channels->header.sampleRate);
    }
done:
    return result;
}

// 0x8014BDCC: PlatformSet3DListenerParms. mask tells which values to take.
void fn_8014BDCC(unsigned int mask, AAA_THREE_D_LISTENER* values) {
    if ((mask & 1) && x_memcmp__FPCvT0i(&_g3DListener.position, &values->position, 12)) {
        x_memcpy_pointer(&_g3DListener.position, &values->position, 12);
        gbListenerChanged = 1;
    }
    if ((mask & 2) && x_memcmp__FPCvT0i(&_g3DListener.velocity, &values->velocity, 12)) {
        x_memcpy_pointer(&_g3DListener.velocity, &values->velocity, 12);
        gbListenerChanged = 1;
    }
    if ((mask & 4) && x_memcmp__FPCvT0i(&_g3DListener.front, &values->front, 12)) {
        x_memcpy_pointer(&_g3DListener.front, &values->front, 12);
        gbListenerChanged = 1;
    }
    if ((mask & 8) && x_memcmp__FPCvT0i(&_g3DListener.top, &values->top, 12)) {
        x_memcpy_pointer(&_g3DListener.top, &values->top, 12);
        gbListenerChanged = 1;
    }
    if (mask & 12) {
        lbl_8030B580.front.x = _g3DListener.front.x;
        lbl_8030B580.front.y = _g3DListener.front.y;
        lbl_8030B580.front.z = _g3DListener.front.z;
        lbl_8030B580.top.x = _g3DListener.top.x;
        lbl_8030B580.top.y = _g3DListener.top.y;
        lbl_8030B580.top.z = _g3DListener.top.z;
        Cheap3DCalcMicMatrix();
    }
    if ((mask & 16) && x_memcmp__FPCvT0i(&_g3DListener.field48, &values->field48, 4)) {
        x_memcpy_pointer(&_g3DListener.field48, &values->field48, 4);
        gbListenerChanged = 1;
    }
    if ((mask & 32) && x_memcmp__FPCvT0i(&_g3DListener.field52, &values->field52, 4)) {
        x_memcpy_pointer(&_g3DListener.field52, &values->field52, 4);
        gbListenerChanged = 1;
    }
    if ((mask & 64) && x_memcmp__FPCvT0i(&_g3DListener.field56, &values->field56, 4)) {
        x_memcpy_pointer(&_g3DListener.field56, &values->field56, 4);
        gbListenerChanged = 1;
    }
    if (mask & 128) {
        Reverb* reverb = &lbl_8030B5C0;
        reverb->coloration = (values->reverb[11] - 20.0f) / 19080.0f;
        if (reverb->coloration > 1.0f) reverb->coloration = 1.0f;
        if (reverb->coloration < 0.0f) reverb->coloration = 0.0f;
        reverb->preDelay = values->reverb[8];
        if (reverb->preDelay > 0.1f) reverb->preDelay = 0.1f;
        if (reverb->preDelay < 0.0f) reverb->preDelay = 0.0f;
        reverb->mix = values->reverb[0];
        if (reverb->mix > 1.0f) reverb->mix = 1.0f;
        if (reverb->mix < 0.0f) reverb->mix = 0.0f;
        reverb->time = values->reverb[3] * 0.5f;
        if (reverb->time > 10.0f) reverb->time = 10.0f;
        if (reverb->time < 0.01f) reverb->time = 0.01f;
        reverb->damping = values->reverb[4] * 0.5f;
        if (reverb->damping > 1.0f) reverb->damping = 1.0f;
        if (reverb->damping < 0.0f) reverb->damping = 0.0f;
        bool enabled = DisableInterrupts();
        if (reverb->coloration == 0.0f && reverb->mix == 0.0f && reverb->time == 0.01f && reverb->damping == 0.0f &&
            reverb->preDelay == 0.0f) {
            if (lbl_802A68C8) {
                fn_80150778(reverb);
                fn_80017EE4(0, 0);
                lbl_802A68C8 = 0;
            }
        } else if (lbl_802A68C8) {
            fn_801507C4(&lbl_8030B5C0);
        } else {
            fn_8015070C(&lbl_8030B5C0);
            fn_80017EE4(fn_80150834, &lbl_8030B5C0);
            lbl_802A68C8 = 1;
        }
        fn_80032A3C(enabled);
    }
}

// 0x8014C204
void PlatformSet3DSampleModulatorValue__FP13AudioInstance15AAA_3DPARM_NAMEPv(AudioInstance* instance, int parm, void* values) {
    VoiceInterface* voices = 0;
    ItemHeader* info = instance->object->Info();
    if (info->Is3D()) {
        switch (info->type) {
        case ITEM_SAMPLE: voices = instance->voices; break;
        case ITEM_STREAM: voices = instance->stream->voices; break;
        }
        int copies = instance->copies;
        if (copies <= 0) copies = 1;
        for (int i = 0; i < copies; ++i) {
            Voice* voice = &voices->voices[i];
            switch (instance->object->header.type) {
            case ITEM_SAMPLE:
            case ITEM_STREAM:
                if (voice->hardware) {
                    switch (parm) {
                    case 0:
                    case 1:
                    case 3: instance->flags |= INSTANCE_3D_CHANGED; break;
                    case 5: {
                        bool enabled = DisableInterrupts();
                        if (voice->hardware) fn_8015193C(voice->hardware, int((static_cast<float*>(values)[2] - 0.5f) * 2000.0f));
                        fn_80032A3C(enabled);
                        break;
                    }
                    case 7: {
                        Instance3DParms* parms = static_cast<Instance3DParms*>(values);
                        PlatformSet3DSampleModulatorValue__FP13AudioInstance15AAA_3DPARM_NAMEPv(instance, 0, parms);
                        PlatformSet3DSampleModulatorValue__FP13AudioInstance15AAA_3DPARM_NAMEPv(instance, 4, &parms->field64);
                        PlatformSet3DSampleModulatorValue__FP13AudioInstance15AAA_3DPARM_NAMEPv(instance, 5, &parms->reverb);
                        break;
                    }
                    }
                }
                break;
            }
        }
    }
}

// The volume of a sound at this distance.
static inline float Attenuation(const Instance3DParms* parms, float distance) {
    float loss;
    if (distance <= parms->minimumDistance) return 1.0f;
    if (distance >= parms->maximumDistance)
        loss = 1.0f + parms->rolloff / parms->minimumDistance * (parms->maximumDistance - parms->minimumDistance);
    else
        loss = 1.0f + parms->rolloff / parms->minimumDistance * (distance - parms->minimumDistance);
    return x_pow__Fff(10.0f, x_log10__Ff(loss) * -20.0f / 20.0f);
}

// 0x8014C3B4: the volume and direction of a 3D sound for the listener
int Cheap3DCalc3DEffects__FP13AudioInstanceP5PAN3D(AudioInstance* instance, PAN3D* pan) {
    Instance3DParms* parms = instance->parms3D;
    float side = 0.0f;
    float front = 0.0f;
    vector3 offset;
    offset.x = parms->position.x - _g3DListener.position.x;
    offset.y = parms->position.y - _g3DListener.position.y;
    offset.z = parms->position.z - _g3DListener.position.z;
    float distance = x_sqrt__Ff(offset.x * offset.x + offset.y * offset.y + offset.z * offset.z);
    pan->volume = Attenuation(parms, distance);
    if (pan->volume < 0.00001f) {
        pan->volume = 0.0f;
        return 0;
    }
    if (pan->volume > 1.0f) pan->volume = 1.0f;
    vector3 local;
    local.x = offset.x * lbl_8030B580.right.x + offset.y * lbl_8030B580.right.y + offset.z * lbl_8030B580.right.z;
    local.y = offset.x * lbl_8030B580.top.x + offset.y * lbl_8030B580.top.y + offset.z * lbl_8030B580.top.z;
    local.z = offset.x * lbl_8030B580.front.x + offset.y * lbl_8030B580.front.y + offset.z * lbl_8030B580.front.z;
    if (distance > 0.00001f) {
        front = local.z / distance;
        side = local.x / distance;
    }
    if (front > 1.0f) front = 1.0f;
    if (front < -1.0f) front = -1.0f;
    if (side > 1.0f) side = 1.0f;
    if (side < -1.0f) side = -1.0f;
    pan->front = front;
    pan->side = side * 0.5f;
    return 0;
}

// 0x8014C5D4
void Platform_Cheap3DUpdate__FP13AudioInstance(AudioInstance* instance) {
    ItemHeader* info = instance->object->Info();
    if (info->Is3D() && (gbListenerChanged || (instance->flags & INSTANCE_3D_CHANGED))) {
        VoiceInterface* voices;
        switch (info->type) {
        case ITEM_SAMPLE: voices = instance->voices; break;
        case ITEM_STREAM: voices = instance->stream->voices; break;
        default: return;
        }
        instance->flags &= ~INSTANCE_3D_CHANGED;
        Cheap3DCalc3DEffects__FP13AudioInstanceP5PAN3D(instance, voices->pan);
        PlatformSetSampleModulatorValue__FP13AudioInstance13AAA_PARM_NAMEfb(instance, PARM_VOLUME, instance->volume * voices->pan->volume, false);
        if (voices->pan->volume != 0.0f) {
            PlatformSetSampleModulatorValue__FP13AudioInstance13AAA_PARM_NAMEfb(instance, PARM_PAN, voices->pan->side, false);
            PlatformSetSampleModulatorValue__FP13AudioInstance13AAA_PARM_NAMEfb(instance, PARM_2, voices->pan->front, false);
        }
    }
}

// 0x8014C6D0: PlatformShareStreamInterface: frees the buffers of a stream, or takes the stream of the owner
void fn_8014C6D0(AudioInstance*, AudioInstance* instance) {
    StreamInterface* stream = instance->stream;
    if (!stream) {
        ShareStream(instance);
    } else {
        ItemObject* object = instance->object;
        ChannelData* channels = object->channels;
        if (stream->voices->voices) {
            GameRelease(stream->voices->voices);
            stream->voices->voices = 0;
        }
        int count = object->Info()->NumberOfChannels();
        if (channels) {
            for (int i = 0; i < count; ++i) {
                if (object->Info()->type == ITEM_STREAM)
                    PlatformStreamFreeBuffer__FPv(channels[i].address);
                else
                    GCNFreeSPUMemory__FP6VAGMEM(channels[i].address);
                channels[i].address = 0;
                channels[i].size = 0;
                channels[i].nibbleAddress = 0;
            }
        }
        if (stream->buffer) {
            fn_801480C0(stream->buffer);
            stream->buffer = 0;
        }
        stream->status = STREAM_STATUS_10;
    }
}

// 0x8014C81C: gives the buffers and the state of a stream to another instance
void PlatformSwapStreamSegments__FP13AudioInstanceP13AudioInstance(AudioInstance* source, AudioInstance* target) {
    ChannelData* from = source->object->channels;
    ChannelData* to = target->object->channels;
    int count = source->object->header.NumberOfChannels();
    for (int i = 0; i < count; ++i) {
        to->address = from->address;
        from->address = 0;
        to->size = from->size;
        to->nibbleAddress = from->nibbleAddress;
        ++to;
        ++from;
    }
    StreamInterface* old = source->stream;
    StreamInterface* stream = target->stream;
    VoiceInterface* oldVoices = old->voices;
    VoiceInterface* voices = stream->voices;
    stream->buffer = old->buffer;
    old->buffer = 0;
    old->readPosition = 0;
    stream->readPosition = 0;
    stream->bufferSize = stream->halfSize;
    stream->chunkReady = old->chunkReady;
    stream->lastPosition = old->lastPosition;
    stream->position = old->position;
    stream->status = STREAM_STATUS_12;
    old->mode = 0;
    stream->mode = 1;
    voices->voices = oldVoices->voices;
    oldVoices->voices = 0;
    stream->time.seconds = old->time.seconds;
    int milliseconds = old->time.milliseconds;
    stream->time.milliseconds = milliseconds;
    stream->segment = old->segment;
    x_memcpy_pointer(&stream->segments[0], &old->segments[0], sizeof(StreamSegment));
    x_memcpy_pointer(&stream->segments[1], &old->segments[1], sizeof(StreamSegment));
    target->playState = source->playState;
    source->playState = PLAY_STOPPED;
    source->object->users--;
    target->object->users++;
    target->volume = source->volume;
    if (target->playState == PLAY_FADING) {
        target->fade84 = source->fade84;
        target->fade88 = source->fade88;
    }
}

enum { STREAM_BUFFER_SIZE = 65536 + 128 };

// 0x8014C984: PlatformStreamAllocateMemory: two buffers for each stream
int fn_8014C984(int streams) {
    int count = streams * 2;
    int result = 0;
    int size = STREAM_BUFFER_SIZE;
    if (_gStreamPool) {
        for (int i = 0; i < _gStreamPool->count; ++i) {
            if (!_gStreamPool->buffers[i].used) GCNFreeSPUMemory__FP6VAGMEM(_gStreamPool->buffers[i].address);
        }
        __dt__8CPosTypeFv(_gStreamPool);
        _gStreamPool = 0;
    }
    if (count > 0) {
        int bytes = sizeof(StreamPool) + (count - 1) * sizeof(StreamBuffer);
        _gStreamPool = static_cast<StreamPool*>(fn_801386E4(bytes, "", 0));
        x_memset__FPvii(_gStreamPool, 0, bytes);
        _gStreamPool->bufferSize = size;
        _gStreamPool->count = count;
        for (int i = 0; i < count; ++i) {
            _gStreamPool->buffers[i].used = 0;
            _gStreamPool->buffers[i].address = fn_80143708(STREAM_BUFFER_SIZE, 0, "", 0);
            if (!_gStreamPool->buffers[i].address) {
                result = -500;
                _gStreamPool->buffers[i].used = 1;
            }
        }
    }
    return result;
}

// 0x8014CAE8
void SetListenerProperties(ListenerSource* source) {
    AAA_THREE_D_LISTENER listener;
    ListenerPreset* preset = source->preset;
    listener.field48 = preset->fields0[0];
    listener.field52 = preset->fields0[1];
    listener.field56 = preset->fields0[2];
    listener.reverb[0] = preset->reverb[0];
    listener.reverb[1] = preset->reverb[1];
    listener.reverb[2] = preset->reverb[2];
    listener.reverb[3] = preset->reverb[3];
    listener.reverb[4] = preset->reverb[4];
    listener.reverb[5] = preset->reverb[5];
    listener.reverb[6] = preset->reverb[6];
    listener.reverb[7] = preset->reverb[7];
    listener.reverb[8] = preset->reverb[8];
    listener.reverb[9] = preset->reverb[9];
    listener.reverb[10] = preset->reverb[10];
    listener.reverb[11] = preset->reverb[11];
    AudioDriver::DriverPointer->Set3dListenerValue(240, &listener);
}

// 0x8014CB94: the volume of an instance in tenths of a decibel
int fn_8014CB94(AudioInstance* instance) {
    VoiceInterface* voices = 0;
    float category;
    AudioDriver::DriverPointer->CategoryGetModulatorValue(instance->object->header.category, PARM_VOLUME, &category);
    float volume = instance->volume * category;
    switch (instance->object->header.type) {
    case ITEM_SAMPLE: voices = instance->voices; break;
    case ITEM_STREAM: voices = instance->stream->voices; break;
    }
    if (instance->object->header.Is3D()) volume *= voices->pan->volume;
    return ToDecibels(volume);
}

// 0x8014CC9C: the pan of an instance for the mixer
int fn_8014CC9C(AudioInstance* instance) {
    float pan = instance->pan;
    VoiceInterface* voices = Voices(instance);
    if (instance->object->header.Is3D()) pan += voices->pan->side;
    int value = int(pan * 64.0f + 64.0f);
    if (value < lbl_802A68C4) value = lbl_802A68C4;
    if (value > lbl_802A68C0) value = lbl_802A68C0;
    return value;
}

// 0x8014CD38: the front to back pan of an instance for the mixer
int fn_8014CD38(AudioInstance* instance) {
    float front = 1.0f;
    VoiceInterface* voices = Voices(instance);
    unsigned int flags = instance->object->header.flags;
    if (flags & ITEM_IS_3D) front = voices->pan->front;
    if (flags & ITEM_HAS_PAN) front = instance->parms3D->position.y;
    int value = int(front * 64.0f + 64.0f);
    if (value < lbl_802A68C4) value = lbl_802A68C4;
    if (value > lbl_802A68C0) value = lbl_802A68C0;
    if (AudioDriver::DriverPointer->speakers <= 1) value = lbl_802A68C0;
    return value;
}

// 0x8014CDFC: PlatformReadFile: the contents of a file, or null
char* fn_8014CDFC(const char* name) {
    char* data = 0;
    void* file = _STDIO_Open(name, "rb");
    if (file) {
        _STDIO_Seek(file, 0, 2);
        int size = lbl_802A6748(file);
        data = static_cast<char*>(GameAllocate(size));
        if (data) {
            _STDIO_Seek(file, 0, 0);
            lbl_802A6738(file, data, size);
        }
        _STDIO_Close(file);
    }
    return data;
}

// 0x8014CF08: PlatformDupSIForSharedStream: a copy of the stream of source for target
void fn_8014CF08(AudioInstance* source, AudioInstance* target) {
    StreamInterface* old = source->stream;
    StreamInterface* stream = static_cast<StreamInterface*>(GameAllocate(sizeof(StreamInterface)));
    VoiceInterface* header = static_cast<VoiceInterface*>(GameAllocate(sizeof(VoiceInterface)));
    x_memcpy_pointer(stream, old, sizeof(StreamInterface));
    x_memcpy_pointer(header, old->voices, sizeof(VoiceInterface));
    header->field0 = 1;
    if (old->voices->pan) {
        PAN3D* pan = static_cast<PAN3D*>(GameAllocate(sizeof(PAN3D)));
        x_memcpy_pointer(pan, old->voices->pan, sizeof(PAN3D));
        header->pan = pan;
    }
    stream->voices = header;
    stream->instance = target;
    target->stream = stream;
    target->Restore3DDefaultModulatorValue(13);
    target->RestoreDefaultModulatorValue(7);
}

// 0x8014D05C: the size, position and sample rate of a stream
int fn_8014D05C(AudioInstance* instance, StreamPosition* result) {
    int channels = instance->object->header.NumberOfChannels();
    int found = -1;
    x_memset__FPvii(result, 0, sizeof(StreamPosition));
    if (instance->object->header.type != ITEM_STREAM) return -102;
    StreamInterface* stream = instance->stream;
    if (!stream || !stream->voices) return -208;
    result->size = stream->voices->size;
    float pitch = instance->pitch;
    float category;
    AudioDriver::DriverPointer->CategoryGetModulatorValue(instance->object->header.category, PARM_PITCH, &category);
    pitch += category;
    pitch = x_pow__Fff(2.0f, pitch / 1200.0f);
    pitch *= static_cast<unsigned int>(instance->object->parms->SampleRate());
    result->sampleRate = pitch;
    if (!(stream->position &&
          (instance->State() == PLAY_STATE_5 || instance->State() == PLAY_PLAYING || instance->State() == PLAY_FADING)))
        return 0;
    for (int i = 0; i < 2 && found == -1; ++i) {
        if (stream->segments[i].start < stream->segments[i].end) {
            if (stream->position >= stream->segments[i].start && stream->position <= stream->segments[i].end) found = i;
        } else {
            if (stream->position >= stream->segments[i].start || stream->position <= stream->segments[i].end) found = i;
        }
    }
    if (found == -1) return 0;
    if (stream->segments[found].start < stream->segments[found].end || stream->position >= stream->segments[found].start)
        result->position = stream->position - stream->segments[found].start + stream->segments[found].offset;
    else
        result->position = stream->position + (stream->instance->object->channels->size - stream->segments[found].start) +
                           stream->segments[found].offset;
    result->position *= channels;
    return 0;
}

// 0x8014D284: memory of the operating system heap for the reverb
void* fn_8014D284(int size) {
    void* memory = fn_800312B8(lbl_8031FF80, size);
    if (!memory) {
        x_printf__FPCce("Sound memory overrun on alloc of %i bytes. Please shrink the size of x_memory's heap.\n", size);
        memory = fn_801386E4(size, "", 0);
    }
    return memory;
}

// 0x8014D2EC
void fn_8014D2EC(void* memory) { fn_800313B4(lbl_8031FF80, memory); }

// 0x8014D318: the hardware took the voice away
void fn_8014D318(HardwareVoice* hardware) {
    Voice* voice = hardware->owner;
    if (voice) {
        fn_801518C4(voice->hardware);
        voice->hardware = 0;
    }
    AudioDriver::DriverPointer->voicesUsed--;
}

// 0x8014D36C
void fn_8014D36C() {
    int enabled = fn_80032A28();
    fn_80151AC8();
    fn_80032A3C(enabled);
}

// 0x8014D3A4: the end of an asynchronous read
int fn_8014D3A4(void* data, int size, int number) {
    if (lbl_802A6890 == number) {
        AudioDriver::DriverPointer->reply.done = 1;
        AudioDriver::DriverPointer->reply.size = size;
        x_memcpy_pointer(AudioDriver::DriverPointer->reply.data, data, size);
    } else {
        x_printf__FPCce("AudioAsync Collision Avoided...\n");
    }
    return 0;
}

// 0x8014D410: stops the sound hardware
int fn_8014D410(int) {
    int result = 0;
    if (lbl_802A68B8) {
        lbl_802A68B8 = 0;
        if (lbl_802A68A0) __dt__8CPosTypeFv(lbl_802A68A0);
        lbl_802A68A0 = 0;
        if (lbl_802A68A4) __dt__8CPosTypeFv(lbl_802A68A4);
        lbl_802A68A4 = 0;
        if (lbl_802A68C8) {
            fn_80150778(&lbl_8030B5C0);
            fn_80017EE4(0, 0);
            lbl_802A68C8 = 0;
        }
        fn_80150A44();
        _InitSys();
    }
    return result;
}

// 0x8014D4B4
void PlatformPumpSoundHardware__Fv() {
    gbListenerChanged = 0;
    lbl_802A6758();
    if (lbl_8030AA00 > 0) {
        fn_8013A210(1, 19, "Stereo Stream [1]: %i", lbl_8030B500[0]);
        fn_8013A210(1, 20, "Stereo Stream [2]: %i", lbl_8030B500[1]);
        fn_8013A210(1, 21, "Mono Stream [1]: %i", lbl_8030B500[2]);
        fn_8013A210(1, 22, "Mono Stream [2]: %i", lbl_8030B500[3]);
        fn_8013A210(1, 23, "Mono Stream [3]: %i", lbl_8030B500[4]);
    }
}

// 0x8014D598: a blocking read
void fn_8014D598(void* file, AAAIOP_ReadReply* reply, unsigned int size, unsigned int offset, int origin) {
    reply->done = 1;
    _STDIO_Seek(file, offset, origin);
    reply->size = lbl_802A6738(file, reply->data, size);
}

// 0x8014D608
int PlatformAsyncReadFileBlock__FiPcP10ItemObjectP16AAAIOP_ReadReplyUiUiUi(int id, const char* name, ItemObject* object, AAAIOP_ReadReply* reply,
                                                                         unsigned int size, unsigned int offset, unsigned int origin) {
    const char* fileName = BuildFileName__FiPc(id, name);
    int result;
    if (!fileName) {
        void* file = object->file;
        int base = 0;
        PlatformGetFileHandleAndBaseOffsetByID__FiPPvPiPc(id, &file, &base, name);
        object->file = file;
        object->fileOffset = base;
        _STDIO_Seek(file, offset + base, origin);
        int read = lbl_802A6738(file, reply->data, size);
        reply->done = 1;
        reply->size = read;
        result = read;
    } else {
        reply->done = 0;
        reply->size = 0;
        lbl_802A6754(fileName, fn_8014D3A4, ++lbl_802A6890, offset, size);
        result = 0;
    }
    return result;
}

// 0x8014D714: is the read done?
int fn_8014D714(void*, AAAIOP_ReadReply* reply, int) {
    lbl_802A6758();
    return reply->done;
}

// 0x8014D750
void fn_8014D750() {}

// 0x8014D754
void fn_8014D754(AudioInstance* instance) { fn_8014A250(instance); }

// 0x8014D774
int PlatformGetNumberOfChannels__Fv() { return 48; }

// 0x8014D77C: are there free voices for this instance?
int fn_8014D77C(AudioInstance* instance) {
    return instance->object->header.NumberOfChannels() < 48 - AudioDriver::DriverPointer->voicesUsed;
}

// 0x8014D7A4
int PlatformProcessMessageQueue__Fv() { return 0; }

// 0x8014D7AC
int fn_8014D7AC(ItemObject*, const void*, int) { return 1; }

// 0x8014D7B4
void fn_8014D7B4(void*, ItemObject*, AAAIOP_ReadReply*, unsigned short) {}

// 0x8014D7B8: finds the data of a stream, after the sample headers
int fn_8014D7B8(AudioInstance* instance, const void*, int) {
    StreamInterface* stream = instance->stream;
    int channels = instance->object->header.NumberOfChannels();
    if (channels == 1) {
        stream->fileOffset = instance->object->fileOffset + 96;
        stream->voices->size = instance->object->header.size - 96;
    } else {
        stream->fileOffset = instance->object->fileOffset + (8 + channels * 96);
        stream->voices->size = instance->object->header.size - (8 + channels * 96);
    }
    return 1;
}

// 0x8014D820
void fn_8014D820(AudioInstance* instance) {
    StreamInterface* stream = instance->stream;
    stream->status = STREAM_STATUS_12;
    stream->buffered = 0;
    stream->chunkReady = 0;
}

// 0x8014D83C: the place and size of the next read of a stream
void fn_8014D83C(AudioInstance* instance, int* offset, int* size) {
    StreamInterface* stream = instance->stream;
    VoiceInterface* header = stream->voices;
    *offset = stream->readPosition + stream->fileOffset;
    *size = 65536;
    if (stream->readPosition >= header->size) {
        stream->readPosition = 0;
        *offset = stream->fileOffset;
    }
    if (*size + stream->readPosition > header->size) *size = header->size - stream->readPosition;
    unsigned int total = stream->halfSize * instance->object->header.NumberOfChannels();
    if (*size + stream->buffered > total) *size = total - stream->buffered;
    stream->readPosition += *size;
}

// 0x8014D8DC: PlatformLoadStreamBuffer: returns 1 when the buffer is full
int fn_8014D8DC(AudioInstance* instance, const void* data, int size) {
    StreamInterface* stream = instance->stream;
    VoiceInterface* header = stream->voices;
    int result = 0;
    if (stream->buffered + size > stream->halfSize * instance->object->header.NumberOfChannels()) x_printf__FPCce("Stream Stuff Error!!!\n");
    x_memcpy_pointer(stream->buffer + stream->buffered, data, size);
    stream->buffered += size;
    if (stream->buffered >= stream->halfSize * instance->object->header.NumberOfChannels() || stream->readPosition >= header->size) {
        result = 1;
        stream->chunkReady = 1;
    }
    return result;
}

// 0x8014D9A0
void fn_8014D9A0(AudioInstance* instance) {
    StreamInterface* stream = instance->stream;
    x_memset__FPvii(&stream->segments[0], 0, sizeof(StreamSegment));
    x_memset__FPvii(&stream->segments[1], 0, sizeof(StreamSegment));
    stream->segment = -1;
    stream->mode = 0;
    stream->position = 0;
    stream->lastPosition = 0;
}

// 0x8014DA00: PlatformGetStreamStatus
int fn_8014DA00(AudioInstance* instance) {
    if (instance->object->header.type == ITEM_STREAM) {
        if (instance->stream) return instance->stream->status;
        if (instance->flags & INSTANCE_IN_STREAM_LIST) ShareStream(instance);
    }
    return STREAM_NOT_READY;
}

// 0x8014DA88: PlatformSetStreamStatus
void fn_8014DA88(AudioInstance* instance, int status) {
    if (instance->object->header.type == ITEM_STREAM) instance->stream->status = status;
}

// 0x8014DAA4
void PlatformUpdateTime__FP11AudioDriver(AudioDriver*) {
    float time = x_GetTime__Fv();
    int seconds = int(time);
    short milliseconds = short((time - float(seconds)) * 1000.0f);
    AudioTime* now = &AudioDriver::m_FrameTime;
    fn_8024E544(now, seconds);
    fn_8024E54C(now, milliseconds);
}

// 0x8014DB44
void PlatformFreeStreamCaches__FP13AudioInstance(AudioInstance*) {}

// 0x8014DB48
void fn_8014DB48() { x_srand(static_cast<unsigned int>(x_GetTime__Fv())); }

// 0x8014DBA4: the one or two parts of a ring buffer that a write covers
int PS2_GetWritePointers(ChannelData* ring, unsigned int position, unsigned int size, unsigned int* start1, unsigned int* size1,
                         unsigned int* start2, unsigned int* size2) {
    *start2 = 0;
    *size2 = 0;
    *start1 = ring->address + position;
    *size1 = size;
    if (position + size > ring->size) {
        *size1 = ring->size - position;
        *start2 = ring->address;
        *size2 = size - *size1;
    }
    return 0;
}

// 0x8014DBF8
int PlatformCheckRoom__FUi(unsigned int size) {
    unsigned int room = PlatformReturnFreeAudioMem__Fv(0);
    int result;
    if (int(room) == -4)
        result = 1;
    else
        result = size < room;
    return result;
}

// 0x8014DC44: the right direction of the listener
void Cheap3DCalcMicMatrix() {
    lbl_8030B580.right.x = lbl_8030B580.top.y * lbl_8030B580.front.z - lbl_8030B580.top.z * lbl_8030B580.front.y;
    lbl_8030B580.right.y = lbl_8030B580.top.z * lbl_8030B580.front.x - lbl_8030B580.top.x * lbl_8030B580.front.z;
    lbl_8030B580.right.z = lbl_8030B580.top.x * lbl_8030B580.front.y - lbl_8030B580.top.y * lbl_8030B580.front.x;
}

// 0x8014DC8C: MyExtractPath: the part of a file name before the last separator
void fn_8014DC8C(const char* name, char* path) {
    int length = 0;
    int end = 0;
    for (const unsigned char* text = reinterpret_cast<const unsigned char*>(name); *text; ++text) {
        ++length;
        if (*text == ':' || *text == '\\' || *text == '/') end = length;
    }
    x_strncpy__FPcPCcUi(path, name, end);
    path[end] = 0;
}

// 0x8014DD14
int fn_8014DD14(AudioInstance* instance) {
    StreamInterface* stream = instance->stream;
    if (instance->object->header.type != ITEM_STREAM) return 0;
    if (!stream) return 0;
    return stream->segments[0].state == 1;
}

// 0x8014DD54
int fn_8014DD54(AudioInstance* instance) {
    if (instance->object->header.type != ITEM_STREAM) return 0;
    return instance->stream->chunkReady;
}

// 0x8014DD78
int PlatformGetFileHandleAndBaseOffsetByID__FiPPvPiPc(int id, void** file, int* base, const char* name) {
    return PlatformGetFileHandleAndBaseOffsetByName__FPcPPvPi(BuildFileName__FiPc(id, name), file, base);
}

// 0x8014DDB8
int PlatformGetFileHandleAndBaseOffsetByName__FPcPPvPi(const char* name, void** file, int* base) {
    int found = 1;
    *base = 0;
    *file = _STDIO_Open(name, "rb");
    if (!*file) found = 0;
    return found;
}

// 0x8014DE18
void PlatformReleaseFileHandleAsNeeded__FPv(void* file) {
    if (file) _STDIO_Close(file);
}

// 0x8014DE4C
char* BuildFileName__FiPc(int id, const char* name) {
    static char fName[256];
    x_strcpy__FPcPCc(fName, AudioDriver::DriverPointer->path);
    x_sprintf__FPcPCce(fName + x_strlen__FPCc(fName), "%07d%s", id, name);
    return fName;
}

// 0x8014DEBC: PlatformResolveHWInterface: uses the sample that is already in sound memory
int fn_8014DEBC(ItemObject* object) {
    SampleManager& samples = AudioDriver::DriverPointer->samples;
    ChannelData* channels = static_cast<ChannelData*>(samples.FindSamplePointer(object->header.linkedID));
    int result;
    if (channels) {
        object->channels = channels;
        object->parms->SetSampleRate(channels->header.sampleRate);
        samples.LockSample(object->header.linkedID);
        result = 1;
    } else {
        result = 0;
    }
    return result;
}

// 0x8014DF40: a buffer of the pool, or new sound memory
unsigned int fn_8014DF40(int size, int) {
    unsigned int address = 0;
    if (_gStreamPool && size <= _gStreamPool->bufferSize) {
        for (int i = 0; i < _gStreamPool->count && !address; ++i) {
            if (!_gStreamPool->buffers[i].used) {
                address = _gStreamPool->buffers[i].address;
                _gStreamPool->buffers[i].used = 1;
            }
        }
    }
    if (!address) address = fn_80143708(size, 0, "", 0);
    return address;
}

// 0x8014DFEC
void PlatformStreamFreeBuffer__FPv(unsigned int address) {
    int found = 0;
    if (_gStreamPool) {
        for (int i = 0; i < _gStreamPool->count && !found; ++i) {
            if (_gStreamPool->buffers[i].address == address) {
                _gStreamPool->buffers[i].used = 0;
                found = 1;
            }
        }
    }
    if (!found) GCNFreeSPUMemory__FP6VAGMEM(address);
}

// 0x8014E074
void PlatformSetHeadPhoneState__Fb(bool) {}

// 0x8014E078: sets the speaker configuration
void fn_8014E078(int configuration) {
    switch (configuration) {
    case 0:
        fn_8001860C(0);
        fn_80150A48(0);
        break;
    case 1:
        fn_8001860C(0);
        fn_80150A48(1);
        break;
    case 2:
        fn_8001860C(2);
        fn_80150A48(3);
        break;
    }
}

// 0x8014E0F0
void fn_8014E0F0(AudioInstance*) {}

// 0x8014E0F4: the volume of an instance that has one of the volume controllers
int fn_8014E0F4(AudioInstance* instance) {
    int volume = -960;
    ItemModulations* modulations = instance->object->modulations;
    if (modulations) {
        int count = modulations->count;
        for (int i = 0; i < count; ++i) {
            switch (modulations->items[i].id) {
            case 11:
            case 12:
            case 13:
            case 16: volume = fn_8014CB94(instance); break;
            }
        }
    }
    return volume;
}

// 0x8014E174
void fn_8014E174(AudioInstance*) {}
}
