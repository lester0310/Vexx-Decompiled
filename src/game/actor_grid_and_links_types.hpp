// Types of actor_grid_and_links.cpp: the actor and the parts that it owns, as far as this file uses them.
//
// INFERRED: member names are descriptive. Names of functions come from the PS2 build where it has them. SlotN is virtual function N.
#ifndef GAME_ACTOR_GRID_AND_LINKS_TYPES_HPP
#define GAME_ACTOR_GRID_AND_LINKS_TYPES_HPP

typedef __SIZE_TYPE__ Size;

struct Actor;

struct Vector3 {
    float x, y, z;
    void Reverse() {
        x = -x;
        y = -y;
        z = -z;
    }
    void Add(const Vector3& other) {
        x += other.x;
        float newY = y + other.y;
        float newZ = z + other.z;
        y = newY;
        z = newZ;
    }
    Vector3() {}
    Vector3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    void Set(float newX, float newY, float newZ) {
        x = newX;
        y = newY;
        z = newZ;
    }
    void SetAll(float value) { x = y = z = value; }
    Vector3& operator+=(const Vector3& other) {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }
    Vector3& operator-=(const Vector3& other) {
        x -= other.x;
        y -= other.y;
        z -= other.z;
        return *this;
    }
};
inline Vector3 operator+(const Vector3& a, const Vector3& b) {
    return Vector3(a.x + b.x, a.y + b.y, a.z + b.z);
}
inline Vector3 operator-(const Vector3& a, const Vector3& b) {
    return Vector3(a.x - b.x, a.y - b.y, a.z - b.z);
}
inline Vector3 operator*(const Vector3& a, float scale) {
    return Vector3(a.x * scale, a.y * scale, a.z * scale);
}

struct Quaternion {
    float x, y, z, w;
    Quaternion() {}
    void SetIdentity() {
        x = y = z = 0.0f;
        w = 1.0f;
    }
    Quaternion(const Vector3& angles) : x(0.0f), y(0.0f), z(0.0f), w(1.0f) { SetAngles(angles); }
    void SetAngles(const Vector3& angles) __asm__("__ct__10quaternionFRC7radian3");
};
Vector3 BuildAngles(const Quaternion& rotation) __asm__("BuildAngles__15CSchizoRotationFRC10quaternion");

typedef float FloatPair __attribute__((mode(PS)));
extern "C" void x_sincos__FfRfRf(float angle, float& sine, float& cosine);
struct Matrix {
    union {
        float m[16];
        FloatPair pairs[8];
    };
    Matrix() {}
    Matrix(FloatPair p0, FloatPair p1, FloatPair p2, FloatPair p3, FloatPair p4, FloatPair p5, FloatPair p6, FloatPair p7) {
        pairs[0] = p0;
        pairs[1] = p1;
        pairs[2] = p2;
        pairs[3] = p3;
        pairs[4] = p4;
        pairs[5] = p5;
        pairs[6] = p6;
        pairs[7] = p7;
    }
    void SetIdentity() {
        m[1] = m[2] = m[3] = m[4] = m[6] = m[7] = m[8] = m[9] = m[11] = m[12] = m[13] = m[14] = 0.0f;
        m[0] = m[5] = m[10] = m[15] = 1.0f;
    }
    void SetAngles(const Vector3& angles) {
        float sx, cx, sy, cy, sz, cz;
        x_sincos__FfRfRf(angles.x, sx, cx);
        x_sincos__FfRfRf(angles.y, sy, cy);
        x_sincos__FfRfRf(angles.z, sz, cz);
        float sxsz = sx * sz;
        float sxcz = sx * cz;
        m[0] = cy * cz + sy * sxsz;
        m[1] = cx * sz;
        m[2] = cy * sxsz - sy * cz;
        m[4] = sy * sxcz - sz * cy;
        m[5] = cx * cz;
        m[6] = sy * sz + sxcz * cy;
        m[8] = cx * sy;
        m[9] = -sx;
        m[10] = cx * cy;
        m[3] = m[7] = m[11] = m[12] = m[13] = m[14] = 0.0f;
        m[15] = 1.0f;
    }
    void SetRotation(const Quaternion& q) {
        float x2 = q.x + q.x, y2 = q.y + q.y, z2 = q.z + q.z;
        float xx = x2 * q.x, yy = y2 * q.y, zz = z2 * q.z;
        float xy = y2 * q.x, xz = z2 * q.x, yz = z2 * q.y;
        float wx = x2 * q.w, wy = y2 * q.w, wz = z2 * q.w;
        m[4] = xy - wz;
        m[8] = xz + wy;
        m[9] = yz - wx;
        m[0] = 1.0f - (yy + zz);
        m[5] = 1.0f - (xx + zz);
        m[10] = 1.0f - (xx + yy);
        m[1] = xy + wz;
        m[2] = xz - wy;
        m[6] = yz + wx;
        m[12] = m[13] = m[14] = m[3] = m[7] = m[11] = 0.0f;
        m[15] = 1.0f;
    }
    void Scale(const Vector3& scale) {
        m[0] *= scale.x;
        m[1] *= scale.y;
        m[2] *= scale.z;
        m[4] *= scale.x;
        m[5] *= scale.y;
        m[6] *= scale.z;
        m[8] *= scale.x;
        m[9] *= scale.y;
        m[10] *= scale.z;
        m[12] *= scale.x;
        m[13] *= scale.y;
        m[14] *= scale.z;
    }
    Vector3 Position() const { return Vector3(m[12], m[13], m[14]); }
    void SetPosition(const Vector3& position) {
        m[12] = position.x;
        m[13] = position.y;
        m[14] = position.z;
    }
    void Place(const Vector3& position) {
        float x = position.x, y = position.y, z = position.z;
        m[12] = x;
        m[13] = y;
        m[14] = z;
    }
    void Move(const Vector3& step) {
        m[12] += step.x;
        m[13] += step.y;
        m[14] += step.z;
    }
    void TurnVector(Vector3& v) const {
        v.Set(m[0] * v.x + m[4] * v.y + m[8] * v.z, m[1] * v.x + m[5] * v.y + m[9] * v.z, m[2] * v.x + m[6] * v.y + m[10] * v.z);
    }
    Vector3 Turned(const Vector3& v) const {
        return Vector3(m[0] * v.x + m[4] * v.y + m[8] * v.z, m[1] * v.x + m[5] * v.y + m[9] * v.z,
                       m[2] * v.x + m[6] * v.y + m[10] * v.z);
    }
    // The product of two matrices without a projection.
    Matrix Times(const Matrix& b) const {
        return Matrix(
            __builtin_ps_madds0(pairs[4], b.pairs[1], __builtin_ps_madds1(pairs[2], b.pairs[0], __builtin_ps_muls0(pairs[0], b.pairs[0]))),
            __builtin_ps_madds0(pairs[5], b.pairs[1], __builtin_ps_madds1(pairs[3], b.pairs[0], __builtin_ps_muls0(pairs[1], b.pairs[0]))),
            __builtin_ps_madds0(pairs[4], b.pairs[3], __builtin_ps_madds1(pairs[2], b.pairs[2], __builtin_ps_muls0(pairs[0], b.pairs[2]))),
            __builtin_ps_madds0(pairs[5], b.pairs[3], __builtin_ps_madds1(pairs[3], b.pairs[2], __builtin_ps_muls0(pairs[1], b.pairs[2]))),
            __builtin_ps_madds0(pairs[4], b.pairs[5], __builtin_ps_madds1(pairs[2], b.pairs[4], __builtin_ps_muls0(pairs[0], b.pairs[4]))),
            __builtin_ps_madds0(pairs[5], b.pairs[5], __builtin_ps_madds1(pairs[3], b.pairs[4], __builtin_ps_muls0(pairs[1], b.pairs[4]))),
            __builtin_ps_madds0(pairs[4], b.pairs[7], __builtin_ps_madds1(pairs[2], b.pairs[6], __builtin_ps_madds0(pairs[0], b.pairs[6], pairs[6]))),
            __builtin_ps_madds0(pairs[5], b.pairs[7], __builtin_ps_madds1(pairs[3], b.pairs[6], __builtin_ps_madds0(pairs[1], b.pairs[6], pairs[7]))));
    }
    inline void Turn(const Vector3& angles);
    inline void TurnFirst(const Quaternion& rotation);
};
Matrix operator*(const Matrix& a, const Matrix& b) __asm__("fn_802213BC");
inline void Matrix::Turn(const Vector3& angles) {
    Matrix turn;
    turn.SetAngles(angles);
    *this = turn * *this;
}
inline void Matrix::TurnFirst(const Quaternion& rotation) {
    Matrix turn;
    turn.SetRotation(rotation);
    *this = *this * turn;
}

