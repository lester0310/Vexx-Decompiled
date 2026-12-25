// Vexx (GJXP51): types of actor_hierarchy_behavior_suite. Function names come from the PS2 build. INFERRED: a name with a number is only
// the byte offset of a field or the number of a virtual function; the other names come from the use of the value.
#ifndef GAME_ACTOR_HIERARCHY_BEHAVIOR_SUITE_TYPES_HPP
#define GAME_ACTOR_HIERARCHY_BEHAVIOR_SUITE_TYPES_HPP

extern "C" float x_sqrt__Ff(float);
extern "C" float x_1oversqrt__Ff(float);
extern "C" float x_atan2__Fff(float, float);
extern "C" void x_sincos__FfRfRf(float, float&, float&);
extern "C" const float& max__H1Zf_5x_stdRCX01T1_RCX01(const float&, const float&);

struct vector3 {
    float x, y, z;
    vector3() {}
    vector3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    void Set(float x_, float y_, float z_) {
        x = x_;
        y = y_;
        z = z_;
    }
    void Clear() { x = y = z = 0.0f; }
    vector3& operator*=(float scale) {
        x *= scale;
        y *= scale;
        z *= scale;
        return *this;
    }
    vector3& operator+=(const vector3& v) {
        x += v.x;
        y += v.y;
        z += v.z;
        return *this;
    }
    vector3& operator-=(const vector3& v) {
        x -= v.x;
        y -= v.y;
        z -= v.z;
        return *this;
    }
    float Dot(const vector3& v) const { return x * v.x + y * v.y + z * v.z; }
    float LengthSquared() const { return x * x + y * y + z * z; }
    float Length() const { return x_sqrt__Ff(LengthSquared()); }
    void Negate() { Set(-x, -y, -z); }
    // Returns whether the vector had a length.
    int SetLength(float wanted) {
        float length = Length();
        *this *= length > 0.0f ? wanted / length : 0.0f;
        return length > 0.0f;
    }
};
inline vector3 operator+(const vector3& a, const vector3& b) { return vector3(a.x + b.x, a.y + b.y, a.z + b.z); }
inline vector3 operator-(const vector3& a, const vector3& b) { return vector3(a.x - b.x, a.y - b.y, a.z - b.z); }
inline vector3 operator*(const vector3& a, float s) { return vector3(a.x * s, a.y * s, a.z * s); }
template <class T> inline T Max(T a, T b) { return a >= b ? a : b; }

