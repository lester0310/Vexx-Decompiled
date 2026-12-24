#ifndef GAME_PARTICLES_TAIL_TYPES_HPP
#define GAME_PARTICLES_TAIL_TYPES_HPP

// Types for the link event sources at the end of scene_particles_link_events_suite.
// The layouts come from the retail offsets. Names follow the PS2 build where it has them;
// `unknownXX` and `reservedNN` (virtual functions) have no recovered name.

class CActor;
class CLevel;

// An x_std::string: the length and capacity sit in front of the characters.
struct LinkString {
    char* data;

    int Length() const { return reinterpret_cast<const int*>(data)[-2]; }
    bool IsEmpty() const { return Length() == 0; }
    const char* c_str() const { return data; }
};

struct LinkVector3 {
    float x, y, z;
};

struct LinkColor {
    unsigned char r, g, b, a;
};

// A history item number: the file in the upper half, the item in the lower half.
union LinkHistoryId {
    unsigned int value;
    struct {
        unsigned short file;
        unsigned short number;
    } part;
};

struct LinkTimerCounter {
    int unknown00;
    int value;
};

struct LinkTimerCounterVector {
    void* allocator;
    LinkTimerCounter* first;
    LinkTimerCounter* last;

    int size() const { return last - first; }
    const LinkTimerCounter& operator[](unsigned int index) const { return first[index]; }
};

struct LinkTimerCounters {
    void* unknown00;
    LinkTimerCounterVector counters;

    bool Has(int number) const { return number <= counters.size(); }
    int Value(int number) const { return counters[number - 1].value; }
};

struct LinkPathPoints {
    char unknown00[8];
    void* allocator;
    char** begin;
    char** end;

    int Count() const { return end - begin; }
};

class CPathFollower {
public:
    LinkPathPoints* path;
    char unknown04[0x30];
    virtual void reserved01(); virtual void MoveToPoint(int flags, int point); virtual void reserved03();
    virtual void reserved04(); virtual void reserved05(); virtual void reserved06(); virtual void reserved07();
    virtual void reserved08(); virtual void reserved09(); virtual void reserved10(); virtual void reserved11();
    virtual void reserved12(); virtual void reserved13(); virtual void reserved14();
    virtual void SetPath(const char* name, CLevel* level); virtual void reserved16(); virtual void reserved17();
    virtual void reserved18(); virtual void reserved19(); virtual void Attach(CActor* actor);
};

// The object that an actor rides or is held by.
struct LinkCarrier {
    char unknown00[0x14];
    int active;
    char unknown18[0xC];
    LinkVector3 position;
    int listener;

    LinkVector3 Position() const { return position; }
};

struct CActorSpecialties {
    char unknown00[0xC];
    LinkCarrier* carrier;
    char unknown10[8];
    int historyId;
    char unknown1C[8];
    CPathFollower* pathFollower;
    char unknown28[0xC];
    void* keySequence;
    char unknown38[0xC];
    LinkTimerCounters* counters;
};

// An owning pointer. The accessors of CActor test it through IsNull().
struct SpecialtiesPtr {
    CActorSpecialties* target;

    bool IsNull() const { return target == 0; }
    CActorSpecialties* operator->() const { return target; }
};

class CMesh {
public:
    char unknown00[0x58];
    virtual void reserved01(); virtual void reserved02(); virtual void reserved03(); virtual void reserved04();
    virtual void reserved05(); virtual void reserved06(); virtual void reserved07(); virtual void reserved08();
    virtual void reserved09(); virtual void reserved10(); virtual void reserved11(); virtual void reserved12();
    virtual void reserved13(); virtual void reserved14(); virtual void reserved15(); virtual void reserved16();
    virtual void reserved17(); virtual void reserved18(); virtual void reserved19(); virtual void reserved20();
    virtual void reserved21(); virtual void reserved22(); virtual void reserved23(); virtual void reserved24();
    virtual void reserved25(); virtual void reserved26(); virtual void reserved27(); virtual void reserved28();
    virtual void reserved29(); virtual void reserved30(); virtual void reserved31(); virtual void reserved32();
    virtual void reserved33(); virtual void reserved34(); virtual void reserved35(); virtual void reserved36();
    virtual int MorphSampleRate(int morph);
};

