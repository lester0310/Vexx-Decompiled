#ifndef GAME_WATER_MESH_FOLLOW_TYPES_HPP
#define GAME_WATER_MESH_FOLLOW_TYPES_HPP
// Declarations that WaterMeshBaseResourceB.cpp, InterestManager.cpp, FreeFollowCameraBehaviorA.cpp share.
// Vexx (GJXP51) - water surface mesh, camera interest manager and free follow camera
// Range: 0x8020D7F0 - 0x80213BB0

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
const int& fn_80225DFC(const int&, const int&);             // x_max
extern const char __vt__14CWaterMeshBase[];                           // table of virtual functions of CWaterMeshBase
extern const char __vt__25CFreeFollowCameraBehavior[];                           // table of virtual functions of CFreeFollowCameraBehavior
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


// ---- Free follow camera ----

// An actor that the camera follows, with the way to do it.
struct ActorToFollowInfo {
    int attenuated;
    int temporary;                          // 4
    int unknown8;
    float weight;                           // 12
    vector3 position;                       // 16
    int removed;                            // 28
};
// List of the actors to follow. The members are calls to the copies in x_std.
class FollowMap {
public:
    struct node {
        node* next;
    };
    struct iterator {
        node* position;
        iterator& operator++() {
            position = position->next;
            return *this;
        }
        bool operator!=(const iterator& other) const { return position != other.position; }
    };
    FollowMap(const x_std::allocator<ActorToFollowInfo>& allocator = x_std::allocator<ActorToFollowInfo>());
    iterator begin();
    iterator end();
    iterator erase(iterator);
    int size() const;
private:
    int words[5];
};

extern "C" void FloatBlend__FffRffi(float current, float target, float& result, float rate, int ticks);    // FloatBlend__FffRffi

// Rays from a camera to a ring of points around what it looks at.
class CTerrainAvoidanceCone {
public:
    const CLevel* level;
    vector3 apex;                           // 4
    vector3 base;                           // 16
    float baseRadius;                       // 28
    float apexRadius;                       // 32
    int againstTerrain;                     // 36
    int unshifted;                          // 40
    int count;                              // 44
    vector3 points[32];                     // 48
    int debug;                              // 432
    int mask;                               // 436
    CTerrainAvoidanceCone();
    void SetDebug(int debug_) { debug = debug_; }
    void SetAxis(vector3 apex_, vector3 base_) {
        apex = apex_;
        base = base_;
    }
};

