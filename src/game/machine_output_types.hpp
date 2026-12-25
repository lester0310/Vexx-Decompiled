#ifndef GAME_MACHINE_OUTPUT_TYPES_HPP
#define GAME_MACHINE_OUTPUT_TYPES_HPP

// What the output channels of a machine part read and write: parts of an actor, of its level and of the game.
// Class and function names are from the PS2 build; member names are descriptive.
#include "game/actor_motion_math.hpp"
#include "game/game_allocator.hpp"

struct fcolor3 {
    float r, g, b;

    fcolor3() {}
    fcolor3(const fcolor3& c) : r(c.r), g(c.g), b(c.b) {}
    void SetAll(float value) {
        r = value;
        g = value;
        b = value;
    }
};

template <class T>
class PartPtr {
public:
    bool IsNull() const { return m_object == 0; }
    T* Get() const { return m_object; }
    T* operator->() const { return m_object; }

private:
    T* m_object;
};

// The movement of an actor under forces
struct CPhysics {
    char pad0[28];
    vector3 m_velocity; // 28
};
struct CAngularPhysics {
    char pad0[64];
    vector3 m_velocity; // 64: radians per second
};
struct CActorHealth {
    int word0;
    float m_health; // 4
};

// How long an actor takes to turn once around each axis, in seconds; 0 when it does not spin
struct CSpinPeriods {
    float x, y, z;
};
struct CActorSpecialties {
    CSpinPeriods* AddSpinPeriods() __asm__("AddSpinPeriods__17CActorSpecialtiesFv");
    CSpinPeriods& EditSpinPeriods() {
        if (!m_spinPeriods)
            AddSpinPeriods();
        return *m_spinPeriods;
    }

    int word0;
    CSpinPeriods* m_spinPeriods; // 4
};

class CSounds {
public:
    float GetVolume(int sound) const __asm__("GetVolume__7CSoundsCFi");
    float GetPitch(int sound) const __asm__("GetPitch__7CSoundsCFi");
    int ChangeVolume(int sound, float volume, float time, int) __asm__("ChangeVolume__7CSoundsFifif");
    int ChangePitch(int sound, float pitch, float time, int) __asm__("ChangePitch__7CSoundsFifif");
};

class CFog {
public:
    void SetThickness(float thickness) __asm__("SetThickness__4CFogFf");
    void SetDistances(float nearest, float farthest) __asm__("SetDistances__4CFogFff");
    void SetNearest(float nearest) { SetDistances(nearest, m_farthest); }
    void SetFarthest(float farthest) { SetDistances(m_nearest, farthest); }
    void SetColor(float red, float green, float blue) __asm__("SetColor__4CFogFfff");
    void SetGray(float gray) { SetColor(gray, gray, gray); }
    float Gray() const { return m_color.r; }
    void SetRed(float red) __asm__("SetRed__4CFogFf");
    void SetGreen(float green) __asm__("SetGreen__4CFogFf");
    void SetBlue(float blue) __asm__("SetBlue__4CFogFf");

    int m_flags;       // 0
    float m_thickness; // 4
    float m_nearest;   // 8
    float m_farthest;  // 12
    int word16;
    fcolor3 m_color;   // 20
};

struct CGeneralClockTime {
    float m_seconds;
    int m_minutes, m_hours, m_days;
};
class CGeneralClock {
public:
    float SecondsOfDay(const CGeneralClockTime& time) const {
        return time.m_seconds + m_secondsPerMinute * (time.m_minutes + m_minutesPerHour * time.m_hours);
    }
    int SecondsPerDay() const { return m_secondsPerMinute * m_minutesPerHour * m_hoursPerDay; }
    float FractionOfDay() const { return SecondsOfDay(m_time) / SecondsPerDay(); }

    float FractionOfHour() const {
        return (m_time.m_seconds + m_secondsPerMinute * m_time.m_minutes) / (m_secondsPerMinute * m_minutesPerHour);
    }
    float FractionOfMinute() const { return m_time.m_seconds / m_secondsPerMinute; }

    int m_hoursPerDay;        // 0
    int m_minutesPerHour;     // 4
    int m_secondsPerMinute;   // 8
    int word12;
    CGeneralClockTime m_time; // 16
};

// Nine numbers of a level that channels change
struct CLevelTuning {
    vector3& Vector24() { return m_vector24; }

    float m_values[6];  // 0
    vector3 m_vector24; // 24
};

class CLevel {
public:
    void SetClockFractionOfDay(float fraction) __asm__("SetClockFractionOfDay__6CLevelFf");

    char pad0[100];
    CFog m_fog;              // 100
    char pad132[288];
    CGeneralClock* m_clock;  // 420
    char pad424[4];
    float m_clockRate;       // 428
    char pad432[40];
    CLevelTuning* m_tuning;  // 472
};

class CGameControllers {
public:
    void SetRumbleIntensity(float intensity) __asm__("SetRumbleIntensity__16CGameControllersFf");

    char pad0[16];
    float m_rumbleIntensity; // 16
};
class CGame {
public:
    void LogWarning(const char* format, ...) __asm__("LogWarning__5CGameFPCce");