struct CFogState {
    unsigned int flags;
    char unknown04[4];
    float nearDistance;
    float farDistance;
};

struct CCalculator {
    float channels[6];

    float Channel(int channel) const { return channels[channel]; }
};

struct LinkCamera {
    char unknown00[0x18];
    LinkVector3 position;
    char unknown24[0x30];
    int listener;
};

class CLevel {
public:
    char unknown00[0x64];
    CFogState fog;
    char unknown74[0x38];
    void* actors;
    char unknownB0[0x20];
    void* paths;
    char unknownD4[0xD0];
    void* clock;
    CCalculator* calculator;
    char unknown1AC[8];
    LinkCamera* camera;
    char unknown1B8[0x1C];
    void* portals;
    char unknown1D8[8];
    void* sounds;
    void* fragments;
};

struct CActorDynamicType {
    const CActorDynamicType* parent;
};

class CActor {
public:
    char unknown00[0x34];
    unsigned int flags;
    char unknown38[0x10];
    LinkVector3 position;
    char unknown54[4];
    CLevel* level;
    char unknown5C[0x18];
    const char* name;
    char unknown78[0xCC];
    void** defaultMode;
    char unknown148[0xB0];
    void* sounds;
    void* typeInfo;
    char unknown200[0xC];
    SpecialtiesPtr specialties;
    char unknown210[0x50];

    bool Has(unsigned int mask) const { return (flags & mask) != 0; }
    int HistoryId() const;
    CPathFollower* PathFollower() const;
    void* KeySequence() const;
    LinkTimerCounters* Counters() const;
    LinkCarrier* Carrier() const;

    virtual const CActorDynamicType* DynamicType() const; virtual void reserved02(); virtual void reserved03();
    virtual void reserved04(); virtual void reserved05(); virtual void reserved06(); virtual void reserved07();
    virtual void reserved08(); virtual void reserved09(); virtual void reserved10(); virtual void reserved11();
    virtual void reserved12(); virtual void SendMessage(int message, void* source, const void* data);
    virtual void reserved14(); virtual void Finger(CActor* actor); virtual void reserved16();
    virtual void reserved17(); virtual void reserved18(); virtual void reserved19(); virtual void reserved20();
    virtual void reserved21(); virtual void reserved22(); virtual void reserved23(); virtual void reserved24();
    virtual void SetPathPoints(LinkPathPoints* path); virtual void reserved26(); virtual void SetPath(void* path);
    virtual void reserved28(); virtual void reserved29(); virtual void reserved30(); virtual void reserved31();
    virtual void reserved32(); virtual void reserved33(); virtual void reserved34(); virtual void reserved35();
    virtual void reserved36(); virtual void reserved37(); virtual void reserved38(); virtual void reserved39();
    virtual void reserved40(); virtual void reserved41(); virtual void reserved42(); virtual void reserved43();
    virtual void reserved44(); virtual void reserved45(); virtual void reserved46(); virtual void reserved47();
    virtual void reserved48(); virtual void reserved49(); virtual void reserved50(); virtual void reserved51();
    virtual void reserved52(); virtual void reserved53(); virtual void reserved54(); virtual void Remove();
    virtual void reserved56(); virtual void reserved57(); virtual void reserved58(); virtual void reserved59();
    virtual void reserved60(); virtual void reserved61(); virtual void reserved62(); virtual void reserved63();
    virtual void reserved64(); virtual void TurnOn(); virtual void Reset(); virtual void TurnOff();
    virtual void reserved68(); virtual void reserved69(); virtual void reserved70(); virtual void reserved71();
    virtual void reserved72(); virtual void reserved73(); virtual void reserved74(); virtual void reserved75();
    virtual void reserved76(); virtual int SetMode(const char* name); virtual void reserved78();
    virtual void reserved79(); virtual void reserved80(); virtual void reserved81();
    virtual int CanPlaySound(short id);
    virtual void SoundPlayed(const void* sound, int slot, int distance, int special);
    virtual int SoundPosition(void** level, LinkVector3* offset, const void* sound); virtual void ResetMode();
};