inline float Larger(float a, float b) { return a >= b ? a : b; }
inline float Smaller(float a, float b) { return a <= b ? a : b; }

// Allocates from the pool for game classes. As a base class it takes the first 4 bytes.
struct GameClass {
    static void* operator new(Size size) __asm__("__nw__19CGameClassAllocatorUi");
    static void operator delete(void* object) __asm__("__dl__19CGameClassAllocatorPv");
};

// Owns an object made with new.
template <class T> struct Owned {
    T* object;
    void Set(T* newObject) {
        delete object;
        object = newObject;
    }
    operator T*() const { return object; }
    T* operator->() const { return object; }
};

// The range of an x_std::vector.
template <class T> struct Range {
    int allocator;
    T* first;
    T* last;
    T* capacity;

    int size() const { return last - first; }
    unsigned Count() const { return last - first; }
    bool IsFilled() const { return last > first; }
    T* begin() const { return first; }
    T* end() const { return last; }
    T& operator[](int index) const { return first[index]; }
};

struct String {
    char* text;
    const char* c_str() const { return text; }
    String& operator=(const String& other) __asm__("__as__Q25x_std6stringFRCQ25x_std6string");
    void clear() __asm__("clear__Q25x_std6stringFv");
    void reserve(unsigned size) __asm__("reserve__Q25x_std6stringFUi");
};

extern "C" char* m_EmptyData__Q25x_std6string;
extern "C" const char lbl_80267608[];  // ""
inline String EmptyString() {
    String empty;
    empty.text = m_EmptyData__Q25x_std6string;
    return empty;
}

// x_std::safe_ptr<CActor>
struct ActorRef {
    int words[3];
    ActorRef();
    ActorRef(Actor* actor) __asm__("__ct__17safe_ptr_6CActor_FP6CActor");
    ~ActorRef();
    void operator=(Actor* actor) { Link(actor); }
    void Link(Actor* actor) __asm__("link__t8safe_ptr1Z6CActorP6CActor");
    ActorRef& Relink(Actor* actor) __asm__("link__t8safe_ptr1Z6CActorP6CActor");  // the same function
    operator Actor*() const __asm__("__opP6CActor__Ct8safe_ptr1Z6CActor");
};

struct ParticleBase {
    int field0, field4;
    int flags;
    char fieldC[24];
    Vector3 velocity;
    char field30[404];
    virtual ~ParticleBase();
    virtual void field2();
    virtual void Suppress(int isSuppressed);  // 3
};
struct Particle : ParticleBase {
    char field1C8[8];
    ActorRef followed;

    int Has(int mask) const {
        if (!(flags & mask)) return 0;
        return 1;
    }
    void Follow(Actor* actor) { followed.Relink(actor); }
    void SetIsAlive(int alive) __asm__("SetIsAlive__9CParticleFi");
};
// What becomes of a particle when its actor goes or changes its mode.
struct OwnedParticle {
    Particle* particle;
    int endsWithMode;
    int whenReleased;
};
struct ParticleNode {
    ParticleNode *next, *previous;
    OwnedParticle value;
};
struct ParticleIterator {
    ParticleNode* node;
    int operator!=(const ParticleIterator& other) const {
        if (node == other.node) return 0;
        return 1;
    }
    void operator++() { node = node->next; }
    OwnedParticle& operator*() const { return node->value; }
};
struct ParticleList {
    int words[5];
};

