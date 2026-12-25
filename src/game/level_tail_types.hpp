#ifndef GAME_LEVEL_TAIL_TYPES_HPP
#define GAME_LEVEL_TAIL_TYPES_HPP

// Types that the back part of Level.cpp shares: level_core.cpp and level_tail.cpp.

struct Level;
struct CActor;
struct String;
extern const char* m_EmptyData__Q25x_std6string;
extern "C" void Delete__Q25x_std6stringFv(String*);
extern "C" const char lbl_8025A260[];    // "<none>"

struct Vector3 {
    float x, y, z;
    Vector3() {}
    Vector3(float newX, float newY, float newZ) : x(newX), y(newY), z(newZ) {}
    void Set(float newX, float newY, float newZ) {
        x = newX;
        y = newY;
        z = newZ;
    }
    Vector3 operator+(const Vector3& v) const { return Vector3(x + v.x, y + v.y, z + v.z); }
    Vector3 operator*(float f) const { return Vector3(x * f, y * f, z * f); }
    Vector3& operator+=(const Vector3& v) {
        x += v.x;
        y += v.y;
        z += v.z;
        return *this;
    }
    Vector3& operator*=(float f) {
        x *= f;
        y *= f;
        z *= f;
        return *this;
    }
    Vector3 Cross(const Vector3& v) const { return Vector3(y * v.z - z * v.y, z * v.x - x * v.z, x * v.y - y * v.x); }
};

struct String {
    const char* data;
    String() : data(m_EmptyData__Q25x_std6string) {}
    String& operator=(const char* text) __asm__("__as__Q25x_std6stringFPCc");
    String(const char* text) __asm__("__ct__Q25x_std6stringFPCc");
    String(const String& other) __asm__("__ct__Q25x_std6stringFRCQ25x_std6string");
    inline ~String();
    bool IsEmpty() const { return reinterpret_cast<const int*>(data)[-2] == 0; }
    String& operator=(const String& other) __asm__("__as__Q25x_std6stringFRCQ25x_std6string");
};

