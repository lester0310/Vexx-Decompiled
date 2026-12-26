// Vexx (GJXP51) - CBounceBehaviour: how an actor pushes away the actors that touch it
// INFERRED: the file name, from the class.
// Range: 0x801008C4 - 0x8010163C (3448 bytes, 6 functions). Built with -mps-float.
//
// Owns .rodata 0x8026BE8C-0x8026BE9C, so the constants of Apply must stay literals.
#include "game/actor_motion_math.hpp"

struct CProperty {
    const char* m_name;
    int m_kind;
    int m_offset;
    const float* m_scale;
};
class CTextFileParser;

extern "C" {
extern const CProperty m_MemberProperties__16CBounceBehaviour[];
int GetProperty__15CTextFileParserFPvPC9CProperty(CTextFileParser*, void*, const CProperty*);
int FindProperty__15CTextFileParserFPC9CProperty(const CTextFileParser*, const CProperty*);
}

#include "game/level.hpp"

struct CGame {
    char pad0[132];
    float m_timeStep; // 132
};
extern CGame* _g_Game __asm__("_g_Game");

struct CPhysics {
    int word0;
    float m_mass;       // 4
    float m_inverse;    // 8
    char pad12[16];
    vector3 m_velocity; // 28
};
struct CHold {
    int word0;
    float m_strength; // 4
};

template <class T>
class PartPtr {
public:
    bool IsSet() const { return m_object != 0; }
    T* operator->() const { return m_object; }

private:
    T* m_object;
};

#include "game/collision_record.hpp"

class CActor {
public:
    vector3 XAxisInWorld() const __asm__("XAxisInWorld__6CActorCFv");
    vector3 YAxisInWorld() const __asm__("YAxisInWorld__6CActorCFv");
    vector3 ZAxisInWorld() const __asm__("ZAxisInWorld__6CActorCFv");
    void AddPhysics() __asm__("AddPhysics__6CActorFv");
    static const vector3 m_ZeroVector __asm__("m_ZeroVector__6CActor");

    const vector3& Velocity() const { return m_physics ? m_physics->m_velocity : m_ZeroVector; }
    float Mass() const { return m_physics ? m_physics->m_mass : 0.0f; }
    bool IsAnyOf(int kinds) const { return (m_kinds & kinds) != 0; }

    char pad0[52];
    int m_kinds;              // 52
    char pad56[16];
    vector3 m_position;       // 72
    char pad84[192];
    CPhysics* m_physics;      // 276
    char pad280[4];
    vector3 m_movement;       // 284
    char pad296[220];
    PartPtr<CHold> m_hold;    // 516
    char pad520[88];
    // 608: table of virtual functions
#define SLOT(n) virtual void Slot##n();
#define SLOTS(n) SLOT(n##0) SLOT(n##1) SLOT(n##2) SLOT(n##3) SLOT(n##4) SLOT(n##5) SLOT(n##6) SLOT(n##7) SLOT(n##8) SLOT(n##9)
    SLOT(1) SLOT(2) SLOT(3) SLOT(4) SLOT(5) SLOT(6) SLOT(7) SLOT(8) SLOT(9)
    SLOTS(1) SLOTS(2) SLOTS(3)
    SLOT(40)
    virtual void SetState(int state, float time); // 41
#undef SLOTS
#undef SLOT
};

// A set of actor kinds
struct CKinds {
    CKinds() : m_bits(0) {}
    void Set(int bits) { m_bits |= bits; }

    int m_bits;
};

class CBounceBehaviour {
public:
    enum Kind { kNone, kMove, kAdd, kAddByMass };
    enum Space { kLevel, kActor, kSurface, kAway, kAwayLevel };
    struct CDetails {
        CDetails() : m_kind(0), m_space(0) {
            m_maximumSpeed = 0.0f;
            m_scale.Set(0.0f, 0.0f, 0.0f);
            m_amount.SetAll(0.0f);
            m_maximum.SetAll(0.0f);
        }
        int m_kind;           // 0
        int m_space;          // 4
        vector3 m_scale;      // 8
        vector3 m_amount;     // 20
        vector3 m_maximum;    // 32
        float m_maximumSpeed; // 44
    };

