#ifndef GAME_WATER_MESH_FOLLOW_TYPES_HPP
#define GAME_WATER_MESH_FOLLOW_TYPES_HPP
// Declarations that WaterMeshBaseResource.cpp and InterestManager.cpp share.
// Vexx (GJXP51) - water surface mesh and camera interest manager
// Range: 0x8020D7F0 - 0x8020F0EC

namespace x_std {
template <class T> class allocator {
public:
    allocator() {}
};
// The members are calls to the copies in x_std.
template <class T, class Allocator = allocator<T> > class list {
public:
    struct node {
        node* next;
        node* previous;
        T value;                            // 8
    };
    struct iterator {
        node* position;
        T& operator*() const { return position->value; }
        iterator& operator++() {
            position = position->next;
            return *this;
        }
        bool operator!=(const iterator& other) const { return position != other.position; }
    };
    list(const Allocator& allocator = Allocator());
    ~list();
    iterator begin();
    iterator end();
    iterator erase(iterator);
    void clear();
private:
    Allocator alloc;
    int unknown4;
    node* first;                            // 8
    node* last;                             // 12
    int count;                              // 16
};
template <class T> class vector {
public:
    allocator<T> alloc;
    T* first;                               // 4
    T* last;                                // 8
    T* capacity;                            // 12
};
}

class CActor;
// Pointer that is cleared when its target goes away.
template <class T> class safe_ptr {
public:
    safe_ptr();
    ~safe_ptr();
    operator T*() const;
    T* operator->() const;
    safe_ptr& operator=(const safe_ptr&);
    safe_ptr& link(T*);
    safe_ptr& operator=(T* actor) {
        return link(actor);
    }
    bool operator!=(const safe_ptr& other) const { return target != other.target; }
private:
    safe_ptr* next;
    safe_ptr* previous;
    T* target;                              // 8
};

extern "C" {
float x_sqrt__Ff(float);
float x_1oversqrt__Ff(float);
float x_atan2__Fff(float, float);
float x_acos__Ff(float);
void x_sincos__FfRfRf(float angle, float& sine, float& cosine);
float x_ModAngle2__Ff(float);
float x_MinAngleDiff__Fff(float, float);
int x_rand__Fv();
void __builtin_delete(void*);
void __builtin_vec_delete(void*);
int SMEM_StackPushMarker__Fv();
void* SMEM_StackAlloc__Fi(int);
void SMEM_StackPopToMarker__Fv();
}


inline float Lesser(float a, float b) { return a <= b ? a : b; }
inline float Greater(float a, float b) { return a >= b ? a : b; }
inline float Absolute(float value) { return value < 0.0f ? -value : value; }

