#ifndef GAME_AUDIO_DRIVER_HPP
#define GAME_AUDIO_DRIVER_HPP

// The audio driver: item objects (the loaded sound data), their playing instances, the driver and the platform layer.
// Class and member function names come from the PS2 build. fieldNN is a member whose meaning is not known.

// The virtual tables and the container members are linked from other units, not emitted here.
#pragma interface

class AudioInstance;
class ItemObject;
class AudioDriver;
struct VoiceInterface;
struct StreamInterface;

struct AAA_THREE_D_LISTENER;
struct AAAIOP_ReadReply;

extern "C" {
// The platform layer (audio_platform.cpp).
void PlatformReleaseSoundMemory__FP10ItemObject(ItemObject*);
int PlatformReleaseInstanceInterface__FP13AudioInstance(AudioInstance*, int);
int PlatformGetNumberOfChannels__Fv();
int PlatformProcessMessageQueue__Fv();
void PlatformPumpSoundHardware__Fv();
void PlatformUpdateTime__FP11AudioDriver(AudioDriver*);
void Platform_Cheap3DUpdate__FP13AudioInstance(AudioInstance*);
void PlatformSetHeadPhoneState__Fb(bool);
int PlatformCheckRoom__FUi(unsigned int);
int PlatformGetFileHandleAndBaseOffsetByID__FiPPvPiPc(int, void**, int*, const char*);
void PlatformReleaseFileHandleAsNeeded__FPv(void*);
int PlatformAsyncReadFileBlock__FiPcP10ItemObjectP16AAAIOP_ReadReplyUiUiUi(int, const char*, ItemObject*, AAAIOP_ReadReply*, unsigned int,
                                                                          unsigned int, unsigned int);
int PlatformInitializeSound__FiPv(int, const char*);                                        // starts the sound hardware
int PlatformGetStreamHeader__FP13AudioInstancePvi(AudioInstance*, const void*, int);                        // PlatformGetStreamHeader
int PlatformGetSoundMemHeader__FP10ItemObjectPvi(ItemObject*);                                         // PlatformGetSoundMemHeader
void PlatformSet3DListenerParms__FUiP20AAA_THREE_D_LISTENER(unsigned int, AAA_THREE_D_LISTENER*);                    // PlatformSet3DListenerParms
int fn_8014C984(int);                                                    // PlatformStreamAllocateMemory
char* PlatformReadFile__FPCc(const char*);                                           // PlatformReadFile
int PlatformAbortSound__FPv(int);
void PlatformSyncReadFileBlock__FPvP16AAAIOP_ReadReplyUiUiUi(void*, AAAIOP_ReadReply*, unsigned int, unsigned int, int);  // a blocking read
int PlatformBufferReady__FPvP16AAAIOP_ReadReplyb(void*, AAAIOP_ReadReply*, int);                           // is the read done?
int PlatformIsThereHWRoom__FP13AudioInstance(AudioInstance*);
int fn_8014D7AC(ItemObject*, const void*, int);
void PlatformData0ToSoundMem__FPvP10ItemObjectP16AAAIOP_ReadReplyUi(void*, ItemObject*, AAAIOP_ReadReply*, unsigned short);
int PlatformFindStreamSeekSet__FP13AudioInstancePvi(AudioInstance*, const void*, int);
void PlatformSetStreamReadFlags__FP13AudioInstance(AudioInstance*);
void PlatformGetStreamReadParms__FP13AudioInstancePUiPUi(AudioInstance*, int*, int*);
int PlatformLoadStreamBuffer__FP13AudioInstancePvi(AudioInstance*, const void*, int);                        // PlatformLoadStreamBuffer
int PlatformGetStreamStatus__FP13AudioInstance(AudioInstance*);                                          // PlatformGetStreamStatus
void PlatformSetStreamStatus__FP13AudioInstance18INSTANCELOADSTATUS(AudioInstance*, int);                                    // PlatformSetStreamStatus
void PlatformInitializeRandomizer__Fv();
void MyExtractPath__FPCUcPUc(const char*, char*);                                     // MyExtractPath
int PlatformResolveHWInterface__FP10ItemObject(ItemObject*);                                             // PlatformResolveHWInterface
void PlatformSetMSS__F13SPEAKERCONFIG(int);                                                    // sets the speaker configuration

char* x_strcpy__FPcPCc(char*, const char*);
unsigned int x_strlen__FPCc(const char*);
int x_strncmp__FPCcT0i(const char*, const char*, int);
char* x_strupr__FPc(char*);
int x_memcmp__FPCvT0i(const void*, const void*, int);
void* x_fn_malloc__FiPCci(unsigned int size, const char* file, int line);  // memory allocation
void x_free__FPv(void*);                                     // memory release
void* x_memset__FPvii(void*, int, int);
void* x_memcpy_pointer(void*, const void*, int);
int x_printf__FPCce(const char*, ...);
}

