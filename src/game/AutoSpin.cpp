// Vexx (GJXP51) - CAutoSpin: turns an actor by itself, so that it faces, pitches, rolls or banks with its movement
// INFERRED: the file name, from the class.
// Range: 0x800FFA00 - 0x80100604 (3076 bytes, 5 functions)
//
// Owns .rodata 0x8026B9F4-0x8026BA5C, so its constants must stay literals.
#include "game/game_allocator.hpp"
#include "game/actor_motion_math.hpp"

struct CProperty {
    const char* m_name;
    int m_kind;
    int m_offset;
    const float* m_scale;
};
class CTextFileParser {
public:
    int GetProperty(void* object, const CProperty* properties) __asm__("GetProperty__15CTextFileParserFPvPC9CProperty");
    int IsProperty(const CProperty* properties) const __asm__("FindProperty__15CTextFileParserFPC9CProperty");

#define SLOT(n) virtual void Slot##n();
    SLOT(1) SLOT(2) SLOT(3) SLOT(4) SLOT(5) SLOT(6) SLOT(7) SLOT(8) SLOT(9) SLOT(10)
    virtual int IsName(const char* name);
#undef SLOT
};

extern "C" {
extern const CProperty m_MemberProperties__9CAutoSpin[]; // SpinAY, SpinAYL, SpinAX, SpinAXT, SpinAXL, SpinAZ, SpinAZT, SpinAZL, SpinAZF
extern vector3 m_Rightward__6CActor;           // the x axis
}

namespace x_std {
const float& max(const float& a, const float& b) __asm__("max__H1Zf_5x_stdRCX01T1_RCX01");
}

struct CGroundInfo {
    char pad0[20];
    int m_isOnGround; // 20
    vector3 m_normal; // 24
    vector3 m_point;  // 36
};
struct CTumblingPhysics {
    void SetAxis(const Triple& v) { m_axis = v; }
    Triple m_axis;
    float m_rate; // 12
};
struct CSpinTimes {
    float x, y, z;
};
template <class T>
class PartPtr {
public:
    bool IsNull() const { return m_object == 0; }
    T* Get() const { return m_object; }
    T* operator->() const { return m_object; }

    T* m_object;
};

struct CActorSpecialties {
    CSpinTimes* AddSpin() __asm__("AddSpinPeriods__17CActorSpecialtiesFv");
    CSpinTimes& Spin() {
        if (!m_spin)
            AddSpin();
        return *m_spin;
    }

    int word0;
    CSpinTimes* m_spin;           // 4
    int word8;
    CGroundInfo* m_ground;        // 12
    int words16[4];
    PartPtr<CTumblingPhysics> m_tumbling; // 32
};

class CActor {
public:
    int Turn(const quaternion* rotation, const radian3* angles, CCollisionSubspace* space, int, CCollision* collision, int*)
        __asm__("Turn__6CActorFPC10quaternionPC7radian3P18CCollisionSubspaceiP10CCollisionPi");
    void TurnBy(const radian3& angles) { Turn(0, &angles, 0, 0, 0, 0); }
    void UseGroundInfo(int use) __asm__("UseGroundInfo__6CActorFi");
    void AddTumblingPhysics() __asm__("AddTumblingPhysics__6CActorFv");
    CActorSpecialties& Specialties() __asm__("AddSpecialtiesIntermediate__6CActorFv");
    vector3 UnscaledLocalPosition(const vector3& point) const __asm__("UnscaledLocalPosition__6CActorCFRC7vector3");
    vector3 UnscaledLocalDirection(const vector3& direction) const __asm__("UnscaledLocalDirection__6CActorCFRC7vector3");

    CGroundInfo* GroundInfo() const { return m_specialties.IsNull() ? 0 : m_specialties->m_ground; }
    CTumblingPhysics* TumblingPart() const { return m_specialties.IsNull() ? 0 : m_specialties->m_tumbling.m_object; }
    CTumblingPhysics* Tumbling() const { return m_specialties.IsNull() ? 0 : m_specialties->m_tumbling.Get(); }
    CTumblingPhysics* TumblingOrNull() const { return m_specialties.Get() ? m_specialties->m_tumbling.Get() : 0; }
    void SetSpin(float x) { Specialties().Spin().x = x; }
    vector3 GroundNormal() const { return GroundInfo()->m_normal; }
    vector3 GroundPoint() const { return GroundInfo()->m_point; }
    radian3 Angles() const { return m_rotation.Angles(); }

