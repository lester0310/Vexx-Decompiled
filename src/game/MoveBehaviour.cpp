// Vexx (GJXP51) - CMoveBehaviour: moves an actor to a point or to another actor
// INFERRED: the file name, from the class.
// Range: 0x8010E164 - 0x8010F3C0 (4700 bytes, 10 functions). Built with -mps-float.
#pragma interface
#include "game/actor_ref.hpp"
#include "game/behaviour.hpp"

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_8026C8E8[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8026C914[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8026C930[] = "Filename not saved in release builds.";
}

extern "C" {
float x_1oversqrt__Ff(float);
void SetMovementTowards__6CActorFRC7vector3(CActor* self, const vector3& position); // moves without a change of the height
const vector3& CurrentVelocity__6CActorCFv(const CActor* self);          // velocity
}

inline vector3 operator*(const vector3& v, float scale) { return vector3(v.x * scale, v.y * scale, v.z * scale); }
inline vector3 operator-(const vector3& a, const vector3& b) { return vector3(a.x - b.x, a.y - b.y, a.z - b.z); }
inline vector3 operator+(const vector3& a, const vector3& b) { return vector3(a.x + b.x, a.y + b.y, a.z + b.z); }

// Not read by any code
extern const float lbl_8026C958 = 0.0f;

struct matrix4 {
    vector3 Position() const { return vector3(m_values[12], m_values[13], m_values[14]); }
    float m_values[16];
};

inline vector3 Way(const vector3& to, const vector3& from) { return to - from; }
inline float Distance(float value) {
    if (value < 0.0f)
        value = -value;
    return value;
}
inline int IsSet(float value) { return value != 0.0f; }

// Who moves, to what, and how
class CMoveInfo {
public:
    enum Who { kNobody, kSender, kReceiver, kSelf, kOwnerOfSender, kOwnerOfReceiver, kPlayer };
    enum Kind { kPosition, kCenter, kFollow, kAccelerate };
    enum Space { kLevel, kActor };

    CMoveInfo();
    // The same values, for an object that gets others at once
    CMoveInfo(int)
        : m_who(0), m_target(0), m_kind(0), m_time(0.0f), m_speed(0.0f) {
        m_offset.SetAll(0.0f);
        m_space = 0;
        m_flags = 0;
    }
    vector3 PositionToMoveTo(const CActor& actor, const CActor* target, int hotPoint) const;
    void GetActors(CActor*& who, CActor*& target, CActor* self, CActor* sender, CActor* receiver) const;
    virtual int ParseProperty(CTextFileParser& parser);

    int m_who;        // 0
    int m_target;     // 4
    int m_kind;       // 8
    float m_time;     // 12
    float m_speed;    // 16
    vector3 m_offset; // 20
    int m_space;      // 32
    int m_flags;      // 36
};

class CMoveBehaviour : public CBehaviour {
public:
    CMoveBehaviour(const CMoveInfo& info, CActor* actor, CActor* target, int hotPoint);
    virtual ~CMoveBehaviour();
    virtual void Start();
    virtual void Stop();
    virtual void End();
    virtual void Update(float dt);

private:
    CMoveInfo m_info;       // 28
    ActorRef m_who;         // 72
    ActorRef m_target;      // 84
    int m_hotPoint;         // 96: of the target, or a negative number
    vector3 m_point;        // 100
    vector3 m_speeds;       // 112
    vector3 m_start;        // 124
    float m_gravityEffect;  // 136: of the actor before the move
    float m_timeToSpeed;    // 140
};

vector3 CMoveInfo::PositionToMoveTo(const CActor&, const CActor* target, int hotPoint) const {
    vector3 result(0.0f, 0.0f, 0.0f);
    vector3 offset = m_offset;
    if (m_space == kActor && target)
        offset = target->UnscaledWorldDirection(offset);
    switch (m_kind) {
    case kCenter:
        if (target)
            result = target->m_center;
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
        offset += matrix.Position() - target->Position();
    }
    result += offset;
    return result;
}

void CMoveInfo::GetActors(CActor*& who, CActor*& target, CActor* self, CActor* sender, CActor* receiver) const {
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
    case kOwnerOfSender:
        who = sender->Owner();
        break;
    case kOwnerOfReceiver:
        who = receiver->Owner();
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
    case kOwnerOfSender:
        target = sender->Owner();
        break;
    case kOwnerOfReceiver:
        target = receiver->Owner();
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
    m_point = m_info.PositionToMoveTo(*actor, target, hotPoint);
    m_start = actor->m_position;
    m_gravityEffect = actor->GravityEffect();
    actor->SetGravityEffect(0.0f);
    if (m_info.m_time != 0.0f)
        m_speeds = (m_point - m_start) * (1.0f / m_info.m_time);
    else
        m_speeds.SetAll(0.0f);
    if (info.m_kind != CMoveInfo::kAccelerate) {
        m_who->EditVelocity().SetAll(0.0f);
        m_timeToSpeed = 0.0f;
    } else {
        int hasSpeed = IsSet(m_info.m_speed);
        float speed = hasSpeed ? m_info.m_speed : CurrentVelocity__6CActorCFv(m_who.operator->()).Length();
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
            m_who->EditVelocity() = direction;
            m_who->EditVelocity() *= -speed;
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
extern const CProperty lbl_8026C99C[] = {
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
    if (m_who.IsEmpty()) {
        isDone = 1;
    } else {
        float time = m_time;
        float timeLeft = m_info.m_time - time;
        if (m_info.m_time != 0.0f && timeLeft <= kShortTime)
            isDone = 1;
        switch (m_info.m_kind) {
        case CMoveInfo::kPosition:
        case CMoveInfo::kCenter: {
            vector3 next;
            if (m_info.m_speed != 0.0f) {
                vector3 step = m_point - m_who->Position();
                float length = step.Length();
                if (length <= m_info.m_speed * dt) {
                    isDone = 1;
                    next = m_point;
                } else {
                    step *= m_info.m_speed / length * dt;
                    next = m_who->Position() + step;
                }
            } else {
                next = isDone ? m_point : m_start + m_speeds * m_time;
            }
            if (m_info.m_flags & 1)
                SetMovementTowards__6CActorFRC7vector3(m_who.operator->(), next);
            else
                m_who->SetPosition(next);
            break;
        }
        case CMoveInfo::kFollow: {
            vector3 next = m_info.PositionToMoveTo(*m_who, m_target, m_hotPoint);
            m_point = next;
            if (m_info.m_speed != 0.0f) {
                vector3 step = m_point - m_who->Position();
                float length = step.Length();
                if (length <= m_info.m_speed * dt) {
                    isDone = 1;
                    next = m_point;
                } else {
                    step *= m_info.m_speed / length * dt;
                    next = m_who->Position() + step;
                }
            } else if (isDone) {
                next = m_point;
            } else {
                float time = m_info.m_time - m_time;
                vector3 step = m_point - m_who->Position();
                next = m_who->Position() + step * dt * (1.0f / (dt + time));
            }
            if (m_info.m_flags & 1)
                SetMovementTowards__6CActorFRC7vector3(m_who.operator->(), next);
            else
                m_who->SetPosition(next);
            break;
        }
        case CMoveInfo::kAccelerate: {
            m_point = m_info.PositionToMoveTo(*m_who, m_target, m_hotPoint);
            vector3& velocity = m_who->EditVelocity();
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
                    vector3 way = m_point - m_who->Position();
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
                SetMovementTowards__6CActorFRC7vector3(m_who.operator->(), m_point);
                velocity.SetAll(0.0f);
            }
            break;
        }
        }
    }
    if (isDone) {
        if (m_who.IsSet() && m_who->GravityEffect() == 0.0f)
            m_who->SetGravityEffect(m_gravityEffect);
        End();
    }
}

// A message of an inline function, not used in this build.
extern const char lbl_8026CA58[] = "Blocking on an async load for CRC=%x.\n";

CMoveInfo::CMoveInfo() : m_who(0), m_target(0), m_kind(0), m_time(0.0f), m_speed(0.0f) {
    m_offset.SetAll(0.0f);
    m_space = 0;
    m_flags = 0;
}

CMoveBehaviour::~CMoveBehaviour() {}

void CMoveBehaviour::Start() { CBehaviour::Start(); }

void CMoveBehaviour::Stop() { CBehaviour::Stop(); }

void CMoveBehaviour::End() { CBehaviour::End(); }

int CMoveInfo::ParseProperty(CTextFileParser& parser) {
    int found = 0;
    if (parser.GetProperty(this, lbl_8026C99C)) {
        found = 1;
        if (parser.IsName("M"))
            m_who++;
    }
    return found;
}
