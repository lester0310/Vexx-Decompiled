#ifndef GAME_CAMERA_BEHAVIORS_HPP
#define GAME_CAMERA_BEHAVIORS_HPP

#include "game/cosine_interpolation.hpp"

// Shared by the small camera behaviors of span 5. Class and function names are from the PS2 build; member names are
// descriptive, and a function without a PS2 name keeps its address.

extern "C" {
float x_sqrt__Ff(float);
float x_atan2__Fff(float, float);
}

extern "C" float x_1oversqrt__Ff(float);

struct vector3 {
    float x, y, z;

    vector3() {}
    vector3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    void Set(float x_, float y_, float z_) {
        x = x_;
        y = y_;
        z = z_;
    }
    void SetAll(float value) { x = y = z = value; }
    void Clear() {
        x = 0.0f;
        y = 0.0f;
        z = 0.0f;
    }
    float Heading() const { return x_atan2__Fff(x, z); }
    float Pitch() const {
        float horizontal = x_sqrt__Ff(x * x + z * z);
        return x_atan2__Fff(y, horizontal);
    }
    float LengthSquared() const { return x * x + y * y + z * z; }
    float Length() const { return x_sqrt__Ff(LengthSquared()); }
    vector3& operator*=(float s) {
        x *= s;
        y *= s;
        z *= s;
        return *this;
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
    // Scales to a given length; a zero vector stays zero.
    vector3& SetLength(float length) {
        float current = Length();
        float scale = current > 0.0f ? length / current : 0.0f;
        return *this *= scale;
    }
    vector3& operator/=(float divisor) { return *this *= 1.0f / divisor; }
    vector3& operator-=(const vector3& v) {
        x -= v.x;
        y -= v.y;
        z -= v.z;
        return *this;
    }
    void RotateY(float sine, float cosine) {
        float oldX = x, oldZ = z;
        x = cosine * oldX + sine * oldZ;
        z = cosine * oldZ - sine * oldX;
    }
    vector3& operator+=(const vector3& v) {
        x += v.x;
        y += v.y;
        z += v.z;
        return *this;
    }
};

struct TypeInfo {
    const TypeInfo* m_base;
    int words[3];
};

class CActor;
class CTextFileParser;
class CPathFollower;

// The actors of a level, linked
struct CLevelActors {
    CActor* m_first; // 0
    int m_word4;
    int m_count; // 8
};

class CLevel {
public:
    char pad0[52];
    vector3 m_gravity;      // 52
    char pad64[108];
    CLevelActors* m_actors; // 172
    char pad176[32];
    void* m_paths;           // 208
    char pad212[180];
    int m_updateNumber; // 392

    int PlayerCount() const __asm__("PlayerCount__6CLevelCFv");
    CActor* Player(int number) const __asm__("Player__6CLevelCFi");
};

class CActorList {
public:
    bool IsEmpty() const { return m_last <= m_first; }

    int m_allocator;
    CActor** m_first; // 4
    CActor** m_last;  // 8
};

extern "C" {
extern const TypeInfo lbl_802A6460; // CThirdPersonCamera
int dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(
    const TypeInfo* wanted, const TypeInfo* base);
}

extern "C" const void* Refresh__6CActorCFv(const CActor* self);

struct ActorPtr {
    void* links[3];

    operator CActor*() const __asm__("__opP6CActor__Ct8safe_ptr1Z6CActor");
};

struct quaternion {
    float x, y, z, w;

    quaternion() {}
    quaternion(const vector3& angles) {
        x = 0.0f;
        y = 0.0f;
        z = 0.0f;
        w = 1.0f;
        SetAngles(angles);
    }
    void SetAngles(const vector3& angles) __asm__("__ct__10quaternionFRC7radian3");
};
// A rotation as angles or as a quaternion
struct CSchizoRotation {
    static vector3 BuildAngles(const quaternion& rotation) __asm__("BuildAngles__15CSchizoRotationFRC10quaternion");
    vector3 Angles() const {
        if (m_isQuaternion)
            return BuildAngles(m_quaternion);
        return m_angles;
    }
    quaternion Quaternion() const {
        if (m_isQuaternion)
            return m_quaternion;
        return quaternion(m_angles);
    }
    void MakeAngles() {
        if (m_isQuaternion) {
            m_isQuaternion = 0;
            m_angles = BuildAngles(m_quaternion);
        }
    }

