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

struct LinkPointerVector {
    void* allocator;
    char** begin;
    char** end;

    int size() const { return end - begin; }
};

struct LinkPathPoints {
    char unknown00[8];
    LinkPointerVector points;

    int Count() const { return points.size(); }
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
    char unknown48[0xC];
    void* unknown54;
};

// An owning pointer. The accessors of CActor test it through IsNull().
struct SpecialtiesPtr {
    CActorSpecialties* target;

    bool IsNull() const { return target == 0; }
    CActorSpecialties* operator->() const { return target; }
};

// The orientation of an actor: a quaternion that turns into angles when the angles are needed.
struct LinkRotation {
    int isQuaternion;
    float quaternion[4];
    LinkVector3 angles;
};

struct LinkPhysics {
    char unknown00[0xC];
    float gravityEffect;            // 0x0C
    char unknown10[0xC];
    LinkVector3 velocity;
};

struct LinkMatrix4;

class LinkSkeleton {
public:
    char unknown00[0x34];
    virtual void reserved01(); virtual void reserved02(); virtual void reserved03(); virtual void reserved04();
    virtual void GetHotPoint(int hotPoint, LinkMatrix4* matrix) const;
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

// A pointer to an actor that becomes 0 when the actor goes away.
struct LinkSafePointer {
    CActor* target;
    void* links[2];
};

// The actors that belong to an actor.
struct LinkAssociates {
    char unknown00[0x24];
    LinkSafePointer owner;          // 0x24
};

// All actors of a level.
struct LinkActorTree {
    CActor* first;
    int unknown04;
    int count;