class CThirdPersonCamera;
class CCameraBehavior : public CActor {
public:
    CCameraBehavior(const char*, const char*, const char*);
};
class CFreeFollowCameraBehavior : public CCameraBehavior {
public:
    char unknown612[8];
    float unknown620;
    float unknown624;
    char unknown628[24];
    float unknown652;
    char unknown656[8];
    int debug;                              // 664
    char unknown668[52];
    vector3 toLookatPoint;                  // 720
    vector3 forward;                        // 732
    float unknown744;
    float unknown748;
    float unknown752;
    float unknown756;
    float yawSpeed;
    float unknown764;
    float unknown768;
    float heightOffset;                     // 772
    int yawWanted;                          // 776
    float desiredYaw;                       // 780
    unsigned int yawFlags;                  // 784
    vector3 previousMovements[10];          // 788
    char unknown908[40];
    int collisionCount;                     // 948
    vector3 lastMovement;                   // 952
    int unknown964;
    CCollision lastCollision;               // 968
    float lookatBlend;                      // 1072
    float desiredLookatBlend;
    float lookatBlendTime;
    int maintainingRelativeVector;          // 1084
    vector3 relativeVector;                 // 1088
    float relativeDistance;                 // 1100
    float unknown1104;
    float unknown1108;
    float relativeTurn;
    float unknown1116;
    float relativeHeight;
    int maintainingLookatVector;            // 1124
    vector3 lookatVector;                   // 1128
    float radius1;                          // 1140
    float radius2;                          // 1144
    float radius3;                          // 1148
    float radius4;                          // 1152
    float desiredRadius1;                   // 1156
    float desiredRadius2;                   // 1160
    float desiredRadius3;                   // 1164
    float desiredRadius4;                   // 1168
    float distanceBelow;                    // 1172
    float distanceAbove;                    // 1176
    float desiredBelow;                     // 1180
    float desiredAbove;                     // 1184
    float overrideBelow;                    // 1188
    float overrideAbove;                    // 1192
    float unknown1196;
    float unknown1200;
    float verticalBlend;                    // 1204
    float desiredVerticalBlend;             // 1208
    CTerrainAvoidanceCone cone;             // 1212
    float occludedTime;                     // 1652
    int unknown1656[5];
    vector3 unknown1676;
    float unknown1688;
    float unknown1692;
    vector3 lookatPrevious;                 // 1696
    vector3 lookatCurrent;                  // 1708
    FollowMap followed;                     // 1720
    vector3 followPull;                     // 1740
    float pullWeight;                       // 1752
    float desiredPullWeight;                // 1756
    float additionalRadius;                 // 1760
    float desiredAdditionalRadius;          // 1764
    int unknown1768;
    float followDistance;                   // 1772
    int fixedHeight;                        // 1776
    vector3 unknown1780;
    vector3 unknown1792;
    float unknown1804;
    int unknown1808;
    float unknown1812;
    float unknown1816;

    CFreeFollowCameraBehavior(const char*, const char*, const char*);
    virtual void Slot1();
    const CActor* CameraFocusActor() const;
    void ZeroRelativeVector() {
        maintainingRelativeVector = 0;
        relativeVector.SetZero();
    }
    void ZeroLookatVector() {
        maintainingLookatVector = 0;
        lookatVector.SetZero();
    }
    float Radius1() const { return radius1 + additionalRadius + unknown1816; }
    // Turn and height from the user while the camera keeps a vector to the focus actor.
    void UpdateDesiredTurn() {
        float target = 0.0f;
        float rate = 0.02f;
        if (unknown748 != 0.0f && unknown1108 != 0.0f) {
            target = unknown748 * (unknown1108 * 0.0174532924f);
            rate = 0.2f;
        }
        FloatBlend__FffRffi(relativeTurn, target, relativeTurn, rate, 1);
    }
    void UpdateDesiredYOffset() {
        float target = 0.0f;
        if (unknown752 != 0.0f && unknown1116 != 0.0f)
            target = -unknown752 * unknown1116;
        FloatBlend__FffRffi(relativeHeight, target, relativeHeight, 0.1f, 1);
    }
    float Distance() const { return unknown744; }
    void CalculateCommonDeltas();
    void UpdatePositionVerticalBlendSpeed();
    void MarkActorsToBeEnded();
    void RemoveEndedActorsToKeepInView();
    void UpdateActorsToKeepInViewPositions();
    void BlendActorPullWeightTowardDesired() { FloatBlend__FffRffi(pullWeight, desiredPullWeight, pullWeight, 0.1f, 1); }
    void BlendAdditionalRadiusTowardsDesired() { FloatBlend__FffRffi(additionalRadius, desiredAdditionalRadius, additionalRadius, 0.1f, 1); }
    void CalculateDesiredAdditionalRadius();
    void CalculateCurrentFinalLookatPosition();
    void AdvanceRadii() {
        FloatBlend__FffRffi(radius1, desiredRadius1, radius1, 0.1f, 1);
        FloatBlend__FffRffi(radius2, desiredRadius2, radius2, 0.1f, 1);
        FloatBlend__FffRffi(radius3, desiredRadius3, radius3, 0.1f, 1);
        FloatBlend__FffRffi(radius4, desiredRadius4, radius4, 0.1f, 1);
    }
    void AdvanceVerticalDifferenceRangeExtents() {
        float below = desiredBelow;
        if (overrideBelow != -1.0f)
            below = overrideBelow;
        float above = desiredAbove;
        if (overrideAbove != -1.0f)
            above = overrideAbove;
        FloatBlend__FffRffi(distanceBelow, below, distanceBelow, 0.1f, 1);
        FloatBlend__FffRffi(distanceAbove, above, distanceAbove, 0.1f, 1);
    }
    float DesiredDistanceFromFollowPoint(float distance) const;
    bool IsWithinRadius1(float distance) const { return distance < Radius1(); }
    float Radius4() const { return radius4 + additionalRadius + unknown1816; }
};