    int m_isQuaternion;      // 0
    quaternion m_quaternion; // 4
    vector3 m_angles;        // 20
};
// Other actors that belong to an actor
struct CAssociates {
    char pad0[28];
    CActor* m_nextPassenger;  // 28
    CActor* m_firstPassenger; // 32
    ActorPtr m_owner; // 36
};

class CActor {
public:
    vector3 WorldDirection(const vector3& direction) const __asm__("WorldDirection__6CActorCFRC7vector3");
    void SetPosition(const vector3& position) __asm__("SetPosition__6CActorFRC7vector3");
    const vector3& Position() const { return m_position; }
    vector3 CopyOfPosition() const { return m_position; }

    vector3 ForwardInWorld() const __asm__("ForwardInWorld__6CActorCFv");
    void AddPhysics() __asm__("AddPhysics__6CActorFv");
    vector3 UnscaledWorldDirection(const vector3& direction) const __asm__("UnscaledWorldDirection__6CActorCFRC7vector3");
    vector3 Angles() const { return m_rotation.Angles(); }
    vector3& EditAngles() {
        m_isMatrixOld |= 2;
        m_rotation.MakeAngles();
        return m_rotation.m_angles;
    }
    void GetHotPoint(int number, struct matrix4& matrix) const __asm__("GetHotPoint__6CActorCFiR7matrix4");
    void SetGravityEffect(float effect) __asm__("SetGravityEffect__6CActorf");
    float GravityEffect() const;
    const vector3& Velocity() const;
    quaternion Rotation() const { return m_rotation.Quaternion(); }
    void SetRotation(const quaternion& rotation) __asm__("SetRotation__6CActorFRC10quaternion");
    int Move(const vector3& step, struct CCollision& collision, struct CCollisionResponse& response, void* space)
        __asm__("Move__6CActorFRC7vector3R10CCollisionR18CCollisionResponseP18CCollisionSubspace");
    void Turn(const quaternion* rotation, const vector3* angles, void* space, int, struct CCollision* collision, int*)
        __asm__("Turn__6CActorFPC10quaternionPC7radian3P18CCollisionSubspaceiP10CCollisionPi");
    void Scale(const vector3& scale, int, struct CCollision* collision) __asm__("Scale__6CActorFRC7vector3iP10CCollision");
    vector3& EditVelocity();
    vector3 LocalPosition(const vector3& position) const __asm__("LocalPosition__6CActorCFRC7vector3");
    vector3 LocalDirection(const vector3& direction) const __asm__("LocalDirection__6CActorCFRC7vector3");
    void Release() __asm__("Release__6CActorFv");
    void AddPublicSetting(int setting) __asm__("AddPublicSetting__6CActorFQ26CActor17PublicSettingType");
    void RemovePublicSetting(int setting) __asm__("RemovePublicSetting__6CActorFQ26CActor17PublicSettingType");
    int HasKind(unsigned int kind) const { return (m_kinds & kind) != 0; }
    int HasPublicSetting(int setting) const { return (m_viewFlags & setting) != 0; }
    float Mass() const;
    CActor* FirstPassenger() const { return m_associates ? m_associates->m_firstPassenger : 0; }
    CActor* NextPassenger() const { return m_associates ? m_associates->m_nextPassenger : 0; }
    CActor* Owner() const { return m_associates ? static_cast<CActor*>(m_associates->m_owner) : 0; }
    bool HasNoMotion() const;
    CPathFollower* PathFollower() const;
    CPathFollower* NestedPathFollower() const;
    // Four spellings of one accessor; the compiled code tells them apart.
    CPathFollower* CheckedPathFollower() const;
    CPathFollower* NestedCheckedPathFollower() const;