    CActor* First() const {
        CActor* actor = 0;
        if (count)
            actor = first;
        return actor;
    }
};

// The controller that an actor listens to.
struct LinkInput {
    int unknown00;
    int unknown04;
    int number;
};

struct LinkCamera {
    char unknown00[0x18];
    LinkVector3 position;
    char unknown24[0xC];
    CActor* secondTarget;           // 0x30
    CActor* target;                 // 0x34
    char unknown38[0x1C];
    int listener;
};

class CLevel {
public:
    char unknown00[0x2C];
    const char* fileName;           // 0x02C
    unsigned int type;              // 0x030
    LinkVector3 gravity;            // 0x034
    char unknown40[0x24];
    CFogState fog;
    char unknown74[0x38];
    LinkActorTree* actors;
    char unknownB0[0x20];
    void* paths;
    char unknownD4[0xC4];
    CActor* player;                 // 0x198
    char unknown19C[8];
    void* clock;
    CCalculator* calculator;
    char unknown1AC[8];
    LinkCamera* camera;
    char unknown1B8[0x1C];
    void* portals;
    char unknown1D8[8];
    void* sounds;
    void* fragments;
    char unknown1E8[4];
    void* particles;                // 0x1EC
    char unknown1F0[0xC];
    LinkSafePointer focus[9];       // 0x1FC: the widget with the focus, for all and for each controller
};

struct CActorDynamicType {
    const CActorDynamicType* parent;
};

class CActor {
public:
    char unknown00[0x2E];
    unsigned char affected;         // 0x02E
    char unknown2F;
    unsigned char removed;          // 0x030
    char unknown31;
    unsigned char changes;          // 0x032
    char unknown33;
    unsigned int flags;
    char unknown38[8];
    unsigned int state;             // 0x040: 2 active, 0x2000 cannot be damaged
    char unknown44[4];
    LinkVector3 position;
    char unknown54[4];
    CLevel* level;
    char unknown5C[0x18];
    const char* name;
    char unknown78[0x18];
    LinkSkeleton* skeleton;         // 0x090
    float scale;                    // 0x094
    char unknown98[4];
    float scaleFactor;              // 0x09C
    char unknownA0[0x48];
    LinkVector3 addedAngles;        // 0x0E8
    LinkRotation rotation;          // 0x0F4
    LinkPhysics* physics;           // 0x114
    char unknown118[0x2C];
    void** defaultMode;
    char unknown148[0xB0];
    void* sounds;
    void* typeInfo;
    char unknown200[8];
    LinkAssociates* associates;     // 0x208
    SpecialtiesPtr specialties;
    char unknown210[0x18];
    LinkInput* input;               // 0x228
    char unknown22C[0x34];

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
    virtual void reserved17(); virtual const char* ActorName(const char* name); virtual const char* ParticleName(const char* name); virtual void reserved20();
    virtual void reserved21(); virtual void reserved22(); virtual void reserved23(); virtual void reserved24();
    virtual void SetPathPoints(LinkPathPoints* path); virtual void reserved26(); virtual void SetPath(void* path);
    virtual void reserved28(); virtual void reserved29(); virtual void reserved30(); virtual void reserved31();
    virtual void reserved32(); virtual void reserved33(); virtual void reserved34(); virtual void reserved35();
    virtual void reserved36(); virtual void reserved37(); virtual void reserved38(); virtual void reserved39();
    virtual void reserved40(); virtual void SetHealth(float health, int); virtual void ParticleSpawned(void* particle, const char* name); virtual void reserved43();
    virtual void reserved44(); virtual void reserved45(); virtual void reserved46(); virtual void reserved47();
    virtual void reserved48(); virtual void reserved49(); virtual void reserved50(); virtual void reserved51();
    virtual void reserved52(); virtual void reserved53(); virtual void reserved54(); virtual void Remove();
    virtual void reserved56(); virtual void reserved57(); virtual void reserved58(); virtual void Damage(void* info, int);
    virtual void reserved60(); virtual void reserved61(); virtual void reserved62(); virtual void reserved63();
    virtual void reserved64(); virtual void TurnOn(); virtual void Reset(); virtual void TurnOff();
    virtual void reserved68(); virtual void reserved69(); virtual void reserved70(); virtual void reserved71();
    virtual void reserved72(); virtual void reserved73(); virtual void reserved74(); virtual void reserved75();
    virtual void reserved76(); virtual int SetMode(const char* name); virtual void reserved78();
    virtual void reserved79(); virtual void reserved80(); virtual void reserved81();
    virtual int CanPlaySound(short id);
    virtual void SoundPlayed(const void* sound, int slot, int distance, int special);
    virtual int SoundPosition(void** level, LinkVector3* offset, const void* sound); virtual void ResetMode();
    virtual void reserved86(); virtual void ActorSpawned(CActor* actor); virtual void reserved88();
    virtual void AddForce(int kind, CActor* source, const LinkVector3& force); virtual CActor* DamageOwner();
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
    char unknownD0[4];
    void* controllers;              // 0x0D4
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
    virtual void ResetHistories(int keepGlobals); virtual void MemoryUnitStarted(void* request);
    virtual void MemoryUnitAction0Done(void* request); virtual void MemoryUnitAction1Done(void* request);
    virtual void MemoryUnitAction1Failed(void* request); virtual void MemoryUnitAction2Done(void* request);
    virtual void MemoryUnitAction3Done(void* request); virtual void MemoryUnitAction4Done(void* request);
    virtual void MemoryUnitAction5Done(void* request);
};

class CProperty;

class CTextFileParser {
public:
    virtual void reserved01(); virtual void reserved02(); virtual void reserved03(); virtual void reserved04();
    virtual void reserved05(); virtual void reserved06(); virtual void reserved07(); virtual void reserved08();
    virtual void reserved09(); virtual const char* Value(); virtual int IsProperty(const char* name);
    virtual void reserved12(); virtual void reserved13(); virtual void reserved14(); virtual void reserved15();
    virtual void reserved16(); virtual void reserved17(); virtual void reserved18(); virtual void reserved19();
    virtual void GetColor(unsigned int* value); virtual void reserved21(); virtual void reserved22();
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
    char unknown08[0x18];
    short hotPoint;                 // 0x20: -1 for none
    short unknown22;
    char unknown24[4];
    const void* vtable;
};

#endif