    const vector3& Position() const { return m_position; }
    char pad0[72];
    vector3 m_position;        // 72
    char pad84[140];
    float m_lastHeading;       // 224
    char pad228[16];
    CSchizoRotation m_rotation; // 244
    char pad276[248];
    PartPtr<CActorSpecialties> m_specialties; // 524
};

class CAutoSpin : public CGameClassAllocator {
public:
    struct CMode {
        CMode() {
            m_kind = 0;
            m_speed = 0.0f;
            m_maximum = 0.0f;
            m_rate = 0.0f;
        }

        int Kind() const { return m_kind; }
        float Degrees() const { return m_speed * 57.295776f; }
        float Speed() const { return m_speed; }
        float Maximum() const { return m_maximum; }

        int m_kind;      // 0
        float m_speed;   // 4
        float m_rate;    // 8
        float m_maximum; // 12
    };

    CAutoSpin();
    ~CAutoSpin();
    void Update(CActor& actor, float dt, const vector3& movement);
    int ParseProperty(CTextFileParser& parser);
    static bool IsProperty(const CTextFileParser& parser);

private:
    CMode m_pitch; // 4
    CMode m_yaw;   // 20
    CMode m_roll;  // 36
};

inline bool IsOn(int kind) { return kind != 0; }
// Lowers a speed near the target.
inline float SlowNear(float difference, float speed, float distance) {
    float size = Absolute(difference);
    if (!(size >= distance))
        speed *= Square(size / distance);
    return speed;
}

// A maximum of 0 is no limit.
inline float Limit(float value, float maximum) { return maximum != 0.0f ? Clamp(value, -maximum, maximum) : value; }
inline float SlowWithin(float difference, float speed) { return Absolute(difference) <= 0.17453292f ? speed * 0.3f : speed; }

