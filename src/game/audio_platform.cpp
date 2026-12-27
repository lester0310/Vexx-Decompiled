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

extern void* _g_Game;
char* s_pStereoStreamBuffers = 0;         // buffers of the stereo streams
char* s_pMonoStreamBuffers = 0;         // buffers of the mono streams
unsigned int s_StereoBuffersInUse = 0;  // stereo buffers in use, one bit for each
unsigned int s_MonoBuffersInUse = 0;  // mono buffers in use
unsigned int s_StereoBufferCount = 2;  // number of stereo buffers
unsigned int s_MonoBufferCount = 3;  // number of mono buffers
int gbHWInitialized = 0;           // is the sound hardware started?
int gbListenerChanged = 0;
int s_MaxHardwarePan = 125;           // largest pan value of the hardware
int s_MinHardwarePan = 2;           // smallest pan value
int lbl_802A68C8 = 0;             // the reverb is running
int lbl_802A68CC = 0;             // no code of the game uses this number and the next one
int lbl_802A68D0 = 0;
struct StreamPool;
StreamPool* _gStreamPool = 0;     // the memory for the streams that PlatformStreamReserve sets aside

void LogWarning__5CGameFPCce(void* game, const char* text, ...);
float x_log10__Ff(float);
float x_pow__Fff(float, float);

int OSDisableInterrupts();         // OSDisableInterrupts
int OSEnableInterrupts();         // OSEnableInterrupts
void OSRestoreInterrupts(int);     // OSRestoreInterrupts
void AIInit(int);     // the audio interface
void AXInit();        // AXInit
void MIXInit();        // MIXInit
void AXFXSetHooks(void* (*allocate)(int), void (*release)(void*));
void AXRegisterCallback(void (*callback)());
HardwareVoice* AXAcquireVoice(int priority, void (*callback)(HardwareVoice*), Voice* owner);  // AXAcquireVoice
void AXFreeVoice(HardwareVoice*);                                                          // AXFreeVoice
void AXSetVoiceSrcType(HardwareVoice*, int);                                                     // AXSetVoiceSrcType
void AXSetVoiceState(HardwareVoice*, int);                                                     // AXSetVoiceState
void AXSetVoiceType(HardwareVoice*, int);                                                     // AXSetVoiceType
void AXSetVoiceAddr(HardwareVoice*, VoiceAddress*);                                           // AXSetVoiceAddr
void AXSetVoiceAdpcm(HardwareVoice*, VoiceAdpcm*);                                             // AXSetVoiceAdpcm
void AXSetVoiceSrc(HardwareVoice*, VoiceRate*);                                              // AXSetVoiceSrc
void AXSetVoiceSrcRatio(HardwareVoice*, float);                                                   // AXSetVoiceSrcRatio
void AXSetVoiceAdpcmLoop(HardwareVoice*, VoiceAdpcmLoop*);                                         // AXSetVoiceAdpcmLoop
void MIXInitChannel(HardwareVoice*, int mode, int input, int auxA, int auxB, int pan, int surround, int fader);  // MIXInitChannel
void MIXReleaseChannel(HardwareVoice*);       // MIXReleaseChannel
void MIXSetInput(HardwareVoice*, int);  // MIXSetInput
void MIXAuxAPostFader(HardwareVoice*);       // MIXAuxAPostFader
void MIXSetAuxA(HardwareVoice*, int);  // MIXSetAuxA
void MIXAuxBPostFader(HardwareVoice*);       // MIXAuxBPostFader
void MIXSetAuxB(HardwareVoice*, int);  // MIXSetAuxB
void MIXSetPan(HardwareVoice*, int);  // MIXSetPan
void MIXSetSPan(HardwareVoice*, int);  // MIXSetSPan
void MIXSetFader(HardwareVoice*, int);  // MIXSetFader

void GCNInitSPUMemory__FPv(int);
unsigned int GCNAllocateSPUMemory__Fii(unsigned int size, int, const char* file, int line);
void GCNCopyToSPUMemory__FPvPvUii(const void* source, unsigned int address, unsigned int size, int wait);  // copies to sound memory
void* GCNFillSPUMemory__FPviUi(unsigned int address, int value, unsigned int size);                     // fills sound memory
void GCNFreeSPUMemory__FP6VAGMEM(unsigned int);

int PS2_GetWritePointers(ChannelData*, unsigned int offset, unsigned int size, unsigned int* first, unsigned int* firstSize, unsigned int* second,
                         unsigned int* secondSize);
void PlatformSet3DSampleModulatorValue__FP13AudioInstance15AAA_3DPARM_NAMEPv(AudioInstance*, int, void*);
void PlatformSwapStreamSegments__FP13AudioInstanceP13AudioInstance(AudioInstance*, AudioInstance*);
void PlatformStreamFreeBuffer__FPv(unsigned int);
void PlatformFreeStreamCaches__FP13AudioInstance(AudioInstance*);
int InstanceVolume__FP13AudioInstance(AudioInstance*);  // the volume
int InstancePan__FP13AudioInstance(AudioInstance*);  // the pan
int InstanceSurroundPan__FP13AudioInstance(AudioInstance*);  // the surround pan
void* AllocateReverbMemory__Fi(int);
void FreeReverbMemory__FPv(void*);
void VoiceDropCallback__FPv(HardwareVoice*);
void AudioFrameCallback__Fv();
unsigned int PlatformStreamAllocateMemory__FiPv(int, int);
void PatformRestartStreamPlay__FP13AudioInstance(AudioInstance*);
int ModulatedInstanceVolume__FP13AudioInstance(AudioInstance*);  // the first auxiliary channel
void PlatformRewindStream__FP13AudioInstance(AudioInstance*);

int WriteStreamBuffer__FPv(void*);
int PlatformPlaySound__FP13AudioInstancei(AudioInstance*, int);
void PlatformSetSampleModulatorValue__FP13AudioInstance13AAA_PARM_NAMEfb(AudioInstance*, AAA_PARM_NAME, float, bool);
int PlatformPumpStreamingSound__FP13AudioInstance(AudioInstance*);

// A volume in tenths of a decibel.
inline int VolumeToDecibels(float volume) {
    if (volume < 0.00001f) return SILENCE;
    if (volume >= 1.0f) return 0;
    int decibels = static_cast<int>(x_log10__Ff(volume) * 20.0f * 10.0f);
    if (decibels > 0) decibels = 0;
    if (decibels < SILENCE) decibels = SILENCE;
    return decibels;
}

inline unsigned int RoundUp32(unsigned int size) { return (size + 31) & ~31; }


// The pan of the hardware for a pan value from -1 to 1.
inline int HardwarePan(float pan) {
    int position = static_cast<int>(pan * 64.0f + 64.0f);
    if (position < s_MinHardwarePan) position = s_MinHardwarePan;
    if (position > s_MaxHardwarePan) position = s_MaxHardwarePan;
    return position;
}

inline HardwareVoice* AcquireVoice(AudioInstance* instance, Voice* voice) {
    int priority = static_cast<unsigned int>(instance->object->parms->priority) * 31 / 99;
    if (priority > 31) priority = 31;
    return AXAcquireVoice(priority, VoiceDropCallback__FPv, voice);
}
inline void ReleaseVoice(Voice* voice) {
    MIXReleaseChannel(voice->hardware);
    AXFreeVoice(voice->hardware);
    AudioDriver::DriverPointer->voicesUsed--;
    voice->hardware = 0;
}
inline void ResumeVoice(HardwareVoice* hardware) {
    if (hardware->loopFlag == 1)
        AXSetVoiceState(hardware, 1);
    else if (hardware->loopAddressHigh != hardware->currentAddressHigh || hardware->loopAddressLow != hardware->currentAddressLow)
        AXSetVoiceState(hardware, 1);
}

inline void SetToFrameTime(AudioTime* time) {
    AudioTime* now = &AudioDriver::m_FrameTime;
    time->seconds = now->seconds;
    int milliseconds = now->milliseconds;
    time->milliseconds = milliseconds;
}

inline void RequestStreamData(AudioInstance* instance) {
    StreamInterface* stream = instance->stream;
    stream->buffered = 0;
    stream->status = STREAM_NEEDS_DATA;
    stream->chunkReady = 0;
}

// The header of a stream file with more than one channel.
struct StreamHeader {
    int field0;
    unsigned short interleave;
    unsigned short field6;
    SampleHeader headers[1];
};
}

enum StreamStatus { STREAM_STATUS_10 = 10, STREAM_STATUS_12 = 12, STREAM_NOT_READY = 14 };

// What PlatformGetStreamPosition__FP13AudioInstancePv reports about a stream.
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
extern int (*_STDIO_Read)(void*, void*, int);                                              // read
extern int (*_STDIO_Tell)(void*);                                                          // tell
extern int (*_STDIO_AsyncLoad)(const char*, int (*)(void*, int, int), int, unsigned int, unsigned int);  // starts a read
extern int (*_STDIO_Synchronize)();                                                               // services the reads

extern int lbl_802A6890;             // the number of the last asynchronous read
extern int SoundProfileSettings__13DebugSettings;             // shows the streams on the screen
// The memory of the platform's part of the sound system
static char fName[256];                   // the last name that BuildFileName made
static int lbl_8030B500[5];               // the objects that own the stream buffers
static AAA_THREE_D_LISTENER _g3DListener;
static MicMatrix gLXFMatrix;
static int lbl_8030B5A4;                  // a silent block of sound memory
static Reverb lbl_8030B5C0 __attribute__((aligned(32)));
// INFERRED: the 32 bytes behind each buffer; retail leaves them free
static char lbl_8030B720[0x8000 + 32] __attribute__((aligned(32)));  // the data of the even channels of a stream
static char lbl_80313740[0x8000 + 32] __attribute__((aligned(32)));  // the data of the odd channels
extern volatile int __OSCurrHeap;           // the heap of the operating system