struct Link {
    int fields[3];
    int target;  // 12
};
struct LinkCause {
    char field0[16];
    Range<Link*> links;
};
struct CLinks : GameClass {
    unsigned mask;  // one bit for each cause
    Range<LinkCause*> causes;
    ~CLinks();
    int Handles(int cause) const {
        int result = 0;
        if (cause > 31 || (mask & (1 << cause))) result = 1;
        return result;
    }
};

struct AnimationLinksList {
    int allocator;
    void **first, **last;
    bool IsFilled() const { return last > first; }
};
struct CTimeEvents : GameClass {
    int fields[11];
    CTimeEvents(AnimationLinksList* list) __asm__("__ct__11CTimeEventsFP19CAnimationLinksList");
    ~CTimeEvents();
};

typedef void (*UpdateFunction)(Actor&, float);
struct UpdateEntry {
    int priority;
    UpdateFunction function;
};
struct UpdateList {
    int allocator;
    UpdateEntry *first, *last, *capacity;
    UpdateEntry* begin() { return first; }
    UpdateEntry* end() { return last; }
    void push_back(const UpdateEntry& entry) __asm__("appendUpdate");
    UpdateEntry* insert(UpdateEntry* position, const UpdateEntry& entry) __asm__("insertUpdate");
};

struct Health {
    int field0;
    float current;        // 4
    float maximum;        // 8
    float minimumDamage;  // 12
    int damageKinds;      // 16
    float hitStunTime;    // 20
    float hitStunLeft;    // 24
};
struct DamageInfo {
    float amount;
    int kind;
    Actor* from;
};

struct TimerVector {
    int words[4];
    ~TimerVector();
};
struct CActorTimers : GameClass {
    float hold;       // 4
    float remaining;  // 8
    float time;       // 12
    TimerVector timers;
    CActorTimers() __asm__("__ct__12CActorTimersFv");
    ~CActorTimers() {}
};

struct Physics {
    int field0;
    float mass;     // 4
    int field8;
    float gravity;  // 12
    char field10[12];
    Vector3 velocity;      // 28
    Vector3 acceleration;  // 40
    void SetMass(float newMass) __asm__("SetMass__13CBasicPhysicsFf");
    int HasFiniteMass() const {
        int result = 0;
        if (mass > 0.0f && mass < 1e30f) result = 1;
        return result;
    }
};
struct Tumbling {
    char field0[64];
    Vector3 spin;    // 64
    Vector3 torque;  // 76
};

struct ModeAnimation {
    float weight;
    int animation;
    int playMode;
    float rate;
};
struct ModeDetails {
    int field0, field4, field8;
    int flags;
    int Has(int mask) const {
        if (!(flags & mask)) return 0;
        return 1;
    }
};
struct ModeAnimations {
    int field0;
    int mode;  // 4
    const char* name;  // 8
    Range<ModeAnimation> animations;  // 12
    ModeDetails* details;  // 28
};
typedef void (*ModeFunction)(Actor*);
struct ModeInfo {
    int id;
    const char* name;  // 4
    ModeFunction enter;  // 8
    int Priority() const { return priority; }
    int field12;
    ModeFunction leave;  // 16
    int priority;  // 20
    int flags;     // 24
    int details;   // 28
    int Has(int mask) const {
        if (!(flags & mask)) return 0;
        return 1;
    }
};
struct ModeTable {
    ModeInfo* modes;
    ModeTable* next;
};
struct Mode {
    int current;            // 0
    int previous;           // 4
    const ModeInfo* info;   // 8
    ModeDetails* details;   // 12
    float time;             // 16
    int field14, field18, field1C;
    int leaves;             // 32
    int locked;             // 36
    Mode() __asm__("__ct__10CActorModeFv");
    static void* operator new(Size size) __asm__("__nw__10CActorModeFUi");
    static void operator delete(void* object) __asm__("__dl__10CActorModeFPv");
    void Reset() __asm__("Reset__10CActorModeFv");
};

struct TransitionEntry {
    int target;
    int fields[5];
    const char* name;  // 24
};
struct ModeTransitions {
    int field0;
    int source;  // 4
    Range<TransitionEntry> entries;  // 8
    const char* name;  // 24
};
struct Expression {
    int field0, field4;
    String name;
};
struct Bounds {
    Vector3 low, high;
};
struct HotPoint {
    int field0, field4;
    int bone;          // 8
    Vector3 position;  // 12
};
struct ActorTypeInfo {
    char field0[20];
    const char* className;     // 20
    String geometryName;       // 24
    char field1C[64];
    Range<ModeAnimations*> modes;  // 92
    int field6C;
    int modesAreFound;             // 112
    char field74[20];
    Range<ModeTransitions*> transitions;  // 136
    int transitionsAreFound;       // 152
    Range<Expression*> expressions;       // 156
    char fieldAC[16];
    Bounds bounds;                 // 188
    char fieldD4[36];
    CLinks* links;                  // 248
    CLinks* GetLinks() const { return links; }

    void AddReference() const __asm__("AddReference__14CActorTypeInfoCFv");
    void RemoveReference() const __asm__("RemoveReference__14CActorTypeInfoCFv");
    int HotPointCount() const __asm__("HotPointCount__14CActorTypeInfoCFv");
    const HotPoint* GetHotPoint(int number) const __asm__("HotPoint__14CActorTypeInfoCFi");
};

