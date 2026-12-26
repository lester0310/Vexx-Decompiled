// Vexx (GJXP51) - CTurnBehaviour: turns an actor towards a point or another actor
// INFERRED: the file name, from the class.
// Range: 0x80112A78 - 0x80113518 (2720 bytes, 11 functions). Built with -mps-float.
#pragma implementation "turn_behaviour.hpp"
#include "game/turn_behaviour.hpp"

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_8026D0E0[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8026D10C[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8026D128[] = "Filename not saved in release builds.";
}

extern "C" {
float x_MinAngleDiff__Fff(float to, float from);
float x_atan2__Fff(float, float);
}


inline radian3 operator*(const radian3& v, float scale) { return radian3(v.x * scale, v.y * scale, v.z * scale); }
inline radian3 operator+(const radian3& a, const radian3& b) { return radian3(a.x + b.x, a.y + b.y, a.z + b.z); }
inline void Clear(radian3& v) {
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
}
inline radian3 AnglesOf(const CActor* actor) { return actor->m_rotation.Angles(); }
inline radian3& EditAngles(CActor* actor) {
    actor->m_oldParts |= CActor::kRotated;
    return actor->m_rotation.EditAngles();
}
inline CActor* FingeredBy(const CActor* actor) { return actor->m_associates.Get() ? actor->m_associates->m_fingered.Get() : 0; }
inline bool IsSet(const ActorRef& ref) { return ref.m_target != 0; }
inline bool IsEmpty(const ActorRef& ref) { return ref.m_target == 0; }

// Not read by any code
extern const float lbl_8026D150 = 0.0f;

vector3 CTurnBehaviour::CTurnInfo::PositionToTurnTowards(const CActor&, const CActor* target) const {
    vector3 result(0.0f, 0.0f, 0.0f);
    vector3 offset = m_offset;
    switch (m_space) {
    case kLevel:
        break;
    case kActor:
        if (target)
            offset = target->UnscaledWorldDirection(offset);
        break;
    }
    switch (m_kind) {
    case kStartPosition:
        if (target)
            result = target->m_startPosition;
        break;
    case kPosition:
    case kFollow:
        if (target)
            result = target->m_position;
        break;
    }
    result += offset;
    return result;
}

void CTurnBehaviour::CTurnInfo::GetActors(CActor*& who, CActor*& target, CActor* self, CActor* sender, CActor* receiver) const {
    switch (m_who) {
    case kSender:
        who = sender;
        break;
    case kReceiver:
        who = receiver;
        break;
    case kSelf:
        who = self;
        break;
    case kFingeredBySender:
        who = FingeredBy(sender);
        break;
    case kFingeredByReceiver:
        who = FingeredBy(receiver);
        break;
    case kPlayer:
        who = sender->m_level->Player(0);
        break;
    case kNobody:
        who = 0;
        break;
    default:
        who = 0;
        break;
    }
    switch (m_target) {
    case kSender:
        target = sender;
        break;
    case kReceiver:
        target = receiver;
        break;
    case kSelf:
        target = self;
        break;
    case kFingeredBySender:
        target = FingeredBy(sender);
        break;
    case kFingeredByReceiver:
        target = FingeredBy(receiver);
        break;
    case kPlayer:
        target = sender->m_level->Player(0);
        break;
    case kNobody:
        target = 0;
        break;
    default:
        target = 0;
        break;
    }
}

CTurnBehaviour::CTurnBehaviour(const CTurnInfo& info, CActor* actor, CActor* target) : CBehaviour(0, 0), m_info(0) {
    m_info = info;
    m_who.Link(actor);
    m_target.Link(target);
    m_point = m_info.PositionToTurnTowards(*actor, target);
    m_startAngles = AnglesOf(actor);
    Clear(m_speeds);
    if (m_info.m_flags & 1)
        m_speeds.y = x_MinAngleDiff__Fff(m_who->WorldYawTo(m_point), m_startAngles.y) / m_info.m_time;
}

// Property names, type (4 = flags, 13 = float, 14 = name from a list), field offset and unit scale
extern const float lbl_8026D264;
const CProperty CTurnBehaviour::CTurnInfo::MemberProperties[] = {
    {"M", 14, 0, 0},              // m_who
    {"D", 14, 4, 0},              // m_target
    {"K", 14, 8, 0},              // m_kind
    {"T", 13, 12, 0},             // m_time
    {"S", 13, 16, &lbl_8026D264}, // m_speed
    {"ok", 14, 32, 0},            // m_space
    {"X", 13, 20, 0},             // m_offset
    {"Y", 13, 24, 0},
    {"Z", 13, 28, 0},
    {"F", 4, 36, 0}, // m_flags
    {0, 0, 0, 0},
};

void CTurnBehaviour::Update(float dt) {
    CBehaviour::Update(dt);
    int isDone;
    if (IsEmpty(m_who)) {
        isDone = 1;
    } else {
        isDone = m_time >= m_info.m_time;
        switch (m_info.m_kind) {
        case CTurnInfo::kPosition:
        case CTurnInfo::kStartPosition: {
            radian3 angles = m_startAngles + m_speeds * (isDone ? m_info.m_time : m_time);
            if (m_info.m_flags & 1)
                EditAngles(m_who.operator->()).y = angles.y;
            break;
        }
        case CTurnInfo::kFollow: {
            if (IsSet(m_target))
                m_point = m_info.PositionToTurnTowards(*m_who, m_target.Get());
            float x = m_point.x - m_who->m_position.x;
            float z = m_point.z - m_who->m_position.z;
            float heading = x_atan2__Fff(x, z) - 3.1415927f;
            float next;
            if (isDone) {
                next = heading;
            } else {
                float time = m_time;
                float timeLeft = m_info.m_time - time;
                float change = x_MinAngleDiff__Fff(heading, AnglesOf(m_who.operator->()).y);
                next = AnglesOf(m_who.operator->()).y + change * dt / (dt + timeLeft);
            }
            EditAngles(m_who.operator->()).y = next;
            break;
        }
        }
    }
    if (isDone)
        End();
}

// A message of an inline function, not used in this build.
extern const char lbl_8026D238[] = "Blocking on an async load for CRC=%x.\n";

CTurnBehaviour::CTurnInfo::CTurnInfo() : m_who(0), m_target(0), m_kind(0), m_time(0.0f), m_speed(0.0f) {
    m_offset.SetAll(0.0f);
    m_space = 0;
    m_flags = 0;
}

void CTurnBehaviour::CTurnInfo::Turn(CActor& actor, const CActor* target) const {
    vector3 point = PositionToTurnTowards(actor, target);
    radian3 angles = AnglesOf(&actor);
    if (m_flags & 1)
        angles.y = actor.WorldYawTo(point);
    actor.SetRotations(angles);
}

CTurnBehaviour::~CTurnBehaviour() {}

void CTurnBehaviour::Start() { CBehaviour::Start(); }

void CTurnBehaviour::Stop() { CBehaviour::Stop(); }

void CTurnBehaviour::End() { CBehaviour::End(); }

int CTurnBehaviour::CTurnInfo::ParseProperty(CTextFileParser& parser) {
    int found = 0;
    if (parser.GetProperty(this, MemberProperties)) {
        found = 1;
        if (parser == "M")
            m_who++;
    }
    return found;
}

extern const float lbl_8026D264 = 0.017453292f; // radians in a degree