unsigned int PlatformReturnFreeAudioMem__Fv(int region);
void SetSeconds__9AudioTimeFi(AudioTime*, int seconds);
void SetMilliseconds__9AudioTimeFi(AudioTime*, int milliseconds);

void* OSAllocFromHeap(int, unsigned int);    // OSAllocFromHeap
void OSFreeToHeap(int, void*);            // OSFreeToHeap
void AXQuit();
void AXRegisterAuxACallback(void (*)(void*, void*), void*);  // AXRegisterAuxACallback
void AXSetMode(int);                   // AXSetMode
int AXFXReverbStdInit(Reverb*);        // starts the reverb
int AXFXReverbStdShutdown(Reverb*);        // stops the reverb
int AXFXReverbStdSettings(Reverb*);        // changes the reverb
void AXFXReverbStdCallback(void*, void*);          // the reverb callback
void MIXQuit();                      // MIXQuit
void MIXSetSoundMode(int);                   // MIXSetSoundMode
void MIXUpdateSettings();

int x_printfxy__FiiPCce(int, int, const char*, ...);  // text on the screen
int x_sprintf__FPcPCce(char*, const char*, ...);
char* x_strncpy__FPcPCcUi(char*, const char*, unsigned int);
double x_GetTime__Fv();
void x_srand(unsigned int);
float x_sqrt__Ff(float);

char* BuildFileName__FiPc(int id, const char* name);
int PlatformGetFileHandleAndBaseOffsetByName__FPcPPvPi(const char*, void**, int*);
void Cheap3DCalcMicMatrix();
int Cheap3DCalc3DEffects__FP13AudioInstanceP5PAN3D(AudioInstance*, PAN3D*);
void PlatformDupSIForSharedStream__FP13AudioInstanceP13AudioInstance(AudioInstance*, AudioInstance*);
}

static inline bool DisableInterrupts() {
    bool enabled = true;
    if (!OSDisableInterrupts()) enabled = false;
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
    if (owner && owner != instance) PlatformDupSIForSharedStream__FP13AudioInstanceP13AudioInstance(owner, instance);
}

// The functions marked inline are small functions that retail emits after all
// others, but with their strings in the order of the source. The pragmas make
// this file their home, so they are normal globals in .text.
#pragma implementation
#pragma interface