struct Counter {
    int kind;
    int value;
};
struct CounterVector {
    int allocator;
    Counter *first, *last, *capacity;
    Counter& operator[](int index) const { return first[index]; }
    ~CounterVector();
};
struct Counters : GameClass {
    CounterVector counters;
    Counters(int count) __asm__("__ct__9CCountersFi");
    ~Counters() {}
    Counter& At(int index) { return counters[index - 1]; }
    const Counter& At(int index) const { return counters[index - 1]; }
    void Enable(int index) __asm__("Release__9CCountersFi");
    void Disable(int index) __asm__("Hold__9CCountersFi");
    void Reset(int index) __asm__("Reset__9CCountersFi");
};
// The data of event 18.
struct CounterChange {
    int index;
    int before;
    int after;
    CounterChange(int i, int b, int a) : index(i), before(b), after(a) {}
};

struct CBehaviours : GameClass {
    int fields[4];
    CBehaviours() __asm__("__ct__11CBehavioursFv");
    ~CBehaviours();
};

#define SLOT(n) virtual void Slot##n();
struct Path;
struct PathFollower : GameClass {
    char field4[48];
    virtual ~PathFollower();
    SLOT(2)
    virtual void TurnOff();  // 3
    SLOT(4) SLOT(5) SLOT(6)
    virtual void TurnOn();   // 7
    SLOT(8) SLOT(9) SLOT(10) SLOT(11) SLOT(12) SLOT(13)
    virtual void SetPath(const Path* path);  // 14
    SLOT(15) SLOT(16) SLOT(17)
    virtual void Reset(int restart);  // 18
    SLOT(19)
    virtual void Start(Actor* actor);  // 20
};
struct DefaultPathFollower : PathFollower {
    char field38[44];
    DefaultPathFollower() __asm__("__ct__20CPrecisePathFollowerFv");
};
struct Inventory : GameClass {
    char field4[12];
    virtual ~Inventory();
};
// A mover that takes the actor from its first position.
struct Mover {
    int isHeld;
    int field4;
    Vector3 start;     // 8
    char field14[44];
    Vector3 position;  // 64
    void SetPosition(const Vector3& newPosition) { position = newPosition; }
};
struct Specialties {
    char field0[16];
    Owned<CBehaviours> behaviours;   // 16
    char field14[16];
    Owned<PathFollower> follower;   // 36
    char field28[16];
    const Path* path;               // 56
    int field3C;
    Owned<Inventory> inventory;     // 64
    Owned<Counters> counters;       // 68
    Mover* mover;                   // 72
    int field4C, field50;
    const void* particleColours;    // 84
    Counters* GetCounters() const { return counters.object; }
    PathFollower* GetFollower() const { return follower.object; }
    Mover* GetMover() const { return mover; }
    const Path* GetPath() const { return path; }
};

struct Associates {
    int field0;
    ActorRef machine;      // 4
    char field10[12];
    Actor* nextPassenger;  // 28
    Actor* passenger;      // 32
    Actor* GetNext() const { return nextPassenger; }
    Actor* GetPassenger() const { return passenger; }
};

struct Constraint {
    char field0[36];
    float field24;
    char field28[16];
    int kind;  // 56
    char field3C[8];
    int IsBroken() const { return field24 < 0.0f; }
    void Update(float time) __asm__("Update__19CMachinePartFormulaFf");
    void Read(Actor& actor, const Vector3& position, const Vector3& angles) __asm__("Value__19CMachinePartFormulaCFRC6CActorRC7vector3RC7radian3f");
    void Write(Actor* actor, const Vector3& position) __asm__("ApplyValue__19CMachinePartFormulaCFfR6CActorRC7vector3");
};
struct CMachineConnection : GameClass {
    Vector3 position;       // 4
    Vector3 angles;         // 16
    Vector3 otherPosition;  // 28
    char field28[28];
    Constraint constraint;  // 68
    char field88[72];
    ActorRef other;         // 208
    void SetAngles(const Vector3& newAngles) { angles = newAngles; }
    ~CMachineConnection();
};
struct ConnectionVector : Range<CMachineConnection*> {
    void push_back(CMachineConnection* const& connection) __asm__("push_back__Q25x_std72vector_P18CMachineConnection_Q25x_std32allocator_P18CMachineConnection__FRCP18CMachineConnection");
    CMachineConnection** erase(CMachineConnection** position) __asm__("eraseConnection");
};
struct ActorRefVector : Range<ActorRef> {
    void push_back(const ActorRef& actor) __asm__("push_back__Q25x_std68vector_17safe_ptr_6CActor__Q25x_std30allocator_17safe_ptr_6CActor___FRC17safe_ptr_6CActor_");
};
struct CActorChannelConnections : GameClass {
    ActorRef driver;            // 4
    ConnectionVector channels;  // 16
    ConnectionVector formulas;  // 32
    ActorRefVector sources;     // 48
    CActorChannelConnections() __asm__("__ct__24CActorChannelConnectionsFv");
    ~CActorChannelConnections();
};

struct Collision {
    int words[24];
    int part;       // 96
    int otherPart;  // 100
    void SetSourceAndTargetInfo(const Actor* source, const Actor* target, const Vector3& start, const Vector3& step)
        __asm__("SetSourceAndTargetInfo__10CCollisionFPC6CActorPC6CActorRC7vector3RC7vector3");
    void Reverse(const Vector3& start) __asm__("reverseCollision");
};

struct CollisionPart {
    int field0;
    Vector3 centre;  // 4
    char field10[12];
    short disabled;  // 28
    short field1E;
    unsigned char kind;  // 32
    unsigned char flags;  // 33
    char field22[10];
    float radius;  // 44
    unsigned char enabled;  // 48
    signed char group;  // 49
    int Has(int mask) const {
        if (!(flags & mask)) return 0;
        return 1;
    }
};
struct CollisionGeometry {
    int field0;
    float radius;                 // 4
    Range<CollisionPart*> parts;  // 8
    void Refresh() __asm__("SetRadius__18CCollisionGeometryFv");
    int FindClosestBlocking(Collision& collision, const Actor& actor, const Vector3& start, const Vector3& step, float radius) const
        __asm__("FindClosestBlockingCollisionFromSphere__18CCollisionGeometryCFR10CCollisionRC6CActorRC7vector3RC7vector3f");
    int FindAny(Collision& collision, const Actor& actor, const Vector3& start, const Vector3& step, float radius, int mask) const
        __asm__("FindClosestBlockingCollisionFromSphere__18CCollisionGeometryCFR10CCollisionRC6CActorRC7vector3RC7vector3fUi");
};