template <class T> struct Vector {
    int allocator;
    T* first;
    T* last;
    T* capacity;
    int Size() const { return last - first; }
    unsigned int Count() const { return last - first; }
    bool IsEmpty() const { return last <= first; }
    T& operator[](int index) const { return first[index]; }
    T* Begin() const { return first; }
    T* End() const { return last; }
    T& Front() const { return *first; }
    T& Back() const { return *(last - 1); }
    unsigned int Reserved() const { return capacity - first; }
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
struct CActor;

// A sphere; an actor has one around its collision shape.
struct Sphere {
    Vector3 center;
    float radius;
    bool Touches(const Sphere& other) const {
        float reach = radius + other.radius;
        float x = center.x - other.center.x;
        float limit = reach * reach;
        float distance = x * x;
        bool touches = false;
        if (distance < limit) {
            float z = center.z - other.center.z;
            distance += z * z;
            if (distance < limit) {
                float y = center.y - other.center.y;
                distance += y * y;
                touches = distance < limit;
            }
        }
        return touches;
    }
};
struct Box {
    Vector3 low, high;
    Box() {}
    Box(const Sphere& s) {
        low.x = s.center.x - s.radius;
        low.y = s.center.y - s.radius;
        low.z = s.center.z - s.radius;
        high.x = s.center.x + s.radius;
        high.y = s.center.y + s.radius;
        high.z = s.center.z + s.radius;
    }
    bool Touches(const Sphere& s) const {
        return s.center.x - s.radius < high.x && s.center.x + s.radius > low.x && s.center.z - s.radius < high.z &&
               s.center.z + s.radius > low.z && s.center.y - s.radius < high.y && s.center.y + s.radius > low.y;
    }
};
struct Angles { float pitch, yaw, roll; };
struct Quaternion {
    float x, y, z, w;
    Vector3 Rotate(const Vector3& v) const {
        Vector3 axis(x, y, z);
        Vector3 once, twice;
        once = axis.Cross(v);
        twice = axis.Cross(once);
        once *= 2.0f * w;
        twice *= 2.0f;
        axis = v + once;
        axis += twice;
        return axis;
    }
};
Angles BuildAngles(const Quaternion&) __asm__("BuildAngles__15CSchizoRotationFRC10quaternion");
extern "C" int Refresh__6CActorCFv(CActor*);
struct View {
    int words[110];
    View() __asm__("__ct__4viewFv");
    ~View();
    void SetViewport(int left, int top, int right, int bottom) __asm__("SetViewport__4viewiiii");
    void SetXFOV(float angle) __asm__("SetXFOV__4viewf");
    void SetZLimits(float nearLimit, float farLimit) __asm__("SetZLimits__4viewff");
};

struct CActor;
struct DelayTimer { char unknown0[8]; float remaining; };
struct Attachment { char unknown0[28]; Vector3 motion; };
extern "C" int fn_800D2358(const CActor*, int kind);

template <class T> inline bool Exists(T* pointer) {
    bool exists = true;
    if (!pointer)
        exists = false;
    return exists;
}

struct WorldLimits;
struct CollisionNode {
    char pad0[32];
    unsigned char kind;             // 32
    char pad33[23];
    WorldLimits* octree;            // 56
};
struct CollisionPart { char pad0[48]; unsigned char active; signed char isSolid; };     // 48, 49
struct CollisionFile {
    int words[3];
    CollisionNode** nodes;
    // The same list, as the parts that collide.
    const Vector<CollisionPart*>& Parts() const { return *reinterpret_cast<const Vector<CollisionPart*>*>(&words[2]); }
};

struct Parser;
struct Links {
    int word0;
    unsigned int kinds;             // 4: a bit for each kind of link
    bool HasKind(unsigned int mask) const {
        bool has = false;
        if (kinds & mask)
            has = true;
        return has;
    }
};
// The fragment (part of a level) that an actor can load.
struct FragmentInfo {
    char pad0[16];
    const char* file;               // 16
    char pad20[208];
    String nickName;                // 228
    char pad232[16];
    Links* links;                   // 248
};

struct ActorBase {
    char pad0[32];
    CActor* next;                    // 32
    char pad36[4];
    signed char order;              // 40
    signed char updateOrder;        // 41: below 0 before the others, above 0 after them
    unsigned short updateIndex;     // 42
    unsigned short renderIndex;     // 44
    unsigned char active;           // 46
    char pad47[2];
    unsigned char isRegion;         // 49
    unsigned char viewChanged;      // 50
    char pad51;
    unsigned int damageKinds;       // 52
    char pad56[8];
    unsigned int options;           // 64
    unsigned int state;             // 68
    Vector3 position;               // 72
    float radius;                   // 84
    Level* level;                   // 88
    char pad92[15];
    unsigned char fragmentNumber;   // 107
    char pad108[7];
    unsigned char timeKind;         // 115: which of the update times it uses
    const char* name;               // 116
    int word120;
    CActor* owner;                  // 124
    CActor* parent;                 // 128
    CActor* children;                // 132
    int word136;
    int childCount;                 // 140
    int word144;
    Vector3 scale;                  // 148
    int word160;
    CollisionFile* collisionFile;   // 164: 0 while it loads
    char pad168[28];
    Vector3 lastPosition;           // 196
    Vector3 motion;                 // 208
    char pad220[24];
    int hasQuaternion;              // 244
    Quaternion quaternion;          // 248
    Angles angles;                  // 264
    Attachment* attachment;         // 276
    char pad280[188];
    int id;                         // 468
    Links* links;                   // 472
    char pad476[28];
    Sounds* sounds;                 // 504
    union {
        FragmentInfo* fragmentInfo; // 508
        int word508;
    };
    int word512;
    DelayTimer* delay;              // 516
    char pad520[20];
    union {
        unsigned int solidKinds;    // 540: the kinds of actors that stop it
        int word540;
    };
    unsigned int ghostKinds;        // 544: the kinds that it notices but passes through
    unsigned int ignoredKinds;      // 548
    char pad552[16];
    int collisionTest;              // 568: the last test that saw this actor
    char pad572[36];

    const char* Name() const { return name ? name : lbl_8025A260; }
    // Whether it has a link of a kind, or its fragment has one.
    bool HasLinkOfKind(unsigned int kinds) const {
        const Links* own = Exists(links) ? links : 0;
        const Links* other = fragmentInfo ? fragmentInfo->links : 0;
        return (own && own->HasKind(kinds)) || (other && other->HasKind(kinds));
    }
    CActor* FirstChild() const { return childCount ? children : 0; }
    bool IsInPortal() const { return order < 0; }
    bool IsAlive() const { return !(options & 0x2000); }
    bool IsDamagedBy(unsigned int kinds) const {
        bool damaged = true;
        if (!(damageKinds & kinds))
            damaged = false;
        return damaged;
    }
    bool HasOption(unsigned int mask) const {
        bool has = true;
        if (!(options & mask))
            has = false;
        return has;
    }
    bool IsSolid() const { return HasOption(128) && active && Exists(collisionFile); }
    const Sphere& Bounds() const { return *reinterpret_cast<const Sphere*>(&position); }
    Angles Rotations() const {
        if (hasQuaternion)
            return BuildAngles(quaternion);
        return angles;
    }
    // The seconds until the actor becomes active, or a negative number.
    float DelayTime() const { return !delay ? (active ? 0.0f : -1.0f) : delay->remaining; }
    bool IsVisible() const {
        bool visible = true;
        if (!(options & 64))
            visible = false;
        return visible;
    }
    void SetUpdateIndex(unsigned short index) { updateIndex = index; }
    void SetRenderIndex(unsigned short index) { renderIndex = index; }
    bool IsRendering() const { return IsVisible() && active; }
    bool Has(unsigned int mask) const {
        bool has = true;
        if (!(state & mask))
            has = false;
        return has;
    }
};

struct DamageInfo;
struct Collision;
struct CollisionResponse;
extern "C" const Vector3 m_ZeroVector__6CActor;
struct CActor : ActorBase {
#define VIRTUALS8(n) virtual void n##0(); virtual void n##1(); virtual void n##2(); virtual void n##3(); \
                     virtual void n##4(); virtual void n##5(); virtual void n##6(); virtual void n##7();
    virtual void V1();
    virtual void Update(float seconds);                                  // 2
    virtual void V3(); virtual void V4();
    virtual void Render();                                               // 5
    virtual void V6(); virtual void V7(); virtual void V8(); virtual void V9(); virtual void V10();
    virtual void V11(); virtual void V12();
    virtual int HandleEvent(int event, const void* sender, const void* data);   // 13
    virtual void V14(); virtual void V15();
    virtual void SetUpdating(int updating);                              // 16
    virtual void SetRendering(int rendering);                            // 17
    VIRTUALS8(A)
    virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29();
    virtual int AcceptsCollision(const CActor& other) const;             // 30
    virtual void V31(); virtual void V32();
    virtual void HandleCollisionWith(CActor& other, const Collision& collision, CollisionResponse& response);   // 33
    virtual int HandleCollisionBy(CActor& other, const Collision& collision);                                   // 34
    virtual void V35(); virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39(); virtual void V40(); virtual void V41();
    virtual void V42(); virtual void V43(); virtual void V44(); virtual void V45();
    virtual int ParseProperty(Parser& parser);                           // 46
    virtual void HandleAddition();                                       // 47
    virtual void HandleRemoval();                                        // 48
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
    
    virtual void UpdateView(int parentMatrix);                            // 97
    virtual void BeginRender();                                           // 98
    virtual void EndRender();                                            // 99
    const Vector3& Motion() const { return attachment ? attachment->motion : m_ZeroVector__6CActor; }
    // Whether another actor stops this one.
    bool IsStoppedBy(const CActor& other) const {
        return IsSolid() && other.IsSolid() && other.IsDamagedBy(solidKinds) && !IsDamagedBy(other.ghostKinds | other.ignoredKinds) &&
               !other.IsDamagedBy(ghostKinds | ignoredKinds) && (!Has(2) || AcceptsCollision(other)) &&
               (!other.Has(2) || other.AcceptsCollision(*this));
    }
    // Whether the two meet without being stopped.
    bool PassesThrough(const CActor& other) const {
        return IsSolid() && other.IsSolid() && (IsDamagedBy(other.ghostKinds) || other.IsDamagedBy(ghostKinds)) &&
               !IsDamagedBy(other.ignoredKinds) && !other.IsDamagedBy(ignoredKinds);
    }
    // Whether this actor hears of a collision with another one.
    bool Notices(const CActor& other) const {
        return IsSolid() && other.IsSolid() && !other.IsDamagedBy(ignoredKinds) && other.IsDamagedBy(solidKinds | ghostKinds) &&
               !IsDamagedBy(other.ignoredKinds) && (!Has(2) || AcceptsCollision(other)) && (!other.Has(2) || other.AcceptsCollision(*this));
    }
    Vector3 LocalPosition(const Vector3& world) const __asm__("LocalPosition__6CActorCFRC7vector3");
    Vector3 WorldDirection(const Vector3& local) const __asm__("WorldDirection__6CActorCFRC7vector3");
    Vector3 WorldPosition(const Vector3& local) const __asm__("WorldPosition__6CActorCFRC7vector3");
    Vector3 UnscaledWorldPosition(const Vector3& local) const __asm__("UnscaledWorldPosition__6CActorCFRC7vector3");
};

struct Camera : CActor {
    int word612;
    View view;                      // 616
    char pad1056[12];
    float farDistance;              // 1068
    int portalPass;                 // 1072
    void SetView(const View& newView) { view = newView; }
    const View& CurrentView() {
        if (viewChanged) {
            UpdateView(owner ? Refresh__6CActorCFv(owner) : 0);
            viewChanged = 0;
        }
        return view;
    }
};
struct Microphone;

struct NamedActor { CActor* actor; };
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
    NamedActor FirstActorByName(const char* name, ...) const __asm__("FirstActorByName__10CActorTreeCFPCc");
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
    virtual int ParseProperty(Parser& parser);      // 2
    virtual void Setup();
};

