// Vexx (GJXP51) - CPlatformBehaviour: platforms that sag, tip, move or disappear with passengers
// INFERRED: the file name, from the class.
// Range: 0x8011157C - 0x80112A78 (5372 bytes, 15 functions). Built with -mps-float.
#include "game/platform_behaviour.hpp"
#include "game/camera_behaviors.hpp"
#include "game/path_followers.hpp"

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_8026CCC0[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8026CCEC[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8026CD08[] = "Filename not saved in release builds.";
}

inline vector3 operator*(const vector3& v, float scale) { return vector3(v.x * scale, v.y * scale, v.z * scale); }
inline vector3 operator-(const vector3& a, const vector3& b) { return vector3(a.x - b.x, a.y - b.y, a.z - b.z); }
inline vector3 operator+(const vector3& a, const vector3& b) { return vector3(a.x + b.x, a.y + b.y, a.z + b.z); }
inline float Dot(const vector3& a, const vector3& b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
inline void MultiplyBy(vector3& v, const vector3& scale) {
    v.x *= scale.x;
    v.y *= scale.y;
    v.z *= scale.z;
}

struct CSphere {
    void Set(const vector3& center, float radius) {
        m_center = center;
        m_radius = radius;
    }
    vector3 m_center;
    float m_radius; // 12
};
struct CBounds {
    vector3 m_center;
    vector3 m_size; // 12
};
struct CBox {
    vector3 m_low;
    vector3 m_high; // 12
};

extern "C" {
void ExternalFunctionCallToCircumventPossibleCompilerOptimizationBug__Fv();
const CBounds* Bounds__6CActorCFv(const CActor& actor);
int AreColliding__12IntersectionFRCQ212Intersection4CBoxRC6sphere(const CBox& box, const CSphere& sphere);
int FirstNode__13CPathFollowerCFv(const CPathFollower* self);
int ThereIsRoomForActor__18CPlatformBehaviourFR6CActor(CActor& actor);
}

inline float Limited(float value, float low, float high) {
    float result;
    if (value <= low)
        result = low;
    else if (value >= high)
        result = high;
    else
        result = value;
    return result;
}
inline float Absolute(float value) { return value < 0.0f ? -value : value; }
inline float LargerOf(float a, float b) { return a >= b ? a : b; }

// Not read by any code
extern const float lbl_8026CD30 = 0.0f;

void CPlatformBehaviour::CSagInfo::Update(float mass, float dt) {
    if (m_state == kWaiting && m_returnTime != 0.0f) {
        m_delay -= dt;
        if (m_delay <= 0.0f) {
            m_delay = 0.0f;
            m_state = kReturning;
        }
    }
    float oldTarget = m_target;
    float target;
    if (m_state != kHeld) {
        if (mass <= 0.0f)
            target = 0.0f;
        else if (m_mass <= 0.0f)
            target = m_max;
        else
            target = m_max * Limited(mass / m_mass, 0.0f, 1.0f);
    } else {
        target = 0.0f;
    }
    int isStart = mass > 0.0f && target == 0.0f && m_state == kAtRest;
    ExternalFunctionCallToCircumventPossibleCompilerOptimizationBug__Fv();
    if ((target != oldTarget && (m_state != kWaiting || target != m_position)) || isStart) {
        m_speed = 0.0f;
        if (m_position <= target) {
            m_state = m_over == 0.0f ? kSagged : kOverSagging;
            m_delay = 0.0f;
            m_target = target;
        } else {
            m_state = kWaiting;
            m_delay = m_returnDelay;
        }
    }
    m_target = target;
    ExternalFunctionCallToCircumventPossibleCompilerOptimizationBug__Fv();
    float goal = m_target;
    if (m_state == kOverSagging)
        goal += m_over;
    else if (m_state == kWaiting)
        goal = m_position;
    else if (m_state == kHeld)
        goal = 0.0f;
    ExternalFunctionCallToCircumventPossibleCompilerOptimizationBug__Fv();
    float way = goal - m_position;
    if (way != 0.0f) {
        float rate = (m_max + m_over) / (m_state == kReturning ? m_returnTime : m_time);
        switch (m_type) {
        case kNone:
        default:
            break;
        case kLinear:
            m_speed = rate;
            break;
        case kAccelerated:
            m_speed += rate * dt;
            break;
        }
        float step;
        if (m_speed != 0.0f)
            step = (way < 0.0f ? -m_speed : m_speed) * dt;
        else
            step = way;
        if (Absolute(step) >= Absolute(way))
            step = way;
        m_position += step;
    } else {
        m_speed = 0.0f;
        if (m_state != kHeld && m_state != kWaiting)
            m_state = kSagged;
        if (m_state == kSagged && mass == 0.0f)
            m_state = m_minSpeed > 0.0f && goal == 0.0f;
    }
}

void CPlatformBehaviour::CTipInfo::Update(float torque, float dt) {
    if (m_state == kWaiting && (m_returnTime != 0.0f || m_target * m_position < 0.0f)) {
        m_delay -= dt;
        if (m_delay <= 0.0f) {
            m_delay = 0.0f;
            m_state = kReturning;
        }
    }
    float limit = torque > 0.0f ? m_max1 : -m_max2;
    float oldTarget = m_target;
    float target;
    if (torque != 0.0f) {
        if (m_torque != 0.0f)
            target = limit * Limited(Absolute(torque) / m_torque, -1.0f, 1.0f);
        else
            target = limit;
    } else {
        target = 0.0f;
    }
    if (target != oldTarget) {
        int isSameSide = m_position * target >= 0.0f;
        m_speed = 0.0f;
        if (isSameSide && Absolute(target) >= Absolute(m_position)) {
            m_state = m_over == 0.0f ? kTipped : kOverTipping;
            m_delay = 0.0f;
            m_target = target;
        } else if (m_state != kReturning && m_state != kWaiting) {
            m_state = kWaiting;
            m_delay = m_returnDelay;
        }
    }
    m_target = target;
    float goal = target;
    if (m_state == kOverTipping)
        goal += m_over;
    else if (m_state == kWaiting)
        goal = m_position;
    float oldPosition = m_position;
    float way = goal - oldPosition;
    if (way != 0.0f) {
        float time = m_state == kReturning && m_returnTime > 0.0f ? m_returnTime : m_time;
        float rate = (LargerOf(m_max1, m_max2) + m_over) / time;
        switch (m_type) {
        case CSagInfo::kNone:
        default:
            break;
        case CSagInfo::kLinear:
            m_speed = rate;
            break;
        case CSagInfo::kAccelerated:
            m_speed += rate * dt;
            break;
        }
        float step;
        if (m_speed != 0.0f)
            step = (way < 0.0f ? -m_speed : m_speed) * dt;
        else
            step = way;
        if (Absolute(step) >= Absolute(way))
            step = way;
        m_position += step;
        if (oldPosition * m_position <= 0.0f) // passed the level position
            m_state = kTipped;
    } else {
        m_speed = 0.0f;
        if (m_state != kWaiting)
            m_state = kTipped;
        if (m_state == kTipped && torque == 0.0f)
            m_state = kAtRest;
    }
}

inline CPlatformBehaviour::CSagInfo::CSagInfo() {
    m_type = kNone;
    m_max = 0.0f;
    m_mass = 0.0f;
    m_time = 0.0f;
    m_returnTime = 0.0f;
    m_returnDelay = 0.0f;
    m_dom = 0;
    m_over = 0.0f;
    m_minSpeed = 0.0f;
    m_state = kAtRest;
    m_position = 0.0f;
    m_target = 0.0f;
    m_speed = 0.0f;
    m_delay = 0.0f;
}

inline CPlatformBehaviour::CTipInfo::CTipInfo() {
    m_type = CSagInfo::kNone;
    m_max1 = 0.0f;
    m_max2 = 0.0f;
    m_over = 0.0f;
    m_torque = 0.0f;
    m_time = 0.0f;
    m_returnTime = 0.0f;
    m_returnDelay = 0.0f;
    m_dom = 0;
    m_state = kAtRest;
    m_position = 0.0f;
    m_speed = 0.0f;
    m_target = 0.0f;
    m_delay = 0.0f;
}

CPlatformBehaviour::CPlatformBehaviour() {
    m_isHeld = 0;
    m_embarks = kEmbarkNone;
    m_disembarks = kLeaveNone;
    m_embarkTimerFlags = 0;
    m_disembarkTimerFlags = 0;
    m_isHidden = 0;
    m_embarkDelay = 0.0f;
    m_disembarkDelay = 0.0f;
    m_embarkTimer = 0.0f;
    m_disembarkTimer = 0.0f;
    m_start.SetAll(0.0f);
    m_startAngles.Clear();
    m_position.SetAll(0.0f);
}

// Property names, type (8 = on or off, 13 = float, 14 = name from a list), field offset and unit scale
extern const CProperty m_MemberProperties__18CPlatformBehaviour[] = {
    {"EmbarkDelay", 13, 40, 0},
    {"DisembarkDelay", 13, 44, 0},
    {"Embarks", 14, 32, 0},
    {"Disembarks", 14, 36, 0},
    {"ap_ec", 14, 56, 0},
    {"ap_dc", 14, 60, 0},
    {"SagType", 14, 76, 0},
    {"SagDOM", 8, 104, 0},
    {"MaxSag", 13, 80, 0},
    {"SagMass", 13, 88, 0},
    {"SagTime", 13, 92, 0},
    {"SagRT", 13, 96, 0},
    {"SagRD", 13, 100, 0},
    {"OverSag", 13, 84, 0},
    {"SagMinS", 13, 108, 0},
    {"TipTypeX", 14, 132, 0},
    {"MaxTipX1", 13, 136, 0},
    {"MaxTipX2", 13, 140, 0},
    {"TipTorqueX", 13, 148, 0},
    {"TipTimeX", 13, 152, 0},
    {"TipRTX", 13, 156, 0},
    {"TipRDX", 13, 160, 0},
    {"TipDOMX", 8, 164, 0},
    {"TipTypeZ", 14, 188, 0},
    {"MaxTipZ1", 13, 192, 0},
    {"MaxTipZ2", 13, 196, 0},
    {"TipTorqueZ", 13, 204, 0},
    {"TipTimeZ", 13, 208, 0},
    {"TipRTZ", 13, 212, 0},
    {"TipRDZ", 13, 216, 0},
    {"TipDOMZ", 8, 220, 0},
    {0, 0, 0, 0},
};

int CPlatformBehaviour::ParseProperty(CTextFileParser& parser) {
    int found = 0;
    if (parser.GetProperty(this, m_MemberProperties__18CPlatformBehaviour)) {
        found = 1;
        if (parser.IsName("MaxTipX1"))
            m_tipX.m_max1 *= 0.017453292f; // degrees to radians
        else if (parser.IsName("MaxTipX2"))
            m_tipX.m_max2 *= 0.017453292f;
        else if (parser.IsName("MaxTipZ1"))
            m_tipZ.m_max1 *= 0.017453292f;
        else if (parser.IsName("MaxTipZ2"))
            m_tipZ.m_max2 *= 0.017453292f;
        else if (parser.IsName("TipTorqueX"))
            m_tipX.m_torque *= 100.0;
        else if (parser.IsName("TipTorqueZ"))
            m_tipZ.m_torque *= 100.0;
    }
    if (m_sag.m_time == 0.0f)
        m_sag.m_time = 1.0f;
    if (m_sag.m_minSpeed > 0.0f)
        m_sag.m_state = CSagInfo::kHeld;
    if (m_tipX.m_time == 0.0f)
        m_tipX.m_time = 1.0f;
    if (m_tipZ.m_time == 0.0f)
        m_tipZ.m_time = 1.0f;
    return found;
}

void CPlatformBehaviour::Update(CActor& actor, float dt) {
    int isSagging = m_sag.IsActive();
    int isTipping = IsTipping();
    if (isSagging || isTipping) {
        const vector3& gravity = actor.m_level->m_properties.m_gravity;
        float torqueX = 0.0f;
        float mass = 0.0f;
        float torqueZ = 0.0f;
        for (CActor* passenger = actor.FirstPassenger(); passenger; passenger = passenger->NextPassenger()) {
            float itsMass = passenger->Mass();
            mass += itsMass;
            if (isTipping) {
                vector3 force = gravity * itsMass;
                vector3 arm = actor.LocalPosition(passenger->m_position);
                const vector3& scale = actor.m_scale;
                MultiplyBy(arm, scale);
                float length = arm.Length();
                if (length > 0.0f) {
                    vector3 across = force - arm * (Dot(force, arm) / (length * length)); // the part that turns the platform
                    vector3 local = actor.LocalDirection(across);
                    MultiplyBy(local, scale);
                    torqueX -= local.y * arm.x;
                    torqueZ -= local.y * arm.z;
                }
            }
        }
        if (isSagging)
            m_sag.Update(mass, dt);
        if (isTipping) {
            if (TipsX())
                m_tipX.Update(torqueX, dt);
            if (TipsZ())
                m_tipZ.Update(torqueZ, dt);
        }
    }
    if (m_embarkTimer > 0.0f) {
        m_embarkTimer -= dt;
        if (m_embarkTimer <= 0.0f)
            DoEmbarkationResponse(actor);
    }
    if (m_disembarkTimer > 0.0f) {
        m_disembarkTimer -= dt;
        if (m_disembarkTimer <= 0.0f)
            DoDisembarkationResponse(actor);
    }
}

inline int HasCollision(const CActor& actor) { return actor.m_collision != 0; }
inline int CanCollide(const CActor& actor) { return actor.HasPublicSetting(0x80) && actor.m_isSolid && HasCollision(actor); }

// Is there room for the actor, or is a player in its place?
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
extern "C" int ThereIsRoomForActor__18CPlatformBehaviourFR6CActor(CActor& actor) {
    int isFree = 1;
    CLevel* level = actor.m_level;
    const CBounds* bounds = Bounds__6CActorCFv(actor);
    if (bounds) {
        const vector3& center = bounds->m_center;
        const vector3& size = bounds->m_size;
        CBox box;
        box.m_low.Set(center.x - size.x * 0.5f, center.y - size.y * 0.5f, center.z - size.z * 0.5f);
        box.m_high.Set(center.x + size.x * 0.5f, center.y + size.y * 0.5f, center.z + size.z * 0.5f);
        vector3 oldPosition = actor.m_position;
        actor.SetPosition(actor.m_center);
        for (int i = 0; isFree && i < level->PlayerCount(); i++) {
            const CActor* player = level->Player(i);
            if (player->m_isSolid && CanCollide(actor)) {
                CSphere sphere = *reinterpret_cast<const CSphere*>(&player->m_position);
                sphere.Set(actor.LocalPosition(sphere.m_center), sphere.m_radius / actor.m_scale.x);
                if (AreColliding__12IntersectionFRCQ212Intersection4CBoxRC6sphere(box, sphere))
                    isFree = 0;
            }
        }
        actor.SetPosition(oldPosition);
    }
    return isFree;
}

void CPlatformBehaviour::DoEmbarkationResponse(CActor& actor) {
    switch (m_embarks) {
    case kEmbarkNone:
        break;
    case kEmbarkGo:
        actor.Slot65();
        if (actor.CheckedPathFollower())
            actor.CheckedPathFollower()->SetStopNode(-1);
        break;
    case kEmbarkStop:
        actor.Slot67();
        break;
    case kEmbarkDisappear:
        actor.Release();
        m_isHidden = !actor.HasPublicSetting(0x80000);
        if (m_isHidden)
            actor.AddPublicSetting(0x80000);
        break;
    case kEmbarkAppear:
        if (ThereIsRoomForActor__18CPlatformBehaviourFR6CActor(actor)) {
            if (m_isHidden) {
                actor.RemovePublicSetting(0x80000);
                m_isHidden = 0;
            }
            actor.Slot66();
        } else {
            m_embarkTimer = 0.1f;
        }
        break;
    }
}

void CPlatformBehaviour::DoDisembarkationResponse(CActor& actor) {
    switch (m_disembarks) {
    case kLeaveNone:
        break;
    case kLeaveStop:
        actor.Slot67();
        break;
    case kLeaveGo:
        actor.Slot65();
        if (actor.CheckedPathFollower())
            actor.CheckedPathFollower()->SetStopNode(-1);
        break;
    case kLeaveGoToStart:
        if (actor.CheckedPathFollower())
            actor.NestedCheckedPathFollower()->SetStopNode(FirstNode__13CPathFollowerCFv(actor.PathFollower()));
        break;
    case kLeaveDisappear:
        actor.Release();
        if (m_isHidden)
            actor.AddPublicSetting(0x80000);
        break;
    case kLeaveAppear:
        if (ThereIsRoomForActor__18CPlatformBehaviourFR6CActor(actor)) {
            if (m_isHidden) {
                actor.RemovePublicSetting(0x80000);
                m_isHidden = 0;
            }
            actor.Slot66();
        } else {
            m_disembarkTimer = 0.1f;
        }
        break;
    }
}

extern "C" int IsProperty__18CPlatformBehaviourFRC15CTextFileParser(const CTextFileParser& parser) { return parser.IsProperty(m_MemberProperties__18CPlatformBehaviour) != 0; }

// Not read by any code
extern const char lbl_8026D0A0[] = "Blocking on an async load for CRC=%x.\n";
extern const float lbl_8026D0C8 = 0.0f;
extern const float lbl_8026D0CC = 0.0f;

enum { kCanBeCarried = 8 };

extern "C" void HandlePassengerEmbarks__18CPlatformBehaviourFR6CActorP6CActor(CPlatformBehaviour* self, CActor& actor,
                                                                              CActor* passenger) {
    if (self->m_sag.m_state == CPlatformBehaviour::CSagInfo::kHeld && -passenger->m_lastVelocity.y >= self->m_sag.m_minSpeed)
        self->m_sag.m_state = CPlatformBehaviour::CSagInfo::kAtRest;
    if (passenger->HasKind(kCanBeCarried) && self->m_embarks) {
        if (self->m_disembarkTimer > 0.0f && (self->m_embarkTimerFlags & CPlatformBehaviour::kStopsOtherTimer))
            self->m_disembarkTimer = 0.0f;
        if (self->m_embarkDelay > 0.0f) {
            if (!(self->m_embarkTimer > 0.0f) || (self->m_embarkTimerFlags & CPlatformBehaviour::kRestartsTimer))
                self->m_embarkTimer = self->m_embarkDelay;
        } else {
            self->DoEmbarkationResponse(actor);
        }
    }
}

extern "C" void HandlePassengerDisembarks__18CPlatformBehaviourFR6CActorP6CActor(CPlatformBehaviour* self, CActor& actor,
                                                                                 CActor* passenger) {
    if (passenger && passenger->HasKind(kCanBeCarried) && self->m_disembarks) {
        if (self->m_embarkTimer > 0.0f && (self->m_disembarkTimerFlags & CPlatformBehaviour::kStopsOtherTimer))
            self->m_embarkTimer = 0.0f;
        if (self->m_disembarkDelay > 0.0f) {
            if (!(self->m_disembarkTimer > 0.0f) || (self->m_disembarkTimerFlags & CPlatformBehaviour::kRestartsTimer))
                self->m_disembarkTimer = self->m_disembarkDelay;
        } else {
            self->DoDisembarkationResponse(actor);
        }
    }
}

int CPlatformBehaviour::DoesSomething() const { return m_embarks || m_disembarks || m_sag.IsActive() || IsTipping(); }

extern "C" int SagWasReached__18CPlatformBehaviourCFv(const CPlatformBehaviour* self) {
    return self->m_sag.m_type && self->m_sag.m_position >= self->m_sag.m_max &&
           self->m_sag.m_state == CPlatformBehaviour::CSagInfo::kSagged;
}

extern "C" int HasReturned__18CPlatformBehaviourCFv(const CPlatformBehaviour* self) {
    return self->m_sag.m_type && self->m_sag.m_position == 0.0f && self->m_sag.m_state == CPlatformBehaviour::CSagInfo::kAtRest;
}

extern "C" void ExternalFunctionCallToCircumventPossibleCompilerOptimizationBug__Fv() {}