struct AnimationResource {
    char field0[48];
    int count;
};
// The name of an animation and of the expression that belongs to it.
struct MorphName {
    String animation, name;
    MorphName() {
        animation.text = m_EmptyData__Q25x_std6string;
        name.text = m_EmptyData__Q25x_std6string;
    }
    MorphName(const MorphName& other);
};
struct StringAllocator {
    StringAllocator() {}
};
struct Strings {
    int allocator;
    MorphName *first, *last, *capacity;
    void Construct(const StringAllocator& allocator) __asm__("__ct__Q25x_std84vector_25CAnimationStreamFileNames_Q25x_std38allocator_25CAnimationStreamFileNames__FRCQ25x_std38allocator_25CAnimationStreamFileNames_");
    void Resize(unsigned size, const MorphName& value) __asm__("fn_8023F1C8");
    void resize(unsigned size) { Resize(size, MorphName()); }
    Strings(unsigned size) {
        Construct(StringAllocator());
        resize(size);
    }
    ~Strings();
    MorphName& operator[](int index) { return first[index]; }
};
struct MorphNames {
    Strings names;
    MorphNames(unsigned size) : names(size) {}
    ~MorphNames() {}
};
struct Mesh {
    int kind;
    AnimationResource* resource;
    char field8[80];
    SLOT(1) SLOT(2) SLOT(3) SLOT(4) SLOT(5) SLOT(6) SLOT(7) SLOT(8) SLOT(9) SLOT(10) SLOT(11) SLOT(12) SLOT(13)
    SLOT(14) SLOT(15) SLOT(16) SLOT(17) SLOT(18) SLOT(19)
    virtual int Animation() const;  // 20
    SLOT(21)
    virtual int PlayMode() const;   // 22
    SLOT(23) SLOT(24) SLOT(25) SLOT(26) SLOT(27) SLOT(28) SLOT(29) SLOT(30) SLOT(31)
    virtual int IsFinished() const;  // 32
    SLOT(33) SLOT(34)
    virtual void LoadExpressions(const Strings& names);  // 35
    int AnimationCount() const { return resource ? resource->count : 0; }
};
struct AnimationRequest {
    int animation;
    int playMode;
    int flags;
    float rate;
    int blend;
    float duration;
    int field18;
    AnimationRequest(int a, int p, int f, float r, int b, float d, int e)
        : animation(a), playMode(p), flags(f), rate(r), blend(b), duration(d), field18(e) {}
};
struct Geometry : GameClass {
    Mesh* mesh;
    Mesh* GetMesh() const { return mesh; }
    char field8[28];
    int isBlending;  // 36
    char field28[12];
    virtual ~Geometry();
    SLOT(2) SLOT(3) SLOT(4)
    virtual void GetHotPoint(int index, Matrix& matrix);           // 5
    virtual void GetCollisionHotPoint(int index, Matrix& matrix);  // 6
    void Play(const AnimationRequest& request) __asm__("SetAnimation__9CGeometryFRC9CAnimData");
};

struct GameClock {
    char field0[12];
    int stopped;    // 12: a bit for each player
    int IsStopped(int player) const { return stopped & (1 << player); }
    float seconds;  // 16
    int field14;
    float scale;    // 24
};
struct Game {
    char field0[212];
    GameClock* clock;
};

// What a new particle gets from the actor that makes it.
struct SpawnVars {
    int isLocal;
    int follows;
    ActorRef actor;  // 8
    int hotPoint;         // 20
    const void* colours;  // 24
    unsigned seed;        // 28
    void Clear() __asm__("fn_80226AA8");
    SpawnVars() { Clear(); }
};
struct ParticleContainer {
    Particle* Spawn(const char* name, int, const Matrix& matrix, const SpawnVars* vars)
        __asm__("SpawnParticle__18CParticleContainerFPCciRC7matrix4PC18CSpawnParticleVars");
};

struct Level {
    char field0[28];
    void* collisionGrids;  // 28
    void* updateGrids;     // 32
    void* renderGrids;     // 36
    char field28[352];
    int frame;             // 392
    char field18C[96];
    ParticleContainer* particles;  // 492
};

struct Joystick {
    int field0;
    int number;
};
struct JoystickState {
    unsigned char active, multiple, inUse, reserved;
    int field4;
    int lastId;
    int GetId() const { return lastId; }
    int frame;
    JoystickState() __asm__("__ct__18CActorJoystickInfoFv");
    void SetNumber(int number) __asm__("fn_800D9120");
    void SetMultiple() __asm__("fn_800D914C");
    void SetAny() __asm__("fn_800D9160");
};
// The data of event 19.
struct JoystickChange {
    int kind, data;
    JoystickChange() {}
    void Set(int active) __asm__("MakeAssignmentDetails__Q220CControllerLinkCause8CDetailsFi");
};

struct ChildList;
struct SiblingLinks {
    Actor *next, *previous;
};
struct ChildIterator {
    Actor* node;
    ChildList* list;
    ChildIterator(Actor* n, ChildList* l) {
        list = l;
        node = n;
    }
    int operator!=(const ChildIterator& other) const { return node != other.node ? 1 : 0; }
    inline void operator++();
};
struct ChildList {
    Actor *first, *last;
    int count;
    ChildIterator begin() { return ChildIterator(first, this); }
    ChildIterator end() { return ChildIterator(0, this); }
};

enum {
    DirtyScale = 1,
    DirtyRotation = 2,
    DirtyOrientation = 4,
    DirtyPosition = 8
};