inline int CActor::HistoryId() const {
    return specialties.IsNull() ? 0 : specialties->historyId;
}
inline CPathFollower* CActor::PathFollower() const {
    return specialties.IsNull() ? 0 : specialties->pathFollower;
}
inline void* CActor::KeySequence() const {
    return specialties.IsNull() ? 0 : specialties->keySequence;
}
inline LinkCarrier* CActor::Carrier() const { return specialties.IsNull() ? 0 : specialties->carrier; }
inline LinkTimerCounters* CActor::Counters() const { return specialties.IsNull() ? 0 : specialties->counters; }

// A volume that is a fixed value (channel 0) or follows one of the calculator channels of the level.
struct LinkVolume {
    float value;
    int channel;

    float Get(const CActor* actor) const {
        float volume = 1.0f;
        switch (channel) {
        case 0:
            volume = value;
            break;
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
            if (actor->level != 0) {
                volume = actor->level->calculator->Channel(channel);
            }
            break;
        }
        return volume;
    }
};

class CStreamingFiles;

class CGame {
public:
    char unknown00[0x9C];
    CStreamingFiles* files;
    void* instanceValues;
    void* fonts;
    char unknownA8[8];
    void* histories;
    char unknownB4[0x18];
    char* memoryUnits;
    char unknownD0[8];
    int videoStream;
    char unknownDC[0x28];
    virtual void reserved01(); virtual void reserved02(); virtual void reserved03(); virtual void reserved04();
    virtual void reserved05(); virtual void reserved06(); virtual void reserved07(); virtual int DefaultSoundDistance();
    virtual void reserved09(); virtual void reserved10(); virtual void reserved11(); virtual void reserved12();
    virtual void reserved13(); virtual void reserved14(); virtual void reserved15(); virtual void reserved16();
    virtual void reserved17(); virtual void reserved18(); virtual void reserved19(); virtual void reserved20();
    virtual void reserved21(); virtual void reserved22(); virtual void reserved23(); virtual void reserved24();
    virtual void reserved25(); virtual void reserved26(); virtual void reserved27(); virtual unsigned int MaterialBits(int material);
    virtual void reserved29(); virtual void reserved30(); virtual void reserved31(); virtual void reserved32();
    virtual void reserved33(); virtual void reserved34(); virtual void reserved35(); virtual void reserved36();
    virtual void reserved37(); virtual void reserved38(); virtual void reserved39();
    virtual void ResetHistories(int keepGlobals); virtual void MemoryUnitStarted(void* data);
    virtual void MemoryUnitDone(void* data); virtual void MemoryUnitSaveFailed(void* data);
    virtual void MemoryUnitFailed(void* data); virtual void MemoryUnitError2(void* data);
    virtual void MemoryUnitError3(void* data); virtual void MemoryUnitError4(void* data);
    virtual void MemoryUnitError5(void* data);
};

class CProperty;

class CTextFileParser {
public:
    virtual void reserved01(); virtual void reserved02(); virtual void reserved03(); virtual void reserved04();
    virtual void reserved05(); virtual void reserved06(); virtual void reserved07(); virtual void reserved08();
    virtual void reserved09(); virtual const char* Value(); virtual int IsProperty(const char* name);
    virtual void reserved12(); virtual void reserved13(); virtual void reserved14(); virtual void reserved15();
    virtual void reserved16(); virtual void reserved17(); virtual void reserved18(); virtual void reserved19();
    virtual unsigned int ColorValue(); virtual void reserved21(); virtual void reserved22();
    virtual void reserved23(); virtual void reserved24(); virtual void reserved25(); virtual void reserved26();
    virtual void reserved27(); virtual void reserved28(); virtual void reserved29(); virtual void reserved30();
    virtual void reserved31(); virtual void reserved32(); virtual void reserved33(); virtual void reserved34();
    virtual void reserved35(); virtual void reserved36(); virtual void reserved37(); virtual void reserved38();
    virtual void reserved39(); virtual void reserved40(); virtual void reserved41(); virtual void reserved42();
    virtual void reserved43(); virtual void reserved44(); virtual void reserved45();
    virtual int GetInteger(const char* name, int* value);
};

// The link event base class: 0x28 bytes and the virtual table.
struct CLinkEvent {
    char unknown00[4];
    float delay;
    char unknown08[0x20];
    const void* vtable;
};

#endif