// One block of sound memory (ARAM) in the list of its region.
struct VAGMEM {
    VAGMEM* next;
    VAGMEM* previous;
    unsigned int address;  // aligned to 32 bytes
    unsigned int start;
    int size;
};

// The game's memory manager, or null when the game uses the C library heap.
class GameAllocatorBackend {
public:
    virtual void* allocate(unsigned int size) = 0;
    virtual void* allocate_debug(unsigned int size, const char* file, int line) = 0;
    virtual void release(void* pointer) = 0;
};
extern GameAllocatorBackend* _g_GameAllocator;

class CGameClassAllocator {
public:
    static void* operator new(unsigned int size);
    static void operator delete(void* pointer);
};

#define GAME_NEW_BYTES(size) \
    (!_g_GameAllocator ? static_cast<void*>(new char[size]) : _g_GameAllocator->allocate(size))
#define GAME_DELETE_BYTES(pointer) \
    (!_g_GameAllocator ? delete[] reinterpret_cast<char*>(pointer) : _g_GameAllocator->release(pointer))

inline void* GameAllocate(unsigned int size) {
    if (!_g_GameAllocator) return new char[size];
    return _g_GameAllocator->allocate(size);
}
inline void GameRelease(void* pointer) {
    if (!_g_GameAllocator)
        delete[] static_cast<char*>(pointer);
    else
        _g_GameAllocator->release(pointer);
}

// x_std::vector as this module uses it. The members without a body are the copies in the container units.
// All allocators are empty. The one of a pointer vector converts to the one of the vector of void*.
struct AudioPointerAllocator {
    AudioPointerAllocator() {}
};
struct AudioAllocator {
    AudioAllocator() {}
    AudioAllocator(const AudioPointerAllocator&) {}
};
template <class T> struct AudioVector {
    AudioAllocator alloc;
    T* first;
    T* last;
    T* capacityEnd;
    AudioVector(const AudioAllocator& source = AudioAllocator());
    ~AudioVector();
    void push_back(const T& value);
    void insert(T* position, const T& value);
    void erase(T* position);
    void resize(unsigned int count, T value);
    void reserve(unsigned int count);
    T* begin() { return first; }
    T* end() { return last; }
    bool empty() const { return last <= first; }
    unsigned int size() const { return last - first; }
    unsigned int capacity() const { return capacityEnd - first; }
    T& operator[](int index) { return first[index]; }
};

// A vector of pointers: all of them share the code of the vector of void*.
template <class T> struct AudioPointerVector : public AudioVector<void*> {
    AudioPointerVector(const AudioPointerAllocator& source = AudioPointerAllocator()) : AudioVector<void*>(AudioAllocator(source)) {}
    void push_back(const T& value) { AudioVector<void*>::push_back(reinterpret_cast<void* const&>(value)); }
    T* begin() { return reinterpret_cast<T*>(first); }
    T* end() { return reinterpret_cast<T*>(last); }
    T& operator[](int index) { return begin()[index]; }
};

// x_std::list, also without bodies.
template <class T> struct AudioList : public CGameClassAllocator {
    struct node {
        node* next;
        node* previous;
        T value;
    };
    struct iterator {
        node* position;
        iterator() {}
        iterator(node* newPosition) : position(newPosition) {}
        T& operator*() const { return position->value; }
        iterator& operator++() {
            position = position->next;
            return *this;
        }
        bool operator==(const iterator& other) const { return position == other.position; }
        bool operator!=(const iterator& other) const { return position != other.position; }
    };
    int fields4[4];
    AudioList(const AudioAllocator& source = AudioAllocator());
    ~AudioList();
    bool empty() const;
    unsigned int size() const;
    iterator begin();
    iterator end();
    void push_back(const T& value);
    iterator erase(iterator position);
    void clear();
};
typedef AudioList<AudioInstance*> InstanceList;

enum ItemType {
    ITEM_SAMPLE = 0,
    ITEM_TYPE_16 = 16,
    ITEM_STREAM = 32,
    ITEM_TYPE_64 = 64,
    ITEM_LIST_128 = 128,
    ITEM_LIST_129 = 129,
    ITEM_LIST_130 = 130,
    ITEM_LIST_131 = 131,
    ITEM_TYPE_135 = 135,
    ITEM_TYPE_136 = 136,
    ITEM_LIST_137 = 137,
    ITEM_LIST_138 = 138,
    ITEM_INVALID = 255
};
enum ItemState {
    ITEM_READ_HEADER = 0,
    ITEM_HEADER_REQUESTED = 1,
    ITEM_FIND_DATA = 2,
    ITEM_READ_DATA = 3,
    ITEM_READ_4 = 4,
    ITEM_READ_5 = 5,
    ITEM_READ_6 = 6,
    ITEM_READ_STREAM_HEADER = 8,
    ITEM_FIND_STREAM_SEEK_SET = 9,
    ITEM_LOADED = 10,
    ITEM_NOT_LOADED = 11
};
enum ItemFlags {
    ITEM_FLAG_1 = 1,
    ITEM_FLAG_2 = 2,
    ITEM_FLAG_16 = 16,
    ITEM_IS_3D = 32,
    ITEM_HAS_PAN = 64,
    ITEM_HAS_VARIANCE = 128
};