struct ActorPrefix {
    char field0[32];
};
struct Actor : ActorPrefix, SiblingLinks {
    char field28[6];
    unsigned char active;  // 46
    char field2F[2];
    unsigned char isOn;    // 49
    unsigned char dirty;   // 50
    char field33;
    int kinds;             // 52
    char field38[8];
    int settings;          // 64: the public settings
    int privateSettings;   // 68
    Vector3 position;      // 72
    float worldRadius;     // 84
    Level* level;          // 88
    float updateRadius;    // 92
    char field60[10];
    unsigned char changed;      // 106: parts of the transform that are not the default
    char field6B;
    unsigned char field6C;      // 108
    unsigned char restarts;     // 109
    char field6E[2];
    unsigned char field70;      // 112
    unsigned char field71;      // 113
    char field72[6];
    String geometryName;   // 120
    Actor* parent;         // 124
    Actor* administrativeParent;  // 128
    ChildList children;    // 132
    Geometry* geometry;    // 144
    Vector3 scale;         // 148
    String className;      // 160
    CollisionGeometry* collision;  // 164
    Vector3 startPosition;         // 168
    Vector3 startAngles;           // 180
    float height;                  // 192
    char fieldC4[36];
    Vector3 orientation;           // 232
    int usesQuaternion;            // 244
    Quaternion rotation;           // 248
    Vector3 angles;                // 264
    Physics* physics;              // 276
    int field118;
    Vector3 movement;              // 284
    char field128[24];
    Tumbling* tumbling;            // 320
    Owned<Mode> mode;              // 324
    float matrix[16];              // 328
    char field188[76];
    int id;                        // 468
    Owned<CLinks> links;            // 472
    char field1DC[4];              // 476
    void* pendingLinks;            // 480
    char field1E4[24];
    const ActorTypeInfo* type;     // 508
    Health* health;                // 512
    Owned<CActorTimers> timers;          // 516
    Associates* associates;        // 520
    Specialties* specialties;      // 524
    int isLooping;                 // 528
    Owned<CActorChannelConnections> connections;  // 532
    Owned<CTimeEvents> events;      // 536
    char field21C[12];
    JoystickState* joystick;       // 552
    const void* collisionPlace;    // 556
    const void* renderPlace;       // 560
    const void* updatePlace;       // 564
    int field238;
    UpdateList updates;            // 572
    ParticleList particles;        // 588

    virtual ~Actor();
    SLOT(2) SLOT(3) SLOT(4) SLOT(5) SLOT(6) SLOT(7) SLOT(8) SLOT(9) SLOT(10) SLOT(11) SLOT(12)
    virtual void HandleEvent(int event, Actor* from, const void* data);  // 13
    SLOT(14) SLOT(15) SLOT(16) SLOT(17) SLOT(18) SLOT(19) SLOT(20) SLOT(21) SLOT(22) SLOT(23) SLOT(24)
    virtual void HandleNewPath(const Path* path);  // 25
    virtual void StartFalling(int);   // 26
    SLOT(27) SLOT(28) SLOT(29) SLOT(30) SLOT(31) SLOT(32) SLOT(33) SLOT(34) SLOT(35) SLOT(36) SLOT(37) SLOT(38) SLOT(39)
    SLOT(40) SLOT(41) SLOT(42) SLOT(43) SLOT(44) SLOT(45) SLOT(46) SLOT(47) SLOT(48) SLOT(49) SLOT(50) SLOT(51) SLOT(52)
    SLOT(53) SLOT(54) SLOT(55) SLOT(56) SLOT(57) SLOT(58) SLOT(59)
    virtual void HandleDeath();       // 60
    SLOT(61) SLOT(62) SLOT(63) SLOT(64) SLOT(65) SLOT(66) SLOT(67) SLOT(68) SLOT(69) SLOT(70) SLOT(71) SLOT(72) SLOT(73)
    virtual ModeInfo* Modes() const;       // 74
    virtual ModeTable* ModeTables() const; // 75
    SLOT(76) SLOT(77) SLOT(78) SLOT(79)
    virtual void HandleModeChange(const char* previous);  // 80
    SLOT(81) SLOT(82) SLOT(83) SLOT(84)
    virtual void HandleNewMode();     // 85
    SLOT(86) SLOT(87) SLOT(88) SLOT(89) SLOT(90) SLOT(91) SLOT(92) SLOT(93) SLOT(94) SLOT(95) SLOT(96)
    virtual void BuildMatrix(const Matrix* parentMatrix);  // 97

    // Defined in other files.
    void AddHealthInfo() __asm__("AddHealthInfo__6CActor");
    void AddSpecialties() __asm__("AddSpecialties__6CActor");
    void AddAssociates() __asm__("AddAssociates__6CActor");
    void AddPhysics() __asm__("AddPhysics__6CActorFv");
    Associates* EditAssociates() __asm__("AddAssociatesIntermediate");
    Health* EditHealth() __asm__("fn_800D231C");
    int HasSetting(int mask) const __asm__("fn_800D2358");
    int IsActive() const __asm__("fn_800D239C");
    int IsDamagedBy(int kind) const __asm__("IsDamagedByKind__6CActorCFi");
    void HandleHold() __asm__("fn_800D41E4");
    void HandleRelease() __asm__("HandleRelease__6CActorFv");
    void SuppressParticles(int suppress) __asm__("SuppressParticles__6CActorFi");
    void SetRenderGridPlacement() __asm__("SetRenderGridPlacement__6CActorFv");
    const Matrix* Refresh() const __asm__("Refresh__6CActorCFv");
    ModeInfo* FindMode(int mode) const __asm__("ModeInfo__6CActorCFi");
    void SetModeDetails(int details) __asm__("SetModeTaskList__6CActorFPCPFR6CActor_i");
    void DriveChannel(CMachineConnection* connection, float time) __asm__("fn_800D5490");
    void GetTransition(int* blend, float* duration, int* first, int* second) const __asm__("GetTransitionDataBasedOnModeChange__6CActorCFRQ25CMesh10eBlendTypeRfRiRi");
    int Turn(const Quaternion* rotation, const Vector3* angles, void* subspace, int, void* collision, int*)
        __asm__("Turn__6CActorFPC10quaternionPC7radian3P18CCollisionSubspaceiP10CCollisionPi");