    char pad0[212];
    CGameControllers* m_controllers; // 212
};

struct matrix4 {
    vector3 Position() const { return vector3(m_values[12], m_values[13], m_values[14]); }
    float m_values[16];
};
struct CCollisionSubspace;
class CMachineConnection;
struct CCollision {
    char pad0[20];
    float m_fraction; // 20: of the step, before the collision
    char pad24[80];
};
// What to do at a collision
struct CCollisionResponse {
    CCollisionResponse(int word4 = 0, int handled = 0) {
        m_kind = 1;
        m_flags = 4;
        m_word24 = handled;
        m_word4 = word4;
    }

    int m_kind;  // 0
    int m_word4;
    int m_flags; // 8
    int words12[3];
    int m_word24;
    int m_word28;
};

// The state of one controller, filled in by the platform code
struct CJoystickState {
    int m_isConnected, word4;
    float m_axes[4]; // 8: x and y of the left and of the right stick, from -1 to 1
    int words24[15];
};
extern "C" CJoystickState lbl_8031FB30[];
struct CJoystick {
    float Axis(int number) const { return lbl_8031FB30[m_number].m_axes[number]; }

    int word0;
    int m_number; // 4
};

class CActorTypeInfo {
public:
    struct CHotPoint {
        int word0, word4;
        int m_bone; // 8: or a negative number
    };
    int HasHotPoints() const __asm__("HasHotPoints__14CActorTypeInfoCFv");
    const CHotPoint* HotPoint(int number) const __asm__("HotPoint__14CActorTypeInfoCFi");
};
// Other actors that belong to an actor
struct CAssociates {
    char pad0[32];
    CActor* m_firstPassenger; // 32
};

class CActor {
public:
    int Turn(const quaternion* rotation, const radian3* angles, CCollisionSubspace* space, int isRelative, CCollision* collision, int*)
        __asm__("Turn__6CActorFPC10quaternionPC7radian3P18CCollisionSubspaceiP10CCollisionPi");
    vector3 UnscaledLocalDirection(const vector3& direction) const __asm__("UnscaledLocalDirection__6CActorCFRC7vector3");
    vector3 UnscaledWorldDirection(const vector3& direction) const __asm__("UnscaledWorldDirection__6CActorCFRC7vector3");
    vector3 WorldPosition(const vector3& position) const __asm__("WorldPosition__6CActorCFRC7vector3");
    vector3 LocalPosition(const vector3& position) const __asm__("LocalPosition__6CActorCFRC7vector3");
    vector3 LocalDirection(const vector3& direction) const __asm__("LocalDirection__6CActorCFRC7vector3");
    vector3 WorldDirection(const vector3& direction) const __asm__("WorldDirection__6CActorCFRC7vector3");
    void GetHotPoint(int number, matrix4& matrix) const __asm__("GetHotPoint__6CActorCFiR7matrix4");
    quaternion NetRotation() const __asm__("NetRotation__6CActorCFv");
    void SetRotation(const quaternion& rotation) __asm__("SetRotation__6CActorFRC10quaternion");
    void TurnTo(const quaternion& rotation) __asm__("TurnTo__6CActorFRC10quaternion");
    void Move(CCollisionSubspace& space) __asm__("Move__6CActorFR18CCollisionSubspace");
    int Move(const vector3& step, CCollision& collision, CCollisionResponse& response, CCollisionSubspace* space)
        __asm__("Move__6CActorFRC7vector3R10CCollisionR18CCollisionResponseP18CCollisionSubspace");
    int Move(const vector3& step, CCollisionSubspace* space, int isRelative) __asm__("Move__6CActorFRC7vector3P18CCollisionSubspacei");
    vector3 UnscaledLocalPosition(const vector3& position) const __asm__("UnscaledLocalPosition__6CActorCFRC7vector3");
    CActor* DrivingMachinePart() const __asm__("DrivingMachinePart__6CActorCFv");
    void SetDrivingMachinePart(CActor* actor) __asm__("SetDrivingMachinePart__6CActorFP6CActor");
    void AddDrivenMachinePart(CMachineConnection* connection) __asm__("AddDrivenMachinePart__6CActorFP18CMachineConnection");
    void AddChannelConnection(CMachineConnection* connection) __asm__("AddChannelConnection__6CActorFP18CMachineConnection");
    CMachineConnection* FindMachineConnection(CActor* actor) const __asm__("FindMachineConnection__6CActorCFP6CActor");
    int JoystickIsActive() const __asm__("JoystickIsActive__6CActorCFv");
    const CJoystick* Joystick() const __asm__("Joystick__6CActorCFv");
    vector3 XAxisInWorld() const __asm__("XAxisInWorld__6CActorCFv");
    vector3 YAxisInWorld() const __asm__("YAxisInWorld__6CActorCFv");
    vector3 ZAxisInWorld() const __asm__("ZAxisInWorld__6CActorCFv");
    void AddPhysics() __asm__("AddPhysics__6CActorFv");
    float AnimationMultiplier() const __asm__("AnimationMultiplier__6CActorCFv");
    void SetAnimationMultiplier(float multiplier, int);
    float Alpha() const __asm__("Alpha__6CActorCFv");
    void SetAlpha(float alpha) __asm__("SetAlpha__6CActorFf");
    void SetHealth(float health, int, int) __asm__("SetHealth__6CActorFfii");
    void SetScale(const vector3& scale) __asm__("SetScale__6CActorFRC7vector3");
    void SetScale(float x, float y, float z) __asm__("SetScale__6CActorFfff");
    void SetMovementTowards(const vector3& position) __asm__("SetMovementTowards__6CActorFRC7vector3");
    void TurnTo(const radian3& angles) __asm__("TurnTo__6CActorFRC7radian3");
    const vector3& VelocityOutOfLine() const __asm__("fn_800D22FC");
    CActorSpecialties& Specialties() __asm__("fn_800D23E8");
    static const vector3 m_ZeroVector __asm__("m_ZeroVector__6CActor");