extern "C" {

// String literals from x_debug.hpp.
extern const char lbl_802728A0[72] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp\0OS HALTED in DebugHalt()\n";

static inline void* SystemAllocate(int size) { return x_fn_malloc__FiPCci(size, "", 0); }

// 0x80147D84 (828 bytes): takes a free stream buffer for an object
// Name INFERRED (not recovered): describes what the code does.
char* GetFreeStreamBuffer__Fiii(int size, int channels, int id) {
    char* buffer = 0;
    unsigned int i;
    if (size > LARGEST_STREAM_HALF) return 0;
    if (channels == 2) {
        for (i = 0; i < s_StereoBufferCount && !buffer; i++) {
            if (!(s_StereoBuffersInUse & (1 << i))) {
                s_StereoBuffersInUse |= 1 << i;
                buffer = s_pStereoStreamBuffers + i * STEREO_BUFFER_SIZE;
                lbl_8030B500[i] = id;
            }
        }
        if (!buffer) {
            LogWarning__5CGameFPCce(_g_Game, "\n*** Stereo stream overflow trying to play sound: %i! ***");
            LogWarning__5CGameFPCce(_g_Game, "*** Stereo stream 1: %s ***", s_StereoBuffersInUse & 1 ? "Used" : "Empty");
            LogWarning__5CGameFPCce(_g_Game, "*** Stereo stream 2: %s ***", s_StereoBuffersInUse & 2 ? "Used" : "Empty");
            LogWarning__5CGameFPCce(_g_Game, "*** Stereo stream 1 IID: %i ***", lbl_8030B500[0]);
            LogWarning__5CGameFPCce(_g_Game, "*** Stereo stream 2 IID: %i ***\n", lbl_8030B500[1]);
        }
    } else if (channels == 1) {
        for (i = 0; i < s_MonoBufferCount && !buffer; i++) {
            if (!(s_MonoBuffersInUse & (1 << i))) {
                s_MonoBuffersInUse |= 1 << i;
                buffer = s_pMonoStreamBuffers + i * MONO_BUFFER_SIZE;
                lbl_8030B500[s_StereoBufferCount + i] = id;
            }
        }
        if (!buffer) {
            LogWarning__5CGameFPCce(_g_Game, "\n*** Mono stream overflow trying to play sound: %i! ***");
            LogWarning__5CGameFPCce(_g_Game, "*** Mono stream 1: %s ***", s_MonoBuffersInUse & 1 ? "Used" : "Empty");
            LogWarning__5CGameFPCce(_g_Game, "*** Mono stream 2: %s ***", s_MonoBuffersInUse & 2 ? "Used" : "Empty");
            LogWarning__5CGameFPCce(_g_Game, "*** Mono stream 3: %s ***", s_MonoBuffersInUse & 4 ? "Used" : "Empty");
            LogWarning__5CGameFPCce(_g_Game, "*** Mono stream 1 IID: %i ***", lbl_8030B500[2]);
            LogWarning__5CGameFPCce(_g_Game, "*** Mono stream 2 IID: %i ***", lbl_8030B500[3]);
            LogWarning__5CGameFPCce(_g_Game, "*** Mono stream 3 IID: %i ***\n", lbl_8030B500[4]);
        }
    }
    return buffer;
}

// 0x801480C0 (332 bytes): gives a stream buffer back
// Name INFERRED (not recovered): describes what the code does.
void ReleaseStreamBuffer__FPc(char* buffer) {
    if (buffer >= s_pStereoStreamBuffers && buffer < s_pStereoStreamBuffers + s_StereoBufferCount * STEREO_BUFFER_SIZE) {
        for (unsigned int i = 0; i < s_StereoBufferCount; i++) {
            if (buffer >= s_pStereoStreamBuffers + i * STEREO_BUFFER_SIZE && buffer < s_pStereoStreamBuffers + (i + 1) * STEREO_BUFFER_SIZE) {
                s_StereoBuffersInUse &= ~(1 << i);
                lbl_8030B500[i] = -1;
            }
        }
    } else if (buffer >= s_pMonoStreamBuffers && buffer < s_pMonoStreamBuffers + s_MonoBufferCount * MONO_BUFFER_SIZE) {
        for (unsigned int i = 0; i < s_MonoBufferCount; i++) {
            if (buffer >= s_pMonoStreamBuffers + i * MONO_BUFFER_SIZE && buffer < s_pMonoStreamBuffers + (i + 1) * MONO_BUFFER_SIZE) {
                s_MonoBuffersInUse &= ~(1 << i);
                lbl_8030B500[s_StereoBufferCount + i] = -1;
            }
        }
    }
}

// 0x8014820C (272 bytes): the first copy of an instance that does not play, or else the oldest one
// Name INFERRED (not recovered): describes what the code does.
int ChooseInstanceCopy__FP13AudioInstance(AudioInstance* instance) {
    int found = -1;
    int copies = instance->copies;
    ItemHeader* header = &instance->object->header;
    int channels = header->NumberOfChannels();
    Voice* voices = instance->voices->voices;
    if (copies == 0 || copies == 1) return 0;
    if (header->type != ITEM_SAMPLE) return 0;
    int i;
    for (i = 0; i < copies && found == -1; i++) {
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
        for (i = 0; i < copies; i++) {
            if (voices[i * channels].time.seconds < seconds || (voices[i * channels].time.seconds == seconds && voices[i * channels].time.milliseconds < milliseconds)) {
                milliseconds = voices[i * channels].time.milliseconds;
                seconds = voices[i * channels].time.seconds;
                found = i;
            }
        }
    }
    return found;
}

// 0x8014D284: memory of the operating system heap for the reverb
// Name INFERRED (not recovered): describes what the code does.
inline void* AllocateReverbMemory__Fi(int size) {
    void* memory = OSAllocFromHeap(__OSCurrHeap, size);
    if (!memory) {
        x_printf__FPCce("Sound memory overrun on alloc of %i bytes. Please shrink the size of x_memory's heap.\n", size);
        memory = SystemAllocate(size);
    }
    return memory;
}

// 0x8014D2EC
// Name INFERRED (not recovered): describes what the code does.
inline void FreeReverbMemory__FPv(void* memory) { OSFreeToHeap(__OSCurrHeap, memory); }

// 0x8014D318: the hardware took the voice away
// Name INFERRED (not recovered): describes what the code does.
inline void VoiceDropCallback__FPv(HardwareVoice* hardware) {
    Voice* voice = hardware->owner;
    if (voice) {
        MIXReleaseChannel(voice->hardware);
        voice->hardware = 0;
    }
    AudioDriver::DriverPointer->voicesUsed--;
}

// 0x8014D36C
// Name INFERRED (not recovered): describes what the code does.
inline void AudioFrameCallback__Fv() {
    int enabled = OSEnableInterrupts();
    MIXUpdateSettings();
    OSRestoreInterrupts(enabled);
}

// 0x8014D3A4: the end of an asynchronous read
// Name INFERRED (not recovered): describes what the code does.
inline int AsyncReadCallback__FPvii(void* data, int size, int number) {
    if (lbl_802A6890 == number) {
        AudioDriver::DriverPointer->reply.done = 1;
        AudioDriver::DriverPointer->reply.size = size;
        x_memcpy_pointer(AudioDriver::DriverPointer->reply.data, data, size);
    } else {
        x_printf__FPCce("AudioAsync Collision Avoided...\n");
    }
    return 0;
}

// 0x8014831C (388 bytes): sets the volume of the voices of a sound
// Name INFERRED (not recovered): describes what the code does.
void UpdateVoiceVolume__FP13AudioInstancePvPvif(AudioInstance* instance, Voice* voice, VoiceInterface* voices, int, float volume) {
    ItemHeader* header = &instance->object->header;
    int channels = header->NumberOfChannels();
    if (voice->state) {
        float categoryVolume;
        AudioDriver::DriverPointer->CategoryGetModulatorValue(header->category, PARM_VOLUME, &categoryVolume);
        float level = instance->volume * categoryVolume * volume;
        volume = level;
        if (instance->object->header.Is3D()) volume *= voices->pan->volume;
        float decibels = VolumeToDecibels(volume);
        bool enabled = OSDisableInterrupts();
        for (int i = 0; i < channels; i++) {
            if (voice[i].hardware) MIXSetFader(voice[i].hardware, static_cast<int>(decibels));
        }
        OSRestoreInterrupts(enabled);
    }
}

// 0x801484A0 (556 bytes): finds the half of the buffer of a stream that needs new data, or -1
int Stream_GetWriteBuffer__FP15STREAMINTERFACE(StreamInterface* stream) {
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
    int enabled = OSEnableInterrupts();
    HardwareVoice* hardware = stream->voices->voices->hardware;
    if (!hardware) return -1;
    unsigned int position = *reinterpret_cast<unsigned int*>(&hardware->currentAddressHigh);
    position -= channel->nibbleAddress;
    OSRestoreInterrupts(enabled);
    position /= 2;
    stream->position = position;
    if (stream->segments[next].start < stream->segments[next].end) {
        if (position >= stream->segments[next].start && position <= stream->segments[next].end) inside = true;
    } else {
        if (position < stream->segments[next].start) {
            if (position <= stream->segments[next].end) inside = true;
        } else {
            inside = true;
        }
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

// The Dolphin SDK macro: a size in whole cache lines.
#define OSRoundUp32B(x) (((unsigned int)(x) + 32 - 1) & ~(32 - 1))

// The history of the decoder is empty when a stream begins again at the start of its buffer.
static inline void RestartDecoder(StreamInterface* stream, int channel, unsigned char predictorScale) {
    VoiceAdpcmLoop loop;
    loop.predictorScale = predictorScale;
    loop.history1 = 0;
    loop.history2 = 0;
    HardwareVoice* hardware = stream->voices->voices[channel].hardware;
    if (hardware) AXSetVoiceAdpcmLoop(hardware, &loop);
}

// 0x801486CC (2036 bytes): copies the data of a stream to a half of its buffer in sound memory
int WriteStreamBuffer__FPv(void* streamInterface) {
    int result = 1;
    StreamInterface* stream = static_cast<StreamInterface*>(streamInterface);
    int i;
    unsigned int length;
    SetToFrameTime(&stream->time);
    int segment = stream->segment;
    int next = (segment + 1) % 2;
    ItemObject* object = stream->instance->object;
    int count = object->Info()->NumberOfChannels();
    ChannelData* channels = object->channels;
    unsigned int first;
    unsigned int firstSize;
    unsigned int second;
    unsigned int secondSize;
    if (stream->segments[next].state == SEGMENT_EMPTY) {
        for (i = 0; i < count; i++) {
            unsigned int size = stream->mode != STREAM_ENDING ? stream->buffered / count : stream->halfSize / (count * 2);
            PS2_GetWritePointers(&channels[i], 0, size, &first, &firstSize, &second, &secondSize);
            if (!second) {
                if (count == 1) {
                    length = OSRoundUp32B(stream->buffered);
                    unsigned int filled = length;
                    if (length < stream->halfSize / 4) filled = OSRoundUp32B(stream->halfSize / 4);
                    if (filled > stream->buffered) x_memset__FPvii(stream->buffer + stream->buffered, 0, filled - stream->buffered);
                    GCNCopyToSPUMemory__FPvPvUii(stream->buffer, first, filled, 1);
                    stream->chunkReady = 0;
                    bool enabled = OSDisableInterrupts();
                    RestartDecoder(stream, 0, stream->buffer[0]);
                    OSRestoreInterrupts(enabled);
                    stream->segments[segment].start = 0;
                    stream->segments[segment].end = length;
                    stream->segments[segment].state = SEGMENT_FILLED;
                    stream->segments[segment].offset = stream->readPosition - stream->buffered;
                    stream->segment = segment;
                    stream->mode = STREAM_PLAYING;
                } else {
                    unsigned int interleave = stream->instance->object->parms->BlockAlign();
                    unsigned int stride = interleave * count;
                    int blocks = stream->buffered / count / interleave;
                    char* source = stream->buffer + interleave * i;
                    char* data = i & 1 ? lbl_80313740 : lbl_8030B720;
                    for (int j = 0; j < blocks; j++) {
                        x_memcpy_pointer(data, source, interleave);
                        data += interleave;
                        source += stride;
                    }
                    data = i & 1 ? lbl_80313740 : lbl_8030B720;
                    length = OSRoundUp32B(firstSize);
                    if (length > stream->buffered / count) x_memset__FPvii(data + stream->buffered / count, 0, length - stream->buffered / count);
                    GCNCopyToSPUMemory__FPvPvUii(data, first, length, 1);
                    stream->chunkReady = 0;
                    bool enabled = OSDisableInterrupts();
                    RestartDecoder(stream, i, data[0]);
                    OSRestoreInterrupts(enabled);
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
        for (i = 0; i < count; i++) {
            unsigned int size = stream->mode != STREAM_ENDING ? stream->buffered / count : stream->halfSize / (count * 2);
            PS2_GetWritePointers(&channels[i], start, size, &first, &firstSize, &second, &secondSize);
            if (stream->mode == STREAM_ENDING) {
                length = OSRoundUp32B(firstSize);
                GCNFillSPUMemory__FPviUi(first, 0, length);
                if (!second) {
                    stream->segments[segment].end = start + length;
                } else {
                    length = OSRoundUp32B(secondSize);
                    GCNFillSPUMemory__FPviUi(second, 0, length);
                    stream->segments[segment].end = length;
                }
                stream->mode = STREAM_ENDED;
                stream->segment = segment;
            } else if (count == 1) {
                length = OSRoundUp32B(firstSize);
                if (length > firstSize) x_memset__FPvii(stream->buffer + firstSize, 0, length - firstSize);
                GCNCopyToSPUMemory__FPvPvUii(stream->buffer, first, length, 1);
                stream->chunkReady = 0;
                stream->segments[segment].offset = stream->readPosition - stream->buffered;
                if (!second) {
                    stream->segments[segment].end = start + length;
                    if (first == channels->address) {
                        bool enabled = OSDisableInterrupts();
                        RestartDecoder(stream, 0, stream->buffer[0]);
                        OSRestoreInterrupts(enabled);
                    }
                } else {
                    char* buffer = stream->buffer;
                    length = OSRoundUp32B(secondSize);
                    unsigned int offset = firstSize;
                    char* data = buffer + offset;
                    if (length > secondSize) x_memset__FPvii(data + secondSize, 0, length - secondSize);
                    GCNCopyToSPUMemory__FPvPvUii(data, second, length, 1);
                    bool enabled = OSDisableInterrupts();
                    RestartDecoder(stream, 0, buffer[offset]);
                    OSRestoreInterrupts(enabled);
                }
            } else {
                unsigned int interleave = stream->instance->object->parms->BlockAlign();
                unsigned int stride = interleave * count;
                int blocks = stream->buffered / count / interleave;
                char* source = stream->buffer + interleave * i;
                char* data = i & 1 ? lbl_80313740 : lbl_8030B720;
                for (int j = 0; j < blocks; j++) {
                    x_memcpy_pointer(data, source, interleave);
                    data += interleave;
                    source += stride;
                }
                data = i & 1 ? lbl_80313740 : lbl_8030B720;
                length = OSRoundUp32B(firstSize);
                if (length > stream->buffered / count) x_memset__FPvii(data + stream->buffered / count, 0, length - stream->buffered / count);
                GCNCopyToSPUMemory__FPvPvUii(data, first, length, 1);
                stream->chunkReady = 0;
                stream->segments[segment].offset = stream->readPosition - stream->buffered;
                if (!second) {
                    stream->segments[segment].end = start + length;
                    if (first == channels->address) {
                        bool enabled = OSDisableInterrupts();
                        RestartDecoder(stream, i, data[0]);
                        OSRestoreInterrupts(enabled);
                    }
                } else {
                    unsigned int offset = firstSize;
                    char* rest = data + offset;
                    length = OSRoundUp32B(secondSize);
                    stream->segments[segment].end = length;
                    if (length > secondSize) x_memset__FPvii(rest + secondSize, 0, length - secondSize);
                    GCNCopyToSPUMemory__FPvPvUii(rest, second, length, 1);
                    bool enabled = OSDisableInterrupts();
                    RestartDecoder(stream, i, data[offset]);
                    OSRestoreInterrupts(enabled);
                }
            }
        }
        stream->segment = segment;
    }
    return result;
}

// 0x80148EC0 (360 bytes): starts the sound hardware
int PlatformInitializeSound__FiPv(int, const char*) {
    if (gbHWInitialized) return -1;
    gbHWInitialized = 1;
    for (unsigned int i = 0; i < s_StereoBufferCount + s_MonoBufferCount; i++) lbl_8030B500[i] = -1;
    s_StereoBuffersInUse = 0;
    s_MonoBuffersInUse = 0;
    s_pStereoStreamBuffers = static_cast<char*>(SystemAllocate(s_StereoBufferCount * STEREO_BUFFER_SIZE));
    s_pMonoStreamBuffers = static_cast<char*>(SystemAllocate(s_MonoBufferCount * MONO_BUFFER_SIZE));
    AIInit(0);
    AXInit();
    MIXInit();
    GCNInitSPUMemory__FPv(0);
    lbl_8030B5A4 = GCNAllocateSPUMemory__Fii(1280, 0, "", 0);
    GCNFillSPUMemory__FPviUi(lbl_8030B5A4, 0, 1280);
    AXFXSetHooks(AllocateReverbMemory__Fi, FreeReverbMemory__FPv);
    AXRegisterCallback(AudioFrameCallback__Fv);
    lbl_8030B5C0.disabled = 0;
    lbl_8030B5C0.coloration = 0.0f;
    lbl_8030B5C0.mix = 0.0f;
    lbl_8030B5C0.time = 0.0f;
    lbl_8030B5C0.damping = 0.0f;
    lbl_8030B5C0.preDelay = 0.0f;
    PlatformSetMSS__F13SPEAKERCONFIG(2);
    return -1;
}

// 0x8014D410: stops the sound hardware
inline int PlatformAbortSound__FPv(int) {
    int result = 0;
    if (gbHWInitialized) {
        gbHWInitialized = 0;
        if (s_pStereoStreamBuffers) x_free__FPv(s_pStereoStreamBuffers);
        s_pStereoStreamBuffers = 0;
        if (s_pMonoStreamBuffers) x_free__FPv(s_pMonoStreamBuffers);
        s_pMonoStreamBuffers = 0;
        if (lbl_802A68C8) {
            AXFXReverbStdShutdown(&lbl_8030B5C0);
            AXRegisterAuxACallback(0, 0);
            lbl_802A68C8 = 0;
        }
        MIXQuit();
        AXQuit();
    }
    return result;
}

// 0x8014D4B4
inline void PlatformPumpSoundHardware__Fv() {
    gbListenerChanged = 0;
    _STDIO_Synchronize();
    if (SoundProfileSettings__13DebugSettings > 0) {
        x_printfxy__FiiPCce(1, 19, "Stereo Stream [1]: %i", lbl_8030B500[0]);
        x_printfxy__FiiPCce(1, 20, "Stereo Stream [2]: %i", lbl_8030B500[1]);
        x_printfxy__FiiPCce(1, 21, "Mono Stream [1]: %i", lbl_8030B500[2]);
        x_printfxy__FiiPCce(1, 22, "Mono Stream [2]: %i", lbl_8030B500[3]);
        x_printfxy__FiiPCce(1, 23, "Mono Stream [3]: %i", lbl_8030B500[4]);
    }
}

// Opens a file of the game for reading.
static inline void* OpenForReading(const char* name) { return _STDIO_Open(name, "rb"); }

// PLAY_ANY_COPY asks for a copy that is free.
static inline void SelectCopy(AudioInstance* instance, int* copy) {
    if (*copy == PLAY_ANY_COPY) *copy = ChooseInstanceCopy__FP13AudioInstance(instance);
}

// 0x80149028 (2144 bytes): starts the voices of one copy of a sound. PLAY_ANY_COPY uses the best copy.
int PlatformPlaySound__FP13AudioInstancei(AudioInstance* instance, int copy) {
    int index = copy;
    int i;
    if (!instance->voices) return AUDIO_FAILED;
    if (instance->object->parms->MaxPlayCount()) {
        int users = instance->object->users;
        if (users >= instance->object->parms->MaxPlayCount() + 1) return AUDIO_TOO_MANY_USERS;
    }
    SelectCopy(instance, &index);
    ItemHeader* header = &instance->object->header;
    ChannelData* channels = instance->object->channels;
    int count = header->NumberOfChannels();
    if (!channels) return AUDIO_FAILED;
    ChannelData* channel = channels;
    switch (header->type) {
    case ITEM_SAMPLE: {
        if (!instance->voices) return AUDIO_FAILED;
        Voice* voices = &instance->voices->voices[index * count];
        if (!voices) return AUDIO_FAILED;
        if (voices->state) {
            if (voices->state == VOICE_PLAYING) voices->state = VOICE_RESTART;
            return AUDIO_OK;
        }
        bool enabled = OSDisableInterrupts();
        for (i = 0; i < count; i++) {
            Voice* voice = &voices[i];
            if (!voice->hardware) {
                voice->hardware = AcquireVoice(instance, voice);
                if (!voice->hardware) {
                    if (i > 0) {
                        MIXReleaseChannel(voices->hardware);
                        AXFreeVoice(voices->hardware);
                        AudioDriver::DriverPointer->voicesUsed--;
                        voices->hardware = 0;
                    }
                    OSRestoreInterrupts(enabled);
                    return AUDIO_FAILED;
                }
                AudioDriver::DriverPointer->voicesUsed++;
            }
            AXSetVoiceType(voice->hardware, 0);
            if (voice->hardware->state == 1) AXSetVoiceState(voice->hardware, 0);
            MIXInitChannel(voice->hardware, 0, 0, ModulatedInstanceVolume__FP13AudioInstance(instance), SILENCE, InstancePan__FP13AudioInstance(instance), InstanceSurroundPan__FP13AudioInstance(instance), InstanceVolume__FP13AudioInstance(instance));
            MIXAuxAPostFader(voice->hardware);
            MIXAuxBPostFader(voice->hardware);
        }
        OSRestoreInterrupts(enabled);
        for (i = 0; i < count; i++) {
            VoiceAddress address;
            x_memset__FPvii(&address, 0, sizeof(address));
            address.format = 0;
            if (instance->loops == 0) {
                address.loopFlag = 1;
                address.loopAddressHigh = (channels[i].nibbleAddress + 2) >> 16;
                address.loopAddressLow = channels[i].nibbleAddress + 2;
            } else {
                address.loopFlag = 0;
                address.loopAddressHigh = static_cast<unsigned int>(lbl_8030B5A4 * 2 + 2) >> 16;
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
            enabled = OSDisableInterrupts();
            if (voices[i].hardware) {
                AXSetVoiceAddr(voices[i].hardware, &address);
                AXSetVoiceAdpcm(voices[i].hardware, &adpcm);
                AXSetVoiceAdpcmLoop(voices[i].hardware, &loop);
            }
            OSRestoreInterrupts(enabled);
            voices[i].state = VOICE_PLAYING;
        }
        if (instance->playState == PLAY_FADING) instance->SetModulatorValue(PARM_VOLUME, instance->startVolume, true);
        instance->playState = PLAY_PLAYING;
        PlatformSetSampleModulatorValue__FP13AudioInstance13AAA_PARM_NAMEfb(instance, PARM_PITCH, instance->pitch, false);
        if (instance->object->header.flags & ITEM_IS_3D) {
            PlatformSet3DSampleModulatorValue__FP13AudioInstance15AAA_3DPARM_NAMEPv(instance, 7, instance->parms3D);
            Platform_Cheap3DUpdate__FP13AudioInstance(instance);
        } else {
            if (instance->object->header.flags & ITEM_HAS_PAN)
                PlatformSetSampleModulatorValue__FP13AudioInstance13AAA_PARM_NAMEfb(instance, PARM_2, 0.0f, false);
            PlatformSetSampleModulatorValue__FP13AudioInstance13AAA_PARM_NAMEfb(instance, PARM_VOLUME, instance->volume, false);
            PlatformSetSampleModulatorValue__FP13AudioInstance13AAA_PARM_NAMEfb(instance, PARM_PAN, instance->pan, false);
        }
        enabled = OSDisableInterrupts();
        for (i = 0; i < count; i++) {
            if (voices[i].hardware) AXSetVoiceState(voices[i].hardware, 1);
        }
        OSRestoreInterrupts(enabled);
        voices->time.milliseconds = AudioDriver::m_FrameTime.milliseconds;
        voices->time.seconds = AudioDriver::m_FrameTime.seconds;
        break;
    }
    case ITEM_STREAM: {
        StreamInterface* stream = instance->stream;
        Voice* voices = stream->voices->voices;
        if (!stream->voices || !voices) return AUDIO_FAILED;
        bool enabled = OSDisableInterrupts();
        for (i = 0; i < count; i++) {
            if (!voices[i].hardware) {
                voices[i].hardware = AcquireVoice(instance, &voices[i]);
                if (!voices[i].hardware) {
                    while (i) {
                        i--;
                        AXFreeVoice(voices[i].hardware);
                        AudioDriver::DriverPointer->voicesUsed--;
                    }
                    OSRestoreInterrupts(enabled);
                    return AUDIO_FAILED;
                }
                AudioDriver::DriverPointer->voicesUsed++;
            }
            if (voices[i].hardware->state == 1) AXSetVoiceState(voices[i].hardware, 0);
            AXSetVoiceType(voices[i].hardware, 1);
            VoiceAddress address;
            x_memset__FPvii(&address, 0, sizeof(address));
            address.loopFlag = 1;
            address.format = 0;
            address.loopAddressHigh = address.currentAddressHigh = (channel->nibbleAddress + 2) >> 16;
            address.loopAddressLow = address.currentAddressLow = channel->nibbleAddress + 2;
            address.endAddressHigh = (channel->nibbleAddress + stream->halfSize * 4 - 1) >> 16;
            address.endAddressLow = channel->nibbleAddress + stream->halfSize * 4 - 1;
            VoiceAdpcm adpcm;
            x_memcpy_pointer(&adpcm, channel->header.coefficients, sizeof(adpcm));
            channel++;
            AXSetVoiceAddr(voices[i].hardware, &address);
            AXSetVoiceAdpcm(voices[i].hardware, &adpcm);
            MIXInitChannel(voices[i].hardware, 0, 0, ModulatedInstanceVolume__FP13AudioInstance(instance), SILENCE, InstancePan__FP13AudioInstance(instance), InstanceSurroundPan__FP13AudioInstance(instance), InstanceVolume__FP13AudioInstance(instance));
            MIXAuxAPostFader(voices[i].hardware);
            MIXAuxBPostFader(voices[i].hardware);
            voices[i].state = VOICE_PLAYING;
        }
        OSRestoreInterrupts(enabled);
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
        enabled = OSDisableInterrupts();
        for (i = 0; i < count; i++) {
            if (voices[i].hardware) {
                AXSetVoiceState(voices[i].hardware, 1);
                voices[i].time.milliseconds = AudioDriver::m_FrameTime.milliseconds;
                voices[i].time.seconds = AudioDriver::m_FrameTime.seconds;
            }
        }
        OSRestoreInterrupts(enabled);
        break;
    }
    }
    return AUDIO_OK;
}

// The volumes of the left and the right channel of a stereo sound.
static inline void StereoVolumes(float volume, float* pan, float* left, float* right) {
    if (*pan > 0.0) {
        *pan = 1.0f - *pan;
        *left = volume * *pan;
        *right = volume * (1.0f - *pan * 0.3f);
    } else if (*pan < 0.0) {
        *pan = *pan + 1.0f;
        *right = volume * *pan;
        *left = volume * (1.0f - *pan * 0.3f);
    } else {
        *right = volume * 0.7f;
        *left = *right;
    }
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
    float pan = 0.0f;
    float categoryVolume;
    float volume;
    float decibels;
    int j;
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
                volume = instance->volume * categoryVolume;
                if (instance->object->header.Is3D()) volume *= voices->pan->volume;
                if (count == 1) {
                    decibels = VolumeToDecibels(volume);
                    bool enabled = OSDisableInterrupts();
                    if (voice->hardware) MIXSetFader(voice->hardware, static_cast<int>(decibels));
                    OSRestoreInterrupts(enabled);
                } else {
                    float left;
                    float right;
                    instance->GetModulatorValue(PARM_PAN, &pan);
                    StereoVolumes(volume, &pan, &left, &right);
                    bool enabled = OSDisableInterrupts();
                    for (j = 0; j < count; j += 2) {
                        if (voice[j].hardware) {
                            decibels = VolumeToDecibels(left);
                            MIXSetFader(voice[j].hardware, static_cast<int>(decibels));
                            decibels = VolumeToDecibels(right);
                            MIXSetFader(voice[j + 1].hardware, static_cast<int>(decibels));
                        }
                    }
                    OSRestoreInterrupts(enabled);
                }
            }
            break;
        case PARM_PAN:
            if (voice->state == VOICE_PLAYING) {
                value = instance->pan;
                if (count == 1) {
                    if (header->Is3D()) value += voices->pan->side;
                    int position = HardwarePan(value);
                    bool enabled = OSDisableInterrupts();
                    if (voice->hardware) MIXSetPan(voice->hardware, position);
                    OSRestoreInterrupts(enabled);
                } else {
                    float left;
                    float right;
                    pan = value;
                    AudioDriver::DriverPointer->CategoryGetModulatorValue(header->category, PARM_VOLUME, &categoryVolume);
                    volume = instance->volume * categoryVolume;
                    StereoVolumes(volume, &pan, &left, &right);
                    bool enabled = OSDisableInterrupts();
                    for (j = 0; j < count; j += 2) {
                        if (voice[j].hardware) {
                            MIXSetPan(voice[j].hardware, 0);
                            decibels = VolumeToDecibels(left);
                            MIXSetFader(voice[j].hardware, static_cast<int>(decibels));
                        }
                        if (voice[j + 1].hardware) {
                            MIXSetPan(voice[j + 1].hardware, 127);
                            decibels = VolumeToDecibels(right);
                            MIXSetFader(voice[j + 1].hardware, static_cast<int>(decibels));
                        }
                    }
                    OSRestoreInterrupts(enabled);
                }
            }
            break;
        case PARM_2:
            if (voice->state == VOICE_PLAYING) {
                value = 1.0f;
                if (header->flags & ITEM_HAS_PAN) value = instance->parms3D->position.y;
                if (header->Is3D()) value = voices->pan->front;
                int position = static_cast<int>(value * 64.0f + 64.0f);
                if (position < s_MinHardwarePan) position = s_MinHardwarePan;
                if (position > s_MaxHardwarePan) position = s_MaxHardwarePan;
                if (AudioDriver::DriverPointer->speakers <= 1) position = s_MaxHardwarePan;
                bool enabled = OSDisableInterrupts();
                for (j = 0; j < count; j++) {
                    if (voice[j].hardware) MIXSetSPan(voice[j].hardware, position);
                }
                OSRestoreInterrupts(enabled);
            }
            break;
        case PARM_PITCH:
            if (voice->state == VOICE_PLAYING) {
                float categoryPitch;
                float rate = value;
                AudioDriver::DriverPointer->CategoryGetModulatorValue(header->category, PARM_PITCH, &categoryPitch);
                rate += categoryPitch;
                rate = x_pow__Fff(2.0f, rate / 1200.0f);
                rate *= static_cast<unsigned int>(instance->object->parms->Frequency());
                VoiceRate source;
                source.ratioHigh = static_cast<int>(rate / 32000.0f);
                source.ratioLow = static_cast<int>((rate / 32000.0f - static_cast<unsigned int>(source.ratioHigh)) * 65535.0f);
                source.fraction = 0;
                source.lastSamples[0] = 0;
                source.lastSamples[1] = 0;
                source.lastSamples[2] = 0;
                source.lastSamples[3] = 0;
                bool enabled = OSDisableInterrupts();
                for (j = 0; j < count; j++) {
                    if (voice[j].hardware) {
                        if (voice[j].hardware->state != 1) {
                            AXSetVoiceSrcType(voice[j].hardware, 1);
                            AXSetVoiceSrc(voice[j].hardware, &source);
                        } else {
                            AXSetVoiceSrcRatio(voice[j].hardware, rate / 32000.0f);
                        }
                    }
                }
                OSRestoreInterrupts(enabled);
            }
            break;
        }
    }
}

// 0x8014A250 (700 bytes): does a sound play? Starts the copies again that ended while they must play.
int PlatformIsSamplePlaying__FP13AudioInstance(AudioInstance* instance) {
    int j;
    int result = 0;
    StreamInterface* stream = 0;
    VoiceInterface* voices = 0;
    int copies = instance->NumberOfCopies();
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
                    bool enabled = OSDisableInterrupts();
                    if (voice->hardware && voice->hardware->state == 1) {
                        result = 1;
                    } else if (voice->state == VOICE_PLAYING) {
                        voice->state = VOICE_FREE;
                    } else {
                        for (j = 0; j < count; j++) voice[j].state = VOICE_FREE;
                        PlatformPlaySound__FP13AudioInstancei(instance, i);
                        result = 1;
                    }
                    OSRestoreInterrupts(enabled);
                    break;
                }
                case ITEM_STREAM: {
                    bool enabled = OSDisableInterrupts();
                    if (voice->hardware && voice->hardware->state == 1) {
                        if (stream->mode != STREAM_ENDED) {
                            result = 1;
                        } else if (stream->segments[(stream->segment + 1) % 2].state == SEGMENT_PLAYED) {
                            for (j = 0; j < count; j++) {
                                if (voice[j].hardware) {
                                    MIXSetFader(voice[j].hardware, SILENCE);
                                    MIXSetInput(voice[j].hardware, SILENCE);
                                    MIXSetAuxA(voice[j].hardware, SILENCE);
                                    MIXSetAuxB(voice[j].hardware, SILENCE);
                                }
                                voice[j].state = VOICE_FREE;
                            }
                        } else {
                            result = 1;
                        }
                    }
                    OSRestoreInterrupts(enabled);
                    break;
                }
                }
            }
            if (voice->state == VOICE_RESTART) {
                UpdateVoiceVolume__FP13AudioInstancePvPvif(instance, voice, voices, 0, 0.0f);
                voice->state = VOICE_FADED;
            } else if (voice->state == VOICE_FADED) {
                voice->state = VOICE_FREE;
                PlatformPlaySound__FP13AudioInstancei(instance, i);
            }
        }
    }
    return result;
}