// The 3D parameters of an object, 52 bytes in the file.
class SL_3DParms {
public:
    float parms[13];
    // 52: virtual table
    void Load3DParmsFromBuffer(const char* buffer);
    virtual ~SL_3DParms();
    virtual int ParmSize();
};

// The parameters of an object as they are in the file. Each type of object has its own class.
class SL_Parms : public CGameClassAllocator {
public:
    int priority;  // 4
    float volume;  // 8, a factor
    float volumeVariance;  // 12, the largest random change of the volume
    float pitch;  // 16, this one and the next two are added to the value of the instance
    float pitchVariance;   // 20
    float pitchStep;       // 24
    float pan;  // 28
    float panVariance;     // 32
    float panPosition;  // 36, for PARM_2
    float panPositionVariance;  // 40
    float parm11;  // 44
    float parm12;  // 48
    int field52;
    SL_3DParms* parms3D;  // 56
    // 60: virtual table
    inline SL_Parms(const char* buffer);
    virtual ~SL_Parms();
    virtual int ParmSize();
    virtual int LoopCount();
    virtual void LoopCount(int);
    virtual int LoopStart();
    virtual void LoopStart(int);
    virtual int LoopEnd();
    virtual void LoopEnd(int);
    virtual int Frequency();
    virtual void Frequency(int);
    virtual float MinDistance();
    virtual void MinDistance(float);
    virtual float MaxDistance();
    virtual void MaxDistance(float);
    virtual float InnerAngle();
    virtual void InnerAngle(float);
    virtual float OuterAngle();
    virtual void OuterAngle(float);
    virtual int OuterVolume();
    virtual void OuterVolume(int);
    virtual float Occlusion();
    virtual void Occlusion(float);
    virtual float Obstruction();
    virtual void Obstruction(float);
    virtual float PlayChance();
    virtual void PlayChance(float);
    virtual float TimeValue();
    virtual void TimeValue(float);
    virtual float TimeVariance();
    virtual void TimeVariance(float);
    virtual int Polyphony();
    virtual void Polyphony(int);
    virtual int PolyValue();
    virtual int MaxPlayCount();
    virtual void MaxPlayCount(int);
    virtual int NumItems();
    virtual void NumItems(int);
    virtual int NumVars();
    virtual void NumVars(int);
    virtual int BlockAlign();
    virtual void BlockAlign(int);
    virtual int SampleFmt();
};
class SL_StreamParms : public SL_Parms {
public:
    int parms64[2];
    int sampleRate;             // 72
    unsigned short interleave;  // 76
    inline SL_StreamParms(const char* buffer, bool is3D, const char* buffer3D);
    virtual ~SL_StreamParms();
};
class SL_DigitalParms : public SL_Parms {
public:
    int parms64[6];
    int sampleRate;             // 88
    unsigned short interleave;  // 92
    inline SL_DigitalParms(const char* buffer, bool is3D, const char* buffer3D);
    virtual ~SL_DigitalParms();
};
class SL_SequenceParms : public SL_Parms {
public:
    int parms64[3];
    inline SL_SequenceParms(const char* buffer);
    virtual ~SL_SequenceParms();
};
class SL_ListParms : public SL_Parms {
public:
    int numberOfItems;
    int numberOfVariances;
    int parms72[3];
    inline SL_ListParms(const char* buffer);
    virtual ~SL_ListParms();
};
class SL_ParmsMic {
public:
    int parms[15];
    // 60: virtual table
    inline SL_ParmsMic(const char* buffer);
    virtual ~SL_ParmsMic();
};

// One controller value that can change the playback, with its limit.
struct ItemModulation {
    unsigned int id;
    int value;
};
struct ItemModulations {
    int count;
    ItemModulation items[1];
};

// The header of an object in its file.
struct ItemHeader {
    int linkedID;  // the object that has the data, or -1
    unsigned int type;     // an ItemType
    unsigned int format;  // number of channels in the low byte
    int size;
    int category;
    unsigned int flags;
    bool Valid() const { return type != ITEM_INVALID; }
    ItemHeader() : linkedID(-1), type(0), format(0), size(0), category(0), flags(0) {}
    bool Is3D() const { return (flags & ITEM_IS_3D) != 0; }
    bool NoFlag1() const { return (flags & ITEM_FLAG_1) == 0; }
    bool Flag2() const { return (flags & ITEM_FLAG_2) != 0; }
    int NumberOfChannels() const { return format & 0xFF; }
    bool HasChildren() const {
        switch (type) {
        case ITEM_LIST_128:
        case ITEM_LIST_129:
        case ITEM_LIST_130:
        case ITEM_LIST_131:
        case ITEM_LIST_137:
        case ITEM_LIST_138: return true;
        default: return false;
        }
    }
};