    char pad0[41];
    unsigned char m_kindByte;    // 41
    char pad42[4];
    unsigned char m_isSolid;     // 46
    char pad47[2];
    unsigned char m_isOn;        // 49
    unsigned char m_isMatrixOld; // 50
    char pad51[1];
    unsigned int m_kinds;        // 52
    char pad56[8];
    unsigned int m_viewFlags;    // 64
    int m_actorFlags;            // 68
    vector3 m_position;          // 72
    float m_radius;              // 84
    CLevel* m_level;             // 88
    char pad92[32];
    CActor* m_parent;            // 124
    char pad128[20];
    vector3 m_scale;             // 148
    char pad160[4];
    struct CActorCollision* m_collision; // 164
    vector3 m_center;            // 168
    char pad180[28];
    vector3 m_lastVelocity;      // 208
    char pad220[24];
    CSchizoRotation m_rotation;  // 244
    struct CPhysics* m_physics;  // 276
    char pad280[4];
    vector3 m_move;              // 284: for the next update
    char pad296[180];
    CActorList* m_children;      // 476
    char pad480[40];
    CAssociates* m_associates;   // 520
    struct CMotion* m_motion;    // 524
    char pad528[12];
    int m_collisionMask;         // 540
    char pad544[64];
    // 608: table of virtual functions
#define SLOT(n) virtual void Slot##n();
#define SLOTS(n) SLOT(n##0) SLOT(n##1) SLOT(n##2) SLOT(n##3) SLOT(n##4) SLOT(n##5) SLOT(n##6) SLOT(n##7) SLOT(n##8) SLOT(n##9)
    virtual const TypeInfo* Type() const;
    SLOT(2) SLOT(3) SLOT(4) SLOT(5) SLOT(6) SLOT(7) SLOT(8) SLOT(9)
    SLOTS(1)
    SLOT(20) SLOT(21) SLOT(22) SLOT(23) SLOT(24)
    virtual void Slot25(void*);
    virtual void Slot26(int);
    SLOT(27) SLOT(28) SLOT(29)
    SLOTS(3) SLOTS(4) SLOTS(5)
    SLOT(60)
    virtual float Slot61() const;
    SLOT(62) SLOT(63) SLOT(64) SLOT(65) SLOT(66) SLOT(67) SLOT(68) SLOT(69)
    SLOTS(7) SLOTS(8)
    SLOT(90) SLOT(91)
    virtual vector3 FollowPosition() const;
    SLOT(93) SLOT(94) SLOT(95) SLOT(96)
    virtual void UpdateMatrix(const void* parentMatrix); // 97
    SLOT(98)
    virtual int Slot99() const;
    virtual int Slot100() const;
#undef SLOTS
#undef SLOT
};

struct CPhysics {
    char pad0[4];
    float m_mass;       // 4
    char pad8[4];
    float m_value12;    // 12
    float m_value16;    // 16
    float m_value20;    // 20
    float m_value24;    // 24
    vector3 m_velocity; // 28
    vector3 m_vector40; // 40
};

inline float CActor::Mass() const { return m_physics ? m_physics->m_mass : 0.0f; }
inline float CActor::GravityEffect() const { return m_physics ? m_physics->m_value12 : 0.0f; }
extern "C" const vector3 m_ZeroVector__6CActor;
inline const vector3& CActor::Velocity() const { return m_physics ? m_physics->m_velocity : m_ZeroVector__6CActor; }
inline vector3& CActor::EditVelocity() {
    if (!m_physics)
        AddPhysics();
    return m_physics->m_velocity;
}

struct CMotion {
    char pad0[36];
    CPathFollower* m_follower; // 36
    CPathFollower* Follower() const { return m_follower; }
};
inline bool CActor::HasNoMotion() const { return m_motion == 0; }
inline CPathFollower* CActor::PathFollower() const { return m_motion ? m_motion->m_follower : 0; }
inline CPathFollower* CActor::NestedPathFollower() const { return m_motion ? m_motion->Follower() : 0; }
inline CPathFollower* CActor::CheckedPathFollower() const { return HasNoMotion() ? 0 : m_motion->m_follower; }
inline CPathFollower* CActor::NestedCheckedPathFollower() const { return HasNoMotion() ? 0 : m_motion->Follower(); }

// A wanted position or look-at point of the camera
struct CCameraPoint {
    CCameraPoint(vector3 position, float weight, int priority) {
        m_position = position;
        m_weight = weight;
        m_priority = priority;
    }

