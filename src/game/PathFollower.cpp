// Vexx (GJXP51) - CPathFollower and CPrecisePathFollower: move an actor along a path
// INFERRED: the file name, from the class.
// Range: 0x8010F3C0 - 0x8011157C (8636 bytes, 40 functions). Built with -mps-float.
#pragma implementation "path_followers.hpp"
// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_8026CA84[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8026CAB0[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8026CACC[] = "";
extern const char lbl_8026CAD0[] = "Filename not saved in release builds.";

#include "game/actor_parts.hpp"
#include "game/camera_behaviors.hpp"
#include "game/path_followers.hpp"
// Inline functions of this file are only used in place: the name keeps the compiler from writing separate copies.
#pragma interface "path_followers_inlines"

extern "C" {
CBasePath* PathWithName__6CPathsCFPCc(const void* paths, const char* name); // PathWithName__6CPathsCFPCc
extern class CGame* _g_Game;
void LogWarning__5CGameFPCce(CGame* self, const char* format, ...);
}

inline vector3 operator*(const vector3& v, float scale) { return vector3(v.x * scale, v.y * scale, v.z * scale); }
inline vector3 operator-(const vector3& a, const vector3& b) { return vector3(a.x - b.x, a.y - b.y, a.z - b.z); }
inline float Dot(const vector3& a, const vector3& b) { return a.x * b.x + a.y * b.y + a.z * b.z; }

// A path follower without a kind has no properties.
extern const CProperty m_MemberProperties__13CPathFollower[] = {{0, 0, 0, 0}};
extern const char lbl_8026CB08[] = "Could not find path named: '%s'";

inline int CPathFollower::ParseBaseProperty(CTextFileParser& parser) {
    int found = 0;
    if (parser.GetProperty(this, m_MemberProperties__13CPathFollower))
        found = 1;
    return found;
}

void CPathFollower::DoActions(int actions, int node) {
    if (actions & 1)
        Pause();
    if (actions & 4)
        ClearPath();
    if (actions & 0x1000)
        SetStopNode(-1);
    if (actions & 8)
        Stop();
    if (actions & 0x40)
        SetDirection(1);
    if (actions & 0x80)
        SetDirection(0);
    if (actions & 0x100)
        SetDirection(!m_isForward);
    if (actions & 0x200)
        SetDirectionTowardsNode(node);
    if (actions & 0x400) {
        if (node == -1)
            node = NextNode();
        SetStopNode(node);
    }
    if (actions & 0x800) {
        if (node == -1)
            node = NextNode();
        GoToNode(node);
    }
    if (actions & 0x20)
        ToggleStop();
    else if (actions & 0x10)
        Resume();
}

void CPathFollower::SetDirectionTowardsNode(int node) {
    if (node != -1 && m_path) {
        CBasePath* path = m_path;
        int last = path->GetCount() - 1;
        int before, after;
        GetSurroundingNodes(before, after);
        int isForward = node >= after;
        switch (path->GetType()) {
        case CBasePath::kOnce:
            break;
        case CBasePath::kLoop: {
            int to = after, from = before;
            int forward = node + (last - to);
            if (node >= to)
                forward = to - node;
            int back = node <= from ? node - from : last - node + from;
            isForward = forward <= back;
            break;
        }
        case CBasePath::kThereAndBack:
            if (path->IsReturning(m_time))
                isForward = node < after;
            break;
        }
        SetDirection(isForward);
    }
}

int CPathFollower::NextNode() const {
    int before;
    int next = -1;
    if (m_path) {
        GetSurroundingNodes(before, next);
        if (before == next) {
            int isReturning = m_path->IsReturning(m_time);
            int isLoop = m_path->GetType() == CBasePath::kLoop;
            next = m_isForward && !isReturning ? next + 1 : next - 1;
            if (next > LastNode())
                next = isLoop ? FirstNode() : LastNode() - 1;
            else if (next < FirstNode())
                next = isLoop ? LastNode() : FirstNode() + 1;
        } else if (!m_isForward) {
            next = before;
        }
    }
    return next;
}

