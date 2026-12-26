// Vexx (GJXP51) - CMoveBehaviour: moves an actor to a point or to another actor
// INFERRED: the file name, from the class.
// Range: 0x8010E164 - 0x8010F3C0 (4700 bytes, 10 functions). Built with -mps-float.
#pragma implementation "move_behaviour.hpp"
#include "game/move_behaviour.hpp"

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_8026C8E8[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8026C914[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8026C930[] = "Filename not saved in release builds.";
}

extern "C" {
float x_1oversqrt__Ff(float);
}


inline vector3 PositionOf(const matrix4& matrix) { return vector3(matrix.M[3][0], matrix.M[3][1], matrix.M[3][2]); }
inline float GravityEffect(const CActor* actor) { return actor->m_physics ? actor->m_physics->m_gravity : 0.0f; }
inline vector3& EditVelocity(CActor* actor) {
    if (!actor->m_physics) actor->AddPhysics();
    return actor->m_physics->m_velocity;
}
inline CActor* FingeredBy(const CActor* actor) { return actor->m_associates.Get() ? actor->m_associates->m_fingered.Get() : 0; }
inline bool IsSet(const ActorRef& ref) { return ref.m_target != 0; }
inline bool IsEmpty(const ActorRef& ref) { return ref.m_target == 0; }

// Not read by any code
extern const float lbl_8026C958 = 0.0f;

inline vector3 Way(const vector3& to, const vector3& from) { return to - from; }
inline float Distance(float value) {
    if (value < 0.0f)
        value = -value;
    return value;
}
inline int IsSet(float value) { return value != 0.0f; }

vector3 CMoveBehaviour::CMoveInfo::Destination(const CActor&, const CActor* target, int hotPoint) const {
    vector3 result(0.0f, 0.0f, 0.0f);
    vector3 offset = m_offset;
    if (m_space == kActor && target)
        offset = target->UnscaledWorldDirection(offset);
    switch (m_kind) {
    case kStartPosition:
        if (target)
            result = target->m_startPosition;
        break;
    case kPosition:
    case kFollow:
    case kAccelerate:
        if (target)
            result = target->m_position;
        break;
    }
    if (hotPoint >= 0 && target) {
        matrix4 matrix;
        target->GetHotPoint(hotPoint, matrix);
        const vector3& position = target->m_position;
        offset += PositionOf(matrix) - position;
    }
    result += offset;
    return result;
}

void CMoveBehaviour::CMoveInfo::GetActors(CActor*& who, CActor*& target, CActor* self, CActor* sender, CActor* receiver) const {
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

CMoveBehaviour::CMoveBehaviour(const CMoveInfo& info, CActor* actor, CActor* target, int hotPoint)
    : CBehaviour(0, 0), m_info(0) {
    m_info = info;
    m_who.Link(actor);
    m_target.Link(target);
    m_hotPoint = hotPoint;
    m_point = m_info.Destination(*actor, target, hotPoint);
    m_start = actor->m_position;
    m_gravityEffect = GravityEffect(actor);
    actor->SetGravityEffect(0.0f);
    if (m_info.m_time != 0.0f)
        m_speeds = (m_point - m_start) * (1.0f / m_info.m_time);
    else
        m_speeds.SetAll(0.0f);
    if (info.m_kind != CMoveInfo::kAccelerate) {
        EditVelocity(m_who.operator->()).SetAll(0.0f);
        m_timeToSpeed = 0.0f;
    } else {
        int hasSpeed = IsSet(m_info.m_speed);
        float speed = hasSpeed ? m_info.m_speed : m_who->CurrentVelocity()->Length();
        if (speed <= 0.0f)
            speed = 5.0f;
        vector3 direction = Way(m_point, m_who->m_position);
        direction.y = 0.0f;
        float square = direction.x * direction.x + direction.z * direction.z;
        int isFar = square >= 1e-25f;
        if (isFar) {
            float scale = x_1oversqrt__Ff(square);
            direction.x *= scale;
            direction.z *= scale;
        }
        if (!isFar)
            direction.Set(1.0f, 0.0f, 0.0f);
        if (hasSpeed) {
            EditVelocity(m_who.operator->()) = direction;
            EditVelocity(m_who.operator->()) *= -speed;
        } else {
            m_info.m_speed = speed;
        }
        float height = m_point.y - m_who->m_position.y;
        float climb = m_info.m_speed;
        if (height < 0.0f)
            climb = -climb;
        m_speeds.Set(0.0f, climb, 0.0f);
        m_timeToSpeed = m_info.m_time * 0.5f;
        if (m_timeToSpeed <= 0.0f)
            m_timeToSpeed = Distance(height) * 2.0f / speed;
    }
}

// Property names, type (4 = flags, 13 = float, 14 = name from a list), field offset and unit scale
const CProperty CMoveBehaviour::CMoveInfo::MemberProperties[] = {
    {"M", 14, 0, 0},              // m_who
    {"D", 14, 4, 0},              // m_target
    {"K", 14, 8, 0},              // m_kind
    {"T", 13, 12, 0},             // m_time
    {"S", 13, 16, 0},             // m_speed
    {"ok", 14, 32, 0},            // m_space
    {"X", 13, 20, 0},             // m_offset
    {"Y", 13, 24, 0},
    {"Z", 13, 28, 0},
    {"F", 4, 36, 0}, // m_flags
    {0, 0, 0, 0},
};

void CMoveBehaviour::Update(float dt) {
    static const float kShortTime = 0.001f;
    CBehaviour::Update(dt);
    int isDone = 0;
    if (IsEmpty(m_who)) {
        isDone = 1;
    } else {
        float time = m_time;
        float timeLeft = m_info.m_time - time;
        if (m_info.m_time != 0.0f && timeLeft <= kShortTime)
            isDone = 1;
        switch (m_info.m_kind) {
        case CMoveInfo::kPosition:
        case CMoveInfo::kStartPosition: {
            vector3 next;
            if (m_info.m_speed != 0.0f) {
                vector3 step = m_point - m_who->m_position;
                float length = step.Length();
                if (length <= m_info.m_speed * dt) {
                    isDone = 1;
                    next = m_point;
                } else {
                    step *= m_info.m_speed / length * dt;
                    next = m_who->m_position + step;
                }
            } else {
                next = isDone ? m_point : m_start + m_speeds * m_time;
            }
            if (m_info.m_flags & 1)
                m_who->SetMovementTowards(next);
            else
                m_who->SetPosition(next);
            break;
        }
        case CMoveInfo::kFollow: {
            vector3 next = m_info.Destination(*m_who, m_target.Get(), m_hotPoint);
            m_point = next;
            if (m_info.m_speed != 0.0f) {
                vector3 step = m_point - m_who->m_position;
                float length = step.Length();
                if (length <= m_info.m_speed * dt) {
                    isDone = 1;
                    next = m_point;
                } else {
                    step *= m_info.m_speed / length * dt;
                    next = m_who->m_position + step;
                }
            } else if (isDone) {
                next = m_point;
            } else {
                float time = m_info.m_time - m_time;
                vector3 step = m_point - m_who->m_position;
                next = m_who->m_position + step * dt * (1.0f / (dt + time));
            }
            if (m_info.m_flags & 1)
                m_who->SetMovementTowards(next);
            else
                m_who->SetPosition(next);
            break;
        }
        case CMoveInfo::kAccelerate: {
            m_point = m_info.Destination(*m_who, m_target.Get(), m_hotPoint);
            vector3& velocity = EditVelocity(m_who.operator->());
            if (!isDone) {
                if (m_timeToSpeed > 0.0f) {
                    m_timeToSpeed -= dt;
                    if (m_timeToSpeed >= kShortTime) {
                        vector3 change = m_speeds - velocity;
                        velocity.x += dt * change.x / m_timeToSpeed;
                        velocity.y += dt * change.y / m_timeToSpeed;
                        velocity.z += dt * change.z / m_timeToSpeed;
                    } else {
                        velocity = m_speeds;
                        m_timeToSpeed = 0.0f;
                    }
                } else {
                    vector3 way = m_point - m_who->m_position;
                    m_speeds = way;
                    m_speeds *= 1.0f / timeLeft;
                    vector3 change = m_speeds - velocity;
                    velocity.x += dt * change.x / timeLeft;
                    velocity.y += dt * change.y / timeLeft;
                    velocity.z += dt * change.z / timeLeft;
                    if (velocity.LengthSquared() * (dt * dt) >= way.LengthSquared())
                        isDone = 1;
                }
            }
            if (isDone) {
                m_who->SetMovementTowards(m_point);
                velocity.SetAll(0.0f);
            }
            break;
        }
        }
    }
    if (isDone) {
        if (IsSet(m_who) && GravityEffect(m_who.operator->()) == 0.0f)
            m_who->SetGravityEffect(m_gravityEffect);
        End();
    }
}

// A message of an inline function, not used in this build.
extern const char lbl_8026CA58[] = "Blocking on an async load for CRC=%x.\n";

CMoveBehaviour::CMoveInfo::CMoveInfo() : m_who(0), m_target(0), m_kind(0), m_time(0.0f), m_speed(0.0f) {
    m_offset.SetAll(0.0f);
    m_space = 0;
    m_flags = 0;
}

CMoveBehaviour::~CMoveBehaviour() {}

void CMoveBehaviour::Start() { CBehaviour::Start(); }

void CMoveBehaviour::Stop() { CBehaviour::Stop(); }

void CMoveBehaviour::End() { CBehaviour::End(); }

int CMoveBehaviour::CMoveInfo::ParseProperty(CTextFileParser& parser) {
    int found = 0;
    if (parser.GetProperty(this, MemberProperties)) {
        found = 1;
        if (parser == "M")
            m_who++;
    }
    return found;
}