static inline unsigned int VoiceBytes(int count) {
    return count * sizeof(Voice);
}

// 0x8014A50C (404 bytes): makes the voices of a sample
int PlatformSetVoiceInterface__FP13AudioInstance(AudioInstance* instance) {
    ItemObject* object = instance->object;
    int copies = instance->NumberOfCopies();
    int count = object->Info()->NumberOfChannels();
    if (!(object->Info()->format & 0x3000000) && !instance->voices) {
        if (count < 1 || count > LARGEST_NUMBER_OF_CHANNELS) {
            count = 1;
            object->Info()->format = (object->Info()->format & ~0xFF) | 1;
        }
        VoiceInterface* voices = static_cast<VoiceInterface*>(GAME_NEW_BYTES(sizeof(VoiceInterface)));
        x_memset__FPvii(voices, 0, sizeof(VoiceInterface));
        if (object->Info()->Is3D()) {
            voices->pan = static_cast<PAN3D*>(GAME_NEW_BYTES(sizeof(PAN3D)));
            x_memset__FPvii(voices->pan, 0, sizeof(PAN3D));
            voices->pan->volume = 1.0f;
        }
        voices->voices = static_cast<Voice*>(GAME_NEW_BYTES(copies * VoiceBytes(count)));
        x_memset__FPvii(voices->voices, 0, copies * VoiceBytes(count));
        instance->voices = voices;
    }
    return 0;
}