// The data of one channel in sound memory. header is a DSPADPCM header of the Dolphin SDK.
struct SampleHeader {
    unsigned int sampleCount;
    unsigned int nibbleCount;
    unsigned int sampleRate;
    unsigned short loopFlag;
    unsigned short format;
    unsigned int loopStart;
    unsigned int loopEnd;
    unsigned int currentAddress;
    unsigned short coefficients[16];
    unsigned short gain;
    unsigned short predictorScale;
    unsigned short history1;
    unsigned short history2;
    unsigned short loopPredictorScale;
    unsigned short loopHistory1;
    unsigned short loopHistory2;
    unsigned short padding[11];
};
struct ChannelData {
    unsigned int address;
    unsigned int nibbleAddress;
    unsigned int size;
    SampleHeader header;
};

// The loaded data of one object, shared by its instances.
class ItemObject : public CGameClassAllocator {
public:
    int state;  // 4
    int id;
    char* data;
    int field16;
    ChannelData* channels;  // 20
    ItemHeader header;      // 24
    SL_Parms* parms;    // 48
    int references;
    int users;
    int fileOffset;  // 60
    int loadedSize;
    int field68;
    int field72;
    void* file;  // 76
    int soundMemorySize;
    ItemModulations* modulations;  // 84

    ItemObject(int newID)
        : state(ITEM_READ_HEADER), id(newID), data(0), field16(0), channels(0), parms(0), references(0), users(0), fileOffset(0),
          loadedSize(0), file(0), soundMemorySize(0), modulations(0) {}
    ~ItemObject();
    ItemHeader* Info() { return &header; }
    int Users() const { return users; }
    int State() const { return state; }
    void SetState(int newState) { state = newState; }
    inline void CheckHeader();
    void LoadItemInfo(const char* buffer, int id);
    int LoadDigitalParms(const char* buffer);
    void ReleaseDigitalParms();
    void UnloadChildObjects(bool dereference, bool destroy);
    void QueueChildrenForObjectLoad(bool reference);
    void ReleaseDataMemory();
    void ItemObjectDestroyer(bool remove);
    bool LoadData(const void* buffer, int size);
};

// A point in time: seconds, and milliseconds in the range 0-999.
struct AudioTime {
    unsigned int seconds;
    short milliseconds;
    AudioTime() : seconds(0), milliseconds(0) {}
    ~AudioTime() {}
    AudioTime& operator=(const AudioTime& other) {
        seconds = other.seconds;
        milliseconds = other.milliseconds;
        return *this;
    }
    void Set(unsigned int newSeconds, int newMilliseconds) {
        seconds = newSeconds;
        milliseconds = newMilliseconds;
    }
    void SetSeconds(float newSeconds) {
        seconds = static_cast<unsigned int>(newSeconds);
        milliseconds = static_cast<short>(newSeconds * 1000.0f) % 1000;
    }
};
inline AudioTime operator-(const AudioTime& left, const AudioTime& right) {
    AudioTime result;
    result.milliseconds = left.milliseconds - right.milliseconds;
    while (result.milliseconds < 0) {
        result.milliseconds += 1000;
        result.seconds--;
    }
    result.seconds += left.seconds - right.seconds;
    return result;
}
inline AudioTime operator+(const AudioTime& time, const float& seconds) {
    AudioTime result;
    result.milliseconds = time.milliseconds + static_cast<int>(seconds * 1000.0f) % 1000;
    while (result.milliseconds > 1000) {
        result.milliseconds -= 1000;
        result.seconds++;
    }
    result.seconds += time.seconds + static_cast<int>(seconds);
    return result;
}
inline bool operator>=(const AudioTime& left, const AudioTime& right) {
    if (left.seconds == right.seconds) return left.milliseconds >= right.milliseconds;
    return left.seconds > right.seconds;
}
inline bool operator==(const AudioTime& time, const float& seconds) {
    return time.seconds == static_cast<unsigned int>(seconds) &&
           time.milliseconds == static_cast<short>(static_cast<short>(seconds * 1000.0f) % 1000);
}
inline bool operator!=(const AudioTime& time, const float& seconds) {
    if (time.seconds != static_cast<unsigned int>(seconds)) return true;
    if (time.milliseconds != static_cast<short>(static_cast<short>(seconds * 1000.0f) % 1000)) return true;
    return false;
}
inline bool operator>(const AudioTime& time, const float& seconds) {
    if (time.seconds < static_cast<unsigned int>(seconds)) return false;
    if (time.seconds > static_cast<unsigned int>(seconds)) return true;
    return time.milliseconds > static_cast<short>(static_cast<short>(seconds * 1000.0f) % 1000);
}