inline bool operator==(const vector3& a, const vector3& b) { return a.x == b.x && a.y == b.y && a.z == b.z; }
struct vector2 {
    float x, y;
    vector2() {}
    vector2(float x_, float y_) : x(x_), y(y_) {}
};
struct radian3 {
    float x, y, z;
    radian3() {}
    radian3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
};
struct quaternion;
extern "C" {
float x_ModAngle__Ff(float);
float Length__10quaternionCFv(const quaternion*);
quaternion fn_8022FEF8(const quaternion&, const quaternion&);  // the product
void __ct__10quaternionFRC7radian3(quaternion*, const radian3&);
radian3 BuildAngles__15CSchizoRotationFRC10quaternion(const quaternion&);
}
struct quaternion {
    float x, y, z, w;
    quaternion() {}
    quaternion(float x_, float y_, float z_, float w_) : x(x_), y(y_), z(z_), w(w_) {}
    void Identity() {
        x = y = z = 0.0f;
        w = 1.0f;
    }
    quaternion(const radian3& angles) : x(0.0f), y(0.0f), z(0.0f), w(1.0f) { __ct__10quaternionFRC7radian3(this, angles); }
    float Dot(const quaternion& q) const { return x * q.x + y * q.y + z * q.z + w * q.w; }
    void Negate() {
        x = -x;
        y = -y;
        z = -z;
        w = -w;
    }
    void Normalize() {
        float scale = 1.0f / Length__10quaternionCFv(this);
        x *= scale;
        y *= scale;
        z *= scale;
        w *= scale;
    }
    void Before(float x_, float y_, float z_, float w_) {
        quaternion q(x_, y_, z_, w_);
        *this = fn_8022FEF8(q, *this);
    }
    // The same as __ct__10quaternionFRC7radian3, written out.
    void Turn(const radian3& angles) {
        Identity();
        float sine, cosine;
        x_sincos__FfRfRf(angles.z * 0.5f, sine, cosine);
        Before(0.0f, 0.0f, sine, cosine);
        float sine2, cosine2;
        x_sincos__FfRfRf(angles.x * 0.5f, sine2, cosine2);
        Before(sine2, 0.0f, 0.0f, cosine2);
        float sine3, cosine3;
        x_sincos__FfRfRf(angles.y * 0.5f, sine3, cosine3);
        Before(0.0f, sine3, 0.0f, cosine3);
        Normalize();
    }
};
inline quaternion operator*(const quaternion& a, const quaternion& b) {
    float w = a.w * b.w - a.x * b.x - a.y * b.y - a.z * b.z;
    float x = a.w * b.x + a.x * b.w + a.y * b.z - a.z * b.y;
    float y = a.w * b.y + a.y * b.w + a.z * b.x - a.x * b.z;
    float z = a.w * b.z + a.z * b.w + a.x * b.y - a.y * b.x;
    quaternion product;
    product.w = w;
    product.x = x;
    product.y = y;
    product.z = z;
    return product;
}
inline vector3 Cross(const vector3& a, const vector3& b) {
    return vector3(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
}
inline vector3 operator*(const quaternion& q, const vector3& v) {
    vector3 axis(q.x, q.y, q.z);
    vector3 once, twice;
    once = Cross(axis, v);
    twice = Cross(axis, once);
    once *= 2.0f * q.w;
    twice *= 2.0f;
    axis = v + once;
    axis += twice;
    return axis;
}
// A rotation that is either a quaternion or three angles.
struct CSchizoRotation {
    int isQuaternion;
    quaternion turn;
    radian3 angles;
    void Set(const quaternion& q) {
        isQuaternion = 1;
        turn = q;
    }
    // Retail reads the result of the product through a pointer that the compiler cannot follow, so it was in an object like this. (INFERRED)
    struct Source {
        const quaternion* value;
        Source(const quaternion& q) : value(&q) {}
    };
    void Assign(const Source& q) { turn = *q.value; }
    quaternion Quaternion() const {
        if (isQuaternion) return turn;
        return quaternion(angles);
    }
    radian3 Angles() const { return isQuaternion ? BuildAngles__15CSchizoRotationFRC10quaternion(turn) : angles; }
    quaternion& EditQuaternion() {
        if (!isQuaternion) {
            isQuaternion = 1;
            turn = quaternion(angles);
        }
        return turn;
    }
    radian3& EditAngles() {
        if (isQuaternion) {
            isQuaternion = 0;
            angles = BuildAngles__15CSchizoRotationFRC10quaternion(turn);
        }
        return angles;
    }
    void Set(const radian3& a) { EditAngles() = a; }
};
struct matrix4;
extern "C" matrix4 fn_802213BC(const matrix4&, const matrix4&);  // the product
struct matrix4 {
    float rows[4][4];
    void Identity() {
        rows[0][1] = rows[0][2] = rows[0][3] = rows[1][0] = rows[1][2] = rows[1][3] = rows[2][0] = rows[2][1] = rows[2][3] = rows[3][0] = rows[3][1] = rows[3][2] = 0.0f;
        rows[0][0] = rows[1][1] = rows[2][2] = rows[3][3] = 1.0f;
    }
    void Scale(const vector3& s) {
        rows[0][0] *= s.x;
        rows[0][1] *= s.y;
        rows[0][2] *= s.z;
        rows[1][0] *= s.x;
        rows[1][1] *= s.y;
        rows[1][2] *= s.z;
        rows[2][0] *= s.x;
        rows[2][1] *= s.y;
        rows[2][2] *= s.z;
        rows[3][0] *= s.x;
        rows[3][1] *= s.y;
        rows[3][2] *= s.z;
    }
    void SetRotation(const radian3& angles) {
        float sx, cx, sy, cy, sz, cz;
        x_sincos__FfRfRf(angles.x, sx, cx);
        x_sincos__FfRfRf(angles.y, sy, cy);
        x_sincos__FfRfRf(angles.z, sz, cz);
        float sxsz = sx * sz;
        float sxcz = sx * cz;
        rows[0][0] = cy * cz + sy * sxsz;
        rows[0][1] = cx * sz;
        rows[0][2] = cy * sxsz - sy * cz;
        rows[1][0] = sy * sxcz - sz * cy;
        rows[1][1] = cx * cz;
        rows[1][2] = sy * sz + sxcz * cy;
        rows[2][0] = cx * sy;
        rows[2][1] = -sx;
        rows[2][2] = cx * cy;
        rows[0][3] = rows[1][3] = rows[2][3] = rows[3][0] = rows[3][1] = rows[3][2] = 0.0f;
        rows[3][3] = 1.0f;
    }
    void Rotate(const radian3& angles) {
        matrix4 rotation;
        rotation.SetRotation(angles);
        *this = fn_802213BC(rotation, *this);
    }
    void SetTranslation(const vector3& v) {
        rows[3][0] = v.x;
        rows[3][1] = v.y;
        rows[3][2] = v.z;
    }
    vector3 Transform(const vector3& v) const {
        return vector3(rows[0][0] * v.x + rows[1][0] * v.y + rows[2][0] * v.z + rows[3][0],
                       rows[0][1] * v.x + rows[1][1] * v.y + rows[2][1] * v.z + rows[3][1],
                       rows[0][2] * v.x + rows[1][2] * v.y + rows[2][2] * v.z + rows[3][2]);
    }
    void AddTranslation(const vector3& v) {
        rows[3][0] += v.x;
        rows[3][1] += v.y;
        rows[3][2] += v.z;
    }
    vector3 RotateVector(const vector3& v) const {
        return vector3(rows[0][0] * v.x + rows[1][0] * v.y + rows[2][0] * v.z, rows[0][1] * v.x + rows[1][1] * v.y + rows[2][1] * v.z,
                       rows[0][2] * v.x + rows[1][2] * v.y + rows[2][2] * v.z);
    }
};

struct CActor;
struct CTextFileParser;
extern "C" {
void* __nw__19CGameClassAllocatorUi(unsigned);
void __dl__19CGameClassAllocatorPv(void*);
void AddPhysics__6CActorFv(CActor*);
void AddSpecialties__6CActor(CActor*);
void AddAssociates__6CActor(CActor*);
void SetGridPlacements__6CActorFv(CActor*);
void RefreshWorldSphere__6CActorFv(CActor*);
const matrix4* Refresh__6CActorCFv(const CActor*);
int fn_800D2358(const CActor*, unsigned);
extern const vector3 m_ZeroVector__6CActor;
}

struct CGameClassAllocator {
    void* operator new(unsigned size) { return __nw__19CGameClassAllocatorUi(size); }
    void operator delete(void* object) { __dl__19CGameClassAllocatorPv(object); }
};
template <class T> struct OwnedPtr {
    T* object;
    T* Get() const { return object; }
    void Set(T* value) {
        delete object;
        object = value;
    }
};

#define SLOT(n) virtual void Slot##n();
#define SLOT4(n) SLOT(n##0) SLOT(n##1) SLOT(n##2) SLOT(n##3)
#include "game/actor_hierarchy_behavior_suite_parts.hpp"

struct CSphere {
    vector3 center;
    float radius;
};
struct CMaterialInfo {
    char field0[16];
    float friction;  // 16
};
struct CCollision {
    int face;
    int flags;
    char field8[12];
    float fraction;        // 20
    vector3 touchPoint;    // 24
    vector3 normal;        // 36
    CActor* source;        // 48
    CActor* target;        // 52
    vector3 start;         // 56
    vector3 movement;      // 68
    const CMaterialInfo* material;  // 80
    unsigned materialTypes;
    int targetVertex, targetEdge, sourcePart, targetPart;
    CCollision() {}
    const vector3& Normal() const { return normal; }
    vector3& SetMovement() { return movement; }
};
struct CCollisionResponse {
    int active;
    int flags;
    int movesLeft;
    vector3 next;   // 12
    int hasNext;    // 24
    int field28;
    CCollisionResponse() : active(1), flags(0), movesLeft(4), hasNext(0) {}
    void SetActive(int value) { active = value; }
    int HasNext() const { return hasNext; }
    const vector3& Next() const { return next; }
    void UseMove() {
        if (active) {
            hasNext = 0;
            active = --movesLeft > 0;
        }
    }
};
struct CActorArray {
    CActor** first;
    CActor** last;
    void clear() { last = first; }
    CActor** begin() const { return first; }
    CActor** end() const { return last; }
    void push_back(CActor* const& actor) {
        *last = actor;
        ++last;
    }
    // Returns how many were removed. The last actor takes the free place.
    int remove(CActor* const& actor) {
        int count = 0;
        for (CActor** it = first; it != last;) {
            if (*it == actor) {
                ++count;
                *it = last[-1];
                --last;
            } else ++it;
        }
        return count;
    }
    bool empty() const { return last <= first; }
};
// Room for a fixed number of actors that somebody else owns.
struct CActorBuffer : CActorArray {
    CActor** limit;
    CActorBuffer() {}
    void Attach(CActor** items, int count) {
        first = items;
        last = first;
        limit = first + count;
    }
    CActorBuffer(CActor** items, int count) {
        first = items;
        last = first;
        limit = first + count;
    }
};
struct CCollisionSubspace {
    vector3 low, high;
    CActorArray actors;  // 24
    CActor** limit;
    CActorArray& Actors() { return actors; }
    void Set(const vector3& center, float reach) {
        low.x = center.x - reach;
        low.y = center.y - reach;
        low.z = center.z - reach;
        high.x = center.x + reach;
        high.y = center.y + reach;
        high.z = center.z + reach;
    }
    CActor* items[1000];
};

// The game uses this value for "infinite", for example the mass of an actor that nothing moves.
static inline float Abs(float v) { return v < 0.0f ? -v : v; }
static inline float Infinity() { return 1e30f; }

struct CActorPhysics : CGameClassAllocator {
    float mass;         // 4
    float inverseMass;  // 8
    float gravity;      // 12
    float maxSpeed;     // 16
    float friction;     // 20
    float elasticity;   // 24
    vector3 velocity;   // 28
    vector3 field40;
    vector3 force;      // 52

    CActorPhysics() __asm__("__ct__13CBasicPhysicsFv");
    void Construct() __asm__("__ct__13CBasicPhysicsFv");  // the constructor, for an object that has its place
    int ParseProperty(CTextFileParser&) __asm__("ParseProperty__13CBasicPhysicsFR15CTextFileParser");
    static int IsProperty(const CTextFileParser&) __asm__("IsProperty__13CBasicPhysicsFRC15CTextFileParser");
    bool HasFiniteMass() const { return mass > 0.0f && mass < Infinity(); }
    float Mass() const { return mass; }
    float Friction() const { return friction; }
    float Elasticity() const { return elasticity; }
};
struct CActorBody : CGameClassAllocator {
    CActorBody() __asm__("__ct__16CFloatingPhysicsFv");
    void Construct() __asm__("__ct__16CFloatingPhysicsFv");  // the constructor, for an object that has its place
    int ParseProperty(CTextFileParser&) __asm__("ParseProperty__16CFloatingPhysicsFR15CTextFileParser");
    static int IsProperty(const CTextFileParser&) __asm__("IsProperty__16CFloatingPhysicsFRC15CTextFileParser");
    float area;          // 4
    float splash;        // 8: INFERRED, factor of the vertical speed at the entry
    float buoyancy;      // 12: INFERRED
    float jumpSpeed;     // 16: INFERRED
    float depth;         // 20
    float density;       // 24
};
struct CStepInfo : CGameClassAllocator {
    CStepInfo() __asm__("__ct__14CGroundStepperFv");
    int used;       // 4: the base takes the first word
    float height;   // 8
    float drop;     // 12
    float stride;   // 16
    int words[2];
    float Stride() const {
        const float usual = 0.5f;
        if (stride == 0.0f) return usual;
        return stride;
    }
};
struct CGroundInfo : CGameClassAllocator {
    CGroundInfo();
    ~CGroundInfo();
    int used;       // 4: the base takes the first word
    int words[15];
    int field68;
};
struct CActorShadow : CGameClassAllocator {
    CActorShadow() __asm__("__ct__12CActorShadowFv");
    ~CActorShadow();
    int ParseProperty(CTextFileParser&) __asm__("ParseProperty__12CActorShadowFR15CTextFileParser");
    int IsEmpty() const __asm__("IsEmpty__12CActorShadowCFv");
    static int IsProperty(const CTextFileParser&) __asm__("IsProperty__12CActorShadowFRC15CTextFileParser");
    float length;    // 4
    float width;     // 8
    float strength;  // 12
    float height;    // 16
};
struct CActorSpecialties {
    int field0;
    OwnedPtr<vector3> spin;        // 4: speeds about the three axes
    OwnedPtr<CStepInfo> step;      // 8
    OwnedPtr<CGroundInfo> ground;  // 12
    int field16;
    int material;                  // 20
    CHistoryItem history;          // 24
    int field32;
    OwnedPtr<CPathFollower> pathFollower;  // 36
    OwnedPtr<CActorShadow> shadow;  // 40
    CBounceBehaviour* bounce;      // 44
    CDamageBehaviour* damage;      // 48
    OwnedPtr<CActorKeySequence> keys;  // 52
    int field56;
    int pathId;                    // 60
    int field64, field68;
    CPlatformBehaviour* platform;  // 72
    OwnedPtr<CAutoSpin> autoSpin;  // 76
    OwnedPtr<CInterest> interest;  // 80

    void AddSpin() __asm__("AddSpinPeriods__17CActorSpecialtiesFv");
    void AddBounce(const CBounceBehaviour&) __asm__("AddBounce__17CActorSpecialtiesFRC7CBounce");
    void AddDamage(const CDamageBehaviour&) __asm__("AddDamage__17CActorSpecialtiesFRC16CDamageBehaviour");
    void AddPlatform(const CPlatformBehaviour&) __asm__("AddPlatform__17CActorSpecialtiesFRC18CPlatformBehaviour");
    vector3* Spin() {
        if (!spin.object) AddSpin();
        return spin.object;
    }
    CPlatformBehaviour* Platform() const { return platform; }
    CPathFollower* PathFollower() const { return pathFollower.object; }
    CBounceBehaviour* Bounce() const { return bounce; }
    CActorKeySequence* Keys() const { return keys.object; }
    CAutoSpin* AutoSpin() const { return autoSpin.object; }
    CInterest* Interest() const { return interest.object; }
    CStepInfo* Step() const { return step.Get(); }
    CGroundInfo* Ground() const { return ground.Get(); }
    CActorShadow* Shadow() const { return shadow.object; }
    CDamageBehaviour* DamagePart() const { return damage; }
};
struct CActorTimers : CGameClassAllocator {
    struct Timers {
        int words[4];
        ~Timers();
    };
    float hold;     // 4: the base takes the first word
    float hide;     // 8
    float time;
    Timers timers;  // 16
    CActorTimers() __asm__("__ct__12CActorTimersFv");
    int ParseProperty(CTextFileParser&) __asm__("ParseProperty__12CActorTimersFR15CTextFileParser");
    int IsEmpty() const __asm__("IsEmpty__12CActorTimersCFv");
    static int IsProperty(const CTextFileParser&) __asm__("IsProperty__12CActorTimersFRC15CTextFileParser");
};

struct ActorListIterator {
    void** node;
};
struct RegionListIterator : ActorListIterator {
    bool operator!=(const RegionListIterator& other) const { return node != other.node; }
    void operator++() { node = static_cast<void**>(*node); }
};
struct RegionList;
extern "C" {
int size__CQ25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor(const RegionList*);
void clear__Q25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor(RegionList*);
RegionListIterator begin__Q25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor(RegionList*, ...);
RegionListIterator SetThickness__4CFogPc(RegionList*, ...);  // end; retail has one copy of equal functions
RegionListIterator begin__CQ25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor(const RegionList*, ...);
RegionListIterator end__CQ25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor(const RegionList*, ...);
CActor* fn_8023EEE4(const RegionListIterator&);
CActor* sym_regionActor(const RegionListIterator&);
}
struct RegionList {
    char words[24];
    unsigned size() const { return size__CQ25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor(this); }
    void clear() { clear__Q25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor(this); }
    RegionListIterator begin() { return begin__Q25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor(this); }
    RegionListIterator end() { return SetThickness__4CFogPc(this); }
    RegionListIterator begin() const { return begin__CQ25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor(this); }
    RegionListIterator end() const { return end__CQ25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor(this); }
};
struct CActorAssociates {
    char field0[28];
    CActor* nextPassenger;   // 28
    CActor* firstPassenger;  // 32
    char field36[24];
    RegionList regions;      // 60
    int RegionCount() const { return regions.size(); }
};

struct CMaterialChange {
    int index;
    float value;
};
struct CMaterialChanges {
    int allocator;
    CMaterialChange* first;
    CMaterialChange* last;
    unsigned size() const { return last - first; }
    bool empty() const { return last <= first; }
};
struct CActorDrawInfo : CGameClassAllocator {
    CActorDrawInfo& operator=(const CActorDrawInfo&) __asm__("__as__14CActorDrawInfoFRC14CActorDrawInfo");
    CActorDrawInfo() __asm__("__ct__14CActorDrawInfoFv");
    ~CActorDrawInfo();
    int ParseProperty(CTextFileParser&) __asm__("ParseProperty__14CActorDrawInfoFR15CTextFileParser");
    static int IsProperty(const CTextFileParser&) __asm__("IsProperty__14CActorDrawInfoFRC15CTextFileParser");
    float alpha;      // 4
    int renderFlags;  // 8
    CMaterialChanges* materials;  // 12
};

struct CGeometry {
    char field0[12];
    float distance;  // 12
    char field16[72];
    SLOT(1) SLOT(2)
    virtual void Render(const matrix4&, float);  // 3
    SLOT4(a) SLOT(b0) SLOT(b1) SLOT(b2)
    virtual void SetMaterial(int index, float value);  // 11
};
struct CGeometryInstance {
    int field0;
    CGeometry* geometry;
    CGeometry* Get() const { return geometry; }
};
// An emitter; the virtual table is at 452.
struct CEmitData { char field0[452]; };
struct CEmit : CEmitData {
    SLOT(1) SLOT(2)
    virtual void Suppress(int);  // 3
};
struct OwnedParticle {
    CEmit* emitter;
    int first, second;
};
struct ParticleNode {
    ParticleNode *next, *previous;
    CEmit* emitter;   // 8
    char field12[16];
};
struct ParticleIterator {
    ParticleNode* node;
    bool operator!=(const ParticleIterator& other) const { return node != other.node; }
    void operator++() { node = node->next; }
    ParticleNode* operator->() const { return node; }
};
struct ParticleList;
extern "C" {
ParticleIterator beginParticles(ParticleList*, ...);
ParticleIterator endParticles(ParticleList*, ...);
}
struct ParticleList {
    char words[20];
    ParticleIterator begin() { return beginParticles(this); }
    ParticleIterator end() { return endParticles(this); }
    void Suppress(int suppress) {
        for (ParticleIterator it = begin(); it != end(); ++it) it->emitter->Suppress(suppress);
    }
};

struct CollisionLevel;
struct CLevel;
struct CAnimationState {
    char field0[12];
    unsigned flags;  // 12
    bool HasFlags(unsigned mask) const { return (flags & mask) != 0; }
};
struct CActorAnimation {
    char field0[12];
    CAnimationState* state;  // 12
    CAnimationState* State() const { return state; }
};
// INFERRED: how an actor turns under forces
struct CActorSpin : CGameClassAllocator {
    CActorSpin() __asm__("__ct__15CAngularPhysicsFv");
    void Construct() __asm__("__ct__15CAngularPhysicsFv");  // the constructor, for an object that has its place
    int ParseProperty(CTextFileParser&) __asm__("ParseProperty__15CAngularPhysicsFR15CTextFileParser");
    int IsEmpty() const __asm__("IsEmpty__15CAngularPhysicsCFv");
    static int IsProperty(const CTextFileParser&) __asm__("IsProperty__15CAngularPhysicsFRC15CTextFileParser");
    vector3 inertia;   // 4: 0 stands for an axis that nothing turns
    char field16[48];
    vector3 velocity;  // 64: about the three axes of the actor
    vector3 field76;
    int words88[9];
    const vector3* Inertia() const { return &inertia; }
};
struct CActorLink {
    char field0[208];
    char target[16];  // 208: safe_ptr
};
// Actors that this one never collides with. INFERRED from the only use, in CActor::Move
struct CActorLinks {
    char field0[16];
    struct List {
        int allocator;
        CActorLink** first;
        CActorLink** last;
        CActorLink** begin() const { return first; }
        CActorLink** end() const { return last; }
        int size() const { return last > first ? last - first : 0; }
        bool empty() const { return last <= first; }
    } list;  // 16
};
struct CActorChildren;
struct ChildLinks {
    CActor* next;
    CActor* previous;
};
struct ChildIterator {
    CActor* node;
    const CActorChildren* list;
    ChildIterator(CActor* n, const CActorChildren* l) {
        list = l;
        node = n;
    }
    int operator!=(const ChildIterator& other) const { return node != other.node ? 1 : 0; }
    inline ChildIterator& operator++();
    CActor* operator->() const { return node; }
};
struct CActorChildren {
    CActor* first;
    CActor* last;
    int count;
    bool empty() const { return count == 0; }
    ChildIterator begin() const { return ChildIterator(first, this); }
    ChildIterator end() const { return ChildIterator(0, this); }
};

struct CActorPrefix { char field0[32]; };
struct CActorData : CActorPrefix, ChildLinks {
    char field40[6];
    unsigned char active;       // 46
    char field47[2];
    unsigned char collides;     // 49
    unsigned char dirty;        // 50
    char field51;
    unsigned options;           // 52
    char field56[8];
    unsigned flags;             // 64
    unsigned settings;          // 68
    vector3 position;           // 72
    float radius;               // 84
    CLevel* level;              // 88
    float updateRadius;         // 92
    float fadeStart;            // 96
    float drawRadius;           // 100
    char field104;
    unsigned char regionFlags;  // 105
    char field106;
    unsigned char gridNumber;   // 107: INFERRED
    char field108[4];
    unsigned char field112;     // 112
    unsigned char particlesSuppressed;  // 113
    char field114[2];
    const char* name;           // 116
    char field120[4];
    CActor* parent;             // 124
    CActor* administrativeParent;
    CActorChildren children;    // 132
    CGeometryInstance* instance;  // 144
    vector3 size;               // 148
    int field160;
    void* collision;            // 164
    vector3 rotation;           // 168
    char field180[12];
    float pivotHeight;          // 192
    char field196[48];
    CSchizoRotation turn;       // 244
    CActorPhysics* physics;     // 276
    OwnedPtr<CActorBody> body;  // 280
    vector3 delta;              // 284
    vector3 shove;              // 296
    char shovedBy[12];          // 308: safe_ptr
    OwnedPtr<CActorSpin> spin;  // 320
    CActorAnimation* animation;  // 324
    matrix4 world;              // 328
    matrix4 inverse;            // 392
    char field456[8];
    float field464;             // 464
    char field468[16];
    OwnedPtr<CActorDrawInfo> drawInfo;  // 484
    CActorUpdateInfo updateInfo;  // 488
    OwnedPtr<CActorMotion> motion;  // 500
    char field504[8];
    OwnedPtr<CActorHealth> health;  // 512
    CActorTimers* timers;       // 516
    CActorAssociates* associates;    // 520
    CActorSpecialties* specialties;  // 524
    int field528;
    CActorLinks* links;         // 532
    int field536;
    unsigned collideMask1;      // 540
    unsigned collideMask2;      // 544
    unsigned ignoreMask;        // 548
    char field552[36];
    ParticleList particles;     // 588
};
struct CActor : CActorData {
    SLOT(1)
    virtual void Update(float dt);  // 2
    SLOT(3) SLOT(4)
    virtual void Render();          // 5
    virtual const matrix4& RenderMatrix(matrix4& out) const;  // 6
    SLOT4(a) SLOT(b0) SLOT(b1)
    virtual void HandleEvent(int event, CActor* other, void* data);  // 13
    SLOT4(c) SLOT4(d) SLOT4(e) SLOT4(f) SLOT(g0)
    virtual void HandleCrush(CActor* other);        // 31
    virtual void HandleCrushing(CActor* other);     // 32
    SLOT(h1) SLOT(h2) SLOT(h3)
    virtual void HandleEntryToRegion(CActor* region);   // 36
    virtual void HandleExitFromRegion(CActor* region);  // 37
    virtual void HandleEntryByActor(CActor* actor);     // 38
    virtual void HandleExitByActor(CActor* actor);      // 39
#define SLOT8(n) SLOT4(n##x) SLOT4(n##y)
    virtual int HandleFailedStep(int tries, const CCollision& collision, vector3& move);  // 40
    SLOT(i0) SLOT(i1) SLOT(i2) SLOT4(ix) SLOT8(j) SLOT8(k) SLOT8(l) SLOT8(m) SLOT8(n) SLOT8(o) SLOT(p)
    virtual void RefreshMatrix(const matrix4* parent);  // 97

    bool HasOptions(unsigned mask) const { return (options & mask) != 0; }
    bool HasFlags(unsigned mask) const { return (flags & mask) != 0; }
    bool HasSettings(unsigned mask) const { return (settings & mask) != 0; }
    bool HasCollision() const { return collision != 0; }
    bool IsCollidable() const { return HasFlags(128) && active && HasCollision(); }
    bool IsRendered() const { return HasFlags(64) && active; }
    bool IsLive() const { return !fn_800D2358(this, 0x4000) && active; }
    bool HasTimers() const { return timers != 0; }
    bool HasNoTimers() const { return timers == 0; }
    bool IsHeld() const { return HasTimers() && timers->hold != 0.0f; }
    bool HasFiniteMass() const { return physics && physics->HasFiniteMass(); }
    bool IsImmovable() const { return !physics || physics->inverseMass == 0.0f; }
    int HasDrawInfo() const { return drawInfo.object ? 1 : 0; }
    bool HasSpin() const { return spin.object != 0; }
    // INFERRED: flag 0x8000 lets an actor turn.
    bool CanTurn() const { return !IsHeld() && (flags & 0x8000); }
    void SetTurn(const quaternion& q) {
        turn.Set(q);
        dirty |= 2;
    }
    CSchizoRotation& EditTurn() {
        dirty |= 2;
        return turn;
    }
    void SetTurn(const radian3& a) {
        turn.Set(a);
        dirty |= 2;
    }
    void AddTurn(const radian3& a) {
        if (turn.isQuaternion) {
            EditTurn().Assign(quaternion(a) * EditTurn().EditQuaternion());
        } else {
            radian3& angles = EditTurn().angles;
            angles.x += a.x;
            angles.y += a.y;
            angles.z += a.z;
        }
    }
    bool HasBody() const { return body.object != 0; }
    bool HasLinks() const { return links != 0; }

    float Mass() const { return physics ? physics->Mass() : 0.0f; }
    float Friction() const { return physics ? physics->Friction() : 0.0f; }
    float Elasticity() const { return physics ? physics->Elasticity() : 0.0f; }
    float Density() const { return body.object ? body.object->density : 0.0f; }
    const vector3& Position() const { return position; }
    const CSphere& Sphere() const { return reinterpret_cast<const CSphere&>(position); }
    vector3& Delta() { return delta; }
    const vector3& Size() const { return size; }
    const vector3& Velocity() const { return physics ? physics->velocity : m_ZeroVector__6CActor; }
    CActorPhysics* Physics() {
        if (!physics) AddPhysics__6CActorFv(this);
        return physics;
    }
    vector3& EditVelocity() { return Physics()->velocity; }
    CActorAssociates* Associates() {
        if (!associates) AddAssociates__6CActor(this);
        return associates;
    }
    bool HasNoSpecialties() const { return specialties == 0; }
    CActorSpecialties* Specialties() {
        if (HasNoSpecialties()) AddSpecialties__6CActor(this);
        return specialties;
    }
    CDamageBehaviour* DamageBehaviour() const { 
        bool none = HasNoSpecialties();
        return none ? 0 : specialties->damage;
    }
    CDamageBehaviour* Damage() const { return specialties ? specialties->DamagePart() : 0; }
    CStepInfo* HasStep() const {
        bool none = HasNoSpecialties();
        return none ? 0 : specialties->step.object;
    }
    CStepInfo* StepPart() const {
        bool none = HasNoSpecialties();
        if (!none) return specialties->Step();
        return 0;
    }
    CStepInfo* Step() const { return specialties ? specialties->step.object : 0; }
    CPlatformBehaviour* HasPlatform() const {
        bool none = HasNoSpecialties();
        return none ? 0 : specialties->platform;
    }
    CPlatformBehaviour* Platform() const {
        bool none = HasNoSpecialties();
        return !none ? specialties->Platform() : 0;
    }
    CActorShadow* HasShadowPart() const {
        bool none = HasNoSpecialties();
        return none ? 0 : specialties->shadow.object;
    }
    CActorShadow* ShadowPart() const {
        bool none = HasNoSpecialties();
        return !none ? specialties->Shadow() : 0;
    }
    CPathFollower* HasPathFollower() const {
        bool none = HasNoSpecialties();
        return none ? 0 : specialties->pathFollower.object;
    }
    CPathFollower* PathFollower() const {
        bool none = HasNoSpecialties();
        if (!none) return specialties->pathFollower.object;
        return 0;
    }
    CBounceBehaviour* HasBounce() const {
        bool none = HasNoSpecialties();
        return none ? 0 : specialties->bounce;
    }
    CBounceBehaviour* Bounce() const {
        bool none = HasNoSpecialties();
        return !none ? specialties->Bounce() : 0;
    }
    CDamageBehaviour* HasDamage() const {
        bool none = HasNoSpecialties();
        return none ? 0 : specialties->damage;
    }
    CDamageBehaviour* DamagePart() const {
        bool none = HasNoSpecialties();
        return !none ? specialties->DamagePart() : 0;
    }
    CActorKeySequence* HasKeys() const {
        bool none = HasNoSpecialties();
        return none ? 0 : specialties->keys.object;
    }
    CActorKeySequence* Keys() const {
        bool none = HasNoSpecialties();
        return !none ? specialties->Keys() : 0;
    }
    CInterest* HasInterest() const {
        bool none = HasNoSpecialties();
        return none ? 0 : specialties->interest.object;
    }
    CInterest* Interest() const {
        bool none = HasNoSpecialties();
        return !none ? specialties->Interest() : 0;
    }
    CAutoSpin* HasAutoSpin() const { return specialties ? specialties->AutoSpin() : 0; }
    CAutoSpin* AutoSpin() const { return specialties ? specialties->AutoSpin() : 0; }
    bool HasMotion() const { return motion.object != 0; }
    bool HasHealth() const { return health.object != 0; }
    bool HasDrawing() const { return drawInfo.object != 0; }
    CGroundInfo* HasGround() const {
        bool none = HasNoSpecialties();
        return none ? 0 : specialties->ground.object;
    }
    CGroundInfo* GroundPart() const {
        bool none = HasNoSpecialties();
        if (!none) return specialties->Ground();
        return 0;
    }
    CGroundInfo* Ground() const { return specialties ? specialties->Ground() : 0; }
    CActorShadow* Shadow() const { return specialties ? specialties->Shadow() : 0; }
    CActorShadow* HasShadow() const {
        CActorShadow* shadow = 0;
        if (specialties) shadow = specialties->shadow.object;
        return shadow;
    }
    const CActorChildren& Children() const { return children; }
    CGeometry* Geometry() const { return instance ? instance->geometry : 0; }
    CActor* FirstPassenger() const { return associates ? associates->firstPassenger : 0; }
    CActor* NextPassenger() const { return associates ? associates->nextPassenger : 0; }
    int RegionCount() const { return associates ? associates->RegionCount() : 0; }
    const RegionList* Regions() const { return associates ? &associates->regions : 0; }
    RegionList* Regions() { return associates ? &associates->regions : 0; }

    CAnimationState* HasAnimation() const {
        bool none = animation == 0;
        return none ? 0 : animation->state;
    }
    bool IsAnimationMoving() const { return HasAnimation() && HasAnimation()->HasFlags(2); }
    // The step data, if the actor can climb steps now.
    CStepInfo* ActiveStep() const {
        if (Step() && (!Geometry() || !IsAnimationMoving()) && HasStep()->used
            && (!(HasGround() && HasSettings(8)) || (HasGround()->field68 <= 1 && !(Velocity().y >= 2.0f))))
            return Step();
        return 0;
    }
    void SetPosition(const vector3& v) {
        dirty |= 8;
        position = v;
        SetGridPlacements__6CActorFv(this);
    }
    void SetScale(const vector3& v) {
        size.x = max__H1Zf_5x_stdRCX01T1_RCX01(v.x, 0.01f);
        size.y = max__H1Zf_5x_stdRCX01T1_RCX01(v.y, 0.01f);
        size.z = max__H1Zf_5x_stdRCX01T1_RCX01(v.z, 0.01f);
        dirty |= 1;
        RefreshWorldSphere__6CActorFv(this);
    }
    void SetScale(float x, float y, float z) {
        size.x = max__H1Zf_5x_stdRCX01T1_RCX01(x, 0.01f);
        size.y = max__H1Zf_5x_stdRCX01T1_RCX01(y, 0.01f);
        size.z = max__H1Zf_5x_stdRCX01T1_RCX01(z, 0.01f);
        dirty |= 1;
        RefreshWorldSphere__6CActorFv(this);
    }
    void RefreshIfDirty() {
        if (dirty) {
            RefreshMatrix(parent ? Refresh__6CActorCFv(parent) : 0);
            dirty = 0;
        }
    }
};
inline ChildIterator& ChildIterator::operator++() {
    node = static_cast<ChildLinks*>(node)->next;
    return *this;
}

struct CLevelGrids {
    char field0[28];
    void* collisionGrid;  // 28
};
struct CLevel : CLevelGrids {
    char field32[332];
    CActor* camera;       // 364
};
struct CGameSettings {
    char field0[32];
    float updateRadius;     // 32
    float fadeStart;        // 36
    float drawRadius;       // 40
    char field44[8];
    float shadowFadeStart;  // 52
    float shadowDistance;   // 56
};
struct CShadowMeshData { char field0[52]; };
struct CShadowMesh : CShadowMeshData {
    SLOT(1) SLOT(2) SLOT(3)
    virtual void Render(const matrix4&, float);  // 4
};
struct CGameData {
    char field0[132];
    float field132;          // INFERRED: length of a step
    char field136[20];
    CGameSettings* drawing;  // 156
    char field160[24];
    int renderFlags;         // 184
    float alpha;             // 188
    char field192[68];
};
extern "C" void ENG_SetGlobalAlpha__Ff(float);
struct CGame : CGameData {
    SLOT8(a) SLOT4(b) SLOT(c)
    virtual int ShadowMaterial(int);           // 14
    virtual CShadowMesh* ShadowMesh(int);      // 15
    void SetAlpha(float value) {
        alpha = value;
        ENG_SetGlobalAlpha__Ff(alpha);
    }
};
struct CMaterialManagerData { char field0[12620]; };
struct CMaterialManager : CMaterialManagerData {
    SLOT8(a) SLOT(b)
    virtual void SetMaterial(int material, int, int, float);  // 10
};
#endif