static inline void SetStream(AudioInstance* instance, StreamInterface* stream) { instance->stream = stream; }

// 0x8014A6A0 (1416 bytes): makes a stream and its buffers from the header of its file
int PlatformGetStreamHeader__FP13AudioInstancePvi(AudioInstance* instance, const void* data, int) {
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
        voices->pan->volume = 1.0f;
    }
    int halfSize;
    if (count > 1) {
        instance->object->parms->BlockAlign(file->interleave);
        unsigned int interleave = instance->object->parms->BlockAlign();
        unsigned int limit = LARGEST_STREAM_HALF;
        if (interleave > limit) {
            halfSize = LARGEST_STREAM_HALF;
        } else if (interleave * 2 > LARGEST_STREAM_HALF) {
            halfSize = interleave;
        } else {
            halfSize = limit / interleave * interleave;
            while (halfSize > 0 && (halfSize & 31)) halfSize -= interleave;
        }
    } else {
        halfSize = LARGEST_STREAM_HALF;
    }
    StreamInterface* stream = static_cast<StreamInterface*>(GAME_NEW_BYTES(sizeof(StreamInterface)));
    x_memset__FPvii(stream, 0, sizeof(StreamInterface));
    stream->segment = -1;
    stream->mode = STREAM_START;
    stream->voices = voices;
    stream->halfSize = halfSize;
    if (!proxy || proxy == instance) {
        stream->buffer = GetFreeStreamBuffer__Fiii(halfSize, count, instance->object->id);
        if (!stream->buffer) {
            GAME_DELETE_BYTES(stream);
            SetStream(instance, 0);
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
        channels[i].address = PlatformStreamAllocateMemory__FiPv(size + 128, 0);
        if (!channels[i].address) {
            if (i > 0) PlatformStreamFreeBuffer__FPv(channels->address);
            GAME_DELETE_BYTES(channels);
            GAME_DELETE_BYTES(voices->voices);
            ReleaseStreamBuffer__FPc(stream->buffer);
            GAME_DELETE_BYTES(stream);
            SetStream(instance, 0);
            return 0;
        }
        channels[i].nibbleAddress = channels[i].address << 1;
    }
    instance->object->parms->Frequency(channels->header.sampleRate);
    instance->object->channels = channels;
    return 1;
}