struct vector2 {
    float x, y;
    vector2() {}
    vector2(float x_, float y_) : x(x_), y(y_) {}
    void Set(float x_, float y_) {
        x = x_;
        y = y_;
    }
    vector2& operator*=(float scale) {
        x *= scale;
        y *= scale;
        return *this;
    }
};
struct vector3 {
    float x, y, z;
    vector3() {}
    vector3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    void Set(float x_, float y_, float z_) {
        x = x_;
        y = y_;
        z = z_;
    }
    void SetZero() { x = y = z = 0.0f; }
    float Yaw() const { return x_atan2__Fff(x, z); }
    void RotateY(float angle) {
        float sine, cosine;
        x_sincos__FfRfRf(angle, sine, cosine);
        float turned = cosine * x + sine * z;
        z = cosine * z - sine * x;
        x = turned;
    }
    vector3& operator+=(const vector3& other) {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }
    vector3& operator-=(const vector3& other) {
        x -= other.x;
        y -= other.y;
        z -= other.z;
        return *this;
    }
    vector3& operator*=(float scale) {
        x *= scale;
        y *= scale;
        z *= scale;
        return *this;
    }
    vector3& operator/=(float divisor) { return *this *= 1.0f / divisor; }
    float Dot(const vector3& other) const { return x * other.x + y * other.y + z * other.z; }
    bool operator==(const vector3& other) const { return x == other.x && y == other.y && z == other.z; }
    float LengthSquared() const { return x * x + y * y + z * z; }
    float Length() const { return x_sqrt__Ff(LengthSquared()); }
    vector3 Cross(const vector3& other) const {
        return vector3(y * other.z - z * other.y, z * other.x - x * other.z, x * other.y - y * other.x);
    }
    // Scales to a given length; a zero vector stays zero.
    void SetLength(float length) {
        float current = Length();
        *this *= current > 0.0f ? length / current : 0.0f;
    }
    // Scales a very short vector up before the second try. Returns 0 when there is no direction.
    int Normalize() {
        float square = LengthSquared();
        float scale;
        if (square >= 1e-7f) {
            scale = x_1oversqrt__Ff(square);
            *this *= scale;
            return 1;
        }
        float bigX = x * 1e6f;
        float bigY = y * 1e6f;
        float bigZ = z * 1e6f;
        square = bigX * bigX + bigY * bigY + bigZ * bigZ;
        if (square >= 1e-7f) {
            scale = x_1oversqrt__Ff(square);
            Set(bigX * scale, bigY * scale, bigZ * scale);
            return 1;
        }
        return 0;
    }
};
inline vector2 operator*(vector2 a, float scale) { return vector2(a.x * scale, a.y * scale); }
inline vector3 operator+(const vector3& a, const vector3& b) { return vector3(a.x + b.x, a.y + b.y, a.z + b.z); }
inline vector3 operator-(const vector3& a, const vector3& b) { return vector3(a.x - b.x, a.y - b.y, a.z - b.z); }
inline vector3 operator-(const vector3& a) { return vector3(-a.x, -a.y, -a.z); }
inline vector3 operator*(const vector3& a, float scale) { return vector3(a.x * scale, a.y * scale, a.z * scale); }
inline vector3 operator/(const vector3& a, float divisor) { return a * (1.0f / divisor); }

struct matrix4 {
    float m[4][4];
    matrix4() {}
    // Moves by an offset in local space.
    void Translate(const vector3& offset) {
        m[3][0] += m[0][0] * offset.x + m[1][0] * offset.y + m[2][0] * offset.z;
        m[3][1] += m[0][1] * offset.x + m[1][1] * offset.y + m[2][1] * offset.z;
        m[3][2] += m[0][2] * offset.x + m[1][2] * offset.y + m[2][2] * offset.z;
        m[3][3] += m[0][3] * offset.x + m[1][3] * offset.y + m[2][3] * offset.z;
    }
};
inline vector3 operator*(const matrix4& a, const vector3& v) {
    return vector3(a.m[0][0] * v.x + a.m[1][0] * v.y + a.m[2][0] * v.z + a.m[3][0],
                   a.m[0][1] * v.x + a.m[1][1] * v.y + a.m[2][1] * v.z + a.m[3][1],
                   a.m[0][2] * v.x + a.m[1][2] * v.y + a.m[2][2] * v.z + a.m[3][2]);
}
struct quaternion {
    float x, y, z, w;
    quaternion() {}
    quaternion(const vector3& axis, float angle) {
        float sine, cosine;
        x_sincos__FfRfRf(angle * 0.5f, sine, cosine);
        w = cosine;
        x = axis.x * sine;
        y = axis.y * sine;
        z = axis.z * sine;
    }
};
inline vector3 operator*(const quaternion& q, const vector3& v) {
    vector3 axis(q.x, q.y, q.z);
    vector3 once, twice;
    once = axis.Cross(v);
    twice = axis.Cross(once);
    once *= 2.0f * q.w;
    twice *= 2.0f;
    axis = v + once;
    axis += twice;
    return axis;
}

struct xcolor {
    unsigned char r, g, b, a;
    xcolor(unsigned char r_, unsigned char g_, unsigned char b_, unsigned char a_ = 255) {
        a = a_;
        r = r_;
        g = g_;
        b = b_;
    }
};

