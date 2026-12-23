#ifndef GAME_CAMERA_BEHAVIORS_HPP
#define GAME_CAMERA_BEHAVIORS_HPP

#include "game/cosine_interpolation.hpp"

// Shared by the small camera behaviors of span 5. Class and function names are from the PS2 build; member names are
// descriptive, and a function without a PS2 name keeps its address.

extern "C" {
float x_sqrt__Ff(float);
float x_atan2__Fff(float, float);
}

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
    float Heading() const { return x_atan2__Fff(x, z); }
    float LengthSquared() const { return x * x + y * y + z * z; }
    float Length() const { return x_sqrt__Ff(LengthSquared()); }
    vector3& operator*=(float s) {
        x *= s;
        y *= s;
        z *= s;
        return *this;
    }
    // Scales to a given length; a zero vector stays zero.
    vector3& SetLength(float length) {
        float current = Length();
        float scale = current > 0.0f ? length / current : 0.0f;
        return *this *= scale;
    }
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

class CLevel {
public:
    char pad0[392];
    int m_updateNumber; // 392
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

struct ActorPtr {
    void* links[3];

    operator CActor*() const __asm__("__opP6CActor__Ct8safe_ptr1Z6CActor");
};

class CActor {
public:
    vector3 WorldDirection(const vector3& direction) const __asm__("WorldDirection__6CActorCFRC7vector3");
    void SetPosition(const vector3& position) __asm__("SetPosition__6CActorFRC7vector3");
    const vector3& Position() const { return m_position; }
    vector3 CopyOfPosition() const { return m_position; }

    vector3 ForwardInWorld() const __asm__("ForwardInWorld__6CActorCFv");
    void AddPhysics() __asm__("AddPhysics__6CActorFv");
    bool HasNoMotion() const;
    CPathFollower* PathFollower() const;
    CPathFollower* NestedPathFollower() const;
    // Four spellings of one accessor; the compiled code tells them apart.
    CPathFollower* CheckedPathFollower() const;
    CPathFollower* NestedCheckedPathFollower() const;

    char pad0[41];
    unsigned char m_kindByte;    // 41
    char pad42[7];
    unsigned char m_isOn;        // 49
    char pad50[18];
    int m_actorFlags;            // 68
    vector3 m_position;          // 72
    char pad84[4];
    CLevel* m_level;             // 88
    char pad92[56];
    float m_radius;              // 148
    char pad152[124];
    struct CPhysics* m_physics;  // 276
    char pad280[196];
    CActorList* m_children;      // 476
    char pad480[44];
    struct CMotion* m_motion;    // 524
    char pad528[80];
    // 608: table of virtual functions
#define SLOT(n) virtual void Slot##n();
#define SLOTS(n) SLOT(n##0) SLOT(n##1) SLOT(n##2) SLOT(n##3) SLOT(n##4) SLOT(n##5) SLOT(n##6) SLOT(n##7) SLOT(n##8) SLOT(n##9)
    virtual const TypeInfo* Type() const;
    SLOT(2) SLOT(3) SLOT(4) SLOT(5) SLOT(6) SLOT(7) SLOT(8) SLOT(9)
    SLOTS(1)
    SLOT(20) SLOT(21) SLOT(22) SLOT(23) SLOT(24) SLOT(25)
    virtual void Slot26(int);
    SLOT(27) SLOT(28) SLOT(29)
    SLOTS(3) SLOTS(4) SLOTS(5)
    SLOT(60)
    virtual float Slot61() const;
    SLOT(62) SLOT(63) SLOT(64) SLOT(65) SLOT(66) SLOT(67) SLOT(68) SLOT(69)
    SLOTS(7) SLOTS(8)
    SLOT(90) SLOT(91)
    virtual vector3 FollowPosition() const;
    SLOT(93) SLOT(94) SLOT(95) SLOT(96) SLOT(97) SLOT(98)
    virtual int Slot99() const;
    virtual int Slot100() const;
#undef SLOTS
#undef SLOT
};

struct CPhysics {
    char pad0[28];
    vector3 m_velocity; // 28
};

class CBasePath;
class CPathFollower {
public:
    void GetNextPosition(float dt, vector3* position, void* rotation, vector3* velocity)
        __asm__("GetNextPosition__13CPathFollowerCFfP7vector3P10quaternionP7vector3");
    void Unitize() __asm__("Unitize__9CBasePathFv");

    CBasePath* m_path;  // 0
    char pad4[31];
    unsigned char m_isActive; // 35
    char pad36[16];
    // 52: table of virtual functions
    virtual void Slot1();
    virtual void Slot2();
    virtual void Start();                  // 3
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
};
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

class CBlendedCamera : public CActor {
public:
    void AddPosition(const vector3& position, float weight, int priority, int, const char* name) __asm__("fn_80115514");
    void BlendPosition(int priority, float weight) __asm__("fn_8011575C");
    void AddLookAt(const vector3& position, float weight, int priority, int, const char* name) __asm__("fn_801155F8");
    void BlendLookAt(int priority, float weight) __asm__("fn_801157D4");
    vector3 LookAtPosition() const { return m_lookAt; }

    char pad612[744];
    vector3 m_lookAt;       // 1356
    char pad1368[52];
    int m_userControl;      // 1420
    char pad1424[52];
    int m_flags;            // 1476
    char pad1480[240];
    int m_controlTime;      // 1720
    char pad1724[60];
    ActorPtr m_focusActor;  // 1784
};

class CCameraBehavior : public CActor {
public:
    void Update(float dt) __asm__("fn_8011657C");
    void Setup() __asm__("Setup__15CCameraBehaviorFv");
    void Activate() __asm__("fn_80116BB0");
    CBlendedCamera* Camera() const __asm__("fn_80116DA4");
    CBlendedCamera* ThirdPersonCamera() const __asm__("fn_80115E50");
    bool HasSuggestedPosition() const __asm__("fn_80116E4C");
    vector3 SuggestedPosition() const;
    void SuggestPosition(const vector3& position, int priority, int, const char* name) __asm__("fn_801162D0");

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
extern const void* const lbl_802AFC40[]; // virtual functions of CCameraBehavior
void* __nw__FUi(unsigned int size);
void __dt__6CActorFv(void* self, int flags);
void* fn_80116A0C(void* self, const char* a, const char* b, const char* c); // CCameraBehavior::CCameraBehavior
int fn_80116B48(void* self, CTextFileParser* parser);                      // CCameraBehavior::ParseProperty
int GetProperty__15CTextFileParserFPvPC9CProperty(CTextFileParser* parser, void* object, const void* properties);
}

inline void SetVirtualFunctions(CActor* actor, const void* const* table) {
    *reinterpret_cast<const void* const**>(reinterpret_cast<char*>(actor) + 608) = table;
}

#endif