void CPathFollower::GetSurroundingNodes(int& before, int& after) const {
    before = -1;
    after = -1;
    CBasePath* path = m_path;
    if (path) {
        int last = path->GetCount() - 1;
        if (m_time <= 0.0f) {
            before = 0;
            after = 0;
        } else if (m_time >= path->m_length) {
            before = last;
            after = last;
        } else if (path->GetType() == CBasePath::kLoop && m_time >= path->GetPoint(last)->m_leaveTime) {
            before = last;
            after = 0;
        } else {
            int isFound = 0;
            for (int i = 0; !isFound && i <= last; i++) {
                int next;
                if (i == last)
                    next = path->GetType() == CBasePath::kLoop ? 0 : i;
                else
                    next = i + 1;
                const CPathNode* node = path->GetPoint(i);
                const CPathNode* nextNode = path->GetPoint(next);
                if (m_time >= node->m_arriveTime && m_time < nextNode->m_arriveTime) {
                    before = i;
                    isFound = 1;
                    after = m_time <= node->m_leaveTime ? i : next;
                } else if (path->GetType() == CBasePath::kThereAndBack) {
                    float arriveTime = nextNode->m_returnArriveTime;
                    if (m_time >= arriveTime && m_time < node->m_returnArriveTime) {
                        before = next;
                        isFound = 1;
                        after = m_time <= nextNode->m_returnLeaveTime ? next : i;
                    }
                }
            }
        }
    }
}

void CPathFollower::AdvanceTime(float dt) {
    float now = m_time;
    float time = !m_isForward ? now - dt : now + dt;
    CBasePath* path = m_path;
    if (path && !IsStopped() && !IsPaused() && dt != 0.0f) {
        float left = TimeUntilStoppedByTarget(dt);
        if (left > 0.0f) {
            time = TimeAfter(left);
            m_stopNode = -1;
            m_isAtStopNode = 1;
            Stop();
        } else {
            int isOnce = path->GetType() == CBasePath::kOnce;
            if (time <= 0.0f) {
                if (isOnce) {
                    time = 0.0f;
                } else {
                    if (m_isForward)
                        time = -time;
                    else
                        time = path->m_length - time;
                    m_isAtEnd = 1;
                }
            } else if (time >= path->m_length) {
                if (isOnce) {
                    time = path->m_length;
                    m_isAtEnd = 1;
                } else {
                    float past = time - path->m_length;
                    time = !m_isForward ? path->m_length - time : past;
                }
            }
        }
        SetTime(time);
    }
}

inline int Compare(float a, float b) { return a > b ? 1 : a < b ? -1 : 0; }

float CPathFollower::TimeUntilStoppedByTarget(float dt) const {
    float result = 0.0f;
    if (m_stopNode != -1) {
        float time = m_time;
        float timeAfter = TimeAfter(dt);
        const CPathNode* node = m_path->GetPoint(m_stopNode);
        float arrive = m_path->IsReturning(m_time) ? node->m_returnArriveTime : node->m_arriveTime;
        if (Compare(arrive, time) != Compare(arrive, timeAfter)) {
            float left = arrive - time;
            if (left < 0.0f)
                left = -left;
            result = left;
        }
    }
    return result;
}