class CCollisionOctree;
struct CMaterial {
    int unknown0[10];
    unsigned int flags;                     // 40
    bool IsSet(unsigned int flag) const {
        bool set = true;
        if (!(flags & flag))
            set = false;
        return set;
    }
};
#include "game/collision_record.hpp"

struct CActorTree {
    CActor* first;
    int unknown4;
    int count;                              // 8
    CActor* First() const { return count ? first : 0; }
};
#include "game/level.hpp"
struct CollisionMasks {
    int unknown0[5];
    int player;                             // 20
};
struct CGame {
    char unknown0[156];
    const CollisionMasks* collisionMasks;   // 156
    char unknown160[24];
    unsigned int renderFlags;               // 184
};
struct DeferredRender {
    int unknown0;
    int flags;                              // 4
    int unknown8;
    int unknown12;
    int unknown16;
    short unknown20;
    int unknown24;
    float alpha;                            // 28
    void* timer;                            // 32
    int unknown36[4];
    void* mesh;                             // 52
    int unknown56[4];
    short matrix;                           // 72
    signed char matrixCount;                // 74
};
struct CMaterialManager {
    char unknown0[12524];
    matrix4* matrices;                      // 12524
    char unknown12528[32];
    DeferredRender* deferred;               // 12560
};

extern CGame* _g_Game;
extern CMaterialManager* _g_pMaterialManager;

extern "C" {
const void* Refresh__6CActorCFv(const CActor*);
int FindCollisionFromRay__C16CCollisionOctreeR10CCollisionRC7vector3T2(const CCollisionOctree*, CCollision&, const vector3&, const vector3&);
int DeferredAllocMatrices__16CMaterialManagerFi(CMaterialManager*, int count);              // DeferredAllocMatrices
void DeferredBegin__16CMaterialManagerFPC19CDeferredRenderBasei(CMaterialManager*, const void* renderer, int material);  // DeferredBegin
void DeferredEnd__16CMaterialManagerFv(CMaterialManager*);                        // DeferredEnd
void __ct__5CMeshFv(void*);                                    // __ct__5CMeshFv
void __dt__5CMeshFv(void*, int);                               // __dt__5CMeshFv
const int& max_i___5x_stdFRCiRCi(const int&, const int&);             // x_max
extern const char __vt__14CWaterMeshBase[];                           // table of virtual functions of CWaterMeshBase
}


struct ActorInterest {
    int unknown0;
    float distance;                         // 4
};
struct ActorType {
    int unknown0[20];
    const ActorInterest* interest;          // 80
};
extern "C" vector3 BuildAngles__15CSchizoRotationFRC10quaternion(const quaternion&);

#include "game/game_allocator.hpp"
#include "game/x_string_field.hpp"
#include "game/collision_part.hpp"
struct CCollisionGeometry {
    int unknown0[3];
    CCollisionPart** parts;                 // 12
};
struct CBasicPhysics {
    int unknown0[3];
    float unknown12;
    int unknown16;
    float unknown20;
    float unknown24;
    vector3 velocity;                       // 28
};

extern "C" const vector3 m_ZeroVector__6CActor;