    CBounceBehaviour();
    void Apply(const CActor& actor, CActor& target, const CCollision& collision, const CDetails& details) const;
    int Bounce(CActor& actor, CActor& target, const CCollision& collision) const;
    int Bounce(CActor& actor, CActor& target, const CCollision& collision);
    int ParseProperty(CTextFileParser& parser);
    static bool IsProperty(const CTextFileParser& parser);

private:
    CDetails m_details[2];
    CKinds m_targetKinds; // 96
    int m_state;         // 100
    float m_stateTime;   // 104
    float m_repeatTime;  // 108
    float m_timeLeft;    // 112
};

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_8026BAAC[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8026BAD8[] = "OS HALTED in DebugHalt()\n";
extern const float lbl_8026BAF4 = 0.0f;
extern const char lbl_8026BAF8[] = "Filename not saved in release builds.";
}

CBounceBehaviour::CBounceBehaviour() {
    m_state = 0;
    m_repeatTime = 0.0f;
    m_stateTime = 0.0f;
    m_timeLeft = 0.0f;
    m_targetKinds.Set(8);
}

struct Axes {
    Triple m_x, m_y, m_z;
};

// The same test with the zero of each function.
#define DEFINE_CAN_BE_PUSHED(name, zero)                                                                       \
    inline bool name##IsHeld(const CActor& actor) { return actor.m_hold.IsSet() && actor.m_hold->m_strength != zero; }  \
    inline bool name##IsFixed(const CActor& actor) { return !actor.m_physics || actor.m_physics->m_inverse == zero; } \
    inline bool name(const CActor& actor) { return !name##IsHeld(actor) && !name##IsFixed(actor); }
DEFINE_CAN_BE_PUSHED(CanBePushed, 0.0f)
DEFINE_CAN_BE_PUSHED(CanBePushedConst, 0.0f)
DEFINE_CAN_BE_PUSHED(CanBePushedNow, 0.0f)

inline void Limit(float& value, float maximum) {
    if (maximum > 0.0f) {
        float size = Absolute(value);
        if (size > maximum)
            value = value > 0.0f ? maximum : -maximum;
    }
}

extern "C" {
extern const CProperty m_MemberProperties__16CBounceBehaviour[] = {
    {"BounceKind", 14, 0, 0},
    {"BounceRelativeTo", 14, 4, 0},
    {"BounceAdjustX", 13, 8, 0},
    {"BounceAdjustY", 13, 12, 0},
    {"BounceAdjustZ", 13, 16, 0},
    {"BounceX", 13, 20, 0},
    {"BounceY", 13, 24, 0},
    {"BounceZ", 13, 28, 0},
    {"BounceMaxSpeed", 13, 44, 0},
    {"BounceMaxSpeedX", 13, 32, 0},
    {"BounceMaxSpeedY", 13, 36, 0},
    {"BounceMaxSpeedZ", 13, 40, 0},
    {"BounceKind2", 14, 48, 0},
    {"BounceRelativeTo2", 14, 52, 0},
    {"BounceAdjustX2", 13, 56, 0},
    {"BounceAdjustY2", 13, 60, 0},
    {"BounceAdjustZ2", 13, 64, 0},
    {"BounceX2", 13, 68, 0},
    {"BounceY2", 13, 72, 0},
    {"BounceZ2", 13, 76, 0},
    {"BounceMaxSpeed2", 13, 92, 0},
    {"BounceMaxSpeedX2", 13, 80, 0},
    {"BounceMaxSpeedY2", 13, 84, 0},
    {"BounceMaxSpeedZ2", 13, 88, 0},
    {"Recharge", 13, 108, 0},
    {"BounceNK", 4, 100, 0},
    {"BounceNP", 13, 104, 0},
    {"Bouncees", 4, 96, 0},
    {0, 0, 0, 0},
};
}

void CBounceBehaviour::Apply(const CActor& actor, CActor& target, const CCollision& collision, const CDetails& details) const {
    if (details.m_kind && CanBePushed(target)) {
        Axes axes;
        switch (details.m_space) {
        case kLevel:
            axes.m_x = CLevel::XAxis();
            axes.m_y = CLevel::YAxis();
            axes.m_z = CLevel::ZAxis();
            break;
        case kActor:
            axes.m_x = actor.XAxisInWorld();
            axes.m_y = actor.YAxisInWorld();
            axes.m_z = actor.ZAxisInWorld();
            break;
        case kSurface:
            axes.m_y = collision.m_contact.m_normal;
            axes.m_z = collision.UnitTangent();
            axes.m_z.Reverse();
            axes.m_x = Cross(axes.m_y, axes.m_z);
            break;
        case kAway:
        case kAwayLevel:
            axes.m_z = target.m_position - actor.m_position;
            if (details.m_space == kAwayLevel)
                axes.m_z.y = 0.0f;
            if (!axes.m_z.Normalize())
                axes.m_z.Set(0.0f, 0.0f, 1.0f);
            axes.m_x = Cross(CLevel::YAxis(), axes.m_z);
            if (!axes.m_x.Normalize())
                axes.m_x.Set(1.0f, 0.0f, 0.0f);
            axes.m_y = Cross(axes.m_z, axes.m_x);
            break;
        default:
            axes.m_x.SetAll(0.0f);
            axes.m_y.x = axes.m_y.y = axes.m_y.z = 0.0f;
            axes.m_z.x = axes.m_z.y = axes.m_z.z = 0.0f;
            break;
        }

        vector3 speed;
        speed.x = Dot(target.Velocity(), axes.m_x);
        speed.y = Dot(target.Velocity(), axes.m_y);
        speed.z = Dot(target.Velocity(), axes.m_z);
        speed.x *= details.m_scale.x;
        speed.y *= details.m_scale.y;
        speed.z *= details.m_scale.z;
        switch (details.m_kind) {
        case kNone:
            break;
        case kMove: {
            float timeStep = _g_Game->m_timeStep;
            vector3 change;
            change = axes.m_x * (timeStep * details.m_amount.x);
            change += axes.m_y * (timeStep * details.m_amount.y);
            change += axes.m_z * (timeStep * details.m_amount.z);
            Triple& movement = target.m_movement;
            movement.x += change.x;
            movement.y += change.y;
            movement.z += change.z;
            break;
        }
        case kAdd:
            speed += details.m_amount;
            break;
        case kAddByMass:
            if (target.Mass() > 0.0f) {
                speed += details.m_amount * (100.0f / target.Mass());
            }
            break;
        }
        if (details.m_kind != kMove) {
            Limit(speed.x, details.m_maximum.x);
            Limit(speed.y, details.m_maximum.y);
            Limit(speed.z, details.m_maximum.z);
        }
        if (details.m_kind != kMove && details.m_maximumSpeed > 0.0f) {
            float maximum = details.m_maximumSpeed;
            if (speed.LengthSquared() > maximum * maximum)
                speed *= details.m_maximumSpeed / speed.Length();
        }
        if (!target.m_physics)
            target.AddPhysics();
        target.m_physics->m_velocity = axes.m_x * speed.x + axes.m_y * speed.y + axes.m_z * speed.z;
    }
}

int CBounceBehaviour::Bounce(CActor& actor, CActor& target, const CCollision& collision) const {
    int bounced = 0;
    if (target.IsAnyOf(m_targetKinds.m_bits) && CanBePushedConst(target)) {
        bounced = 1;
        Apply(actor, target, collision, m_details[0]);
        Apply(actor, target, collision, m_details[1]);
        if (m_state)
            target.SetState(m_state, m_stateTime);
    }
    return bounced;
}

int CBounceBehaviour::Bounce(CActor& actor, CActor& target, const CCollision& collision) {
    int bounced = 0;
    if (target.IsAnyOf(m_targetKinds.m_bits) && CanBePushedNow(target)) {
        bounced = 1;
        m_timeLeft = m_repeatTime;
        Apply(actor, target, collision, m_details[0]);
        Apply(actor, target, collision, m_details[1]);
        if (m_state)
            target.SetState(m_state, m_stateTime);
    }
    return bounced;
}

int CBounceBehaviour::ParseProperty(CTextFileParser& parser) {
    int found = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(&parser, this, m_MemberProperties__16CBounceBehaviour))
        found = 1;
    return found;
}

bool CBounceBehaviour::IsProperty(const CTextFileParser& parser) { return FindProperty__15CTextFileParserFPC9CProperty(&parser, m_MemberProperties__16CBounceBehaviour) != 0; }

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_8026BEA4[] = "Blocking on an async load for CRC=%x.\n";
extern const float lbl_8026BECC = 0.0f;
extern const char lbl_8026BED0[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8026BEFC[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8026BF18[] = "Filename not saved in release builds.";
extern const float lbl_8026BF40 = 0.0f;
}