struct vector3 {
    float x, y, z;
};

// The parameters of a 3D sound (104 bytes), or two numbers for a sound with a pan position.
struct Instance3DParms {
    vector3 position;
    vector3 velocity;
    float minimumDistance;  // 24
    float maximumDistance;
    float field32;
    float rolloff;  // 36
    float fields40[6];
    float field64;
    float reverb;  // 68
    float fields72[8];
};

// The start of a voice of the hardware library (AXVPB of the Dolphin SDK), with the members that the platform layer reads.
struct Voice;
struct HardwareVoice {
    int fields0[5];
    Voice* owner;  // 20, the user context
    int fields24[75];
    unsigned short field324;
    unsigned short state;  // 326, 1 when it plays
    unsigned short fields328[47];
    unsigned short loopFlag;  // 422
    unsigned short format;
    unsigned short loopAddressHigh;
    unsigned short loopAddressLow;
    unsigned short endAddressHigh;
    unsigned short endAddressLow;
    unsigned short currentAddressHigh;  // 434
    unsigned short currentAddressLow;
};

// One channel of a playing sound (28 bytes).
enum VoiceState { VOICE_FREE = 0, VOICE_PLAYING = 1, VOICE_RESTART = 2, VOICE_FADED = 3 };
struct Voice {
    int field0;
    HardwareVoice* hardware;  // 4
    int field8;
    AudioTime time;  // 12, when it started
    int state;       // 20
    int field24;
};

// What the position of a 3D sound gives (12 bytes).
struct PAN3D {
    float volume;
    float front;
    float side;
};

// The voices of a sample, or of a stream (20 bytes).
struct VoiceInterface {
    int field0;
    unsigned int size;  // 4, of the stream in its file
    int field8;
    PAN3D* pan;  // 12, of a 3D sound
    Voice* voices;
};

// One half of the buffer of a stream in sound memory.
struct StreamSegment {
    unsigned int start;
    unsigned int end;
    int state;
    int offset;  // from the start of the stream
};

// The state of a stream (96 bytes).
struct StreamInterface {
    int status;
    AudioTime time;             // 4
    int chunkReady;             // 12
    int readPosition;           // 16
    int bufferSize;             // 20
    unsigned int buffered;      // 24, bytes in buffer
    int fileOffset;             // 28
    unsigned int halfSize;      // 32
    StreamSegment segments[2];  // 36
    int segment;                // 68
    unsigned int lastPosition;  // 72
    unsigned int position;      // 76
    int mode;                   // 80
    char* buffer;               // 84
    VoiceInterface* voices;     // 88
    AudioInstance* instance;    // 92
};

// The stream that plays now in a sequence, and the number of the next one.
struct SequencePosition {
    AudioInstance* instance;
    int next;
};
// One stream of a sequence. The numbers of the streams that can follow come after it.
struct SequenceEntry {
    AudioInstance* instance;
    int next;
};

// The items of a list of type 131 that can play now, and the ones that play.
struct ListSelection {
    InstanceList* eligible;
    InstanceList* playing;
};

// The values that SetModulatorValue changes. The parameters of a category use the first four.
enum AAA_PARM_NAME {
    PARM_VOLUME = 0,
    PARM_PAN = 1,
    PARM_2 = 2,  // the pan position of a sound that has one
    PARM_PITCH = 3,
    PARM_LOOPS = 4,
    PARM_5 = 5,
    PARM_6 = 6,
    PARM_7 = 7,
    PARM_8 = 8,
    PARM_9 = 9,
    PARM_11 = 11,
    PARM_12 = 12,
    PARM_ALL = 13
};
// The parts of Instance3DParms.
enum AAA_3DPARM_NAME {
    PARM_3D_POSITION = 0,
    PARM_3D_VELOCITY = 1,
    PARM_3D_DISTANCE = 2,  // the four floats from minimumDistance
    PARM_3D_CONE = 3,      // fields40
    PARM_3D_4 = 4,         // field64
    PARM_3D_REVERB = 5,    // the nine floats from reverb
    PARM_3D_6 = 6,
    PARM_3D_ALL = 7
};
struct AAA_OBJECTSTATUS {
    int isStopped;
    int flags;
    int type;
    int category;
};
// One value that selects the items of a list. id is what it means, 0 fits every value.
struct VARIANCE_IDVAL {
    int id;
    int value;
};