    // Defined in this file.
    void AddTimers() __asm__("AddTimers__6CActorFv");
    void AddMode() __asm__("fn_800D19F8");
    void Release() __asm__("Release__6CActorFv");
    void Hold(float time) __asm__("Hold__6CActorFf");
    void ResetMachineParts() __asm__("ResetMachineParts__6CActorFv");
    void SetMode(const ModeInfo* info) __asm__("SetModeFromInfo__6CActorFPC14CActorModeInfo");
    const ModeAnimation* ChooseAnimation(const ModeInfo* info) const __asm__("GetModeAnimation__6CActorCFPC14CActorModeInfo");
    int SetAnimation(int animation, float rate, int playMode, int blend, float duration, int first, int second) __asm__("SetAnimation__6CActorFifQ24Anim9ePlayModeQ25CMesh10eBlendTypefii");
    void SetGridPlacements() __asm__("SetGridPlacements__6CActorFv");
    void SetUpdateGridPlacement() __asm__("SetUpdateGridPlacement__6CActorFv");
    void RefreshWorldSphere() __asm__("RefreshWorldSphere__6CActorFv");
    void AddPublicSetting(int mask) __asm__("AddPublicSetting__6CActorFQ26CActor17PublicSettingType");
    void RemovePublicSetting(int mask) __asm__("RemovePublicSetting__6CActorFQ26CActor17PublicSettingType");

    int Is(int mask) const {
        return (settings & mask) ? 1 : 0;
    }
    int IsPrivate(int mask) const {
        if (!(privateSettings & mask)) return 0;
        return 1;
    }
    int HasCollision() const { return collision ? 1 : 0; }
    int IsCollidable() const { return HasCollision() ? 1 : 0; }
    int Collides() const {
        int result = 0;
        if (Is(0x80) && active && HasCollision()) result = 1;
        return result;
    }
    int IsRendered() const {
        int result = 0;
        if (Is(0x40) && active) result = 1;
        return result;
    }
    int IsUpdated() const {
        int result = 0;
        if (!HasSetting(0x4000) && active) result = 1;
        return result;
    }

    int LacksSpecialties() const { return specialties == 0; }
    int LacksAssociates() const { return associates == 0; }
    int LacksTimers() const { return timers.object == 0; }
    int LacksMode() const { return mode.object == 0; }

    int HasLinks() const { return links.object ? 1 : 0; }
    CLinks* TypeLinks() const {
        if (type) return type->GetLinks();
        return 0;
    }

    int IsDead() const {
        int result = 0;
        if (!health || health->current <= 0.0f) result = 1;
        return result;
    }
    float MaximumHealth() const { return health ? health->maximum : 0.0f; }

    int HasTimers() const { return timers.object ? 1 : 0; }
    int IsHeld() const {
        int result = 0;
        if (HasTimers() && timers->hold != 0.0f) result = 1;
        return result;
    }
    CActorTimers* EditTimers() {
        if (LacksTimers()) AddTimers();
        return timers.object;
    }
    float TimeLeft() const {
        return !timers.object ? (active ? 0.0f : -1.0f) : timers->remaining;
    }

    Physics* EditPhysics() {
        if (!physics) AddPhysics();
        return physics;
    }
    void SetMass(float mass) { EditPhysics()->SetMass(mass); }
    float Mass() const { return physics ? physics->mass : 0.0f; }
    int HasTumbling() const { return tumbling ? 1 : 0; }

    Specialties* EditSpecialties() {
        if (LacksSpecialties()) AddSpecialties();
        return specialties;
    }
    int HasSpecialties() const { return specialties ? 1 : 0; }
    CBehaviours* GetBehaviours() const {
        if (!LacksSpecialties()) return specialties->behaviours.object;
        return 0;
    }
    const PathFollower* ReadFollower() const {
        if (!LacksSpecialties()) return specialties->follower.object;
        return 0;
    }
    PathFollower* GetFollower() {
        if (!LacksSpecialties()) return specialties->GetFollower();
        return 0;
    }
    Inventory* GetInventory() const {
        if (!LacksSpecialties()) return specialties->inventory.object;
        return 0;
    }
    const Counters* ReadCounters() const {
        if (!LacksSpecialties()) return specialties->counters.object;
        return 0;
    }
    Counters* GetCounters() {
        if (!LacksSpecialties()) return specialties->GetCounters();
        return 0;
    }
    const Mover* ReadMover() const {
        if (!LacksSpecialties()) return specialties->mover;
        return 0;
    }
    Mover* GetMover() {
        if (!LacksSpecialties()) return specialties->GetMover();
        return 0;
    }

    int HasMode() const { return mode.object ? 1 : 0; }
    int CurrentMode() const { return LacksMode() ? 0 : mode->current; }
    const ModeInfo* CurrentModeInfo() const {
        if (!LacksMode()) return mode->info;
        return 0;
    }
    Mode* EditMode() {
        if (LacksMode()) AddMode();
        return mode.object;
    }

    Actor* NextPassenger() const {
        if (!LacksAssociates()) return associates->nextPassenger;
        return 0;
    }
    Actor* Passenger() const {
        if (!LacksAssociates()) return associates->passenger;
        return 0;
    }
    // The same, as another function that retail expands in another way.
    Actor* FindNextPassenger() const {
        Actor* result;
        if (!LacksAssociates()) result = associates->nextPassenger;
        else result = 0;
        return result;
    }
    Actor* FindPassenger() const {
        Actor* result;
        if (!LacksAssociates()) result = associates->passenger;
        else result = 0;
        return result;
    }
    Vector3& EditVelocity() { return EditPhysics()->velocity; }
    int LacksJoystick() const { return joystick == 0; }
    int JoystickNumber() const { return joystick ? joystick->lastId : 8; }
    int J1() const { if (!LacksJoystick()) return joystick->lastId; return 8; }
    int J2() const { return joystick ? joystick->GetId() : 8; }
    int J3() const { if (joystick) return joystick->lastId; return 8; }
    int J4() const { return LacksJoystick() ? 8 : joystick->lastId; }