    bool HasJoystick() const { return m_controller && JoystickIsActive(); }
    const vector3& Position() const { return m_position; }
    const vector3& StartPosition() const { return m_startPosition; }
    CActor* FirstPassenger() const { return m_associates ? m_associates->m_firstPassenger : 0; }
    const vector3& Scale() const { return m_scale; }
    radian3 Angles() const { return m_rotation.Angles(); }
    const vector3& Velocity() const { return m_physics ? m_physics->m_velocity : m_ZeroVector; }
    radian3& EditAngles() {
        m_isMatrixOld |= 2;
        if (m_rotation.m_isQuaternion) {
            m_rotation.m_isQuaternion = 0;
            m_rotation.m_angles = CSchizoRotation::BuildAngles(m_rotation.m_quaternion);
        }
        return m_rotation.m_angles;
    }
    vector3& Movement() { return m_movement; }
    void AddMovementTowards(const vector3& position) { Movement() += position - m_position; }
    // Moves `position`, which starts at the place of the actor, and then the actor towards it.
    void AddMovementAlong(vector3& position, const vector3& direction, float distance) {
        position += direction * distance;
        Movement() += position - m_position;
    }
    vector3& EditVelocity() {
        if (!m_physics)
            AddPhysics();
        return m_physics->m_velocity;
    }
    vector3& AngularVelocity() { return m_angularPhysics->m_velocity; }
    CSpinPeriods* SpinPeriods() const { return m_specialties.IsNull() ? 0 : m_specialties->m_spinPeriods; }
    float SpinPeriodX() const { return SpinPeriods() ? SpinPeriods()->x : 0.0f; }
    float SpinPeriodY() const { return SpinPeriods() ? SpinPeriods()->y : 0.0f; }
    float SpinPeriodZ() const { return SpinPeriods() ? SpinPeriods()->z : 0.0f; }
    float Health() const { return m_health ? m_health->m_health : 0.0f; }

    char pad0[50];
    unsigned char m_isMatrixOld;              // 50
    char pad51[21];
    vector3 m_position;                       // 72
    char pad84[4];
    CLevel* m_level;                          // 88
    char pad92[56];
    vector3 m_scale;                          // 148
    char pad160[8];
    vector3 m_startPosition;                  // 168
    char pad180[64];
    CSchizoRotation m_rotation;               // 244
    CPhysics* m_physics;                      // 276
    char pad280[4];
    vector3 m_movement;                       // 284: for the next update
    char pad296[24];
    CAngularPhysics* m_angularPhysics;        // 320
    char pad324[180];
    CSounds* m_sounds;                        // 504
    CActorTypeInfo* m_typeInfo;               // 508
    CActorHealth* m_health;                   // 512
    char pad516[4];
    CAssociates* m_associates;                // 520
    PartPtr<CActorSpecialties> m_specialties; // 524
    char pad528[24];
    void* m_controller;                       // 552
    char pad556[52];
    // 608: table of virtual functions
#define SLOT(n) virtual void Slot##n();
#define SLOTS(n) SLOT(n##0) SLOT(n##1) SLOT(n##2) SLOT(n##3) SLOT(n##4) SLOT(n##5) SLOT(n##6) SLOT(n##7) SLOT(n##8) SLOT(n##9)
    SLOT(1) SLOT(2) SLOT(3) SLOT(4) SLOT(5) SLOT(6) SLOT(7) SLOT(8) SLOT(9)
    SLOTS(1) SLOTS(2) SLOTS(3) SLOTS(4) SLOTS(5)
    SLOT(60)
    virtual float Strength() const;              // 61
    virtual void SetStrength(float strength);    // 62
    virtual fcolor3 Color() const;               // 63
    virtual void SetColor(const fcolor3& color); // 64
#undef SLOTS
#undef SLOT
};

extern "C" {
extern CGame* _g_Game;
int AAA_CategoryGetModulatorValue(int category, int modulator, float* value) __asm__("fn_8013B630");
int AAA_CategorySetModulatorValue(int category, int modulator, float value) __asm__("fn_8013B5DC");
}

#endif