// Results of the driver functions.
enum AudioResult {
    AUDIO_OK = 0,
    AUDIO_FAILED = -1,
    AUDIO_UNKNOWN_PARM = -4,
    AUDIO_INVALID_OBJECT = -5,
    AUDIO_NO_ROOM = -6,
    AUDIO_READING_STOPPED = -100,
    AUDIO_BAD_ID = -101,
    AUDIO_NOT_FOUND = -102,
    AUDIO_NO_CHANNEL = -200,
    AUDIO_STILL_PLAYING = -201,
    AUDIO_NO_FREE_CHANNEL = -202,
    AUDIO_CHANNEL_IN_USE = -203,
    AUDIO_HAS_PARENT = -205,
    AUDIO_NOT_PLAYING = -206,
    AUDIO_NOT_IN_QUEUE = -207,
    AUDIO_NOT_LOADED = -208,
    AUDIO_TOO_MANY_USERS = -209,
    AUDIO_LOADING = -211,
    AUDIO_NOT_VALID = -302,
    AUDIO_NO_VARIANCE = -303,
    AUDIO_BAD_PARM = -304,
    AUDIO_BAD_CATEGORY = -306,
    AUDIO_ALREADY_LOADED = -307,
    AUDIO_NOT_3D = -320,
    AUDIO_NO_SOUND_MEMORY = -500,
    AUDIO_NOT_SUPPORTED = -600,
    AUDIO_IS_STREAM = -603
};

// What the callback of the user reports.
enum AudioEvent { EVENT_STARTED = 1, EVENT_STOPPED = 2, EVENT_ENDED = 4, EVENT_PAUSED = 8, EVENT_RESUMED = 16 };

enum InstanceFlags {
    INSTANCE_VALID = 1,
    INSTANCE_PRECACHED = 2,
    INSTANCE_LOADED = 4,
    INSTANCE_FLAG_8 = 8,
    INSTANCE_DESTROY_AT_END = 16,
    INSTANCE_3D_CHANGED = 64,
    INSTANCE_PAUSED = 128,
    INSTANCE_IN_STREAM_LIST = 256,
    INSTANCE_FLAG_1024 = 1024
};
enum PlayState {
    PLAY_STOPPED = 0,
    PLAY_QUEUED = 1,
    PLAY_QUEUED_AGAIN = 2,  // it already played, so it starts again
    PLAY_STATE_3 = 3,
    PLAY_PLAYING = 4,
    PLAY_STATE_5 = 5,
    PLAY_PAUSED = 6,
    PLAY_FADING = 7,
    PLAY_STATE_8 = 8
};

// One playing (or ready to play) sound.
class AudioInstance : public CGameClassAllocator {
public:
    AudioTime time;      // 4
    ItemObject* object;  // 12
    unsigned int flags;  // 16
    union {
        VoiceInterface* voices;      // 20, for a sample
        StreamInterface* stream;     // for a stream
        SequencePosition* sequence;  // for a list of streams that play one after the other
        InstanceList* children;      // for another list
        ListSelection* selection;    // for a list of type 131
    };
    // Volume, pan and pitch: the value that was set, and the value that includes the default of the object.
    float ownVolume;    // 24
    float startVolume;  // 28
    float volume;       // 32
    float ownPan;       // 36
    float pan;          // 40
    float ownPitch;     // 44
    float pitch;        // 48
    float parm11;       // 52
    float parm12;       // 56
    int loops;          // 60, 0 plays without end
    int loopsLeft;
    int channel;  // 68, or AUDIO_NO_CHANNEL
    union {
        AudioInstance* list;  // 72, for a stream of a sequence: the list that owns it
        int* table;           // for a list: the numbers from its file, first the variances (VARIANCE_IDVAL), then the items
    };
    int playState;          // 76
    AudioInstance* parent;  // 80
    float fadeTarget;       // 84, the volume at the end of a ramp
    float fadeStep;         // 88, for each update of the driver
    float parm7;            // 92
    float parm8;            // 96
    float parm9;            // 100
    int field104;
    int copies;                // 108
    Instance3DParms* parms3D;  // 112