// 0x8014D598: a blocking read
inline void PlatformSyncReadFileBlock__FPvP16AAAIOP_ReadReplyUiUiUi(void* file, AAAIOP_ReadReply* reply, unsigned int size, unsigned int offset, int origin) {
    reply->done = 1;
    _STDIO_Seek(file, offset, origin);
    reply->size = _STDIO_Read(file, reply->data, size);
}

// 0x8014D608
inline int PlatformAsyncReadFileBlock__FiPcP10ItemObjectP16AAAIOP_ReadReplyUiUiUi(int id, const char* name, ItemObject* object, AAAIOP_ReadReply* reply,
                                                                         unsigned int size, unsigned int offset, unsigned int origin) {
    const char* fileName = BuildFileName__FiPc(id, name);
    if (fileName) {
        int (*callback)(void*, int, int) = AsyncReadCallback__FPvii;
        reply->done = 0;
        reply->size = 0;
        _STDIO_AsyncLoad(fileName, callback, ++lbl_802A6890, offset, size);
        return 0;
    }
    void* file = object->file;
    int base = 0;
    PlatformGetFileHandleAndBaseOffsetByID__FiPPvPiPc(id, &file, &base, name);
    object->file = file;
    object->fileOffset = base;
    _STDIO_Seek(file, offset + base, origin);
    int read = _STDIO_Read(file, reply->data, size);
    reply->done = 1;
    reply->size = read;
    return read;
}

// 0x8014D714: is the read done?
inline int PlatformBufferReady__FPvP16AAAIOP_ReadReplyb(void*, AAAIOP_ReadReply* reply, int) {
    _STDIO_Synchronize();
    return reply->done;
}

// 0x8014D750
inline void PlatformGetSampleModulatorValue__FP13AudioInstance13AAA_PARM_NAMEPf() {}

// 0x8014D754
inline void PlatformHasSampleStarted__FP13AudioInstance(AudioInstance* instance) { PlatformIsSamplePlaying__FP13AudioInstance(instance); }

// 0x8014D774
inline int PlatformGetNumberOfChannels__Fv() { return 48; }

// 0x8014D77C: are there free voices for this instance?
inline int PlatformIsThereHWRoom__FP13AudioInstance(AudioInstance* instance) {
    return instance->object->header.NumberOfChannels() < 48 - AudioDriver::DriverPointer->voicesUsed;
}

// 0x8014D7A4
inline int PlatformProcessMessageQueue__Fv() { return 0; }

// 0x8014D7AC
inline int PlatformGetSoundMemHeader__FP10ItemObjectPvi(ItemObject*, const void*, int) { return 1; }

// 0x8014D7B4
inline void PlatformData0ToSoundMem__FPvP10ItemObjectP16AAAIOP_ReadReplyUi(void*, ItemObject*, AAAIOP_ReadReply*, unsigned short) {}