extern "C" {
extern const char lbl_8026B898[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8026B8C4[] = "OS HALTED in DebugHalt()\n";
extern const float lbl_8026B8E0 = 0.0f;
extern const char lbl_8026B8E4[] = "Filename not saved in release builds.";
extern const float lbl_8026BA5C;
extern const float lbl_8026BA5C;
extern const float lbl_8026BA5C;
extern const float lbl_8026BA5C;
extern const float lbl_8026BA5C;
extern const float lbl_8026BA5C;
extern const CProperty m_MemberProperties__9CAutoSpin[] = {
    {"SpinAY", 13, 24, &lbl_8026BA5C},
    {"SpinAYL", 13, 32, &lbl_8026BA5C},
    {"SpinAX", 13, 8, &lbl_8026BA5C},
    {"SpinAXT", 14, 4, 0},
    {"SpinAXL", 13, 16, &lbl_8026BA5C},
    {"SpinAZ", 13, 40, &lbl_8026BA5C},
    {"SpinAZT", 14, 36, 0},
    {"SpinAZL", 13, 48, &lbl_8026BA5C},
    {"SpinAZF", 13, 44, 0},
    {0, 0, 0, 0},
};
}

void CAutoSpin::Update(CActor& actor, float dt, const vector3& movement) {
    if (IsOn(m_yaw.m_kind)) {
        const float kSmall = 0.001f;
        vector3 flat = movement;
        flat.y = 0.0f;
        if (flat.LengthSquared() >= Square(kSmall)) {
            float heading = flat.Heading() + 3.1415927f;
            radian3 angles = actor.Angles();
            float difference = x_MinAngleDiff__Fff(heading, angles.y);
            float turn = Approach(0.0f, difference, SlowNear(difference, m_yaw.m_speed, 0.17453292f) * dt);
            angles.Set(0.0f, 0.0f, 0.0f);
            angles.y = turn;
            actor.TurnBy(angles);
        }
    }

    if (IsOn(m_pitch.m_kind) && dt > 0.0f) {
        switch (m_pitch.Kind()) {
        case 0:
            break;
        case 1:
            if (Absolute(movement.y) >= Square(0.001f)) {
                float flatSpeed = x_sqrt__Ff(movement.x * movement.x + movement.z * movement.z);
                float pitch = Limit(x_atan2__Fff(movement.y, flatSpeed), m_pitch.Maximum());
                radian3 angles = actor.Angles();
                float turn = Approach(0.0f, x_MinAngleDiff__Fff(pitch, angles.x), m_pitch.Speed() * dt);
                angles.Set(0.0f, 0.0f, 0.0f);
                angles.x = turn;
                actor.TurnBy(angles);
            }
            break;
        case 2:
            if (!actor.GroundInfo()) {
                actor.UseGroundInfo(1);
            } else if (actor.GroundInfo()->m_isOnGround) {
                vector3 normal = actor.GroundNormal();
                vector3 slide = movement - normal * Dot(movement, normal);
                if (m_roll.m_kind == 2) {
                    vector3 arm = actor.GroundPoint() - actor.Position();
                    vector3 axis = Cross(arm, movement);
                    if (!actor.TumblingPart())
                        actor.AddTumblingPhysics();
                    if (axis.Normalize()) {
                        float radius = arm.Length();
                        float distance = movement.Length();
                        float velocity = distance / x_std::max(0.001f, dt);
                        float rate = -m_pitch.Degrees() * velocity / radius;
                        float maximum = m_pitch.m_maximum;
                        actor.TumblingOrNull()->m_rate = Limit(rate, maximum);
                        actor.Tumbling()->SetAxis(axis);
                    } else {
                        actor.Tumbling()->m_rate = 0.0f;
                    }
                } else {
                    actor.Specialties().Spin().x = 0.0f;
                    vector3 point = actor.UnscaledLocalPosition(actor.GroundPoint());
                    point.x = 0.0f;
                    float radius = x_sqrt__Ff(point.y * point.y + point.z * point.z);
                    vector3 direction = actor.UnscaledLocalDirection(slide);
                    direction.x = 0.0f;
                    vector3 axis = Cross(point, direction);
                    float side = Dot(axis, m_Rightward__6CActor) >= 0.0f ? 1.0f : -1.0f;
                    if (radius >= 0.01f) {
                        float distance = x_sqrt__Ff(direction.y * direction.y + direction.z * direction.z);
                        float velocity = -distance / x_std::max(0.001f, dt);
                        float rate = side * m_pitch.Degrees() * velocity / radius;
                        rate = Limit(rate, m_pitch.m_maximum);
                        if (Absolute(rate) <= 0.001f)
                            actor.SetSpin(0.0f);
                        else
                            actor.SetSpin(6.2831855f / rate);
                    }
                }
            } else if (m_roll.m_kind == 2) {
                if (actor.TumblingPart())
                    actor.Tumbling()->m_rate = actor.Tumbling()->m_rate * 0.99f;
            }
            break;
        }
    }

    if (IsOn(m_roll.m_kind) && dt > 0.0f) {
        switch (m_roll.m_kind) {
        case 1:
            if (dt >= 0.001f) {
                float rate = x_MinAngleDiff__Fff(actor.Angles().y, actor.m_lastHeading) / dt * m_roll.m_rate;
                float maximum = m_roll.Maximum() != 0.0f ? m_roll.Maximum() : 2.9670597f;
                float target = Clamp(rate, -maximum, maximum);
                radian3 angles = actor.Angles();
                float difference = target - x_ModAngle2__Ff(angles.z);
                float turn = Approach(0.0f, difference, SlowWithin(difference, m_roll.Speed()) * dt);
                angles.Set(0.0f, 0.0f, 0.0f);
                angles.z = turn;
                actor.TurnBy(angles);
            }
            break;
        }
    }
}

// A message of an inline function, not used in this build.
extern const char lbl_8026BA28[] = "Blocking on an async load for CRC=%x.\n";
// No function here reads this one: it belongs to a function that the original linker removed.
extern const float lbl_8026BA50 = 0.0f;

CAutoSpin::CAutoSpin() {}

CAutoSpin::~CAutoSpin() {}

int CAutoSpin::ParseProperty(CTextFileParser& parser) {
    int found = 0;
    if (parser.GetProperty(this, m_MemberProperties__9CAutoSpin)) {
        found = 1;
        if (parser.IsName("SpinAY") && m_yaw.m_speed != 0.0f)
            m_yaw.m_kind = 1;
    }
    return found;
}

bool CAutoSpin::IsProperty(const CTextFileParser& parser) { return parser.IsProperty(m_MemberProperties__9CAutoSpin) != 0; }

// No code of the game reads these
extern "C" {
extern const float lbl_8026BA5C = 0.017453292f;
}
