#ifndef GAME_LEVEL_TAIL_TYPES_HPP
#define GAME_LEVEL_TAIL_TYPES_HPP

// Types that the back part of Level.cpp shares: level_core.cpp and level_tail.cpp.

struct Level;
struct CActor;

struct Vector3 { float x, y, z; };

template <class T> struct Vector {
    int allocator;
    T* first;
    T* last;
    T* capacity;
    int Size() const { return last - first; }
    unsigned int Count() const { return last - first; }
    bool IsEmpty() const { return last <= first; }
    T& operator[](int index) const { return first[index]; }
    T& Back() const { return *(last - 1); }
};

// A link to an actor that is cleared when the actor is destroyed. Its members are out of line, in the container units.
template <class T> struct safe_ptr {
    safe_ptr* previous;
    safe_ptr* next;
    T* target;
    safe_ptr();
    ~safe_ptr();
    operator T*() const;
    void link(T* actor);
    safe_ptr& operator=(const safe_ptr& other);
    bool Exists() const {
        bool exists = true;
        if (!target)
            exists = false;
        return exists;
    }
};
typedef safe_ptr<CActor> ActorPtr;

struct Sounds;

struct ActorBase {
    char pad0[32];
    CActor* next;                    // 32
    char pad36[4];
    signed char order;              // 40
    char pad41;
    short updateIndex;              // 42
    short renderIndex;              // 44
    char pad46[6];
    unsigned int damageKinds;       // 52
    char pad56[8];
    unsigned int options;           // 64
    unsigned int state;             // 68
    Vector3 position;               // 72
    int word84;
    Level* level;                   // 88
    char pad92[40];
    CActor* children;                // 132
    int word136;
    int childCount;                 // 140
    char pad144[360];
    Sounds* sounds;                 // 504
    char pad508[100];

    CActor* FirstChild() const { return childCount ? children : 0; }
    bool IsInPortal() const { return order < 0; }
    bool IsAlive() const { return !(options & 0x2000); }
    bool IsDamagedBy(unsigned int kinds) const {
        bool damaged = true;
        if (!(damageKinds & kinds))
            damaged = false;
        return damaged;
    }
    bool Has(unsigned int mask) const {
        bool has = true;
        if (!(state & mask))
            has = false;
        return has;
    }
};

struct DamageInfo;
struct CActor : ActorBase {
#define VIRTUALS8(n) virtual void n##0(); virtual void n##1(); virtual void n##2(); virtual void n##3(); \
                     virtual void n##4(); virtual void n##5(); virtual void n##6(); virtual void n##7();
    virtual void V1(); virtual void V2(); virtual void V3(); virtual void V4();
    virtual void Render();                                               // 5
    virtual void V6(); virtual void V7(); virtual void V8(); virtual void V9(); virtual void V10();
    virtual void V11(); virtual void V12();
    virtual int HandleEvent(int event, const void* sender, const void* data);   // 13
    virtual void V14(); virtual void V15();
    virtual void SetUpdating(int updating);                              // 16
    virtual void SetRendering(int rendering);                            // 17
    VIRTUALS8(A) VIRTUALS8(B) VIRTUALS8(C)
    virtual void V42(); virtual void V43(); virtual void V44(); virtual void V45(); virtual void V46();
    virtual void V47(); virtual void V48();
    virtual void Initialize();                                           // 49
    virtual void Start();                                                // 50
    virtual void V51(); virtual void V52(); virtual void V53(); virtual void V54(); virtual void V55();
    virtual void V56(); virtual void V57(); virtual void V58();
    virtual int TakeDamage(const DamageInfo& damage, int kind);                // 59
    VIRTUALS8(D) VIRTUALS8(E) VIRTUALS8(F)
    virtual void V84(); virtual void V85(); virtual void V86(); virtual void V87(); virtual void V88();
    virtual void V89(); virtual void V90();
    virtual ~CActor();                                                    // 91
    virtual void V92(); virtual void V93(); virtual void V94(); virtual void V95(); virtual void V96();
    virtual void V97(); virtual void V98();
    virtual void EndRender();                                            // 99
};

struct Camera : CActor {
    char pad612[460];
    int portalPass;                 // 1072
};
struct Microphone;

struct ActorTree {
    CActor* first;
    int word4;
    int count;
    CActor* First() const {
        CActor* actor = 0;
        if (count)
            actor = first;
        return actor;
    }
};

struct DeepIterator;
extern "C" void __pp__Q210CActorTree18CConstDeepIteratorFv(DeepIterator*);
struct DeepIteratorAll;
extern "C" void fn_802256C0(DeepIteratorAll*);     // CActorTree::CDeepIterator::operator++
// Walks over all actors of a level, children included.
struct DeepIterator {
    CActor* actor;
    DeepIterator(CActor* first) : actor(first) {}
    bool HasMore() const {
        bool more = true;
        if (!actor)
            more = false;
        return more;
    }
    void operator++() { __pp__Q210CActorTree18CConstDeepIteratorFv(this); }
};

struct DeepIteratorAll {
    CActor* actor;
    DeepIteratorAll(CActor* first) : actor(first) {}
    bool HasMore() const {
        bool more = true;
        if (!actor)
            more = false;
        return more;
    }
    void operator++() { fn_802256C0(this); }
    CActor* operator*() const { return actor; }
};

struct PropBase { char pad0[100]; };
struct Prop : PropBase {
    virtual ~Prop();
    virtual void V2();
    virtual void Setup();
};