float CPathFollower::CheckAdvanceTime(float dt) {
    float now = m_time;
    float time = TimeAfter(dt);
    CBasePath* path = m_path;
    float result = dt;
    if (!path || IsStopped() || IsPaused() || result <= 0.0f) {
        result = 0.0f;
    } else {
        float left = TimeUntilStoppedByTarget(result);
        if (left > 0.0f) {
            result = left;
        } else {
            int isOnce = path->GetType() == CBasePath::kOnce;
            const float kShortTime = 0.001f;
            if (time <= 0.0f) {
                if (isOnce)
                    result = now + kShortTime;
            } else if (time >= path->m_length) {
                if (isOnce)
                    result = path->m_length - now + kShortTime;
            }
        }
    }
    return result;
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

inline int NodeOnWayBack(int node) {
    if (node == 0)
        return 1;
    return node - 1;
}

// The nodes before and after a time, in the direction of the movement. Returns 1 if it waits at a node.
extern "C" int FindToAndFromNodes__FRiRiRC5CPathif(int& from, int& to, const CBasePath* path, int isForward, float time) {
    int isWaiting = 0;
    int isReturning = path->IsReturning(time);
    int first = 0;
    int isLoop = path->GetType() == CBasePath::kLoop;
    int last = path->LastIndex();
    float t = Limited(time, 0.0f, path->m_length);
    vector3 position;
    if (isForward && !isReturning) {
        from = path->GetPosition(t, &position, 0, 0);
        if (from == last)
            to = isLoop ? first : last - 1;
        else
            to = from + 1;
        const CPathNode* node = path->GetPoint(from);
        if (t >= node->m_arriveTime && t <= node->m_leaveTime)
            isWaiting = 1;
    } else if (!isForward && !isReturning) {
        int number = path->GetPosition(t, &position, 0, 0);
        to = number;
        const CPathNode* node = path->GetPoint(number);
        if (t >= node->m_arriveTime && t <= node->m_leaveTime) {
            isWaiting = 1;
            from = to;
            to = from - 1;
        } else {
            from = to + 1;
        }
        if (to < 0) {
            if (!isLoop)
                to = from + 1;
            else
                to = last;
            from = first;
        } else if (from > last) {
            from = first;
        }
        node = path->GetPoint(from);
        if (t >= node->m_arriveTime && t <= node->m_leaveTime)
            isWaiting = 1;
    } else if (isForward) {
        from = path->GetPosition(t, &position, 0, 0);
        to = NodeOnWayBack(from);
        const CPathNode* node = path->GetPoint(from);
        if (t >= node->m_returnArriveTime && t <= node->m_returnLeaveTime)
            isWaiting = 1;
    } else {
        to = path->GetPosition(t, &position, 0, 0);
        const CPathNode* node = path->GetPoint(to);
        if (t >= node->m_returnArriveTime && t <= node->m_returnLeaveTime) {
            isWaiting = 1;
            from = to;
            to = from + 1;
        } else {
            from = NodeOnWayBack(to);
        }
    }
    return isWaiting;
}

void CPrecisePathFollower::Advance(float dt) {
    CBasePath* path = m_path;
    if (path) {
        int from = -1, to = -1;
        int wasWaiting = FindToAndFromNodes__FRiRiRC5CPathif(from, to, path, m_isForward, m_time);
        AdvanceTime(dt);
        int newFrom = -1, newTo = -1;
        int isWaiting = FindToAndFromNodes__FRiRiRC5CPathif(newFrom, newTo, path, m_isForward, m_time);
        if (newFrom != from || newTo != to) {
            m_nodeNow = newFrom;
            m_node = newFrom;
            if (isWaiting) {
                m_leftNodeNow = -1;
            } else {
                m_leftNodeNow = newFrom;
                m_leftNode = newFrom;
            }
        } else {
            m_nodeNow = -1;
            int left = -1;
            if (wasWaiting && !isWaiting)
                left = newFrom;
            m_leftNodeNow = left;
        }
    }
}

// Property names, type (8 = on or off, 13 = float), field offset and unit scale
extern const CProperty m_MemberProperties__20CPrecisePathFollower[] = {
    {"SlidesOnPath", 8, 72, 0},       // m_isSliding
    {"FreePathY", 8, 68, 0},          // m_isHeightFree
    {"PathEndBounce", 13, 76, 0},     // m_bounce
    {"PathRelease1Speed", 13, 80, 0}, // m_release1Speed
    {"PathRelease2Speed", 13, 84, 0}, // m_release2Speed
    {"PathFriction", 13, 88, 0},      // m_friction
    {"PathPush", 13, 92, 0},          // m_push
    {"PathSlideWarpsBack", 8, 96, 0}, // m_doesWarpBack
    {0, 0, 0, 0},
};

void CPrecisePathFollower::Start(CActor& actor) {
    CBasePath* path = m_path;
    if (path) {
        vector3 position = m_useCenter ? actor.m_center : actor.m_position;
        quaternion rotation = actor.Rotation();
        m_startNode = path->m_isAbsolute ? path->ClosestNodeIndex(position) : 0;
        const CPathNode* node = path->GetPoint(m_startNode);
        SetTime(node->m_arriveTime);
        if (path->m_isAbsolute) {
            m_offset.SetAll(0.0f);
        } else {
            vector3& offset = m_offset;
            offset = actor.m_position - node->Position();
        }
        if (actor.m_physics) {
            actor.m_physics->m_velocity.SetAll(0.0f);
            actor.m_physics->m_vector40.SetAll(0.0f);
        }
        actor.m_move.SetAll(0.0f);
        path->GetNextPosition(m_time, &position, &rotation, 0);
        if (path->m_isAbsolute)
            actor.SetPosition(position);
        actor.SetRotation(rotation);
        SetResetSoon(0);
        if (!m_isSliding)
            actor.m_viewFlags &= ~8;
    }
}

inline float NotAbove(float value, float limit) {
    float result;
    if (value <= limit)
        result = value;
    else
        result = limit;
    return result;
}
inline float NotBelow(float value, float limit) {
    float result;
    if (value >= limit)
        result = value;
    else
        result = limit;
    return result;
}

#include "game/collision_record.hpp"
struct CCollisionResponse {
    CCollisionResponse() {
        m_kind = 1;
        m_flags = 4;
        m_word4 = 0;
        m_word24 = 0;
    }

    int m_kind;  // 0
    int m_word4;
    int m_flags; // 8
    int words12[3];
    int m_word24;
    int m_word28;
};

void CPrecisePathFollower::AdvanceMovementAlongSlidingPath(CActor& actor, float dt, const vector3*) {
    CBasePath* path = m_path;
    float time = m_time;
    vector3 tangent = path->UnitTangent(time);
    float speedY = actor.Velocity().y;
    if (m_isHeightFree) {
        tangent.y = 0.0f;
        float length = tangent.Length();
        if (length > 0.0f)
            tangent /= length;
    }
    float push = m_push;
    float drive = path->IsReturning(time) ? -push : push;
    float speed = Dot(actor.Velocity(), tangent);
    float friction = m_friction * (actor.m_physics ? actor.m_physics->m_value20 : 0.0f);
    if (friction != 0.0f) {
        friction *= dt;
        if (speed < 0.0f)
            speed = NotAbove(speed + friction, 0.0f);
        else
            speed = NotBelow(speed - friction, 0.0f);
    }
    actor.EditVelocity() = tangent * speed;
    if (m_isHeightFree)
        actor.EditVelocity().y = speedY;

    float advance = (drive + speed) * dt;
    int isAtStart = 0;
    int isAtEnd = 0;
    if (path->GetType() != CBasePath::kLoop) {
        if (time + advance <= 0.0f) {
            advance = -time;
            isAtStart = 1;
        } else if (time + advance >= path->m_length) {
            float left = path->m_length - time;
            isAtEnd = 1;
            advance = NotBelow(left, 0.0f);
        }
    }
    vector3 next;
    NextPosition(advance, &next, 0, 0);
    CCollision collision;
    const vector3& oldPosition = actor.m_position;
    vector3 step = next - oldPosition;
    if (m_isHeightFree)
        step.y = speedY * dt;

    int hasHitEnd = 0;
    CCollisionResponse response;
    int hasHitStart = 0;
    if (actor.Move(step, collision, response, 0)) {
        SetDirection(advance >= 0.0f);
        Advance(advance < 0.0f ? -advance : advance);
        hasHitStart = isAtStart;
        hasHitEnd = isAtEnd;
    } else {
        Advance(advance * collision.m_contact.m_fraction);
    }

    vector3 newTangent = path->UnitTangent(m_time);
    float newSpeedY = actor.Velocity().y;
    if (m_isHeightFree) {
        newTangent.y = 0.0f;
        float length = newTangent.Length();
        if (length > 0.0f)
            newTangent /= length;
    }
    float newSpeed = Dot(actor.Velocity(), newTangent);
    actor.EditVelocity() = newTangent * newSpeed;
    if (m_isHeightFree)
        actor.EditVelocity().y = newSpeedY;

    float release;
    if (hasHitStart)
        release = m_release1Speed;
    else if (hasHitEnd)
        release = m_release2Speed;
    else
        return;
        unsigned char isReleased =
            release == 0.0f || (release > 0.0f && actor.EditVelocity().LengthSquared() >= release * release);
        if (isReleased) {
            actor.Slot25(0);
            actor.m_viewFlags |= 8;
        } else if (m_isHeightFree) {
            actor.EditVelocity().x *= -m_bounce;
            actor.EditVelocity().z *= -m_bounce;
        } else {
            actor.EditVelocity() *= -m_bounce;
        }
        if (hasHitEnd && !isReleased && m_doesWarpBack) {
            SetResetSoon(1);
            m_useCenter = 1;
        }
    
}

void CPrecisePathFollower::AdvanceMovementAlongLiteralPath(CActor& actor, float dt, const vector3* offset) {
    CBasePath* path = m_path;
    vector3 position;
    quaternion rotation = actor.Rotation();
    vector3 scale = actor.m_scale;
    float advance = CheckAdvanceTime(dt);
    NextPosition(advance, &position, &rotation, &scale);
    if (offset)
        position += *offset;
    const vector3& oldPosition = actor.m_position;
    vector3 step = position - oldPosition;
    vector3& velocity = actor.EditVelocity();
    velocity = advance == 0.0f ? vector3(0.0f, 0.0f, 0.0f) : step * (1.0f / advance);
    if (m_isJump) {
        actor.SetPosition(position);
        m_isJump = 0;
    } else {
        vector3& move = actor.m_move;
        move += step;
    }
    if (m_path) {
        Advance(advance);
        if (path->m_turns)
            actor.Turn(&rotation, 0, 0, 0, 0, 0);
        if (path->m_scales)
            actor.Scale(scale, 1, 0);
    }
}

int CPathFollower::ResetSoon() const { return 0; }

void CPathFollower::SetResetSoon(int) {}

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
void CPathFollower::SetTime(float time) {
    m_isTimeSet = 1;
    m_time = time;
}

int CPrecisePathFollower::ResetSoon() const { return m_resetSoon; }

void CPrecisePathFollower::SetResetSoon(int value) { m_resetSoon = value; }

CPathFollower::~CPathFollower() {}

int CPathFollower::ParseProperty(CTextFileParser& parser) { return ParseBaseProperty(parser); }

int CPathFollower::SetPathByName(const char* name, const CLevel& level) {
    int isFound = 0;
    CBasePath* path = PathWithName__6CPathsCFPCc(level.m_paths, name);
    if (!path) {
        LogWarning__5CGameFPCce(_g_Game, lbl_8026CB08, name);
    } else {
        isFound = 1;
        ClearPath();
        SetPath(path);
    }
    return isFound;
}

// Not read by any code
extern const char lbl_8026CC6C[] = "Blocking on an async load for CRC=%x.\n";
extern const float lbl_8026CC94 = 0.5f;
extern const float lbl_8026CC98 = 0.0f;
extern const float lbl_8026CC9C = 0.0f;

void CPathFollower::Reset() {
    SetTime(0.0f);
    m_isAtEnd = 0;
    m_isAtStopNode = 0;
    m_isJump = 0;
}

void CPathFollower::SetPath(CBasePath* path) {
    m_path = path;
    SetTime(0.0f);
}

void CPathFollower::SetStopNode(int node) {
    m_stopNode = node;
    m_isAtStopNode = 0;
}

void CPathFollower::Stop() { m_isStopped = 1; }

extern "C" int FirstNode__13CPathFollowerCFv(const CPathFollower* self) { return self->FirstNode(); }

void CPathFollower::ToggleStop() {
    if (m_isStopped)
        Resume();
    else
        Stop();
}

void CPathFollower::Pause() { m_isPaused = 1; }

void CPathFollower::ClearPath() { m_path = 0; }

void CPathFollower::Resume() { m_isStopped = 0; }

void CPathFollower::Reverse() { SetDirection(!m_isForward); }

void CPathFollower::SetDirection(int isForward) { m_isForward = isForward; }

void CPathFollower::GoToNode(int node) {
    if (node != -1 && m_path) {
        m_isJump = 1;
        float time = m_path->GetPoint(node)->m_arriveTime;
        SetTime(time);
        m_node = node;
        m_nodeNow = node;
        m_leftNodeNow = -1;
        if (node == m_stopNode) {
            Stop();
            m_stopNode = -1;
            m_isAtStopNode = 1;
        }
    }
}

CPrecisePathFollower::CPrecisePathFollower() { SetDefaults(); }

void CPrecisePathFollower::SetDefaults() {
    m_resetSoon = 0;
    m_useCenter = 0;
    m_isHeightFree = 0;
    m_isSliding = 0;
    m_bounce = 0.0f;
    m_release1Speed = -1.0f;
    m_release2Speed = -1.0f;
    m_friction = 0.0f;
    m_push = 0.0f;
    m_doesWarpBack = 0;
}

void CPrecisePathFollower::SetTime(float time) {
    m_isTimeSet = 1;
    m_time = time;
    if (m_path) {
        m_leftNode = -1;
        if (time == 0.0f) {
            m_leftNodeNow = -1;
            m_node = m_startNode;
            m_nodeNow = m_startNode;
        } else {
            vector3 position;
            m_node = m_path->GetPosition(time, &position, 0, 0);
        }
    }
}

int CPrecisePathFollower::IsEmpty() const { return m_isSliding == 0; }

extern "C" int IsProperty__20CPrecisePathFollowerFRC15CTextFileParser(const CTextFileParser& parser) { return parser.IsProperty(m_MemberProperties__20CPrecisePathFollower) != 0; }

int CPrecisePathFollower::ParseProperty(CTextFileParser& parser) {
    int found = 0;
    if (parser.GetProperty(this, m_MemberProperties__20CPrecisePathFollower) || ParseBaseProperty(parser))
        found = 1;
    return found;
}

void CPrecisePathFollower::SetPath(CBasePath* path) {
    m_path = path;
    SetTime(0.0f);
    if (m_isSliding && m_path)
        m_path->NormalizeByDistance();
}

void CPrecisePathFollower::AdvanceActor(CActor& actor, float dt, const vector3* offset) {
    if (m_path) {
        if (!m_isStopped || m_isTimeSet) {
            if (m_isStopped)
                dt = 0.0f;
            if (m_isSliding)
                AdvanceMovementAlongSlidingPath(actor, dt, offset);
            else
                AdvanceMovementAlongLiteralPath(actor, dt, offset);
            m_isTimeSet = 0;
        } else {
            m_nodeNow = -1;
            m_leftNodeNow = -1;
        }
    }
}