// 0x8014D7B8: finds the data of a stream, after the sample headers
inline int PlatformFindStreamSeekSet__FP13AudioInstancePvi(AudioInstance* instance, const void*, int) {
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
inline void PlatformSetStreamReadFlags__FP13AudioInstance(AudioInstance* instance) {
    StreamInterface* stream = instance->stream;
    stream->status = STREAM_STATUS_12;
    stream->buffered = 0;
    stream->chunkReady = 0;
}

// 0x8014D83C: the place and size of the next read of a stream
inline void PlatformGetStreamReadParms__FP13AudioInstancePUiPUi(AudioInstance* instance, int* offset, int* size) {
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
inline int PlatformLoadStreamBuffer__FP13AudioInstancePvi(AudioInstance* instance, const void* data, int size) {
    StreamInterface* stream = instance->stream;
    VoiceInterface* header = stream->voices;
    int result = 0;
    if (stream->buffered + size > stream->halfSize * instance->object->header.NumberOfChannels()) x_printf__FPCce("Stream Stuff Error!!!\n");
    x_memcpy_pointer(stream->buffer + stream->buffered, data, size);
    stream->buffered += size;
    if (stream->buffered >= stream->halfSize * instance->object->header.NumberOfChannels()) {
        result = 1;
        stream->chunkReady = 1;
    } else if (stream->readPosition >= header->size) {
        result = 1;
        stream->chunkReady = 1;
    }
    return result;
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
    stream->position = 0;
    stream->lastPosition = 0;
    stream->mode = STREAM_START;
    stream->time.Set(0, 0);
    DiskRequest request(instance);
    AudioDriver::DriverPointer->AudioInstance_RequestPriorityService(request);
}

// 0x8014ACD4 (660 bytes): gives new data to a playing stream. Returns true while it plays.
int PlatformPumpStreamingSound__FP13AudioInstance(AudioInstance* instance) {
    int result = 1;
    StreamInterface* stream = instance->stream;
    if (!stream) return 1;
    int segment = Stream_GetWriteBuffer__FP15STREAMINTERFACE(stream);
    if (stream->mode == STREAM_ENDED) {
        SetToFrameTime(&stream->time);
        return 1;
    }
    if (segment != -1) {
        if (stream->chunkReady || stream->mode == STREAM_ENDING) {
            stream->segment = segment;
            WriteStreamBuffer__FPv(stream);
        }
    } else if (instance->playState == PLAY_STATE_5) {
        AudioTime elapsed = AudioDriver::m_FrameTime - stream->time;
        if (elapsed > 6.0f) {
            SetToFrameTime(&stream->time);
            PatformRestartStreamPlay__FP13AudioInstance(instance);
            return 1;
        }
    }
    if (stream->status != STREAM_NEEDS_DATA && !stream->chunkReady) {
        bool ended = instance->stream->readPosition >= instance->stream->voices->size;
        if (!ended) {
            RequestStreamData(instance);
            DiskRequest request(instance);
            AudioDriver::DriverPointer->AudioInstance_RequestPriorityService(request);
        } else {
            result = !ended;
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
        char* base = reinterpret_cast<char*>(list->list);
        int variances = list->object->parms->NumVars();
        int stride = (variances + 2) * sizeof(int);
        SequenceEntry* entry = reinterpret_cast<SequenceEntry*>(base + (variances * sizeof(ItemModulation) + stride * position->next));
        AudioInstance* next = entry->instance;
        position->instance = next;
        next->loopsLeft = next->loops;
        position->next = entry->next;
        if (next != instance) {
            PlatformSwapStreamSegments__FP13AudioInstanceP13AudioInstance(instance, next);
        } else {
            StreamInterface* own = instance->stream;
            PlatformRewindStream__FP13AudioInstance(own->instance);
            own->readPosition = 0;
        }
        RequestStreamData(next);
        { DiskRequest request(entry->instance);
 AudioDriver::DriverPointer->AudioInstance_RequestPriorityService(request); }
        return;
    }
    if (instance->flags & INSTANCE_IN_STREAM_LIST) {
        InstanceList* children = instance->BaseParentInstance()->children;
        if (children->size() > 1) {
            InstanceList::iterator first = children->begin();
            children->erase(first);
            if (!children->empty()) {
                first = children->begin();
                AudioInstance* next = *first;
                buffered = stream->buffered;
                halfSize = stream->halfSize;
                PlatformSwapStreamSegments__FP13AudioInstanceP13AudioInstance(instance, next);
                next->flags |= INSTANCE_FLAG_8;
                instance = next;
                RequestStreamData(instance);
                { DiskRequest request(instance);
 AudioDriver::DriverPointer->AudioInstance_RequestPriorityService(request); }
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
            WriteStreamBuffer__FPv(stream);
        }
    }
}

// 0x8014B1B0 (324 bytes): stops the voices of a sound, but keeps their positions
int PlatformPauseSound__FP13AudioInstance(AudioInstance* instance) {
    int copies = instance->NumberOfCopies();
    ItemHeader* header = &instance->object->header;
    int count = header->NumberOfChannels();
    switch (header->type) {
    case ITEM_SAMPLE: {
        Voice* voice = instance->voices->voices;
        bool enabled = OSDisableInterrupts();
        for (int i = 0; i < copies; i++) {
            for (int j = 0; j < count; j++, voice++) {
                if (voice->state && voice->hardware && voice->hardware->state == 1) AXSetVoiceState(voice->hardware, 0);
            }
        }
        OSRestoreInterrupts(enabled);
        break;
    }
    case ITEM_STREAM: {
        Voice* voice = instance->stream->voices->voices;
        bool enabled = OSDisableInterrupts();
        for (int j = 0; j < count; j++, voice++) {
            if (voice->hardware && voice->hardware->state == 1) AXSetVoiceState(voice->hardware, 0);
        }
        OSRestoreInterrupts(enabled);
        break;
    }
    }
    return 0;
}

// 0x8014B2F4 (456 bytes): starts the voices of a stopped sound again
int PlatformResumeSound__FP13AudioInstance(AudioInstance* instance) {
    int copies = instance->NumberOfCopies();
    ItemHeader* header = &instance->object->header;
    int count = header->NumberOfChannels();
    switch (header->type) {
    case ITEM_SAMPLE: {
        Voice* voice = instance->voices->voices;
        bool enabled = OSDisableInterrupts();
        for (int i = 0; i < copies; i++) {
            for (int j = 0; j < count; j++, voice++) {
                if (voice->state && voice->hardware) ResumeVoice(voice->hardware);
            }
        }
        OSRestoreInterrupts(enabled);
        break;
    }
    case ITEM_STREAM: {
        StreamInterface* stream = instance->stream;
        Voice* voice = stream->voices->voices;
        bool enabled = OSDisableInterrupts();
        for (int j = 0; j < count; j++, voice++) {
            if (voice->hardware) ResumeVoice(voice->hardware);
        }
        OSRestoreInterrupts(enabled);
        SetToFrameTime(&stream->time);
        break;
    }
    }
    instance->flags |= INSTANCE_PAUSED;
    return 0;
}

// 0x8014B4BC (696 bytes): stops a sound and gives its voices back
int PlatformAbortPlayBack__FP13AudioInstance(AudioInstance* instance) {
    int copies = instance->NumberOfCopies();
    int count = instance->object->Info()->NumberOfChannels();
    switch (instance->object->Info()->type) {
    case ITEM_SAMPLE:
        if (instance->voices) {
            Voice* voice = instance->voices->voices;
            if (voice) {
                bool enabled = OSDisableInterrupts();
                for (int i = 0; i < copies; i++) {
                    for (int j = 0; j < count; j++, voice++) {
                        if (voice->hardware) {
                            if (voice->hardware->state == 1) AXSetVoiceState(voice->hardware, 0);
                            ReleaseVoice(voice);
                        }
                        voice->state = VOICE_FREE;
                    }
                }
                OSRestoreInterrupts(enabled);
            }
        }
        break;
    case ITEM_STREAM:
        if (instance->stream->voices) {
            Voice* voice = instance->stream->voices->voices;
            if (voice) {
                bool enabled = OSDisableInterrupts();
                for (int j = 0; j < count; j++, voice++) {
                    if (voice->hardware) {
                        if (voice->hardware->state == 1) {
                            MIXSetFader(voice->hardware, SILENCE);
                            AXSetVoiceState(voice->hardware, 0);
                        }
                        ReleaseVoice(voice);
                    }
                    voice->state = VOICE_FREE;
                }
                OSRestoreInterrupts(enabled);
                if (!(instance->flags & INSTANCE_IN_STREAM_LIST)) {
                    AudioDriver::DriverPointer->AudioInstance_CancelPendingDiskTransactions(instance);
                    if (!(instance->flags & INSTANCE_DESTROY_AT_END) && !(instance->object->Info()->flags & ITEM_FLAG_2))
                        PlatformResetStreamState__FP13AudioInstance(instance);
                }
            }
        }
        break;
    }
    if (instance->object->Info()->type == ITEM_STREAM && (instance->object->Info()->flags & ITEM_FLAG_2)) {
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
    switch (instance->object->Info()->type) {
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
                        if (!instance->stream) return 0;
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
            if (stream->buffer) ReleaseStreamBuffer__FPc(stream->buffer);
            stream->buffer = 0;
        }
        break;
    }
    case ITEM_TYPE_64: break;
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

// 0x8014BAC0: PlatformGetSoundMemHeader: moves the data of a sample to sound memory
int PlatformPostLoadOperation(ItemObject* object) {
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
                channels->address = GCNAllocateSPUMemory__Fii(size, 0, "", 0);
                if (!channels->address) {
                    GameRelease(channels);
                    result = -1;
                    goto done;
                }
                channels->size = size;
                GCNCopyToSPUMemory__FPvPvUii(source, channels->address, size, 0);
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
                    channel->address = GCNAllocateSPUMemory__Fii(roundedSize, 0, "", 0);
                    channel->size = roundedSize;
                    GCNCopyToSPUMemory__FPvPvUii(buffer, channel->address, roundedSize, 0);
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
        object->parms->Frequency(channels->header.sampleRate);
    }
done:
    return result;
}

// 0x8014BDCC: PlatformSet3DListenerParms. mask tells which values to take.
void PlatformSet3DListenerParms__FUiP20AAA_THREE_D_LISTENER(unsigned int mask, AAA_THREE_D_LISTENER* values) {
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
        gLXFMatrix.front.x = _g3DListener.front.x;
        gLXFMatrix.front.y = _g3DListener.front.y;
        gLXFMatrix.front.z = _g3DListener.front.z;
        gLXFMatrix.top.x = _g3DListener.top.x;
        gLXFMatrix.top.y = _g3DListener.top.y;
        gLXFMatrix.top.z = _g3DListener.top.z;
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
                AXFXReverbStdShutdown(reverb);
                AXRegisterAuxACallback(0, 0);
                lbl_802A68C8 = 0;
            }
        } else if (lbl_802A68C8) {
            AXFXReverbStdSettings(&lbl_8030B5C0);
        } else {
            AXFXReverbStdInit(&lbl_8030B5C0);
            AXRegisterAuxACallback(AXFXReverbStdCallback, &lbl_8030B5C0);
            lbl_802A68C8 = 1;
        }
        OSRestoreInterrupts(enabled);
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
            switch (instance->object->Info()->type) {
            case ITEM_SAMPLE:
            case ITEM_STREAM:
                if (voice->hardware) {
                    switch (parm) {
                    case 0:
                    case 1:
                    case 3: instance->flags |= INSTANCE_3D_CHANGED; break;
                    case 5: {
                        bool enabled = DisableInterrupts();
                        if (voice->hardware) MIXSetAuxA(voice->hardware, int((static_cast<float*>(values)[2] - 0.5f) * 2000.0f));
                        OSRestoreInterrupts(enabled);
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
    local.x = offset.x * gLXFMatrix.right.x + offset.y * gLXFMatrix.right.y + offset.z * gLXFMatrix.right.z;
    local.y = offset.x * gLXFMatrix.top.x + offset.y * gLXFMatrix.top.y + offset.z * gLXFMatrix.top.z;
    local.z = offset.x * gLXFMatrix.front.x + offset.y * gLXFMatrix.front.y + offset.z * gLXFMatrix.front.z;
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
void PlatformShareStreamInterface__FP13AudioInstanceP13AudioInstance(AudioInstance*, AudioInstance* instance) {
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
            ReleaseStreamBuffer__FPc(stream->buffer);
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
        target->fadeTarget = source->fadeTarget;
        target->fadeStep = source->fadeStep;
    }
}

enum { STREAM_BUFFER_SIZE = 65536 + 128 };

// 0x8014C984: a new pool with two buffers for each stream
int PlatformStreamReserve__Fi(int streams) {
    int count = streams * 2;
    int result = 0;
    int size = STREAM_BUFFER_SIZE;
    if (_gStreamPool) {
        for (int i = 0; i < _gStreamPool->count; ++i) {
            if (!_gStreamPool->buffers[i].used) GCNFreeSPUMemory__FP6VAGMEM(_gStreamPool->buffers[i].address);
        }
        x_free__FPv(_gStreamPool);
        _gStreamPool = 0;
    }
    if (count > 0) {
        int bytes = sizeof(StreamPool) + (count - 1) * sizeof(StreamBuffer);
        _gStreamPool = static_cast<StreamPool*>(SystemAllocate(bytes));
        x_memset__FPvii(_gStreamPool, 0, bytes);
        _gStreamPool->bufferSize = size;
        _gStreamPool->count = count;
        for (int i = 0; i < count; ++i) {
            _gStreamPool->buffers[i].used = 0;
            _gStreamPool->buffers[i].address = GCNAllocateSPUMemory__Fii(STREAM_BUFFER_SIZE, 0, "", 0);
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

// 0x8014D9A0
// Name INFERRED (not recovered): describes what the code does.
inline void PlatformResetStreamSegments__FP13AudioInstance(AudioInstance* instance) {
    StreamInterface* stream = instance->stream;
    x_memset__FPvii(&stream->segments[0], 0, sizeof(StreamSegment));
    x_memset__FPvii(&stream->segments[1], 0, sizeof(StreamSegment));
    stream->segment = -1;
    stream->mode = 0;
    stream->position = 0;
    stream->lastPosition = 0;
}

// 0x8014DA00: PlatformGetStreamStatus
inline int PlatformGetStreamStatus__FP13AudioInstance(AudioInstance* instance) {
    if (instance->object->header.type == ITEM_STREAM) {
        if (instance->stream) return instance->stream->status;
        if (instance->flags & INSTANCE_IN_STREAM_LIST) ShareStream(instance);
    }
    return STREAM_NOT_READY;
}

// 0x8014DA88: PlatformSetStreamStatus
inline void PlatformSetStreamStatus__FP13AudioInstance18INSTANCELOADSTATUS(AudioInstance* instance, int status) {
    if (instance->object->header.type == ITEM_STREAM) instance->stream->status = status;
}

// 0x8014DAA4
inline void PlatformUpdateTime__FP11AudioDriver(AudioDriver*) {
    float time = x_GetTime__Fv();
    int seconds = int(time);
    short milliseconds = short((time - float(seconds)) * 1000.0f);
    AudioTime* now = &AudioDriver::m_FrameTime;
    SetSeconds__9AudioTimeFi(now, seconds);
    SetMilliseconds__9AudioTimeFi(now, milliseconds);
}

// 0x8014DB44
inline void PlatformFreeStreamCaches__FP13AudioInstance(AudioInstance*) {}

// 0x8014DB48
inline void PlatformInitializeRandomizer__Fv() { x_srand(static_cast<unsigned int>(x_GetTime__Fv())); }

// 0x8014DBA4: the one or two parts of a ring buffer that a write covers
inline int PS2_GetWritePointers(ChannelData* ring, unsigned int position, unsigned int size, unsigned int* start1, unsigned int* size1,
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
inline int PlatformCheckRoom__FUi(unsigned int size) {
    unsigned int room = PlatformReturnFreeAudioMem__Fv(0);
    int result;
    if (int(room) == -4)
        result = 1;
    else
        result = size < room;
    return result;
}

// 0x8014DC44: the right direction of the listener
inline void Cheap3DCalcMicMatrix() {
    gLXFMatrix.right.x = gLXFMatrix.top.y * gLXFMatrix.front.z - gLXFMatrix.top.z * gLXFMatrix.front.y;
    gLXFMatrix.right.y = gLXFMatrix.top.z * gLXFMatrix.front.x - gLXFMatrix.top.x * gLXFMatrix.front.z;
    gLXFMatrix.right.z = gLXFMatrix.top.x * gLXFMatrix.front.y - gLXFMatrix.top.y * gLXFMatrix.front.x;
}

// 0x8014DC8C: MyExtractPath: the part of a file name before the last separator
inline void MyExtractPath__FPCUcPUc(const char* name, char* path) {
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
inline int PlatformStreamIsReadyToPlay__FP13AudioInstance(AudioInstance* instance) {
    StreamInterface* stream = instance->stream;
    if (instance->object->header.type != ITEM_STREAM) return 0;
    if (!stream) return 0;
    return stream->segments[0].state == 1;
}

// 0x8014DD54
inline int PlatformIsStreamReady__FP13AudioInstance(AudioInstance* instance) {
    if (instance->object->header.type != ITEM_STREAM) return 0;
    return instance->stream->chunkReady;
}

// 0x8014DD78
inline int PlatformGetFileHandleAndBaseOffsetByID__FiPPvPiPc(int id, void** file, int* base, const char* name) {
    return PlatformGetFileHandleAndBaseOffsetByName__FPcPPvPi(BuildFileName__FiPc(id, name), file, base);
}

// 0x8014DDB8
inline int PlatformGetFileHandleAndBaseOffsetByName__FPcPPvPi(const char* name, void** file, int* base) {
    int found = 1;
    *base = 0;
    *file = OpenForReading(name);
    if (!*file) found = 0;
    return found;
}

// 0x8014DE18
inline void PlatformReleaseFileHandleAsNeeded__FPv(void* file) {
    if (file) _STDIO_Close(file);
}


// 0x8014DE4C
inline char* BuildFileName__FiPc(int id, const char* name) {
    x_strcpy__FPcPCc(fName, AudioDriver::DriverPointer->path);
    x_sprintf__FPcPCce(fName + x_strlen__FPCc(fName), "%07d%s", id, name);
    return fName;
}

// 0x8014DEBC: PlatformResolveHWInterface: uses the sample that is already in sound memory
inline int PlatformResolveHWInterface__FP10ItemObject(ItemObject* object) {
    SampleManager& samples = AudioDriver::DriverPointer->samples;
    ChannelData* channels = static_cast<ChannelData*>(samples.FindSamplePointer(object->header.linkedID));
    int result;
    if (channels) {
        object->channels = channels;
        object->parms->Frequency(channels->header.sampleRate);
        samples.LockSample(object->header.linkedID);
        result = 1;
    } else {
        result = 0;
    }
    return result;
}

// 0x8014DF40: a buffer of the pool, or new sound memory
inline unsigned int PlatformStreamAllocateMemory__FiPv(int size, int) {
    unsigned int address = 0;
    if (_gStreamPool && size <= _gStreamPool->bufferSize) {
        for (int i = 0; i < _gStreamPool->count && !address; ++i) {
            if (!_gStreamPool->buffers[i].used) {
                address = _gStreamPool->buffers[i].address;
                _gStreamPool->buffers[i].used = 1;
            }
        }
    }
    if (!address) address = GCNAllocateSPUMemory__Fii(size, 0, "", 0);
    return address;
}

// 0x8014DFEC
inline void PlatformStreamFreeBuffer__FPv(unsigned int address) {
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
inline void PlatformSetHeadPhoneState__Fb(bool) {}

// 0x8014E078: sets the speaker configuration
inline void PlatformSetMSS__F13SPEAKERCONFIG(int configuration) {
    switch (configuration) {
    case 0:
        AXSetMode(0);
        MIXSetSoundMode(0);
        break;
    case 1:
        AXSetMode(0);
        MIXSetSoundMode(1);
        break;
    case 2:
        AXSetMode(2);
        MIXSetSoundMode(3);
        break;
    }
}

// 0x8014E0F0
inline void PatformRestartStreamPlay__FP13AudioInstance(AudioInstance*) {}

// 0x8014E0F4: the volume of an instance that has one of the volume controllers
// Name INFERRED (not recovered): describes what the code does.
inline int ModulatedInstanceVolume__FP13AudioInstance(AudioInstance* instance) {
    int volume = -960;
    ItemModulations* modulations = instance->object->modulations;
    if (modulations) {
        int count = modulations->count;
        for (int i = 0; i < count; ++i) {
            switch (modulations->items[i].id) {
            case 11:
            case 12:
            case 13:
            case 16: volume = InstanceVolume__FP13AudioInstance(instance); break;
            }
        }
    }
    return volume;
}

// 0x8014E174
// Name INFERRED (not recovered): describes what the code does.
inline void PlatformRewindStream__FP13AudioInstance(AudioInstance*) {}

// Constant of a function that the original linker dropped as unused.
extern const float lbl_80272C88 = 32767.0f;

// 0x8014CB94: the volume of an instance in tenths of a decibel
// Name INFERRED (not recovered): describes what the code does.
int InstanceVolume__FP13AudioInstance(AudioInstance* instance) {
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
// Name INFERRED (not recovered): describes what the code does.
int InstancePan__FP13AudioInstance(AudioInstance* instance) {
    float pan = instance->pan;
    VoiceInterface* voices = Voices(instance);
    if (instance->object->header.Is3D()) pan += voices->pan->side;
    int value = int(pan * 64.0f + 64.0f);
    if (value < s_MinHardwarePan) value = s_MinHardwarePan;
    if (value > s_MaxHardwarePan) value = s_MaxHardwarePan;
    return value;
}

// 0x8014CD38: the front to back pan of an instance for the mixer
// Name INFERRED (not recovered): describes what the code does.
int InstanceSurroundPan__FP13AudioInstance(AudioInstance* instance) {
    float front = 1.0f;
    VoiceInterface* voices = Voices(instance);
    unsigned int flags = instance->object->header.flags;
    if (flags & ITEM_IS_3D) front = voices->pan->front;
    if (flags & ITEM_HAS_PAN) front = instance->parms3D->position.y;
    int value = int(front * 64.0f + 64.0f);
    if (value < s_MinHardwarePan) value = s_MinHardwarePan;
    if (value > s_MaxHardwarePan) value = s_MaxHardwarePan;
    if (AudioDriver::DriverPointer->speakers <= 1) value = s_MaxHardwarePan;
    return value;
}

// 0x8014CDFC: PlatformReadFile: the contents of a file, or null
char* PlatformReadFile__FPCc(const char* name) {
    char* data = 0;
    void* file = OpenForReading(name);
    if (file) {
        _STDIO_Seek(file, 0, 2);
        int size = _STDIO_Tell(file);
        data = static_cast<char*>(GameAllocate(size));
        if (data) {
            _STDIO_Seek(file, 0, 0);
            _STDIO_Read(file, data, size);
        }
        _STDIO_Close(file);
    }
    return data;
}

// 0x8014CF08: PlatformDupSIForSharedStream: a copy of the stream of source for target
void PlatformDupSIForSharedStream__FP13AudioInstanceP13AudioInstance(AudioInstance* source, AudioInstance* target) {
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
    target->RestoreDefaultModulatorValue(PARM_ALL);
    target->Restore3DDefaultModulatorValue(PARM_3D_ALL);
}

// 0x8014D05C: the size, position and sample rate of a stream
// Name INFERRED (not recovered): describes what the code does.
int PlatformGetStreamPosition__FP13AudioInstancePv(AudioInstance* instance, StreamPosition* result) {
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
    pitch *= static_cast<unsigned int>(instance->object->parms->Frequency());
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

// Constants of a function that the original linker dropped as unused: a volume in decibels, as in InstanceVolume__FP13AudioInstance.
extern const float lbl_80272CB8[4] = { 0.00001f, 1.0f, 20.0f, 10.0f };
}

// INFERRED: nothing reads it; retail leaves room for it here
int lbl_8031B760[8];