struct NavigationBase { char pad0[88]; };
struct Navigation : NavigationBase {
    virtual ~Navigation();
    virtual void V2(Level* level);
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

class CHistories;
struct GameClock {
    char pad0[12];
    unsigned int stopped;           // 12
    float scale;                    // 16
    float word20;
    float seconds;                  // 24
    int IsStopped(int player) const { return stopped & (1 << player); }
};
struct GameSettings {
    char pad0[28];
    int word28;
    float updateDistance;           // 32
    int word36;
    float renderDistance;           // 40
};
struct GameBase {
    char pad0[156];
    GameSettings* settings;         // 156
    char pad160[16];
    CHistories* histories;          // 176
    char pad180[32];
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

struct ClockTime {
    float seconds;
    int minutes, hours, days;
    int Seconds(int perMinute, int perHour) const { return (int)seconds + perMinute * (minutes + perHour * hours); }
};
struct GeneralClock {
    int hoursPerDay, minutesPerHour, secondsPerMinute;
    int word12;
    ClockTime time;                 // 16
    int SecondsPerDay() const { return secondsPerMinute * minutesPerHour * hoursPerDay; }
    int Now() const {
        const ClockTime& now = time;
        return (int)now.seconds + secondsPerMinute * (now.minutes + minutesPerHour * now.hours);
    }
    const ClockTime& Time() const { return time; }
};
// Retail computes the address of the time again, so one read went through an object like this. (INFERRED)
struct ClockReader {
    const GeneralClock* clock;
    ClockReader(const GeneralClock* source) : clock(source) {}
    const ClockTime& Time() const { return clock->time; }
};
struct SimpleTaskBase { char pad0[12]; int done; };
struct SimpleTask : SimpleTaskBase {
    virtual ~SimpleTask();
    virtual void V2(); virtual void V3(); virtual void V4();
    virtual void Run();
};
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
struct ExpensiveTask {
    SimpleTask* task;
    safe_ptr<CActor> owner;
    int ownsTask;
    int hasOwner;
    ExpensiveTask(SimpleTask* newTask, int newOwnsTask, CActor* newOwner) {
        task = newTask;
        owner.link(newOwner);
        ownsTask = newOwnsTask;
        hasOwner = newOwner != 0;
    }
};
struct PostEffects;
struct PerformanceGroups;
struct Portals;
struct PropTree;
struct Visibility;
struct PreCacheManager;
struct Deity;

// A list in a buffer of its caller.
template <class T> struct QuickVector {
    T* first;
    T* last;
    T* limit;
    QuickVector() {}
    QuickVector(T* buffer, int count) : first(buffer), last(buffer), limit(buffer + count) {}
    void Clear() { last = first; }
    int Capacity() const { return limit - first; }
    int Contains(T value) const { return Holds(value); }
    int Holds(const T& value) const {
        int holds = 0;
        for (T* it = first; it != last; ++it) {
            if (*it == value) {
                holds = 1;
                break;
            }
        }
        return holds;
    }
    void Add(T value) {
        *last = value;
        ++last;
    }
};

struct Fog {
    int words[13];
    Fog() {}
    ~Fog();
};
// Also the front part of a deity.
struct LevelSettings {
    Vector3 unknown0;
    float unknown12, unknown16;
    int flags;                      // 20
    int unknown24;
    String unknown28, unknown32;
    int unknown36, unknown40;
    String unknown44;
    Fog fog;                        // 48
    float unknown100, unknown104;
    int unknown108, unknown112;
    LevelSettings() __asm__("__ct__16CLevelPropertiesFv");
};
struct ActorGrid {
    Vector<void*> cells;
};
typedef CActor* (*ActorMaker)();

struct LevelBase {
    float timeWarp, timeWarpDuration, timeWarpRamp;     // 0
    Vector<ActorMaker> actorMakers;                     // 12
    ActorGrid* collisionGrid;                           // 28
    ActorGrid* updateGrid;                              // 32
    ActorGrid* renderGrid;                              // 36
    PropTree* propTree;                                 // 40
    String fileName;                                    // 44
    int nameId;                                         // 48
    LevelSettings settings;                             // 52
    int word168;
    ActorTree* actors;                                  // 172
    Vector<Prop*> props;                                // 176
    Vector<CActor*> actorsById;                         // 192
    void* paths;                                        // 208
    Vector<Camera*> cameras;                            // 212
    Vector<Microphone*> microphones;                    // 228
    Vector<CActor*> endingActors;                        // 244
    Navigation* navigation;                             // 260
    Vector<CActor*> earlyActors;                        // 264
    Vector<CActor*> lateActors;                         // 280
    Vector<CActor*> updatedActors;                      // 296: in the last frame
    Vector<CActor*> updatingActors;                     // 312
    Vector<CActor*> renderedActors;                     // 328
    Vector<CActor*> renderingActors;                    // 344
    int word360;
    Camera* currentCamera;                              // 364
    Camera* renderCamera;                               // 368
    int word372;
    Vector<CActor*> players;                             // 376
    int updateCount;                                    // 392
    float totalTime;                                    // 396
    float updateTime;                                   // 400
    PerformanceGroups* performances;                    // 404
    CActor* collision;                                  // 408
    WorldLimits* limits;                                // 412
    Deity* deity;                                       // 416
    GeneralClock* clock;                                // 420
    int word424;
    float clockRate;                                    // 428
    float word432;
    int word436;
    int collisionTest;                                  // 440: counts them
    CActor* screenProxy;                                // 444
    Vector<Level*> childLevels;                         // 448
    void* lights;                                       // 464
    Portals* portals;                                   // 468
    void* word472;
    Visibility* visibility;                             // 476
    Sounds* sounds;                                     // 480
    FragmentList* fragments;                            // 484
    PreCacheManager* preCache;                          // 488
    Particles* particles;                               // 492
    PostEffects* postEffects;                           // 496
    int fragmentNumber;                                 // 500
    CActor* fragment;                                    // 504
    ActorPtr focus[9];                                  // 508
    ActorPtr previousFocus[8];                          // 616
    ActorPtr fingered[6];                               // 712
    int loadState;                                      // 784
    Vector<CActor*> timedActors;                        // 788: they want clock events
    Vector<int> standbyChildren;                        // 804
    int word820, word824;
    Vector<ExpensiveTask> expensiveTasks;               // 828
    unsigned char flag844, flag845, flag846, flag847, flag848;
    unsigned char isStandby;                            // 849
    char pad850;
    unsigned char pendingStandby;                       // 851
    unsigned char movedOffStandby;                      // 852
    char pad853[2];
    unsigned char noParticles;                          // 855
    unsigned char particlesEnabled;                     // 856
    unsigned char particlesInitialized;                 // 857
    char pad858[2];
};
struct Level : LevelBase {
    virtual void SetStandby(int standby);                                                                     // 1
    virtual ~Level();                                                                                         // 2
    virtual void Setup();                                                                                     // 3
    virtual void V4(); virtual void V5(); virtual void V6(); virtual void V7(); virtual void V8(); virtual void V9();
    virtual void RenderView(Camera* camera);                                                                  // 10
    virtual void RenderOverlays(Camera* camera);                                                              // 11
    virtual void HandleEndOfVideoStream();                                                                    // 12
};

struct MaterialManagerBase { void* ambientVolumes; int word4; Level* level; Level* loadingLevel; char pad16[12552]; int word12568; char pad12572[48]; };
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

inline String::~String() {
    if (data != m_EmptyData__Q25x_std6string)
        Delete__Q25x_std6stringFv(this);
}
extern "C" {
extern Game* _g_Game;
CActor* AddActor__6CLevelFP6CActorP6CActor(Level*, CActor*, CActor* parent);
void RemoveActor__6CLevelFP6CActor(Level*, CActor*);
void Load__6CLevelFPCc(Level*, const char*);
int LogWarning__5CGameFPCce(Game*, const char*, ...);
void fn_80080DC0(Sounds*);                  // CSounds::StopAll
void* __nw__19CGameClassAllocatorUi(unsigned int);
void* __nw__FUi(unsigned int);
void __builtin_delete(void*);
}

#endif