// The camera of a player.
class CThirdPersonCamera : public CActor {
public:
    char unknown612[744];
    vector3 lookatPoint;                    // 1356
    char unknown1368[108];
    unsigned int cameraFlags;               // 1476
    char unknown1480[240];
    int unknown1720;
    char unknown1724[60];
    safe_ptr<CActor> focusActor;            // 1784
    char unknown1796[16];
    unsigned int unknown1812;
    int locked;                             // 1816
    vector3 LookatPoint() const { return lookatPoint; }
    bool CanTurn() const {
        bool result = false;
        if (unknown1720 <= 0 || (cameraFlags & 32))
            result = true;
        return result;
    }
    bool IsLocked() const {
        bool result = true;
        if (!locked)
            result = false;
        return result;
    }
};

extern "C" {
int x_sprintf__FPcPCce(char* out, const char* format, ...);
CThirdPersonCamera* GetThirdPersonCamera__15CCameraBehaviorCFv(const CActor*);     // GetThirdPersonCamera__15CCameraBehaviorCFv
CThirdPersonCamera* Camera__15CCameraBehaviorCFv(const CActor*);     // Camera__15CCameraBehaviorCFv
vector3 LinearVector3Blend__FRC7vector3RC7vector3fi(const vector3& current, const vector3& target, float rate, int ticks);  // LinearVector3Blend
CActor* Actor__72CActorInfoList_6CActor_Q225CFreeFollowCameraBehavior17ActorToFollowInfo_FRCQ35x_std196list_Q25x_std74pair_17safe_ptr_6CActor__Q225CFreeFollowCameraBehavior17ActorToFollowInfo__Q25x_std95allocator_Q25x_std74pair_17safe_ptr_6CActor__Q225CFreeFollowCameraBehavior17ActorToFollowInfo___8iterator(const FollowMap::iterator&);    // Actor
ActorToFollowInfo* FollowInfo(const FollowMap::iterator&);
extern const char __vt__25CFreeFollowCameraBehavior[];
float Radius2__25CFreeFollowCameraBehaviorCFv(const CFreeFollowCameraBehavior*);
float Radius3__25CFreeFollowCameraBehaviorCFv(const CFreeFollowCameraBehavior*);
}


inline const CActor* CFreeFollowCameraBehavior::CameraFocusActor() const {
    const CActor* focus = 0;
    if (Camera__15CCameraBehaviorCFv(this))
        focus = GetThirdPersonCamera__15CCameraBehaviorCFv(this)->focusActor;
    return focus;
}
inline float CFreeFollowCameraBehavior::DesiredDistanceFromFollowPoint(float distance) const {
    if (distance < Radius2__25CFreeFollowCameraBehaviorCFv(this))
        return Radius2__25CFreeFollowCameraBehaviorCFv(this);
    if (distance < Radius3__25CFreeFollowCameraBehaviorCFv(this))
        return distance;
    return Radius3__25CFreeFollowCameraBehaviorCFv(this);
}

extern "C" {
vector3 RotateAboutPosition__15CCameraBehaviorCFRC7vector3RC7vector3RCf(const CActor*, const vector3& position, const vector3& pivot, const float& angle);  // RotateAboutPosition
extern const vector3 m_ZeroVector__6CActor;
void NormalizedScreenCoordinates(const CActor* camera, const vector3& point, float* x, float* y, float width, float height);
}
class CDebugI;