    vector3 m_position; // 0
    int m_priority;     // 12
    float m_weight;     // 16
    float m_total;      // 20: weight for this update
    char m_name[12];    // 24
};

struct CCameraPoints {
    struct Allocator {
        Allocator() {}
    };
    CCameraPoints() {}
    CCameraPoints(const Allocator& allocator) __asm__("fn_802473E8");
    void reserve(int size) __asm__("reserve__Q25x_std108vector_Q214CBlendedCamera19CCameraBlendedPoint_Q25x_std50allocator_Q214CBlendedCamera19CCameraBlendedPoint__FUi");
    void clear() __asm__("fn_80247214");
    void push_back(const CCameraPoint& point) __asm__("push_back__Q25x_std108vector_Q214CBlendedCamera19CCameraBlendedPoint_Q25x_std50allocator_Q214CBlendedCamera19CCameraBlendedPoint__FRCQ214CBlendedCamera19CCameraBlendedPoint");
    int size() const { return m_last - m_first; }
    CCameraPoint& operator[](unsigned int i) { return m_first[i]; }
    const CCameraPoint& operator[](unsigned int i) const { return m_first[i]; }

    Allocator m_allocator;
    CCameraPoint* m_first; // 4
    CCameraPoint* m_last;  // 8
    CCameraPoint* m_end;   // 12
};

class CBlendedCamera : public CActor {
public:
    virtual void Slot101();

    void AddPosition(const vector3& position, float weight, int priority, int, const char* name) __asm__("AddPosition__14CBlendedCameraFRC7vector3fQ214CBlendedCamera17ePositionPriorityiPc");
    void BlendPosition(int priority, float weight) __asm__("SetPriorityAttenuation__14CBlendedCameraFQ214CBlendedCamera17ePositionPriorityf");
    void AddLookAt(const vector3& position, float weight, int priority, int, const char* name) __asm__("AddLookAtPosition__14CBlendedCameraFRC7vector3fQ214CBlendedCamera17ePositionPriorityiPCc");
    void BlendLookAt(int priority, float weight) __asm__("SetLookAtPriorityAttenuation__14CBlendedCameraFQ214CBlendedCamera17ePositionPriorityf");
    vector3 LookAtPosition() const { return m_lookAt; }

    // The view, with a current matrix
    void* View() {
        if (m_isMatrixOld) {
            UpdateMatrix(m_parent ? Refresh__6CActorCFv(m_parent) : 0);
            m_isMatrixOld = 0;
        }
        return m_view;
    }
    int HasFlag(int flag) const { return m_flags & flag; }
    bool IsLookAtFrozen() const {
        bool result = false;
        if ((m_flags & 1) && m_isLookAtFrozen)
            result = true;
        return result;
    }
    // Only a firm wish can be ignored.
    bool Ignores(int isFirm) const {
        bool result = false;
        if ((m_flags & 32) && isFirm)
            result = true;
        return result;
    }