    AudioInstance(int id, void* parent);
    int Destroy(bool deleteThis);
    ~AudioInstance();
    int Play(int channel, bool);
    int StartPlayback(bool);
    int ResumePlayback();
    int PausePlayback();
    int StopPlayback(float fadeTime, bool now);
    void PlayInstancesAtStop();
    void PurgePlaybackStatus();
    void QueueInstance(int channel, bool, void*);
    void PostLoadOperations(bool);
    int UpdateInstancePlayStatus();
    inline void UpdateFade(const float& current);
    inline void SetNextStart();
    void PlayQueuedInstance();
    int SetModulatorValue(AAA_PARM_NAME parm, float value, bool now);
    int SetVariance(int, int, int*, bool);
    int GetModulatorValue(AAA_PARM_NAME parm, float* value);
    int Restore3DDefaultModulatorValue(AAA_3DPARM_NAME parm);
    int RestoreDefaultModulatorValue(AAA_PARM_NAME parm);
    int Set3DParameterModulatorValue(AAA_3DPARM_NAME parm, void* values, bool now);
    int Get3DParameterModulatorValue(AAA_3DPARM_NAME parm, void* values);
    int FillEligibleList();
    int FillPlayingList(int, void*);
    void ResetListContentsBasedOnVariance();
    bool AllPartsLoaded();
    bool InstanceWillLoopForever();
    int IsNOTPrecacheCandidate();
    AudioInstance* GetProxyInstance();
    int fn_80143180(void* status);
    int RampModulatorValue(AAA_PARM_NAME parm, float value, float time, bool now);
    int GetObjectStauts(AAA_OBJECTSTATUS* status);
    void ResetListVariance();
    bool IsEligible(int count, VARIANCE_IDVAL* variances, unsigned int* values, bool exact);
    AudioInstance* BaseParentInstance();
    int State() const { return playState; }
    InstanceList* PlayingItems() const { return object->Info()->type == ITEM_LIST_131 ? selection->playing : children; }
    void SetState(int newState) { playState = newState; }
    bool IsPlaying() const {
        return State() == PLAY_STATE_5 || State() == PLAY_PLAYING || State() == PLAY_PAUSED || State() == PLAY_FADING ||
               State() == PLAY_STATE_8;
    }
    void SetLoops(int newLoops) {
        if (object->Info()->type != ITEM_INVALID && object->state == ITEM_LOADED) loops = newLoops;
    }
    int NumberOfCopies() const {
        int count = copies;
        if (count <= 0) count = 1;
        return count;
    }
};

// The item objects that are loaded, with the instance that owns each one, sorted by id.
struct ItemInstancePair {
    int id;
    AudioInstance* instance;
    ItemObject* object;
    ItemInstancePair() : id(-1), instance(0), object(0) {}
    ~ItemInstancePair() {}
    void Set(int newID, AudioInstance* newInstance, ItemObject* newObject) {
        id = newID;
        instance = newInstance;
        object = newObject;
    }
    AudioInstance* Instance() const { return instance; }
};
class ItemInstancePairManager {
public:
    AudioVector<ItemInstancePair> pairs;
    int fixedSize;  // 16
    ItemInstancePairManager() : fixedSize(0) {}
    void Reserve(int count, int fixed) {
        pairs.reserve(count);
        fixedSize = fixed;
    }
    ~ItemInstancePairManager();
    void InsertItem(ItemInstancePair*);
    void RemoveInstance(AudioInstance*);
    bool ValidateObject(ItemObject*);
    ItemObject* FindItemObjectPtrByID(int id);
    AudioInstance* FindInstancePtrByID(int id);
    void RemoveBaseItem(int id, bool remove);
    int FindItemOccurrenceIndex(int id);
    bool PreInsertTest();
};

// The samples in sound memory, with their number of users, sorted by id.
struct Sample {
    int id;
    int locks;
    void* data;
    Sample(int newId, void* newData) : id(newId), locks(1), data(newData) {}
};
class SampleManager {
public:
    AudioVector<Sample> samples;
    int fixedSize;  // 16
    SampleManager() : fixedSize(0) {}
    void Reserve(int count, int fixed) {
        samples.reserve(count);
        fixedSize = fixed;
    }
    void InsertSample(int id, void* data);
    bool UnlockSample(int id);
    bool LockSample(int id);
    void* FindSamplePointer(int id);
    int FindSampleIndex(int id);
    bool PreInsertTest();
};

// The position of the listener and the reverb of the place (108 bytes).
struct AAA_THREE_D_LISTENER {
    vector3 position;
    vector3 velocity;
    vector3 front;  // 24
    vector3 top;
    float field48;
    float field52;
    float field56;
    float reverb[12];  // 60
};

// Changes of the default table sizes. size tells which of them are present.
struct VECTORBehavior {
    unsigned int size;
    int requests;
    int requestsFixed;
    int items;
    int itemsFixed;
    int samples;
    int samplesFixed;
    int instances;
    int instancesFixed;
};

// Volume, pan and pitch of all sounds of a category.
struct Category {
    float volume;
    float pan;
    float pitch;
    float fields12[3];
};

enum RequestType { REQUEST_INSTANCE = 0, REQUEST_OBJECT = 1, REQUEST_OBJECT_REFERENCE = 2 };
struct DiskRequest {
    int type;
    union {
        AudioInstance* instance;
        ItemObject* object;
    };
    DiskRequest() : type(REQUEST_INSTANCE), object(0) {}
    ~DiskRequest() {}
    DiskRequest(ItemObject* newObject, bool reference) {
        int newType = reference ? REQUEST_OBJECT_REFERENCE : REQUEST_OBJECT;
        type = newType;
        object = newObject;
    }
    DiskRequest(int newType, AudioInstance* newInstance) : type(newType), instance(newInstance) {}
    DiskRequest(AudioInstance* newInstance) : type(REQUEST_INSTANCE), instance(newInstance) {}
};