    const Matrix& CurrentMatrix() const {
        if (dirty) {
            Actor* self = const_cast<Actor*>(this);
            self->BuildMatrix(parent ? parent->Refresh() : 0);
            self->dirty = 0;
        }
        return reinterpret_cast<const Matrix&>(matrix);
    }
    void TurnToWorld(Vector3& direction) const {
        const Matrix& m = CurrentMatrix();
        if (changed != 8) m.TurnVector(direction);
    }
    int HasTransform(int part) const { return (changed | dirty) & part; }
    Quaternion GetRotation() const { return usesQuaternion ? rotation : Quaternion(angles); }
    const ModeDetails* Details() const {
        if (!LacksMode()) return mode->details;
        return 0;
    }
    int IsDetail(int mask) const {
        int result = 0;
        if (Details() && Details()->Has(mask)) result = 1;
        return result;
    }
    int IsDetailOrNone(int mask) const {
        int result = 0;
        if (!Details() || Details()->Has(mask)) result = 1;
        return result;
    }
    int NeedsAnimation(int animation, int playMode) const {
        int result = 0;
        if (geometry) {
            if (!geometry->isBlending) {
                result = 1;
            } else {
                Mesh* mesh = geometry->mesh;
                if (mesh && animation != -1 && animation <= mesh->AnimationCount()
                    && (restarts || mesh->Animation() != animation || (mesh->Animation() == animation && mesh->PlayMode() != playMode)
                        || (mesh->Animation() == animation && mesh->IsFinished())))
                    result = 1;
            }
        }
        return result;
    }
    const char* ModeName() const {
        return mode.object ? (mode->info ? mode->info->name : lbl_80267608) : lbl_80267608;
    }
    int IsModeLocked() const {
        int result = 0;
        if (HasMode() && mode->locked) result = 1;
        return result;
    }
    int CallsModeFunctions() const {
        int result = 0;
        if (HasMode() && mode->leaves && IsActive()) result = 1;
        return result;
    }
    ModeFunction Leave() const { return CurrentModeInfo() ? CurrentModeInfo()->leave : 0; }
    ModeFunction Enter() const { return CurrentModeInfo() ? CurrentModeInfo()->enter : 0; }
    float ToLocal(float r) const { if (changed & 1) r *= 1.0f / scale.x; return r; }
    int HasChanged(int part) const { return changed & part; }
    int IsAnimated() const {
        int result = 0;
        if (!HasSetting(0x4000) && active) result = 1;
        return result;
    }
    const void* ParticleColours() const { return specialties ? specialties->particleColours : 0; }
    int IsKind(int mask) const { return (kinds & mask) ? 1 : 0; }
    Vector3 WorldDirection(const Vector3& direction) const __asm__("WorldDirection__6CActorCFRC7vector3");
    Vector3 WorldPosition(const Vector3& position) const __asm__("WorldPosition__6CActorCFRC7vector3");
    int FindSphereCollision(Collision& collision, const Vector3& start, const Vector3& step, float radius) const {
        int isFound = 0;
        if (Collides() && HasCollision()) {
            isFound = this->collision->FindClosestBlocking(collision, *this, start, step, ToLocal(radius));
            if (isFound) collision.SetSourceAndTargetInfo(0, this, start, step);
        }
        return isFound;
    }
    int FindAnySphereCollision(Collision& collision, const Vector3& start, const Vector3& step, float radius, int mask) const {
        int isFound = 0;
        if (Collides() && HasCollision()) {
            isFound = this->collision->FindAny(collision, *this, start, step, ToLocal(radius), mask);
            if (isFound) collision.SetSourceAndTargetInfo(0, this, start, step);
        }
        return isFound;
    }
    void SetNextPassenger(Actor* actor) { EditAssociates()->nextPassenger = actor; }
    int HasConnections() const { return connections.object ? 1 : 0; }
    CActorChannelConnections* EditConnections() {
        if (!connections.object) connections.Set(new CActorChannelConnections);
        return connections.object;
    }
    Mesh* FindMesh() const { return geometry ? geometry->GetMesh() : 0; }
    Mesh* GetMesh() const {
        if (geometry) return geometry->mesh;
        return 0;
    }

    Vector3 GetAngles() const {
        if (usesQuaternion) return BuildAngles(rotation);
        return angles;
    }
    Vector3& EditAngles() {
        if (usesQuaternion) {
            usesQuaternion = 0;
            angles = BuildAngles(rotation);
        }
        return angles;
    }
    void SetAngles(const Vector3& newAngles) {
        EditAngles() = newAngles;
        dirty |= DirtyRotation;
    }
    void SetPosition(const Vector3& newPosition) {
        dirty |= DirtyPosition;
        position = newPosition;
        SetGridPlacements();
    }

    inline void PlaceInCollisionGrid();
    inline void RefreshCollisionGrid();
    inline void PlaceInRenderGrid();
    inline void AddUpdateFunction(int priority, UpdateFunction function);
    inline void DriveByMachine();
    inline void ShowJoystickChange();
};
#undef SLOT

inline void ChildIterator::operator++() { node = static_cast<SiblingLinks*>(node)->next; }

inline void Actor::AddUpdateFunction(int priority, UpdateFunction function) {
    UpdateEntry* position = updates.begin();
    int found = 0;
    for (UpdateEntry* entry = position; !found && entry != updates.end(); ++entry) {
        if (entry->function == function) found = 1;
        else if (priority > entry->priority) position = entry + 1;
    }
    if (!found) {
        if (position == updates.end()) {
            UpdateEntry empty = {0, 0};
            updates.push_back(empty);
            position = updates.end() - 1;
        } else {
            UpdateEntry empty = {0, 0};
            position = updates.insert(position, empty);
        }
        position->function = function;
        position->priority = priority;
    }
}

#endif
