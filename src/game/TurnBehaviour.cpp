// Vexx (GJXP51) - CTurnBehaviour: turns an actor towards a point or another actor
// INFERRED: the file name, from the class.
// Range: 0x80112A78 - 0x80113518 (2720 bytes, 11 functions). Built with -mps-float.
#pragma interface
#include "game/actor_ref.hpp"
#include "game/behaviour.hpp"

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_8026D0E0[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8026D10C[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8026D128[] = "Filename not saved in release builds.";
}

extern "C" {
float x_MinAngleDiff__Fff(float to, float from);
float WorldYawTo__6CActorCFRC7vector3(const CActor* self, const vector3& point); // heading to a point
void SetRotations__6CActorFRC7radian3(CActor* self, const vector3& angles);
}

inline vector3 operator*(const vector3& v, float scale) { return vector3(v.x * scale, v.y * scale, v.z * scale); }
inline vector3 operator+(const vector3& a, const vector3& b) { return vector3(a.x + b.x, a.y + b.y, a.z + b.z); }

// Not read by any code
extern const float lbl_8026D150 = 0.0f;

// Who turns, to what, and how
class CTurnInfo {
public:
    enum Who { kNobody, kSender, kReceiver, kSelf, kOwnerOfSender, kOwnerOfReceiver, kPlayer };
    enum Kind { kPosition, kCenter, kFollow };
    enum Space { kLevel, kActor };

    CTurnInfo();
    // The same values, for an object that gets others at once
    CTurnInfo(int)
        : m_who(0), m_target(0), m_kind(0), m_time(0.0f), m_speed(0.0f) {
        m_offset.SetAll(0.0f);
        m_space = 0;
        m_flags = 0;
    }
    vector3 PositionToTurnTowards(const CActor& actor, const CActor* target) const;
    void GetActors(CActor*& who, CActor*& target, CActor* self, CActor* sender, CActor* receiver) const;
    void Turn(CActor& actor, const CActor* target) const;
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

class CTurnBehaviour : public CBehaviour {
public:
    CTurnBehaviour(const CTurnInfo& info, CActor* actor, CActor* target);
    virtual ~CTurnBehaviour();
    virtual void Start();
    virtual void Stop();
    virtual void End();
    virtual void Update(float dt);

private:
    CTurnInfo m_info;       // 28
    ActorRef m_who;         // 72
    ActorRef m_target;      // 84
    vector3 m_point;        // 96
    vector3 m_speeds;       // 108
    vector3 m_startAngles;  // 120
};

vector3 CTurnInfo::PositionToTurnTowards(const CActor&, const CActor* target) const {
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
    case kCenter:
        if (target)
            result = target->m_center;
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

void CTurnInfo::GetActors(CActor*& who, CActor*& target, CActor* self, CActor* sender, CActor* receiver) const {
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

CTurnBehaviour::CTurnBehaviour(const CTurnInfo& info, CActor* actor, CActor* target) : CBehaviour(0, 0), m_info(0) {
    m_info = info;
    m_who.Link(actor);
    m_target.Link(target);
    m_point = m_info.PositionToTurnTowards(*actor, target);
    m_startAngles = actor->Angles();
    m_speeds.Clear();
    if (m_info.m_flags & 1)
        m_speeds.y = x_MinAngleDiff__Fff(WorldYawTo__6CActorCFRC7vector3(m_who.operator->(), m_point), m_startAngles.y) / m_info.m_time;
}

// Property names, type (4 = flags, 13 = float, 14 = name from a list), field offset and unit scale
extern const float lbl_8026D264;
extern const CProperty lbl_8026D184[] = {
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
    if (m_who.IsEmpty()) {
        isDone = 1;
    } else {
        isDone = m_time >= m_info.m_time;
        switch (m_info.m_kind) {
        case CTurnInfo::kPosition:
        case CTurnInfo::kCenter: {
            vector3 angles = m_startAngles + m_speeds * (isDone ? m_info.m_time : m_time);
            if (m_info.m_flags & 1)
                m_who->EditAngles().y = angles.y;
            break;
        }
        case CTurnInfo::kFollow: {
            if (m_target.IsSet())
                m_point = m_info.PositionToTurnTowards(*m_who, m_target);
            float x = m_point.x - m_who->m_position.x;
            float z = m_point.z - m_who->m_position.z;
            float heading = x_atan2__Fff(x, z) - 3.1415927f;
            float next;
            if (isDone) {
                next = heading;
            } else {
                float time = m_time;
                float timeLeft = m_info.m_time - time;
                float change = x_MinAngleDiff__Fff(heading, m_who->Angles().y);
                next = m_who->Angles().y + change * dt / (dt + timeLeft);
            }
            m_who->EditAngles().y = next;
            break;
        }
        }
    }
    if (isDone)
        End();
}

// A message of an inline function, not used in this build.
extern const char lbl_8026D238[] = "Blocking on an async load for CRC=%x.\n";

CTurnInfo::CTurnInfo() : m_who(0), m_target(0), m_kind(0), m_time(0.0f), m_speed(0.0f) {
    m_offset.SetAll(0.0f);
    m_space = 0;
    m_flags = 0;
}

void CTurnInfo::Turn(CActor& actor, const CActor* target) const {
    vector3 point = PositionToTurnTowards(actor, target);
    vector3 angles = actor.Angles();
    if (m_flags & 1)
        angles.y = WorldYawTo__6CActorCFRC7vector3(&actor, point);
    SetRotations__6CActorFRC7radian3(&actor, angles);
}

CTurnBehaviour::~CTurnBehaviour() {}

void CTurnBehaviour::Start() { CBehaviour::Start(); }

void CTurnBehaviour::Stop() { CBehaviour::Stop(); }

void CTurnBehaviour::End() { CBehaviour::End(); }

int CTurnInfo::ParseProperty(CTextFileParser& parser) {
    int found = 0;
    if (parser.GetProperty(this, lbl_8026D184)) {
        found = 1;
        if (parser.IsName("M"))
            m_who++;
    }
    return found;
}

extern const float lbl_8026D264 = 0.017453292f; // radians in a degree