// First bytes of each object, kept in memory for all objects.
// They are packed: only 6 bytes for each object.
struct ItemCacheEntry {
    int flags;
    unsigned short type;
};
enum { ITEM_CACHE_ENTRY_SIZE = 6 };

// The answer to a file read, with its data.
struct AAAIOP_ReadReply {
    int done;
    int size;
    char data[65600];
};

enum ReadMode { READ_BLOCKING = 0, READ_ASYNC = 1, READ_MODE_3 = 3 };
enum DiskState { DISK_IDLE = 0, DISK_READING = 1, DISK_STATE_2 = 2, DISK_DONE = 3 };

typedef void (*AudioCallback)(AudioInstance* instance, int id, int event);

class AudioDriver : public CGameClassAllocator {
public:
    SampleManager samples;                  // 4
    char* cache;                            // 24, the packed ItemCacheEntry data
    int readMode;                           // 28
    int diskState;                          // 32
    int error;                              // 36
    int aborting;                           // 40
    float updateRate;                       // 44
    float updateTime;                       // 48
    float version;                          // 52
    int numberOfCategories;                 // 56
    int requestedSize;                      // 60
    int numberOfItems;                      // 64
    int fileID;                             // 68
    AudioVector<DiskRequest> requests;      // 72
    AudioVector<Category> categories;       // 88
    ItemInstancePairManager items;          // 104
    AudioPointerVector<InstanceList*> channels;    // 124
    AudioPointerVector<AudioInstance*> instances;  // 140
    AudioVector<int> table156;              // 156
    AAA_THREE_D_LISTENER listener;          // 172
    unsigned int soundMemoryLimit;          // 280
    unsigned int soundMemoryUsed;           // 284
    int callbackEvents;                     // 288
    AudioCallback callback;                 // 292
    char* fileName;                         // 296
    char path[256];                         // 300
    int field556;
    int voicesUsed;           // 560
    int speakers;             // 564
    int field568;
    VECTORBehavior behavior;  // 572
    AAAIOP_ReadReply reply;   // 608

    static AudioDriver* DriverPointer;
    static int m_AudioDriverDebugLevel;
    static AudioTime m_FrameTime;

    static AudioDriver* Initialize(char* name, int mode, float rate, unsigned int memory, VECTORBehavior* newBehavior);
    AudioDriver(const char* name, int mode, float rate, unsigned int memory, VECTORBehavior* newBehavior);
    ~AudioDriver();
    int Abort(float fadeTime);
    int CategorySetModulatorValue(int category, AAA_PARM_NAME parm, float value);
    int QueueClearPastInstance(int channel, AudioInstance* instance);
    int LoadAudioObject(unsigned int id, AudioInstance** result, AudioInstance* parent);
    int ManageSound();
    int DiskInterface();
    int FindOpenChannel(AudioInstance* instance);
    int RemoveInstanceFromPlaybackQueue(AudioInstance* instance);
    void AudioInstance_CancelPendingDiskTransactions(AudioInstance* instance);
    int Set3dListenerValue(unsigned int mask, AAA_THREE_D_LISTENER* values);
    void AudioInstance_RequestPriorityService(const DiskRequest& request);
    void PauseAll();
    void ResumeAll();
    void AbortAtOnce();
    int CategoryGetModulatorValue(int category, AAA_PARM_NAME parm, float* value);
    void PurgeAudioDriver(bool keepPrecached);
    void KickStartQueue(int channel);
    void AddInstanceToGlobalList(void* instance);
    int GIL_PreInsert();
    void RemoveInstanceFromGlobalList(void* instance);
    void AddInstanceToChannelQueue(AudioInstance* instance, int channel);
    bool IsChannelOpen(int channel);
    int Get3dListenerValue(AAA_THREE_D_LISTENER* values);
    void CallBack_Started(AudioInstance* instance);
    void CallBack_Stopped(AudioInstance* instance);
    void CallBack_Ended(AudioInstance* instance);
    void CallBack_Paused(AudioInstance* instance);
    void CallBack_Resumed(AudioInstance* instance);
    void SetFileName(const char* name);
    void DebugValidateObject(void* object);
    int InitializePS2Treefile(char* path);
    int SpeakerConfig(int configuration, bool headphones);
    void SetSpeakers(int configuration);
    int IsNOTPrecacheCandidate(int id);
    unsigned short GetTypeFromCache(int id);
    int GetFlagsFromCache(int id);
    int CheckStream(int id);

    void AddRequest(const DiskRequest& request) { requests.push_back(request); }
    bool RoomForSoundMemory(unsigned int size) const {
        if (soundMemoryLimit) return size < soundMemoryLimit - soundMemoryUsed;
        return true;
    }
    void ReadCache(ItemCacheEntry* entry, int id) const {
        x_memcpy_pointer(entry, cache + id * ITEM_CACHE_ENTRY_SIZE, ITEM_CACHE_ENTRY_SIZE);
    }
};


#endif