class CActor {
public:
    char unknown0[46];
    unsigned char visible;                  // 46
    char unknown47[3];
    unsigned char viewDirty;                // 50
    char unknown51[13];
    unsigned int flags;                     // 64
    int unknown68;
    vector3 position;                       // 72
    char unknown84[4];
    CLevel* level;                          // 88
    char unknown92[23];
    unsigned char unknown115;
    const char* name;                       // 116
    int unknown120;
    CActor* parent;                         // 124
    char unknown128[36];
    struct CCollisionGeometry* collision;   // 164
    char unknown168[28];
    vector3 previousPosition;               // 196
    char unknown208[36];
    int hasQuaternion;                      // 244
    quaternion turn;                        // 248
    vector3 angles;                         // 264
    struct CBasicPhysics* physics;          // 276
    int unknown280;
    vector3 movement;                       // 284
    char unknown296[32];
    matrix4 world;                          // 328
    char unknown392[132];
    const ActorType* type;                  // 524
    char unknown528[12];
    int collisionMask;                      // 540
    char unknown544[64];
    // 608: table of virtual functions
#define SLOT(n) virtual void Slot##n();
    SLOT(1) SLOT(2) SLOT(3) SLOT(4) SLOT(5) SLOT(6) SLOT(7) SLOT(8) SLOT(9)
    SLOT(10) SLOT(11) SLOT(12) SLOT(13) SLOT(14) SLOT(15) SLOT(16) SLOT(17) SLOT(18) SLOT(19)
    SLOT(20) SLOT(21) SLOT(22) SLOT(23) SLOT(24) SLOT(25) SLOT(26) SLOT(27) SLOT(28) SLOT(29)
    SLOT(30) SLOT(31) SLOT(32) SLOT(33) SLOT(34) SLOT(35) SLOT(36) SLOT(37) SLOT(38) SLOT(39)
    SLOT(40) SLOT(41) SLOT(42) SLOT(43) SLOT(44) SLOT(45) SLOT(46) SLOT(47) SLOT(48) SLOT(49)
    SLOT(50) SLOT(51) SLOT(52) SLOT(53) SLOT(54) SLOT(55) SLOT(56) SLOT(57) SLOT(58) SLOT(59)
    SLOT(60)
    virtual float TimeScale();              // 61
    SLOT(62) SLOT(63) SLOT(64) SLOT(65) SLOT(66) SLOT(67) SLOT(68) SLOT(69)
    SLOT(70) SLOT(71) SLOT(72) SLOT(73) SLOT(74) SLOT(75) SLOT(76) SLOT(77) SLOT(78) SLOT(79)
    SLOT(80) SLOT(81) SLOT(82) SLOT(83) SLOT(84) SLOT(85) SLOT(86) SLOT(87) SLOT(88) SLOT(89)
    SLOT(90) SLOT(91)
    virtual vector3 FollowPosition();       // 92
    SLOT(93) SLOT(94) SLOT(95) SLOT(96)
    virtual void PlaceView(const void* parent);     // 97
    SLOT(98) SLOT(99) SLOT(100) SLOT(101)
    virtual void TurnedByUser();            // 102
    virtual float DesiredYCoordinate(float y, float distance);  // 103

    vector3 Position() const { return position; }
    vector3 Angles() const { return hasQuaternion ? BuildAngles__15CSchizoRotationFRC10quaternion(turn) : angles; }
    const ActorInterest* Interest() const { return type ? type->interest : 0; }
    const vector3& Velocity() const { return physics ? physics->velocity : m_ZeroVector__6CActor; }
    bool IsSet(unsigned int flag) const {
        bool set = true;
        if (!(flags & flag))
            set = false;
        return set;
    }
    bool HasCollision() const {
        bool has = true;
        if (!collision)
            has = false;
        return has;
    }
    bool IsCollidable() const {
        bool collidable = false;
        if (IsSet(128) && visible && HasCollision())
            collidable = true;
        return collidable;
    }
    void ClearFlags(unsigned int mask) { flags &= ~mask; }
    void UpdateView() {
        if (viewDirty) {
            PlaceView(parent ? Refresh__6CActorCFv(parent) : 0);
            viewDirty = 0;
        }
    }
};
// The actor that shows the water.
class CWaterActor : public CActor {
public:
    char unknown612[8];
    float amplitude;                        // 620
    float speed;                            // 624
    float scale;                            // 628
    int detail;                             // 632
    const matrix4& World() {
        UpdateView();
        return world;
    }
};

extern "C" {
int FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
    const CLevel*, CCollision&, const CActor*, int mask, const vector3& from, const vector3& move, float radius);
}

#endif