    char pad612[4];
    char m_view[616];                 // 616
    vector3 m_previousPosition;       // 1232
    vector3 m_previousLookAt;         // 1244
    vector3 m_lookAtVelocity;         // 1256
    float m_updateTime;               // 1268: length of the last update
    vector3 m_lookAtSteps[3];         // 1272: the last steps of the look-at point
    vector3 m_lastLookAt;             // 1308: before smoothing
    float m_softLookAtTime;           // 1320
    CCameraPoints m_positions;        // 1324
    CCameraPoints m_lookAts;          // 1340
    vector3 m_lookAt;                 // 1356
    int m_isLookAtFrozen;             // 1368: together with flag 1
    float m_positionWeights[3];       // 1372: by priority
    float m_lookAtWeights[3];         // 1384: by priority
    int m_hasNewPosition;             // 1396
    int m_hadNewPosition;             // 1400
    int m_hasNewLookAt;               // 1404
    int m_hadNewLookAt;               // 1408
    int m_hasForcedPosition;          // 1412
    int m_hasForcedLookAt;            // 1416
    int m_userControl;                // 1420
    int m_value1424;                  // 1424
    float m_yaw;                      // 1428
    CCosineInterpolation m_yawBlend;  // 1432
    CCosineInterpolation m_fovBlend;  // 1452
    float m_defaultFov;               // 1472
    int m_flags;                      // 1476
    char pad1480[240];
    int m_controlTime;                // 1720
    vector3 m_velocity;               // 1724: of the spring
    float m_stiffness;                // 1736
    float m_damping;                  // 1740
    int m_value1744;                  // 1744
    vector3 m_motion;                 // 1748: of the last update
    char pad1760[12];
    vector3 m_lastTarget;             // 1772
    ActorPtr m_focusActor;  // 1784
};

class CCameraBehavior : public CActor {
public:
    virtual int Slot101() const;
    virtual int Slot102() const;

    void Update(float dt) __asm__("Update__15CCameraBehaviorFf");
    void Setup() __asm__("Setup__15CCameraBehaviorFv");
    void Activate() __asm__("TurnOn__15CCameraBehaviorFv");
    CBlendedCamera* Camera() const __asm__("Camera__15CCameraBehaviorCFv");
    CBlendedCamera* ThirdPersonCamera() const __asm__("GetThirdPersonCamera__15CCameraBehaviorCFv");
    bool HasSuggestedPosition() const __asm__("ShouldGenerateSuggestedPosition__15CCameraBehaviorFv");
    vector3 SuggestedPosition() const;
    void SuggestPosition(const vector3& position, int priority, int, const char* name) __asm__("AddPositionToCamera__15CCameraBehaviorFRC7vector3Q214CBlendedCamera17ePositionPriorityiPc");

    float Weight() const { return Slot61() * m_weight; }

    // The countdown to turn on again runs or starts soon.
    bool IsWaiting() const { return m_startsCountdown || m_countdown > 0.0f; }

    char pad612[4];
    float m_maxStrength;            // 616
    float m_timeToReachMaxStrength; // 620
    float m_timeToTurnOff;          // 624
    CCosineInterpolation m_blend;   // 628: of the strength
    float m_strength;               // 648
    float m_weight;                 // 652
    int m_affectsTarget;            // 656
    int m_updateNumber;             // 660
    int m_isShown;                  // 664
    float m_value668;               // 668
    vector3 m_lastPosition;         // 672: of the camera
    int m_flags;                    // 684
    int m_startsCountdown;          // 688
    float m_countdown;              // 692
    float m_turnBackOnTime;         // 696
    float m_horizontalOffset;       // 700
    float m_verticalOffset;         // 704
    int m_preventsUserControl;      // 708
    int m_hasCinematicPriority;     // 712
    int m_collidesWhileActive;      // 716
};

extern "C" {
extern const void* const __vt__15CCameraBehavior[]; // virtual functions of CCameraBehavior
void* __nw__FUi(unsigned int size);
void __dt__6CActorFv(void* self, int flags);
void* __ct__15CCameraBehaviorFPCcPCcPCc(void* self, const char* a, const char* b, const char* c); // CCameraBehavior::CCameraBehavior
int ParseProperty__15CCameraBehaviorFR15CTextFileParser(void* self, CTextFileParser* parser);                      // CCameraBehavior::ParseProperty
int GetProperty__15CTextFileParserFPvPC9CProperty(CTextFileParser* parser, void* object, const void* properties);
}

inline void SetVirtualFunctions(CActor* actor, const void* const* table) {
    *reinterpret_cast<const void* const**>(reinterpret_cast<char*>(actor) + 608) = table;
}

#endif