extern "C" {
float FloatCosBlend__Fffff(float a, float b, float x, float end);    // FloatCosBlend
void PrintToScreen(CDebugI&, float x, float y, const char* format, ...);
void AddPositionToCamera__15CCameraBehaviorFRC7vector3Q214CBlendedCamera17ePositionPriorityiPc(CCameraBehavior*, const vector3& position, int priority, int, const char* name);   // AddPositionToCamera
void AddLookAtPosition__14CBlendedCameraFRC7vector3fQ214CBlendedCamera17ePositionPriorityiPCc(CActor* camera, const vector3& point, float weight, int priority, int, const char* name);
const char* fs__FPCce(const char* format, ...);
vector3 DesiredLookatMaintainingRelativeVector__25CFreeFollowCameraBehaviorFv(CFreeFollowCameraBehavior*);    // DesiredLookatMaintainingRelativeVector
}


inline void CFreeFollowCameraBehavior::MarkActorsToBeEnded() {
    if (followed.size()) {
        for (FollowMap::iterator it = followed.begin(); it != followed.end(); ++it) {
            ActorToFollowInfo* info = FollowInfo(it);
            if (!Actor__72CActorInfoList_6CActor_Q225CFreeFollowCameraBehavior17ActorToFollowInfo_FRCQ35x_std196list_Q25x_std74pair_17safe_ptr_6CActor__Q225CFreeFollowCameraBehavior17ActorToFollowInfo__Q25x_std95allocator_Q25x_std74pair_17safe_ptr_6CActor__Q225CFreeFollowCameraBehavior17ActorToFollowInfo___8iterator(it))
                info->removed = 1;
        }
    }
}
inline void CFreeFollowCameraBehavior::RemoveEndedActorsToKeepInView() {
    if (followed.size()) {
        for (FollowMap::iterator it = followed.begin(); it != followed.end();) {
            ActorToFollowInfo* info = FollowInfo(it);
            bool ended = info->removed && info->weight == 0.0f;
            if (ended)
                it = followed.erase(it);
            else
                ++it;
        }
    }
}
inline void CFreeFollowCameraBehavior::UpdateActorsToKeepInViewPositions() {
    for (FollowMap::iterator it = followed.begin(); it != followed.end(); ++it) {
        ActorToFollowInfo* info = FollowInfo(it);
        if (!info->removed) {
            CActor* actor = Actor__72CActorInfoList_6CActor_Q225CFreeFollowCameraBehavior17ActorToFollowInfo_FRCQ35x_std196list_Q25x_std74pair_17safe_ptr_6CActor__Q225CFreeFollowCameraBehavior17ActorToFollowInfo__Q25x_std95allocator_Q25x_std74pair_17safe_ptr_6CActor__Q225CFreeFollowCameraBehavior17ActorToFollowInfo___8iterator(it);
            if (actor)
                info->position = actor->FollowPosition();
        }
    }
}
inline void CFreeFollowCameraBehavior::CalculateDesiredAdditionalRadius() {
    if (followed.size()) {
        vector3 offset = lookatCurrent;
        offset -= lookatPrevious;
        desiredAdditionalRadius = offset.Length();
        desiredAdditionalRadius += 2.0f * Absolute(offset.y);
    } else {
        desiredAdditionalRadius = 0.0f;
    }
}
inline void CFreeFollowCameraBehavior::CalculateCurrentFinalLookatPosition() {
    if (maintainingLookatVector) {
        lookatCurrent = DesiredLookatMaintainingRelativeVector__25CFreeFollowCameraBehaviorFv(this);
    } else {
        lookatCurrent = lookatPrevious;
        lookatCurrent += followPull;
    }
}

#endif