struct NavigationBase { char pad0[88]; };
struct Navigation : NavigationBase {
    virtual void V1(); virtual void V2();
    virtual void Update(Level* level);
};

struct ActorType {
    char pad0[28];
    Vector<const char**> files;     // 28
    const Vector<const char**>& Files() const { return files; }
};
struct ActorTypeInfo {
    char pad0[276];
    int geometry;                   // 276
};
struct ActorTypeList;

struct GameClock {
    char pad0[12];
    unsigned int stopped;           // 12
    float scale;                    // 16
    float word20;
    float seconds;                  // 24
};
struct GameBase {
    char pad0[212];
    GameClock* clock;               // 212
    int word216;
    ActorTypeList* actorTypes;      // 220
    char pad224[36];
};
struct Game : GameBase {
#define VIRTUALS4(n) virtual void n##0(); virtual void n##1(); virtual void n##2(); virtual void n##3();
    VIRTUALS8(A) VIRTUALS8(B)
    virtual void V17(); virtual void V18(); virtual void V19();
    virtual Level* CreateLevel(const char* name);                                                             // 20
    virtual CActor* CreateActor(const Level* level, const char* type, const char* name, const char* values);   // 21
};

struct ClockTime { int hours, minutes, seconds; float fraction; };
struct GeneralClock {
    char pad0[16];
    ClockTime time;                 // 16
};
struct SimpleTask;
struct WorldLimits {
    char pad0[40];
    Vector3 low;                    // 40
    Vector3 high;                   // 52
};
struct FragmentList {
    int word0;
    CActor** first;
    CActor** last;
    int Size() const { return last - first; }
    CActor* const& operator[](int index) const { return first[index]; }
    CActor* Get(int number) const {
        if (number <= Size())
            return (*this)[number - 1];
        return 0;
    }
};
struct Particles;
struct PostEffects;
struct PerformanceGroups;
struct Portals;
struct PropTree;
struct Deity;

struct LevelBase {
    float timeWarp, timeWarpDuration, timeWarpRamp;     // 0
    Vector<Level*> children;                            // 12
    char pad28[12];
    PropTree* propTree;                                 // 40
    char pad44[28];
    int flags;                                          // 72
    char pad76[24];
    char visibility[72];                                // 100
    ActorTree* actors;                                  // 172
    Vector<Prop*> props;                                // 176
    char pad192[20];
    Vector<Camera*> cameras;                            // 212
    Vector<Microphone*> microphones;                    // 228
    Vector<CActor*> endingActors;                        // 244
    Navigation* navigation;                             // 260
    char pad264[16];
    Vector<CActor*> actors280;                           // 280
    char pad296[68];
    Camera* currentCamera;                              // 364
    int word368, word372;
    Vector<CActor*> players;                             // 376
    int word392, word396;
    float updateTime;                                   // 400
    PerformanceGroups* performances;                    // 404
    int word408;
    WorldLimits* limits;                                // 412
    Deity* deity;                                       // 416
    GeneralClock* clock;                                // 420
    int word424;
    float clockRate;                                    // 428
    char pad432[16];
    Vector<Level*> childLevels;                         // 448
    int word464;
    Portals* portals;                                   // 468
    char pad472[8];
    Sounds* sounds;                                     // 480
    FragmentList* fragments;                            // 484
    int word488;
    Particles* particles;                               // 492
    PostEffects* postEffects;                           // 496
    int fragmentNumber;                                 // 500
    CActor* fragment;                                    // 504
    ActorPtr focus[9];                                  // 508
    ActorPtr previousFocus[8];                          // 616
    ActorPtr fingered[6];                               // 712
    int loadState;                                      // 784
    char pad788[16];
    Vector<int> standbyChildren;                        // 804
    char pad820[8];
    char expensiveTasks[21];                            // 828
    unsigned char isStandby;                            // 849
    char pad850[5];
    unsigned char noParticles;                          // 855
    unsigned char particlesEnabled;                     // 856
    unsigned char particlesInitialized;                 // 857
    char pad858[2];
};
struct Level : LevelBase {
    VIRTUALS8(A)
    virtual void V9(); virtual void V10(); virtual void V11();
    virtual void HandleEndOfVideoStream();                                                                    // 12
};

struct MaterialManagerBase { char pad0[12620]; };
struct MaterialManager : MaterialManagerBase {
    VIRTUALS8(A)
    virtual void V9(); virtual void V10(); virtual void V11(); virtual void V12();
    virtual void DeferredRender(int, int);                                                                    // 13
};
struct FogManagerBase { char pad0[68]; };
struct FogManager : FogManagerBase {
    virtual void V1();
    virtual void TurnOn();
    virtual void TurnOff();
    VIRTUALS4(A)
    virtual void V8(); virtual void V9();
    virtual void RenderPostEffect();                                                                          // 10
};

extern "C" {
extern Game* _g_Game;
int AddActor__6CLevelFP6CActorP6CActor(Level*, CActor*, CActor* parent);
void RemoveActor__6CLevelFP6CActor(Level*, CActor*);
void Load__6CLevelFPCc(Level*, const char*);
int LogWarning__5CGameFPCce(Game*, const char*, ...);
void fn_80080DC0(Sounds*);                  // CSounds::StopAll
void* __nw__19CGameClassAllocatorUi(unsigned int);
void* __nw__FUi(unsigned int);
void __builtin_delete(void*);
}

#endif
