// Vexx (GJXP51): scene_particles_link_events_suite
// Range: 0x80063790 - 0x8006AFA8 (30744 bytes, 44 functions).
// Owns .rodata 0x8025DFB8-0x80260620. The property tables and strings that no function here uses belong to inline functions of the same
// original file, which are in link_events_tail.cpp and link_events_part2.cpp. The order of the retail file must stay.
#include "game/predefined_link_events_parts.hpp"

extern "C" {
extern const char lbl_8025D5F4[];
extern const char lbl_8025D5F8[];
extern const char lbl_8025D87C[];
extern const char lbl_8025DA9C[];
extern const char lbl_8025DB24[];
extern const char lbl_8025DC2C[];
extern const char lbl_8025DDE8[];
extern const char lbl_8025DDEC[];
extern const char lbl_8025DE5C[];
extern const char lbl_8025DE64[];
extern const char lbl_8025DE68[];
extern const float lbl_80260748;
}

// The constants of the original file start before this unit and end after it, and those outside are read through their labels.
extern "C" {
extern const char lbl_8025D4E4[];   // "Special level name %s was specified but there was no fingered level."
extern const char lbl_8025D550[];   // "F"
extern const char lbl_8026073C[];   // "<finger>"
}

extern "C" {
void x_sincos__FfRfRf(float angle, float& sine, float& cosine);
float x_atan2__Fff(float y, float x);
float x_1oversqrt__Ff(float value);
float x_sin__Ff(float angle);
void fn_802256C0(CActor**);  // CActorTree::CDeepIterator::operator++
void fn_800E6308(CPortal*, CActor*, float);
void fn_800E77EC(CPortal*, CActor*);
}

inline void operator+=(radian3& a, const radian3& b) {
    a.x += b.x;
    a.y += b.y;
    a.z += b.z;
}

// A matrix with the position in the last row
struct CEventMatrix : public matrix4 {
    vector3 Position() const { return vector3(M[3][0], M[3][1], M[3][2]); }
    void Identity() {
        M[0][1] = M[0][2] = M[0][3] = M[1][0] = M[1][2] = M[1][3] = M[2][0] = M[2][1] = M[2][3] = M[3][0] = M[3][1] = M[3][2] = 0.0f;
        M[0][0] = M[1][1] = M[2][2] = M[3][3] = 1.0f;
    }
    void SetTranslation(const vector3& v) {
        M[3][0] = v.x;
        M[3][1] = v.y;
        M[3][2] = v.z;
    }
    void Translate(const vector3& v) {
        M[3][0] += v.x;
        M[3][1] += v.y;
        M[3][2] += v.z;
    }
    void PreMultiply(const CEventMatrix& other);
    void SetRotation(const radian3& angles);
    void RotateX(float angle);
    void RotateY(float angle);
    void RotateZ(float angle);
};
extern "C" CEventMatrix fn_802213BC(const CEventMatrix&, const CEventMatrix&);  // the product

inline void CEventMatrix::PreMultiply(const CEventMatrix& other) { *this = fn_802213BC(other, *this); }
inline void CEventMatrix::SetRotation(const radian3& angles) {
    float sx, cx, sy, cy, sz, cz;
    x_sincos__FfRfRf(angles.x, sx, cx);
    x_sincos__FfRfRf(angles.y, sy, cy);
    x_sincos__FfRfRf(angles.z, sz, cz);
    float sxsz = sx * sz;
    float sxcz = sx * cz;
    M[0][0] = cy * cz + sy * sxsz;
    M[0][1] = cx * sz;
    M[0][2] = cy * sxsz - sy * cz;
    M[1][0] = sy * sxcz - sz * cy;
    M[1][1] = cx * cz;
    M[1][2] = sy * sz + sxcz * cy;
    M[2][0] = cx * sy;
    M[2][1] = -sx;
    M[2][2] = cx * cy;
    M[0][3] = M[1][3] = M[2][3] = M[3][0] = M[3][1] = M[3][2] = 0.0f;
    M[3][3] = 1.0f;
}
inline void CEventMatrix::RotateX(float angle) {
    if (angle != 0.0f) {
        float s, c;
        x_sincos__FfRfRf(angle, s, c);
        CEventMatrix turn;
        turn.M[0][1] = turn.M[0][2] = turn.M[0][3] = turn.M[1][0] = turn.M[1][3] = turn.M[2][0] = turn.M[2][3] = turn.M[3][0] =
            turn.M[3][1] = turn.M[3][2] = 0.0f;
        turn.M[0][0] = turn.M[3][3] = 1.0f;
        turn.M[1][1] = c;
        turn.M[2][1] = -s;
        turn.M[1][2] = s;
        turn.M[2][2] = c;
        *this = fn_802213BC(turn, *this);
    }
}
inline void CEventMatrix::RotateY(float angle) {
    if (angle != 0.0f) {
        float s, c;
        x_sincos__FfRfRf(angle, s, c);
        CEventMatrix turn;
        turn.M[0][1] = turn.M[0][3] = turn.M[1][0] = turn.M[1][2] = turn.M[1][3] = turn.M[2][1] = turn.M[2][3] = turn.M[3][0] =
            turn.M[3][1] = turn.M[3][2] = 0.0f;
        turn.M[1][1] = turn.M[3][3] = 1.0f;
        turn.M[0][0] = c;
        turn.M[2][0] = s;
        turn.M[0][2] = -s;
        turn.M[2][2] = c;
        *this = fn_802213BC(turn, *this);
    }
}
inline void CEventMatrix::RotateZ(float angle) {
    if (angle != 0.0f) {
        float s, c;
        x_sincos__FfRfRf(angle, s, c);
        CEventMatrix turn;
        turn.M[0][2] = turn.M[0][3] = turn.M[1][2] = turn.M[1][3] = turn.M[2][0] = turn.M[2][1] = turn.M[2][3] = turn.M[3][0] =
            turn.M[3][1] = turn.M[3][2] = 0.0f;
        turn.M[2][2] = turn.M[3][3] = 1.0f;
        turn.M[0][0] = c;
        turn.M[1][0] = -s;
        turn.M[0][1] = s;
        turn.M[1][1] = c;
        *this = fn_802213BC(turn, *this);
    }
}

// Draws lines in debug builds
struct CDebugLines {
    int m_isEnabled;
    int unknown4;
    int m_isReady;

    bool IsOn() const { return m_isReady && m_isEnabled; }
};
extern "C" CDebugLines lbl_8030A908;

inline bool HasAny(unsigned int bits, unsigned int mask) { return (bits & mask) != 0; }
inline radian3 Angles(const CActor* actor) { return actor->m_rotation.Angles(); }
// The angles of an actor, ready for a change
inline radian3& EditAngles(CActor* actor) {
    actor->m_oldParts |= CActor::kRotated;
    return actor->m_rotation.EditAngles();
}
inline const vector3& Velocity(const CActor* actor) { return actor->m_physics ? actor->m_physics->m_velocity : CActor::m_ZeroVector; }
inline bool IsLoose(const CParticle* particle) { return HasAny(particle->m_flags, 1); }
inline float Clamp(float value, float low, float high) { return value <= low ? low : value >= high ? high : value; }

inline bool HasNoSpecialties(const CActor* actor) { return actor->m_specialties.Get() == 0; }
inline const void* SpawnedType(const CActor* actor) { return HasNoSpecialties(actor) ? 0 : actor->m_specialties->m_trackingId; }
inline int HistoryOf(const CActor* actor) { return HasNoSpecialties(actor) ? 0 : actor->m_specialties->m_defaultHistory[0]; }
inline CPathFollower* PathFollowerOf(const CActor* actor) { return HasNoSpecialties(actor) ? 0 : actor->m_specialties->m_pathFollower; }

inline void SetColor(color& value, int red, int green, int blue, int alpha) {
    value.a = alpha;
    value.r = red;
    value.g = green;
    value.b = blue;
}
struct CLetterSize {
    void Set(float width, float height) {
        m_width = width;
        m_height = height;
    }
    float m_width, m_height;
};
inline CLetterSize& LetterSizeOf(CWidget* widget) { return reinterpret_cast<CLetterSize&>(widget->m_letterWidth); }

// A history item as a number, or as its two parts
union CHistoryNumber {
    unsigned int value;
    struct {
        unsigned short file;
        unsigned short number;
    } part;
};

extern "C" const CActor::dynamic_cast_info_type lbl_802A6310;  // of CPortal
// Defines the test whether an actor is of a class, as the original wrote for each class.
#define DEFINE_TYPE_TEST(Name, wanted) \
    inline bool Name(const CActor* actor) { \
        bool result = false; \
        const CActor::dynamic_cast_info_type* type = actor->dynamic_cast_info(); \
        const CActor::dynamic_cast_info_type* target = &wanted; \
        if (target == type || (type && CActor::dynamic_cast_type_is_in_hierarchy(target, type->m_parent))) \
            result = true; \
        return result; \
    }
DEFINE_TYPE_TEST(IsThirdPersonCamera, CThirdPersonCamera::m_dynamic_cast_info)
DEFINE_TYPE_TEST(IsPortal, lbl_802A6310)
DEFINE_TYPE_TEST(IsWidget, CWidget::m_dynamic_cast_info)

// Replaces the name lbl_8026073C by the level that was chosen before.
inline const char* LevelName(const char* text) {
    const char* name = text;
    if (x_stricmp(name, lbl_8026073C) == 0) {
        name = _g_Game->FingeredLevelFileName();
        if (!*name) _g_Game->LogWarning(lbl_8025D4E4, lbl_8026073C);
    }
    return name;
}
extern "C" const float lbl_80260620;  // 1

// 0x80063790 (632 bytes)
void CLinkEventToAttach::Apply(CActor*, CActor* source, CActor* target) const {
    switch (m_action) {
    case 0:
    case 4: {
        CActor* oldSource = source;
        if (source && target) {
            const char* sourcePoint = m_sourceHotPoint.c_str();
            const char* oldPoint = sourcePoint;
            const char* targetPoint = m_targetHotPoint.c_str();
            if (m_action == 4) {
                source = target;
                sourcePoint = targetPoint;
                target = oldSource;
                targetPoint = oldPoint;
            }
            _g_Game->NarrateLink(target, "Attach %s to %s", target->m_name, source->m_name);
            int sourceIndex = -1;
            int targetIndex = -1;
            if (*targetPoint && target->m_typeInfo) {
                targetIndex = target->m_typeInfo->FindHotPointIndex(targetPoint);
                if (targetIndex < 0)
                    _g_Game->LogWarning("Attach event could not find target hot point '%s'", targetPoint);
            }
            if (m_options & 1)
                EditAngles(target) = Angles(source);
            if (*sourcePoint && source->m_typeInfo) {
                sourceIndex = source->m_typeInfo->FindHotPointIndex(sourcePoint);
                if (sourceIndex < 0)
                    _g_Game->LogWarning("Attach event could not find Source hot point '%s'", sourcePoint);
            }
            int mode = m_type;
            CMachinePartFormula formula;
            CMachineConnection::ConnectMachineParts(*source, *target, sourceIndex, targetIndex, CMachineConnection::ConnectionType(mode), formula);
        }
        break;
    }
    case 1:
        _g_Game->NarrateLink(target, "Detach");
        if (target) {
            CActor* parent = target->DrivingMachinePart();
            if (parent && parent->RemoveDrivenMachinePart(target))
                target->SetDrivingMachinePart(0);
        }
        break;
    case 2:
    case 3:
        break;
    }
}

extern "C" {
extern const CProperty m_MemberProperties__25CLinkEventToChangeChannel[3] = {
    {"RV", 13, 88, 0},
    {lbl_8025DE64, 4, 92, 0},
    {0, 0, 0, 0},
};
}

// 0x80063A08 (552 bytes)
static inline float FromCalculator(const CLevel* level, float value, int channel) {
    if (channel)
        value *= level->m_calculator->Channel(channel);
    return value;
}

void CLinkEventToChangeChannel::Apply(CActor*, CActor*, CActor* target) const {
    CLevel* level = target->m_level;
    float value = FromCalculator(level, m_change.m_value + (m_random != 0.0f ? x_frand__Fff(-m_random, m_random) : 0.0f), m_calculatorChannel);
    _g_Game->NarrateLink(target, "Channel change");
    if (!target)
        return;
    if (m_change.m_duration != 0.0f) {
        CChannelChangeBehaviour* behaviour = new CChannelChangeBehaviour(m_change);
        behaviour->m_info.m_value = value;
        target->AddBehaviour(behaviour, 1);
        return;
    }
    float scale = m_change.m_isPerSecond ? _g_Game->m_frameTime : 1.0f;
    switch (m_change.m_kind) {
    case 0: {
        float limited = m_change.m_minimum < m_change.m_maximum
                            ? Clamp(value * scale, m_change.m_minimum, m_change.m_maximum)
                            : value;
        CMachinePartFormula::SetChannel(*target, m_change.m_channel, limited);
        break;
    }
    case 1:
        if (m_change.m_minimum < m_change.m_maximum)
            CMachinePartFormula::AddToChannel(*target, m_change.m_channel, value * scale, m_change.m_minimum, m_change.m_maximum);
        else
            CMachinePartFormula::AddToChannel(*target, m_change.m_channel, value * scale);
        break;
    case 2: {
        float current = CMachinePartFormula::ChannelValue(*target, m_change.m_channel);
        if (m_change.m_minimum < m_change.m_maximum)
            current = Clamp(current * value * scale, m_change.m_minimum, m_change.m_maximum);
        else
            current = current * value;
        CMachinePartFormula::SetChannel(*target, m_change.m_channel, current);
        break;
    }
    }
}

extern "C" {
extern const CProperty m_MemberProperties__22CLinkEventToSpawnActor[16] = {
    {"PKind", 14, 44, 0},
    {"OffsetX", 13, 48, 0},
    {"OffsetY", 13, 52, 0},
    {"OffsetZ", 13, 56, 0},
    {"RKind", 14, 60, 0},
    {"RotP", 13, 64, &lbl_80260748},
    {"RotY", 13, 68, &lbl_80260748},
    {"RotR", 13, 72, &lbl_80260748},
    {"Actor", 15, 96, 0},
    {lbl_8025DB24, 15, 92, 0},
    {"VKind", 14, 76, 0},
    {"VX", 13, 80, 0},
    {"VY", 13, 84, 0},
    {"VZ", 13, 88, 0},
    {lbl_8025D550, 4, 100, 0},
    {0, 0, 0, 0},
};
}

// 0x80063C30 (304 bytes)
// Turns a new actor and gives it its first velocity.
void CLinkEventToSpawnActor::DoAdditionalSpawnedActorSetup(CActor* spawned, const CActor* source, const CActor* target) const {
    {
        radian3 angles(0.0f, 0.0f, 0.0f);
        ApplyRotation(angles, source, target);
        EditAngles(spawned) = angles;
    }
    vector3 velocity(0.0f, 0.0f, 0.0f);
    ApplyVelocity(velocity, source, target, spawned);
    if (!spawned->m_physics)
        spawned->AddPhysics();
    spawned->m_physics->m_velocity += velocity;
}

// 0x80063D60 (600 bytes)
void CLinkEventToSpawnActor::ApplyVelocity(vector3& velocity, const CActor* source, const CActor* target,
                 const CActor* spawned) const {
    switch (m_velocityKind) {
    case 0:
        velocity += m_velocity;
        break;
    case 1:
        if (source)
            velocity += source->UnscaledWorldDirection(m_velocity);
        break;
    case 2:
        if (spawned)
            velocity += spawned->UnscaledWorldDirection(m_velocity);
        break;
    case 3:
        if (target && spawned) {
            vector3 other = Velocity(target);
            other.x *= m_velocity.x;
            other.y *= m_velocity.y;
            other.z *= m_velocity.z;
            velocity += other;
        }
        break;
    case 4:
        if (target && spawned) {
            vector3 other = target->UnscaledLocalDirection(Velocity(target));
            other.x *= m_velocity.x;
            other.y *= m_velocity.y;
            other.z *= m_velocity.z;
            velocity += spawned->UnscaledWorldDirection(other);
        }
        break;
    }
}

// 0x80063FB8 (460 bytes)
void CLinkEventToSpawnActor::ApplyRotation(radian3& angles, const CActor* source, const CActor* target) const {
    switch (m_angleKind) {
    case 0:
        if (source) {
            angles += Angles(source);
            angles += source->m_orientation;
            angles += m_angles;
        }
        break;
    case 1:
        break;
    case 3:
        if (target) {
            angles += Angles(target);
            angles += target->m_orientation;
            angles += m_angles;
        }
        break;
    case 2:
        angles = m_angles;
        break;
    }
}

// 0x80064184 (844 bytes)
static inline const char* SpawnNickname(const x_std::string& name) { return name.empty() ? "<spawned>" : name.c_str(); }

static inline const char* SpawnedName(CActor* target, const char* name) {
    return target ? target->ChooseActorTypeName(name) : name;
}

// The spawn event
void CLinkEventToSpawnActor::Apply(CActor*, CActor* source, CActor* target) const {
    CActor* place = target ? target : source;
    const char* name = SpawnedName(target, m_actor.c_str());
    if (!name || !*name)
        return;
    CLevel* level = place->m_level;
    vector3 position = place->m_position;
    if (hotPoint >= 0 && source->m_typeInfo->HasHotPoints()) {
        const CHotPoint* point = source->m_typeInfo->HotPoint(hotPoint);
        if (point) {
            if (point->m_bone) {
                CEventMatrix matrix;
                if (source->m_geometry)
                    source->m_geometry->GetHotPoint(hotPoint, matrix);
                position = matrix.Position();
            } else {
                position += source->WorldDirection(point->m_position);
            }
        }
    }
    switch (m_offsetKind) {
    case 0:
        position += m_offset;
        break;
    case 1:
        if (source)
            position += source->UnscaledWorldDirection(m_offset);
        break;
    case 2:
        position = m_offset;
        break;
    }
    if (m_options & 1) {
        if (level->m_collision)
            position = level->m_collision->m_contact.m_touchPoint;
    }
    const char* nickname = SpawnNickname(m_name);
    CActor* spawned =
        level->SpawnActor(SpawnedType(target), nickname, m_actor.c_str(), position, 0);
    if (spawned) {
        DoAdditionalSpawnedActorSetup(spawned, source, target);
        target->HandleSpawnedActor(*spawned);
        _g_Game->NarrateLink(target, "Actor spawn: %s", name);
    } else {
        target->AddAssociatesIntermediate()->m_spawned.Link(0);
        _g_Game->LogWarning("Could not spawn actor %s", m_actor.c_str());
    }
}

// 0x800644D0 (676 bytes)
static inline void SetAngles(CActor* actor, float x, float y, float z) {
    radian3& angles = EditAngles(actor);
    angles.x = x;
    angles.y = y;
    angles.z = z;
}

static inline void Assign(vector3& a, const vector3& b) { a = b; }
// The spawn event for a particle
void CLinkEventToSpawnActor::Apply(CParticle* particle) const {
    vector3 start = particle->Position();
    vector3 position = start;
    CLevel* level = particle->Level();
    const char* name = m_actor.c_str();
    if (!name || !*name)
        return;
    const char* nickname = SpawnNickname(m_name);
    if (m_options & 1) {
        if (level->m_collision)
            position = level->m_collision->m_contact.m_touchPoint;
    }
    switch (m_offsetKind) {
    case 0:
        position += m_offset;
        break;
    case 1:
        break;
    case 2:
        Assign(position, m_offset);
        break;
    }
    CActor* spawned = level->SpawnActor(particle->GetTrackingId(), nickname, name, position, 0);
    if (spawned) {
        DoAdditionalSpawnedActorSetup(spawned, 0, 0);
        if (m_options & 2) {
            vector3 normal;
            if (particle->Direction(normal)) {
                float zero = 0.0f;
                float length = x_sqrt__Ff(normal.x * normal.x + normal.z * normal.z);
                float pitch = x_atan2__Fff(normal.y, length);
                float yaw = x_atan2__Fff(normal.x, normal.z) + 3.1415927f;
                SetAngles(spawned, pitch, yaw, zero);
            }
        }
        _g_Game->NarrateLink(0, "Actor spawn(particle): %s", name);
    } else {
        _g_Game->LogWarning("Could not spawn actor %s", m_actor.c_str());
    }
}

extern "C" {
extern const CProperty m_MemberProperties__25CLinkEventToSpawnParticle[18] = {
    {"FollowActor", 8, 44, 0},
    {"UseOffset", 8, 48, 0},
    {"OffsetX", 13, 68, 0},
    {"OffsetY", 13, 72, 0},
    {"OffsetZ", 13, 76, 0},
    {"OffsetPitch", 13, 80, &lbl_80260748},
    {"OffsetYaw", 13, 84, &lbl_80260748},
    {"OffsetRoll", 13, 88, &lbl_80260748},
    {"MimmicSource", 8, 60, 0},
    {"AddSourceVelocity", 8, 64, 0},
    {lbl_8025DB24, 15, 92, 0},
    {"OffsetRelative", 8, 56, 0},
    {"HPName", 15, 100, 0},
    {"KillAfter", 8, 104, 0},
    {lbl_8025D550, 4, 108, 0},
    {"NN", 15, 96, 0},
    {"AR", 14, 112, 0},
    {0, 0, 0, 0},
};
}

// 0x80064774 (172 bytes)
static inline void SetVector(radian3& v, float x, float y, float z) {
    v.x = x;
    v.y = y;
    v.z = z;
}
static inline void SetVector(vector3& v, float x, float y, float z) {
    v.x = x;
    v.y = y;
    v.z = z;
}

static inline void Clear(vector3& v) { v.x = v.y = v.z = 0.0f; }
CLinkEventToSpawnParticle::CLinkEventToSpawnParticle() {
    Clear(m_offset);
    m_follows = 0;
    m_hasOffset = 0;
    unknown52 = 0;
    m_isOffsetRelative = 0;
    m_killsAfter = 0;
    m_mimicsSource = 0;
    m_addsSourceVelocity = 0;
    m_options = 0;
    Clear(m_offset);
    SetVector(m_angles, 0.0f, 0.0f, 0.0f);
    m_relationship = CActor::kDefaultRelationship;
}

// 0x80064820 (724 bytes)
// The particle event
void CLinkEventToSpawnParticle::Apply(CActor*, CActor* source, CActor* target) const {
    CActor* original = target;
    if (!target)
        target = source;
    const char* name = m_particle.c_str();
    if (original)
        name = original->ChooseParticleName(name);
    if (!target || target->m_hasEnded || !name || !*name)
        return;
    if (m_options & 1) {
        CLevel* level = source->m_level;
        const CCollision* collision = level->m_collision;
        if (!collision)
            return;
        vector3 position = collision->m_contact.m_touchPoint;
        level->m_particles->SpawnParticle(SpawnedType(target), m_particle.c_str(), position);
    } else {
        int second = (m_options & 2) != 0;
        if (hotPoint == -1 && !m_hotPointName.empty())
            hotPoint = target->m_typeInfo->FindHotPointIndex(m_hotPointName.c_str());
        const char* type = m_particle.c_str();
        unsigned int none = 0;
        int hotPoint = this->hotPoint;
        CParticle* particle = target->SpawnParticle(type, m_relationship, m_follows, second, m_hasOffset, m_isOffsetRelative, m_offset, m_angles, hotPoint, none);
        if (particle) {
            if (m_mimicsSource) {
                if (IsLoose(particle))
                    static_cast<CEmit*>(particle)->Place(source->m_position, Angles(source), source->m_scale.z);
                else
                    particle->Place(source->m_position, Angles(source), source->m_scale.z);
            }
            if (m_addsSourceVelocity) {
                if (IsLoose(particle))
                    static_cast<CEmit*>(particle)->AddVelocity(Velocity(source));
                else
                    particle->AddVelocity(Velocity(source));
            }
            if (!m_nickname.empty())
                target->HandleSpawnedParticle(*particle, m_nickname.c_str());
        }
    }
}

static inline const char* ParticleNameFor(CActor* actor, const char* name) { return actor ? actor->ChooseParticleName(name) : name; }
static inline void GetAngles(const vector3& way, float& x, float& y) {
    float distance = x_sqrt__Ff(way.x * way.x + way.z * way.z);
    float pitch = -x_atan2__Fff(way.y, distance);
    float yaw = x_atan2__Fff(way.x, way.z);
    x = pitch;
    y = yaw;
}
static inline void ScaleBy(vector3& v, float scale) {
    v.x *= scale;
    v.y *= scale;
    v.z *= scale;
}
static inline vector3 Way(const vector3& to, const vector3& from) { return vector3(to.x - from.x, to.y - from.y, to.z - from.z); }

// The particle event for a particle
void CLinkEventToSpawnParticle::Apply(CParticle* particle) const {
    CActor* owner = particle->GetActorFromRoot();
    const char* name = ParticleNameFor(owner, m_particle.c_str());
    if (!name || !*name)
        return;
    CEventMatrix matrix;
    if (m_isOffsetRelative) {
        static_cast<matrix4&>(matrix) = particle->m_base;
    } else {
        matrix.Identity();
        matrix.Translate(particle->Position());
    }
    if (m_hasOffset) {
        matrix.Translate(m_offset);
        CEventMatrix rotation;
        rotation.SetRotation(m_angles);
        matrix.PreMultiply(rotation);
    }
    CSpawnParticleVars vars;
    vars.Clear();
    if (m_relationship != 1)
        vars.m_actor.Link(owner);
    vars.m_trackingId = particle->GetTrackingId();
    vars.m_gameSpecificData = particle->m_gameSpecificData;
    CParticle* spawned;
    CParticleContainer* world;
    CActor* player;
    if ((m_options & 4) && (world = particle->m_container, player = world->m_surfaceActor)) {
        if (player->m_hasEnded)
            return;
        vector3 offset;
        radian3 angles;
        offset = Way(particle->Position(), player->m_position);
        GetAngles(world->m_surfaceNormal, angles.x, angles.y);
        radian3& turn = angles;
        turn.z = 0.0f;
        if (player == player->m_level->m_worldActor) {
            int hotPoint = this->hotPoint;
            spawned = player->SpawnParticle(m_particle.c_str(), m_relationship, 0, (m_options & 2) != 0, 1, m_isOffsetRelative, offset, turn, hotPoint, 0);
        } else {
            vars.m_actor.Link(player);
            vars.unknown4 = 1;
            vars.m_hotPoint = -1;
            ScaleBy(offset, 1.0f / player->m_scale.x);
            matrix.Identity();
            matrix.SetRotation(angles);
            matrix.SetTranslation(offset);
            matrix.RotateY(-Angles(player).y);
            matrix.RotateX(-Angles(player).x);
            matrix.RotateZ(-Angles(player).z);
            spawned = particle->Level()->m_particles->SpawnParticle(m_particle.c_str(), 1, matrix, &vars);
        }
        if (spawned && spawned->ClipToCollisionSurface())
            spawned->UnlinkFollowers();
    } else {
        spawned = particle->Level()->m_particles->SpawnParticle(m_particle.c_str(), 1, matrix, &vars);
    }
    if (spawned) {
        if (m_mimicsSource) {
            if (IsLoose(spawned))
                static_cast<CEmit*>(spawned)->Place(particle->m_newPosition, particle->m_angles, particle->m_scale);
            else
                spawned->Place(particle->m_newPosition, particle->m_angles, particle->m_scale);
        }
        if (m_addsSourceVelocity) {
            if (IsLoose(spawned))
                static_cast<CEmit*>(spawned)->AddVelocity(particle->m_velocity);
            else
                spawned->AddVelocity(particle->m_velocity);
        }
    }
    if (m_killsAfter)
        particle->SetIsAlive(0);
}

extern "C" {
extern const CProperty m_MemberProperties__26CLinkEventToBounceParticle[3] = {
    {"NormM", 13, 44, 0},
    {"TangM", 13, 48, 0},
    {0, 0, 0, 0},
};
extern const CProperty m_MemberProperties__23CLinkEventToShakeScreen[11] = {
    {lbl_8025DC2C, 13, 44, 0},
    {"InTime", 13, 48, 0},
    {"OutTime", 13, 52, 0},
    {"ShakeType", 1, 56, 0},
    {"ShakeDirections", 1, 60, 0},
    {"Magnitude", 13, 64, 0},
    {"Radius", 13, 68, 0},
    {"EdgeMagnitude", 13, 72, 0},
    {"Affect", 1, 76, 0},
    {"Freq", 13, 80, 0},
    {0, 0, 0, 0},
};
extern const char lbl_8025E548[] = "Screen shake";
extern const char lbl_8025E558[] = "Screen shake (particle)";
extern const CProperty m_MemberProperties__18CLinkEventToRumble[6] = {
    {lbl_8025DC2C, 13, 44, 0},
    {"Ints", 13, 48, 0},
    {"Rad", 13, 52, 0},
    {"EMlt", 13, 56, 0},
    {"Who", 1, 60, 0},
    {0, 0, 0, 0},
};
extern const char lbl_8025E5E8[] = "Rumble";
}

// 0x80065668 (256 bytes)
// The rumble event for a particle
void CLinkEventToRumble::Apply(CParticle* particle) const {
    _g_Game->NarrateLink(0, &lbl_8025E5E8[0]);
    if (!particle)
        return;
    switch (m_who) {
    case 0:
        particle->Level()->ActivateRumble(m_intensity, m_time, m_radius, m_edgeFactor, particle->Position());
        break;
    case 1: {
        CActor* player = particle->m_container->m_surfaceActor;
        if (player)
            player->ActivateRumble(m_intensity, m_time);
        break;
    }
    case 2: {
        int player = CControllerButtonLinkCause::m_LastControllerNumberThatTriggeredCause;
        if (player > 0)
            particle->Level()->ActivateRumble(player - 1, m_intensity, m_time);
        break;
    }
    }
}

extern "C" {
extern const CProperty m_MemberProperties__27CLinkEventToActivateRumbles[2] = {
    {"Actn", 1, 44, 0},
    {0, 0, 0, 0},
};
}

// 0x80065768 (292 bytes)
void CLinkEventToActivateRumbles::Apply(CActor*, CActor*, CActor* target) const {
    switch (m_action) {
    case 0:
        _g_Game->NarrateLink(target, "Rumbles Activated");
        _g_Game->m_controllers->EnableAllRumbles();
        break;
    case 1:
        _g_Game->NarrateLink(target, "Rumbles Deactivated");
        _g_Game->m_controllers->DisableAllRumbles();
        break;
    case 2:
        _g_Game->NarrateLink(target, "Rumbles Killed");
        _g_Game->m_controllers->KillAllRumbles();
        break;
    case 3:
        _g_Game->NarrateLink(target, "Rumbles Paused");
        _g_Game->m_controllers->PauseAllRumbles();
        break;
    case 4:
        _g_Game->NarrateLink(target, "Rumbles Resumed");
        _g_Game->m_controllers->ResumeAllRumbles();
        break;
    }
}

extern "C" {
extern const CProperty m_MemberProperties__18CLinkEventToDamage[8] = {
    {"Damage", 13, 44, 0},
    {"Types", 1, 48, 0},
    {"Radius", 13, 52, 0},
    {"EdgeDamage", 13, 56, 0},
    {"Who", 1, 60, 0},
    {"Kind", 4, 64, 0},
    {lbl_8025D87C, 15, 68, 0},
    {0, 0, 0, 0},
};
}

// 0x8006588C (960 bytes)
static inline bool CanBeDamaged(const CActor* actor) { return (actor->m_settings & 0x2000) == 0; }
static inline bool IsActive(const CActor* actor) { return HasAny(actor->m_settings, 2); }

// The damage event
void CLinkEventToDamage::Apply(CActor*, CActor* source, CActor* target) const {
    CActor* attacker = source;
    if (!attacker)
        attacker = target;
    CActor* only = 0;
    _g_Game->NarrateLink(target, "Damage");
    if (!attacker || !IsActive(attacker))
        return;
    CLevel* level = source->m_level;
    if (m_who == 7) {
        if (target && CanBeDamaged(target)) {
            CDamageInfo info(m_damage, m_kind, attacker, 0);
            target->HandleDamage(info, 1);
        }
    } else if (m_who == 6) {
        if (CanBeDamaged(attacker)) {
            CDamageInfo info(m_damage, m_kind, attacker, 0);
            attacker->HandleDamage(info, 1);
        }
    } else {
        if (m_who >= 3 && m_who <= 5) {
            const CCollision* collision = level->m_collision;
            CActor* player = 0;
            if (collision)
                player = collision->m_target;
            if (player == target) {
                player = 0;
                if (collision)
                    player = collision->m_source;
            }
            if (player && CanBeDamaged(player)) {
                CDamageInfo info(m_damage, m_kind, source, 0);
                info.SetCollision(collision);
                player->HandleDamage(info, 1);
                // The original drew the damage here in debug builds.
                if (lbl_8030A908.IsOn())
                    color white(255, 255, 255, 255);
            }
            if (m_who == 4 || m_who == 5)
                only = player;
        }
        if (m_who == 3)
            return;
        if (m_who == 0)
            only = attacker;
        if (m_radius > 0.0f) {
            int index = -1;
            if (!m_hotPointName.empty()) {
                index = target->m_typeInfo->FindHotPointIndex(m_hotPointName.c_str());
                if (index == -1)
                    _g_Game->LogWarning("Damage event hotpoint '%s' on %s not found!", m_hotPointName.c_str(), target->IdText());
            }
            int hotPoint = index == -1 ? this->hotPoint : index;
            level->DamageActorsWithinRadiusOfActor(attacker, m_radius, m_damage, m_edgeDamage, m_types, m_who != 1, m_who != 0, hotPoint, m_kind, only);
            if (lbl_8030A908.IsOn())
                color white(255, 255, 255, 255);
        } else {
            level->DamageActors(attacker, m_damage, m_types, m_who != 1, m_who != 0, m_kind, only);
            if (lbl_8030A908.IsOn())
                color white(255, 255, 255, 255);
        }
    }
}

// 0x80065C4C (924 bytes)
// The damage event for a particle
void CLinkEventToDamage::Apply(CParticle* particle) const {
    CActor* only = 0;
    _g_Game->NarrateLink(0, "Damage (particle)");
    if (!particle)
        return;
    CLevel* level = particle->Level();
    CActor* owner = particle->GetActorFromRoot();
    if (owner)
        owner = owner->RootOwner();
    if (m_who == 7) {
        CActor* player = 0;
        if (level->m_collision)
            player = level->m_collision->m_target;
        if (player && CanBeDamaged(player)) {
            CDamageInfo info(m_damage, m_kind, owner, 0);
            player->HandleDamage(info, 1);
        }
    } else if (m_who == 6) {
        if (CanBeDamaged(owner)) {
            CDamageInfo info(m_damage, m_kind, owner, 0);
            owner->HandleDamage(info, 1);
        }
    } else {
        if (m_who >= 3 && m_who <= 5) {
            const CCollision* collision = level->m_collision;
            CActor* player = 0;
            if (collision)
                player = collision->m_target;
            if (player && CanBeDamaged(player)) {
                CDamageInfo info(m_damage, m_kind, owner, particle);
                info.SetCollision(collision);
                player->HandleDamage(info, 1);
                if (lbl_8030A908.IsOn())
                    color white(255, 255, 255, 255);
            }
            if (m_who == 4 || m_who == 5)
                only = player;
        }
        if (m_who == 3)
            return;
        if (m_who == 0)
            only = owner;
        if (m_radius > 0.0f) {
            level->DamageActorsWithinRadiusOfParticle(particle, m_radius, m_damage, m_edgeDamage, m_types, m_who != 1, m_who != 0, m_kind, only);
            if (lbl_8030A908.IsOn()) {
                vector3 center = particle->Position();
                color white(255, 255, 255, 255);
            }
        } else {
            level->DamageActors(owner, m_damage, m_types, m_who != 1, m_who != 0, m_kind, only);
            if (lbl_8030A908.IsOn()) {
                vector3 center = particle->Position();
                color white(255, 255, 255, 255);
            }
        }
    }
}

extern "C" {
extern const CProperty m_MemberProperties__23CLinkEventToFlashScreen[10] = {
    {lbl_8025DC2C, 13, 44, 0},
    {"Red", 13, 56, 0},
    {"Green", 13, 60, 0},
    {"Blue", 13, 64, 0},
    {"Alpha", 13, 68, 0},
    {"FadeInTime", 13, 48, 0},
    {"FadeOutTime", 13, 52, 0},
    {"Radius", 13, 72, 0},
    {"Affect", 1, 76, 0},
    {0, 0, 0, 0},
};
extern const char lbl_8025E830[] = "Screen flash";
extern const char lbl_8025E840[] = "Screen flash (particle)";
extern const CProperty m_MemberProperties__24CLinkEventToForceImpulse[12] = {
    {"FrcX", 13, 44, 0},
    {"FrcY", 13, 48, 0},
    {"FrcZ", 13, 52, 0},
    {"Types", 1, 56, 0},
    {"Rad", 13, 60, 0},
    {"Cntr", 13, 68, 0},
    {"Edge", 13, 72, 0},
    {"Kind", 1, 64, 0},
    {"VDir", 1, 76, 0},
    {"NudK", 4, 80, 0},
    {"NudP", 13, 84, 0},
    {0, 0, 0, 0},
};
}

// 0x80065FE8 (1448 bytes)
static inline CActor* FirstOf(const CActorSiblings& actors) {
    CActor* first = 0;
    if (actors.m_count) first = actors.m_first;
    return first;
}
// Walks over all actors of a level, children included.
struct LinkActorIterator {
    CActor* actor;

    LinkActorIterator(const CLevel* level) {
        actor = FirstOf(level->m_actors->m_actors);
    }
    bool HasMore() const { return actor != 0; }
    CActor* operator*() const { return actor; }
    void operator++() { fn_802256C0(&actor); }
};

static inline vector3 Cross(const vector3& a, const vector3& b) {
    return vector3(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
}
static inline float LengthSquared(const vector3& v) { return v.x * v.x + v.y * v.y + v.z * v.z; }
static inline bool Normalize(vector3& v) {
    float squared = LengthSquared(v);
    bool valid = squared >= 1e-25f;
    if (valid) {
        float scale = x_1oversqrt__Ff(squared);
        v.x *= scale;
        v.y *= scale;
        v.z *= scale;
    }
    return valid;
}

// Pushes the actors around a point. Used by the force events of actors and of particles.
void CLinkEventToForceImpulse::Apply(CActor* source, CLevel* level, const vector3& center) const {
    float limit = m_radius * m_radius;
    for (LinkActorIterator it(level); it.HasMore(); ++it) {
        CActor* actor = *it;
        if (actor == source)
            continue;
        if (m_types && !HasAny(actor->m_kinds, m_types))
            continue;
        if (!actor->m_isActive || HasAny(actor->m_kinds, 2) || HasAny(actor->m_kinds, 0x80) || HasAny(actor->m_kinds, 0x1000))
            continue;
        vector3 distance = center - actor->m_position;
        float squared = LengthSquared(distance);
        if (m_radius != 0.0f && !(squared <= limit))
            continue;
        float strength = m_centerFactor;
        if (m_radius != 0.0f && m_edgeFactor != strength) {
            if (m_edgeFactor < strength)
                strength = (strength - m_edgeFactor) * ((limit - squared) / limit) + m_edgeFactor;
            else
                strength = (m_edgeFactor - strength) * (squared / limit) + strength;
        }
        vector3 forward = actor->m_position - center;
        if (m_direction == 1)
            forward.y = 0.0f;
        if (!Normalize(forward))
            SetVector(forward, 1.0f, 0.0f, 0.0f);
        vector3 force, side, up;
        side = Cross(forward, CLevel::YAxis());
        if (!Normalize(side))
            SetVector(side, 1.0f, 0.0f, 0.0f);
        up = Cross(side, forward);
        if (!Normalize(up))
            SetVector(up, 0.0f, 1.0f, 0.0f);
        force = forward * m_force.x + up * m_force.y + side * m_force.z;
        force *= strength;
        if (m_kind == 2)
            force *= 100.0f;
        actor->HandleForceEvent(m_kind, source, force);
        if (m_nudge)
            actor->HandleNudge(m_nudge, m_nudgeStrength);
    }
}

extern "C" {
extern const char lbl_8025E968[] = "Force";
extern const char lbl_8025E970[] = "Force (particle)";
extern const CProperty m_MemberProperties__23CLinkEventToSetHotPoint[3] = {
    {lbl_8025DB24, 15, 48, 0},
    {"State", 1, 44, 0},
    {0, 0, 0, 0},
};
extern const char lbl_8025E9BC[] = "Hotpoint %s = %s";
extern const char lbl_8025E9D0[] = "on";
extern const char lbl_8025E9D4[] = "off";
extern const char lbl_8025E9D8[] = "Hotpoint %s turned %s";
extern const char lbl_8025E9F0[] = "ON";
extern const char lbl_8025E9F4[] = "OFF";
extern const CProperty m_MemberProperties__25CLinkEventToChangeTexture[1] = {
    {0, 0, 0, 0},
};
extern const char lbl_8025EA08[] = "Texture";
extern const char lbl_8025EA10[] = "Texture change is not supported";
extern const CProperty m_MemberProperties__29CLinkEventToChangeHistoryItem[4] = {
    {"Val", 1, 56, 0},
    {"Fnc", 1, 44, 0},
    {lbl_8025D550, 5, 60, 0},
    {0, 0, 0, 0},
};
}

// 0x80066590 (1004 bytes)
static inline int RoundToInt(float value) { return static_cast<int>(value < 0.0f ? value - 0.5f : value + 0.5f); }

// The history event
void CLinkEventToChangeHistoryItem::Apply(CActor*, CActor* source, CActor* target) const {
    unsigned int id = m_item.m_id;
    if (id == 0)
        id = HistoryOf(target);
    CLevel* level = 0;
    int notify = (m_options & 1) == 0;
    if (m_options & 2)
        level = target->m_level;
    switch (m_action) {
    case 0:
    case 2:
        if (id) {
            _g_Game->NarrateLink(target, "History: set #%i[%s] to %i", id & 0xFFFF, _g_Game->m_histories->ItemName(id), m_value);
            _g_Game->SetHistoryItem(id, m_value, m_action == 2, 0, notify, level);
        } else if (m_action == 2) {
            _g_Game->NarrateLink(target, "History: clear");
            _g_Game->ResetHistories(0);
        } else {
            _g_Game->LogWarning("Set History event triggered by %s with no history file defined.", source->IdText());
        }
        break;
    case 1:
        if (id) {
            _g_Game->NarrateLink(target, "History: Add %i to item #%i [%s]", m_value, id & 0xFFFF, _g_Game->m_histories->ItemName(id));
            _g_Game->AddToHistoryItem(id, m_value, notify, level);
        } else {
            _g_Game->LogWarning("Add to History event triggered by %s with no history file defined.", source->IdText());
        }
        break;
    case 3:
    case 4:
    case 5:
    case 6:
    case 7: {
        int channel = m_action - 2;
        if (id) {
            int value = _g_Game->m_histories->Value(id);
            _g_Game->NarrateLink(target, "History: copy into M%i, value:%i", channel, value);
            target->m_level->m_calculator->m_channels[channel] = value;
        } else {
            _g_Game->LogWarning("History event (copy to calculator memory) with no history file defined");
        }
        break;
    }
    case 8:
    case 9:
    case 10:
    case 11:
    case 12: {
        int channel = m_action - 7;
        int value = RoundToInt(target->m_level->m_calculator->Channel(channel));
        if (id) {
            _g_Game->SetHistoryItem(id, value, 0, 0, notify, level);
            _g_Game->NarrateLink(target, "History: copy from M%i, new value:%i", channel, value);
        } else {
            _g_Game->LogWarning("History event (copy from calculator memory) with no history file defined");
        }
        break;
    }
    case 13:
        if (id) {
            _g_Game->NarrateLink(target, "History: change default for target to %08x", id);
            target->SetDefaultHistory(id);
        }
        break;
    case 14:
        _g_Game->NarrateLink(target, "History: reset excluding saved/persistent.");
        _g_Game->ResetHistories(1);
        break;
    }
}

// 0x8006697C (388 bytes)
// The history event for a particle
void CLinkEventToChangeHistoryItem::Apply(CParticle* particle) const {
    unsigned int id = m_item.m_id;
    int notify = (m_options & 1) == 0;
    CLevel* level = m_options & 2 ? particle->Level() : 0;
    switch (m_action) {
    case 0:
    case 2:
        if (id)
            _g_Game->SetHistoryItem(id, m_value, m_action == 2, 0, notify, level);
        else if (m_action == 2)
            _g_Game->ResetHistories(0);
        else
            _g_Game->LogWarning("Set History event triggered by %s with no history file defined.", particle->m_definition->m_name);
        break;
    case 1:
        if (id)
            _g_Game->AddToHistoryItem(id, m_value, notify, level);
        else
            _g_Game->LogWarning("Add to History event triggered by %s with no history file defined.", particle->m_definition->m_name);
        break;
    case 14:
        _g_Game->ResetHistories(1);
        break;
    }
}

extern "C" {
extern const char lbl_8025EC98[] = "HstF";
extern const char lbl_8025ECA0[] = "Itm";
extern const CProperty m_MemberProperties__21CCopyHistoryLinkEvent[2] = {
    {"S2", 1, 52, 0},
    {0, 0, 0, 0},
};
}

// 0x80066B00 (244 bytes)
static inline unsigned short Next(unsigned short number) { return number + 1; }

// Copies a range of history items.
void CCopyHistoryLinkEvent::Apply(CActor*, CActor*, CActor* target) const {
    CGame* game = _g_Game;
    CHistories* histories = game->m_histories;
    unsigned int first = m_first.m_id;
    if (first == 0)
        first = HistoryOf(target);
    unsigned int last = m_last;
    unsigned int second = m_to.m_id;
    if (second == 0)
        second = HistoryOf(target);
    game->NarrateLink(target, "History copy: [%i..%i] -> [%i]", first, last, second);
    CHistoryNumber from, to;
    from.value = first;
    to.value = second;
    while (from.part.number <= last) {
        game->SetHistoryItem(to.value, histories->Value(from.value), 0, 0, 1, 0);
        from.part.number = Next(from.part.number);
        to.part.number = Next(to.part.number);
    }
}

extern "C" {
extern const char lbl_8025ECE8[] = "SF";
extern const char lbl_8025ECEC[] = "S1";
extern const char lbl_8025ECF0[] = "TF";
extern const char lbl_8025ECF4[] = "T1";
extern const CProperty lbl_8025ECF8[2] = {
    {lbl_8025DC2C, 13, 44, 0},
    {0, 0, 0, 0},
};
extern const char lbl_8025ED18[] = "Perf. group: play %s";
extern const char lbl_8025ED30[] = "Perf. group: stop %s";
extern const CProperty m_MemberProperties__26CPerformanceGroupLinkEvent[3] = {
    {lbl_8025DB24, 15, 44, 0},
    {lbl_8025D5F4, 14, 48, 0},
    {0, 0, 0, 0},
};
}

// 0x80066BF4 (496 bytes)
// Fingers an actor, also one of another level.
void CLinkEventToFinger::Apply(CActor*, CActor* source, CActor* target) const {
    if (!m_actor.empty() || !m_level.empty()) {
        if (m_actor.empty())
            _g_Game->LogWarning("Finger (cross-level): missing actor name");
        if (m_level.empty())
            _g_Game->LogWarning("Finger (cross-level): missing level name");
        target = 0;
        const char* name = LevelName(m_level.c_str());
        CLevel* level = _g_Game->FindLevelByFileName(name);
        if (!level) {
            _g_Game->LogWarning("Finger (cross-level): Could not find level '%s'", name);
        } else {
            target = level->m_actors->FirstActorByName(m_actor.c_str()).m_actor;
            if (!target)
                _g_Game->LogWarning("Finger (cross-level): Could not find target actor '%s'", m_actor.c_str());
        }
    }
    if (!target)
        return;
    _g_Game->NarrateLink(target, "Finger");
    CLevel* level = target->m_level;
    switch (m_kind) {
    case 0:
        if (m_options & 1)
            target->HandleFingeredActor(source);
        else
            source->HandleFingeredActor(target);
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        level->SetFingeredActor(m_kind, target);
        break;
    }
}

extern "C" {
extern const char lbl_8025EE40[] = "K";
extern const char lbl_8025EE44[] = "L";
extern const CProperty m_MemberProperties__18CLinkEventToFinger[5] = {
    {lbl_8025EE40, 14, 44, 0},
    {lbl_8025D550, 4, 48, 0},
    {lbl_8025DDE8, 15, 52, 0},
    {lbl_8025EE44, 15, 56, 0},
    {0, 0, 0, 0},
};
extern const char lbl_8025EE98[] = "Hey!";
extern const CProperty m_MemberProperties__18CLinkEventToNotify[4] = {
    {lbl_8025EE40, 14, 44, 0},
    {lbl_8025DE64, 15, 52, 0},
    {lbl_8025DDEC, 13, 48, 0},
    {0, 0, 0, 0},
};
}

// 0x80066DE4 (468 bytes)
// The path event
void CLinkEventToChangePath::Apply(CActor*, CActor*, CActor* target) const {
    _g_Game->NarrateLink(target, "Path");
    unsigned int actions = m_actions;
    CPathFollower* found;
    if (actions & 2) {
        if (PathFollowerOf(target)) {
            CPathFollower* follower;
            if (!target->m_specialties.IsNull()) {
                found = target->m_specialties->m_pathFollower;
                follower = found;
            } else {
                follower = 0;
            }
            follower->SetPathByName(m_path.c_str(), *target->m_level);
            target->SetPath(reinterpret_cast<const CPath*>(follower->m_path));
            follower->Start(*target);
        } else {
            CPath* path = target->m_level->m_paths->PathWithName(m_path.c_str());
            if (!path)
                _g_Game->LogWarning("Change to path '%s': path not found", m_path.c_str());
            else
                target->SetupPath(path);
        }
        actions &= ~6;
    }
    if (actions && PathFollowerOf(target)) {
        CPathFollower* follower;
        if (!target->m_specialties.IsNull()) {
            found = target->m_specialties->m_pathFollower;
            follower = found;
        } else {
            follower = 0;
        }
        int point;
        if (m_node == -1 && follower->m_path)
            point = follower->m_path->LastIndex();
        else
            point = m_node ? m_node - 1 : -1;
        follower->DoActions(actions, point);
    }
}

extern "C" {
extern const CProperty m_MemberProperties__22CLinkEventToChangePath[4] = {
    {"Do", 4, 44, 0},
    {"Node", 4, 48, 0},
    {lbl_8025DA9C, 15, 52, 0},
    {0, 0, 0, 0},
};
}

// 0x80066FB8 (196 bytes)
CLinkEventToChangeCamera::CLinkEventToChangeCamera() {
    m_actions = 0;
    m_priority = 0;
    m_weight = 1.0f;
    m_radii[0] = -1.0f;
    m_radii[1] = -1.0f;
    m_radii[2] = -1.0f;
    m_radii[3] = -1.0f;
    m_lowest = -1.0f;
    m_highest = -1.0f;
    m_fieldOfView = -1.0f;
    m_fieldOfViewTime = 1.0f;
    m_roll = 0.0f;
    m_rollTime = 0.0f;
    m_height = 0.0f;
    m_direction.x = 0.0f;
    m_rollDirection = 0;
    m_followOption = 1;
    m_direction.y = 0.0f;
    m_direction.z = -1.0f;
    m_directionValues[0] = 0.1f;
    m_directionValues[2] = 1.0f;
    m_directionValues[1] = 90.0f;
}

extern "C" {
extern const char lbl_8025EF6C[] = "Radius 2 < Radius 1 in Camera(Set Follow Radius) Event.";
extern const char lbl_8025EFA4[] = "Radius 3 < Radius 2 in Camera(Set Follow Radius) Event.";
extern const char lbl_8025EFDC[] = "Radius 4 < Radius 3 in Camera(Set Follow Radius) Event.";
}

// 0x8006707C (1112 bytes)
static inline CThirdPersonCamera* AsThirdPersonCamera(CActor* actor) {
    return actor && IsThirdPersonCamera(actor) ? static_cast<CThirdPersonCamera*>(actor) : 0;
}

// The camera event
void CLinkEventToChangeCamera::Apply(CActor*, CActor*, CActor* target) const {
    _g_Game->NarrateLink(target, "Camera");
    CThirdPersonCamera* camera = AsThirdPersonCamera(target->m_level->Camera(0));
    if (!camera) {
        _g_Game->LogWarning("Camera event can only apply to CThirdPersonCamera");
        return;
    }
    if (m_actions & 1)
        camera->AddActorToKeepInView(target, m_followOption, 1, 0);
    else if (m_actions & 2)
        camera->RemoveActorToKeepInView(target);
    if (m_actions & 0x20)
        camera->SetFocusActor(target, 0);
    else if (m_actions & 0x40)
        camera->SetFocusActor(0, 0);
    if (m_actions & 4) {
        bool valid = true;
        float radius1 = m_radii[0];
        float radius2 = m_radii[1];
        float radius3 = m_radii[2];
        float radius4 = m_radii[3];
        if (radius2 < radius1) {
            _g_Game->LogWarning(&lbl_8025EF6C[0]);
            valid = false;
        }
        if (radius3 < radius2) {
            _g_Game->LogWarning(&lbl_8025EFA4[0]);
            valid = false;
        }
        if (radius4 < radius3) {
            _g_Game->LogWarning(&lbl_8025EFDC[0]);
            valid = false;
        }
        if (valid)
            camera->SetFollowRadii(m_radii[0], m_radii[1], m_radii[2], m_radii[3]);
    }
    if (m_actions & 8)
        camera->SetFollowVerticalDifferenceRangeOverride(m_lowest, m_highest);
    if (m_actions & 0x10)
        camera->SetupXFOVChange(m_fieldOfView, m_fieldOfViewTime);
    if (m_actions & 0x100)
        camera->m_yaw = 0.0f;
    else if (m_actions & 0x80)
        camera->SetupRoll(m_roll * 0.017453293f, CBlendedCamera::eRollDirectionType(m_rollDirection), m_rollTime);
    if (m_actions & 0x200)
        camera->m_height = m_height;
    if (m_actions & 0x400)
        camera->m_yawActor = target;
    else if (m_actions & 0x800)
        camera->m_yawActor = 0;
    if (m_actions & 0x1000)
        camera->SetMicrophoneActor(target);
    else if (m_actions & 0x2000)
        camera->SetMicrophoneActor(0);
    if (m_actions & 0x4000)
        camera->m_followFlags &= ~2;
    else if (m_actions & 0x8000)
        camera->m_followFlags |= 2;
    if (m_actions & 0x10000) {
        vector3 direction(m_direction.x, m_direction.y, m_direction.z);
        if (LengthSquared(direction) == 0.0f)
            direction.z = 4.0f;
        camera->FollowMaintainRelativeVectorToFocusActor(direction, m_directionValues[0], m_directionValues[1], m_directionValues[2]);
    } else if (m_actions & 0x20000) {
        camera->EndFollowMaintainRelativeVectorToFocusActor();
    }
}

extern "C" {
extern const CProperty m_MemberProperties__24CLinkEventToChangeCamera[23] = {
    {"Do", 4, 44, 0},
    {"Wt", 13, 52, 0},
    {"Pri", 4, 48, 0},
    {"FR1", 13, 56, 0},
    {"FR2", 13, 60, 0},
    {"FR3", 13, 64, 0},
    {"FR4", 13, 68, 0},
    {"FVL", 13, 72, 0},
    {"FVU", 13, 76, 0},
    {"RDT", 13, 88, 0},
    {"RDR", 4, 92, 0},
    {"RTM", 13, 96, 0},
    {"AYO", 13, 100, 0},
    {"TFV", 13, 80, 0},
    {"FVCT", 13, 84, 0},
    {"TGTA", 8, 104, 0},
    {"FV3X", 13, 108, 0},
    {"FV3Y", 13, 112, 0},
    {"FV3Z", 13, 116, 0},
    {"FV3MB", 13, 120, 0},
    {"FV3MT", 13, 124, 0},
    {"FV3MYO", 13, 128, 0},
    {0, 0, 0, 0},
};
extern const CProperty m_MemberProperties__16CPortalLinkEvent[2] = {
    {"Do", 4, 44, 0},
    {0, 0, 0, 0},
};
}

// 0x800674D4 (396 bytes)
void fn_800E6308(CPortal*, CActor*, float);
void fn_800E77EC(CPortal*, CActor*);

static inline CPortal* AsPortal(CActor* actor) {
    return actor && IsPortal(actor) ? reinterpret_cast<CPortal*>(actor) : 0;
}

// The portal event
void CPortalLinkEvent::Apply(CActor* actor, CActor*, CActor* target) const {
    _g_Game->NarrateLink(target, "Portal");
    if (m_actions & 1)
        actor->m_level->m_portalManager->AddCrossPortalActor(actor);
    else if (m_actions & 2)
        actor->m_level->m_portalManager->RemoveCrossPortalActor(actor);
    if (m_actions & 4) {
        CPortal* portal = AsPortal(target);
        if (portal)
            fn_800E6308(portal, actor, 0.0f);
    } else if (m_actions & 8) {
        CPortal* portal = AsPortal(target);
        if (portal)
            fn_800E77EC(portal, actor);
    }
}

// 0x80067660 (3100 bytes)
// The level event
void CLinkEventToChangeLevel::Apply(CActor*, CActor*, CActor* target) const {
    CGame* game = _g_Game;
    CLevel* current = target->m_level;
    int option2000 = (m_options & 0x2000) != 0;
    int alone = (m_options & 2) != 0;
    int option400 = (m_options & 0x400) != 0;
    int saves = (m_options & 1) != 0;
    int option200 = (m_options & 0x200) == 0;
    if (m_actions & 0x8000) {
        game->NarrateLink(target, "Level: finger %s", m_level.c_str());
        if (!m_level.empty())
            game->SetFingeredLevelFileName(m_level.c_str());
        else
            game->SetFingeredLevelFileName(current->m_name);
    }
    if (m_actions & 0x10000) {
        game->NarrateLink(target, "Level: clean", m_level.c_str());
        game->CleanLevels();
    }
    if (m_actions & 8) {
        game->ClearPendingLevels();
        game->NarrateLink(target, "Level: clear stack");
    }
    if (m_actions & 4) {
        game->PushPendingLevel(current->m_name, saves, alone);
        game->NarrateLink(target, "Level: push current");
    }
    if (m_actions & 2) {
        if (m_level.empty()) {
            game->PushPendingLevel(current->m_name, saves, alone);
            game->NarrateLink(target, "Level: push %s", current->m_name);
        } else {
            const char* name = LevelName(m_level.c_str());
            game->PushPendingLevel(name, saves, alone);
            game->NarrateLink(target, "Level: push %s", name);
        }
    }
    if (m_actions & 0x81) {
        if (m_actions & 0x80)
            game->PopLevels();
        else
            game->PopLevel();
        if (m_level.empty()) {
            game->NarrateLink(target, "Level: change pending");
            game->UsePendingLevel(option200);
        } else {
            const char* name = LevelName(m_level.c_str());
            game->NarrateLink(target, "Level: change %s", name);
            CGame::CLevelCreationInfo info;
            info.m_level = name;
            info.m_saves = saves;
            info.m_isAlone = alone;
            info.m_entry = m_entry.c_str();
            info.unknown32 = option200;
            info.unknown36 = option2000;
            info.unknown20 = option400;
            game->PushLevelSoon(info);
        }
    }
    if (m_actions & 0x10) {
        if (m_level.empty()) {
            game->NarrateLink(target, "Level: run empty");
            game->UsePendingLevel(option200);
        } else {
            const char* name = LevelName(m_level.c_str());
            game->NarrateLink(target, "Level: run %s", name);
            CGame::CLevelCreationInfo info;
            info.m_level = name;
            info.m_isHidden = (m_options & 0x40) == 0;
            info.m_isPaused = (m_options & 0x80) == 0;
            info.m_isAlone = alone;
            info.m_saves = saves;
            info.unknown24 = (m_options & 0x100) != 0;
            info.unknown28 = (m_options & 0x800) != 0;
            info.m_entry = m_entry;
            info.unknown20 = option400;
            info.unknown32 = option200;
            info.unknown36 = option2000;
            game->PushLevelSoon(info);
        }
    }
    if ((m_actions & 0x20) && !m_level.empty()) {
        const char* name = LevelName(m_level.c_str());
        game->NarrateLink(target, "Level: add hud %s", name);
        current->AddChild(name);
    }
    if (m_actions & 0x100) {
        const char* name = LevelName(m_level.c_str());
        CLevel* level = *name ? game->FindLevelByFileName(name) : current;
        if (level) {
            game->NarrateLink(target, "Level: modify %s", name);
            if (m_options & 1)
                level->SetDead(1);
            if (m_options & 2)
                level->SetAllowsOthersToUpdate(1);
            if (m_options & 4)
                level->SetDead(0);
            if (m_options & 8)
                level->SetAllowsOthersToUpdate(0);
            if (m_options & 0x10)
                level->SetPendingReload(1);
            if (m_options & 0x20)
                level->SetUpdated(1);
            if (m_options & 0x40)
                level->SetPendingReload(0);
            if (m_options & 0x80)
                level->SetUpdated(0);
            if (option2000)
                level->SetRendered(1);
        } else {
            game->NarrateLink(target, "Level: modify [not found] %s", name);
        }
    }
    if (m_actions & 0x40) {
        const char* name = LevelName(m_level.c_str());
        game->NarrateLink(target, "Level: load stand-by %s", name);
        if (*name)
            game->PrepareStandbyLevel(name, (m_options & 0x1000) != 0, option200, target, target->m_level->m_id);
        else
            game->LogWarning("Level: load stand-by with empty name.");
    }
    if (m_actions & 0x200) {
        if (!m_level.empty()) {
            const char* name = LevelName(m_level.c_str());
            game->NarrateLink(target, "Level: unload stand-by %s", name);
            game->DeleteStandbyLevel(name);
        } else if (m_type || m_subtype) {
            game->NarrateLink(target, "Level: unload stand-by type=%x subtype=%x", m_type, m_subtype);
            game->DeleteStandbyLevels(m_type, m_subtype);
        } else {
            game->LogWarning("Unload stand-by levels: no level specified");
        }
    }
    if (m_actions & 0x400) {
        if (!m_level.empty()) {
            const char* name = LevelName(m_level.c_str());
            game->NarrateLink(target, "Level: move to stand-by %s", name);
            game->MoveLevelToStandby(name);
        } else if (m_type || m_subtype) {
            game->NarrateLink(target, "Level: move to stand-by type=%x subtype=%x", m_type, m_subtype);
            game->MoveLevelsToStandby(m_type, m_subtype);
        } else {
            game->NarrateLink(target, "Level: move top level to stand-by");
            game->MoveLevelToStandby(0);
        }
    }
    if (m_actions & 0x800) {
        const char* name = LevelName(m_level.c_str());
        game->NarrateLink(target, "Level: cancel load %s", name);
        game->CancelLevelLoad(name);
    }
    if (m_actions & 0x1000) {
        game->NarrateLink(target, "Level: delete others except current");
        game->RemoveLevelsExcept(current);
    }
    if (m_actions & 0x2000) {
        if (m_actions & ~0x2000) {
            game->LogWarning("Level event:PREPARE_FOR_PLAYER_ENTRY flag cannot be set with others.");
        } else {
            const char* name = LevelName(m_level.c_str());
            CLevel* level = *name ? game->FindLevelByFileName(name) : current;
            if (level) {
                game->NarrateLink(target, "Level: prepare for player entry %s", name);
                static_cast<CLevel*>(level)->PrepareForPlayerEntry(0);
            } else {
                game->NarrateLink(target, "Level: prepare for player entry [not found] %s", name);
            }
        }
    }
    if (m_actions & 0x4000) {
        if (m_actions & ~0x4000) {
            game->LogWarning("Level event:PREPARE_FOR_PLAYER_ENTRY_THROUGH_PORTAL flag cannot be set with others.");
        } else {
            const char* name = LevelName(m_level.c_str());
            CLevel* level = *name ? game->FindLevelByFileName(name) : current;
            if (level) {
                game->NarrateLink(target, "Level: prepare for player entry %s", name);
                static_cast<CLevel*>(level)->PrepareForPlayerEntry(1);
            } else {
                game->NarrateLink(target, "Level: prepare for player entry [not found] %s", name);
            }
        }
    }
}

extern "C" {
extern const char lbl_8025F5AC[] = "LN";
extern const CProperty m_MemberProperties__23CLinkEventToChangeLevel[7] = {
    {"Do", 4, 44, 0},
    {lbl_8025F5AC, 15, 48, 0},
    {"EN", 15, 52, 0},
    {lbl_8025D550, 4, 56, 0},
    {"Ty", 4, 60, 0},
    {"Su", 4, 64, 0},
    {0, 0, 0, 0},
};
}

// 0x8006827C (292 bytes)
class CLevelFragment;

void CActorGroupLinkEvent::Apply(CActor*, CActor*, CActor* target) const {
    const char* name = m_group.c_str();
    CLevel* level = target->m_level;
    if (m_group.empty())
        name = target->m_name;
    CLevelFragment* fragment = level->m_fragments->FindByNickName(name);
    _g_Game->NarrateLink(target, "Actor group");
    if (m_actions & 5) {
        if (fragment)
            fragment->SetUpdated(1);
    } else if (m_actions & 10) {
        if (fragment)
            fragment->SetUpdated(0);
    }
    if (m_actions & 17) {
        if (fragment)
            fragment->SetRendered(1);
    } else if (m_actions & 34) {
        if (fragment)
            fragment->SetRendered(0);
    }
    if (m_actions & 64) {
        if (fragment)
            fragment->Load();
    }
    if (m_actions & 128) {
        if (fragment)
            fragment->Unload();
    }
}

extern "C" {
extern const CProperty m_MemberProperties__20CActorGroupLinkEvent[3] = {
    {lbl_8025D5F4, 4, 44, 0},
    {"G", 15, 48, 0},
    {0, 0, 0, 0},
};
extern const char lbl_8025F66C[] = "Time warp";
extern const CProperty m_MemberProperties__18CTimeWarpLinkEvent[4] = {
    {lbl_8025DE5C, 13, 44, 0},
    {"C", 13, 48, 0},
    {"O", 13, 52, 0},
    {0, 0, 0, 0},
};
extern const CProperty m_MemberProperties__28CLinkEventToChangeController[4] = {
    {"TAct", 14, 44, 0},
    {"PAct", 14, 48, 0},
    {"CNum", 4, 52, 0},
    {0, 0, 0, 0},
};
}

// 0x800683A0 (1008 bytes)
static inline bool UsesOneController(const CActor* actor) {
    bool uses = false;
    if (actor->m_joystick && actor->JoystickIsActive())
        uses = true;
    return uses;
}

void CLinkEventToChangeController::Apply(CActor*, CActor*, CActor* target) const {
    CGame* game = _g_Game;
    CActor* player = target->m_level->Player(0);
    int number;
    if (m_controller)
        number = m_controller;
    else if (player && UsesOneController(player))
        number = player->m_joystick->m_joystick.m_number + 1;
    else if (player && player->LastJoystickId() != 8)
        number = player->LastJoystickId() + 1;
    else {
        int found = game->m_controllers->FindController();
        number = found != 8 ? found + 1 : 1;
    }
    switch (m_action) {
    case 0:
        break;
    case 1:
        game->NarrateLink(target, "Controller: use #%i", number);
        if (number < 0)
            target->SetJoysticks();
        else
            target->SetJoystickNumber(number);
        break;
    case 2:
        game->NarrateLink(target, "Controller: release");
        target->ReleaseJoystick();
        break;
    case 3:
        game->NarrateLink(target, "Controller: restore");
        target->RestoreJoystick();
        break;
    case 4:
        game->NarrateLink(target, "Controller: disable %i (-1 for all)", number);
        if (number > 0)
            game->m_controllers->Disable(number - 1, 1);
        else if (number < 0)
            game->m_controllers->DisableAll();
        break;
    case 5:
        game->NarrateLink(target, "Controller: enable %i (-1 for all)", number);
        if (number > 0)
            game->m_controllers->Enable(number - 1, 1);
        else if (number < 0)
            game->m_controllers->EnableAll();
        break;
    case 6:
        game->NarrateLink(target, "Controller: mark not-in-use %i (-1 for all)", number);
        if (number > 0)
            game->m_controllers->SetUsed(number - 1, 0);
        else if (number < 0)
            game->m_controllers->SetAllNotUsed();
        break;
    case 7:
        game->NarrateLink(target, "Controller: mark in-use %i (-1 for all)", number);
        if (number > 0)
            game->m_controllers->SetUsed(number - 1, 1);
        else if (number < 0)
            game->m_controllers->SetAllUsed();
        break;
    case 8: {
        int last = CControllerButtonLinkCause::m_LastControllerNumberThatTriggeredCause;
        game->NarrateLink(target, "Controller: use last controller (%i)", last);
        if (last > 0)
            game->m_controllers->SetUsed(last - 1, 1);
        break;
    }
    case 9:
        game->NarrateLink(target, "Controller: use in-use");
        target->SetInUseJoysticks();
        break;
    }
    if (player) {
        switch (m_playerAction) {
        case 0:
            break;
        case 1:
            _g_Game->NarrateLink(target, "Controller: player use #%i", number);
            player->SetJoystickNumber(number);
            break;
        case 2:
            _g_Game->NarrateLink(target, "Controller: player release");
            player->ReleaseJoystick();
            break;
        case 3:
            _g_Game->NarrateLink(target, "Controller: player restore");
            player->RestoreJoystick();
            break;
        }
    }
}

extern "C" {
extern const CProperty m_MemberProperties__15CFocusLinkEvent[5] = {
    {lbl_8025D5F4, 14, 44, 0},
    {lbl_8025D550, 4, 48, 0},
    {"mt", 13, 52, 0},
    {"CN", 4, 56, 0},
    {0, 0, 0, 0},
};
}

// 0x80068790 (1360 bytes)
static inline bool UsesAnyController(const CActor* actor) {
    bool uses = false;
    if (actor->m_joystick && actor->JoysticksAreActive())
        uses = true;
    return uses;
}
static inline bool UsesControllersInUse(const CActor* actor) {
    bool uses = false;
    if (actor->m_joystick && actor->InUseJoysticksAreActive())
        uses = true;
    return uses;
}
static inline CWidget* AsWidget(CActor* actor) { return actor && IsWidget(actor) ? static_cast<CWidget*>(actor) : 0; }

void CFocusLinkEvent::Apply(CActor*, CActor*, CActor* target) const {
    CLevel* level = target->m_level;
    CActor* focus = reinterpret_cast<const ActorRef&>(level->m_focus[0]).Get();
    bool multiple = (m_options & 4) != 0;
    _g_Game->NarrateLink(target, "Focus");
    CActor* old = focus;
    switch (m_action) {
    case 0:
        focus = target;
        break;
    case 1:
        focus = 0;
        if (multiple) {
            if (m_controller)
                old = reinterpret_cast<const ActorRef&>(level->m_focus[m_controller]).Get();
            else
                old = 0;
        }
        break;
    case 2:
    case 3:
    case 4:
    case 5: {
        CWidget* widget = AsWidget(target);
        if (widget) {
            bool wrap = (m_options & 2) != 0;
            int controller;
            if (multiple) {
                if (UsesOneController(target))
                    controller = target->Joystick().m_number + 1;
                else
                    controller = 0;
                if (!controller)
                    _g_Game->LogWarning("Focus event with multifocus tried to move focus from widget without controller");
                else
                    old = reinterpret_cast<const ActorRef&>(level->m_focus[controller]).Get();
            } else {
                if (UsesOneController(target))
                    controller = target->Joystick().m_number + 1;
                else
                    controller = 0;
            }
            CWidget* found = 0;
            switch (m_action) {
            case 2:
                found = widget->FindFocusAbove(m_tolerance, wrap, controller);
                break;
            case 3:
                found = widget->FindFocusBelow(m_tolerance, wrap, controller);
                break;
            case 4:
                found = widget->FindFocusLeft(m_tolerance, wrap, controller);
                break;
            case 5:
                found = widget->FindFocusRight(m_tolerance, wrap, controller);
                break;
            }
            if (found)
                focus = found;
        } else {
            _g_Game->LogWarning("Target of event 'Focus' was not a widget.");
        }
        break;
    }
    case 6: {
        CWidget* widget = AsWidget(target);
        if (widget)
            widget->m_state |= 1;
        else
            _g_Game->LogWarning("Target of event 'Focus' was not a widget.");
        break;
    }
    case 7: {
        CWidget* widget = AsWidget(target);
        if (widget)
            widget->m_state &= ~1;
        else
            _g_Game->LogWarning("Target of event 'Focus' was not a widget.");
        break;
    }
    }
    if (old != focus) {
        int controller = m_controller;
        if (old && (m_options & 1) == 0) {
            if (UsesOneController(old)) {
                if (!controller)
                    controller = old->m_joystick->m_joystick.m_number + 1;
                old->ReleaseJoystick();
            } else if (UsesAnyController(old)) {
                if (!controller)
                    controller = -1;
                old->ReleaseJoystick();
            } else if (UsesControllersInUse(old)) {
                if (!controller)
                    controller = -2;
                old->ReleaseJoystick();
            }
        }
        if (focus) {
            if (controller > 0)
                focus->SetJoystickNumber(controller);
            else if (controller == -1)
                focus->SetJoysticks();
            else if (controller == -2)
                focus->SetInUseJoysticks();
        }
        if (multiple && controller)
            level->SetFocus(controller, focus, 1);
        else
            level->SetFocus(focus, 1);
    }
}

// 0x80068CE0 (316 bytes)
void CLinkEventToMove::Apply(CActor* actor, CActor* source, CActor* receiver) const {
    _g_Game->NarrateLink(receiver, "Move");
    int targetHotPoint = -1;
    CActor* who;
    CActor* target;
    m_move.GetActors(who, target, actor, source, receiver);
    if (!m_hotPoint.empty() && target && target->m_typeInfo) {
        targetHotPoint = target->m_typeInfo->FindHotPointIndex(m_hotPoint.c_str());
        if (targetHotPoint < 0)
            _g_Game->LogWarning("Move event could not find target hot point '%s'", m_hotPoint.c_str());
    }
    if (who) {
        if (m_move.m_time <= 0.0f && m_move.m_speed == 0.0f) {
            vector3 position = m_move.Destination(*who, target, targetHotPoint);
            who->SetPosition(position);
        } else {
            CMoveBehaviour* behaviour = new CMoveBehaviour(m_move, who, target, targetHotPoint);
            who->AddBehaviour(behaviour, 1);
        }
    }
}

extern "C" {
extern const CProperty m_MemberProperties__16CLinkEventToMove[2] = {
    {"HP", 15, 88, 0},
    {0, 0, 0, 0},
};
}

// 0x80068E1C (1636 bytes)
extern "C" vector3 FindLaunchForTime__10TrajectoryFR7vector3RC7vector3ff(const vector3& way, float time, float gravity); // the speed for an arc

static inline CActor* FingeredBy(const CActor* actor) { return actor->m_associates.Get() ? actor->m_associates->m_fingered.Get() : 0; }
static inline CActor* SelectActor(int which, const CLevel* level, CActor* itself, CActor* source, CActor* target) {
    CActor* actor;
    switch (which) {
    case 1:
        actor = source;
        break;
    case 2:
        actor = target;
        break;
    case 3:
        actor = itself;
        break;
    case 4:
        actor = FingeredBy(source);
        break;
    case 5:
        actor = FingeredBy(target);
        break;
    case 6:
        actor = level->Player(0);
        break;
    case 0:
        actor = 0;
        break;
    default:
        actor = 0;
        break;
    }
    return actor;
}
static inline float Length(const vector3& v) { return x_sqrt__Ff(LengthSquared(v)); }
static inline float HorizontalDistance(const vector3& a, const vector3& b) {
    vector3 way = a - b;
    return x_sqrt__Ff(way.x * way.x + way.z * way.z);
}
static inline vector3& EditVelocity(CActor* actor) {
    if (!actor->m_physics)
        actor->AddPhysics();
    return actor->m_physics->m_velocity;
}
static inline float GravityEffect(const CActor* actor) { return actor->m_physics ? actor->m_physics->m_gravity : 0.0f; }
static inline const vector3& Gravity(const CLevel* level) { return level->m_properties.m_gravity; }

void CVelocityLinkEvent::Apply(CActor* actor, CActor* source, CActor* target) const {
    CLevel* level = target->m_level;
    _g_Game->NarrateLink(target, "Velocity");
    CActor* who = SelectActor(m_who, level, actor, source, target);
    if (!who)
        return;
    CActor* to = SelectActor(m_target, level, actor, source, target);
    vector3 position;
    SetVector(position, 0.0f, 0.0f, 0.0f);
    switch (m_space) {
    case 0:
        position = m_offset;
        break;
    case 1:
        if (to)
            position = to->UnscaledWorldPosition(m_offset);
        break;
    case 2:
        if (to)
            position = to->UnscaledWorldPosition(m_offset);
        break;
    }
    float speed = m_speed != 0.0f ? m_speed : m_time == 0.0f ? Length(*who->CurrentVelocity()) : 0.0f;
    float time = m_speed == 0.0f ? m_time : 0.0f;
    if (speed < 0.001f)
        speed = 0.0f;
    if (time < 0.001f)
        time = 0.0f;
    vector3 way = position - who->m_position;
    float length = Length(way);
    if (length <= 0.001f)
        return;
    way *= 1.0f / length;
    if (m_options & 1) {
        float angle = x_atan2__Fff(way.x, way.z) + 3.14159265f;
        EditAngles(who).y = angle;
    }
    if (speed == 0.0f && time == 0.0f) {
        _g_Game->LogWarning("Velocity event: speed and duration are both to small.");
        return;
    }
    if (m_kind == 0) {
        if (speed == 0.0f)
            speed = length / time;
        EditVelocity(who) = way;
        EditVelocity(who) *= speed;
    } else if (m_kind == 1) {
        float gravity = -Gravity(level).y * GravityEffect(who);
        if (gravity <= 0.0f) {
            _g_Game->LogWarning("Velocity event: actor has no gravity effect, can't move in parabolic arc.");
        } else if (time > 0.0f) {
            vector3 velocity = FindLaunchForTime__10TrajectoryFR7vector3RC7vector3ff(position - who->m_position, time, gravity);
            EditVelocity(who) = velocity;
        }
    } else if (m_kind == 2) {
        float gravity = -Gravity(level).y * GravityEffect(who);
        if (gravity <= 0.0f) {
            _g_Game->LogWarning("Velocity event: actor has no gravity effect, can't move in parabolic arc.");
        } else if (time > 0.0f) {
            time = time * x_sqrt__Ff(HorizontalDistance(who->m_position, position)) * 0.2f;
            vector3 velocity = FindLaunchForTime__10TrajectoryFR7vector3RC7vector3ff(position - who->m_position, time, gravity);
            EditVelocity(who) = velocity;
        }
    }
}

extern "C" {
extern const char lbl_8025FA64[] = "Ac";
extern const CProperty m_MemberProperties__18CVelocityLinkEvent[11] = {
    {lbl_8025FA64, 14, 44, 0},
    {"To", 14, 48, 0},
    {"P", 14, 52, 0},
    {lbl_8025D5F8, 13, 56, 0},
    {lbl_8025DE68, 13, 60, 0},
    {"ok", 14, 64, 0},
    {lbl_8025D550, 4, 80, 0},
    {"X", 13, 68, 0},
    {"Y", 13, 72, 0},
    {"Z", 13, 76, 0},
    {0, 0, 0, 0},
};
extern const char lbl_8025FB30[] = "Turn";
extern const CProperty m_MemberProperties__16CLinkEventToTurn[1] = {
    {0, 0, 0, 0},
};
extern const char lbl_8025FB48[] = "Settings";
extern const CProperty m_MemberProperties__24CPublicSettingsLinkEvent[3] = {
    {lbl_8025E9D0, 14, 44, 0},
    {lbl_8025E9D4, 14, 48, 0},
    {0, 0, 0, 0},
};
extern const CProperty m_MemberProperties__18CMaterialLinkEvent[5] = {
    {"MN", 15, 44, 0},
    {lbl_8025D5F4, 4, 48, 0},
    {"Al", 13, 52, 0},
    {"fn", 4, 56, 0},
    {0, 0, 0, 0},
};
extern const char lbl_8025FBE0[] = "Material %s";
extern const char lbl_8025FBEC[] = "Material change: '%s' not found";
}

// 0x80069480 (276 bytes)

// CLinkEventToChangeFog::Apply
void CLinkEventToChangeFog::Apply(CActor*, CActor*, CActor* target) const {
    CLevel* level = target->m_level;
    _g_Game->NarrateLink(target, "Fog");
    CFog* fog = &level->m_properties.m_fog;
    if (m_changes & 1) {
        fog->SetFlags(m_fog.m_flags);
    }
    if (m_changes & 2) {
        fog->SetFlags(fog->m_flags | m_fog.m_flags);
    }
    if (m_changes & 4) {
        fog->SetFlags(fog->m_flags & ~m_fog.m_flags);
    }
    if (m_changes & 8) {
        fog->SetDesiredDistances(m_fog.m_nearest, fog->m_farthest);
    }
    if (m_changes & 0x10) {
        fog->SetDesiredDistances(fog->m_nearest, m_fog.m_farthest);
    }
    if (m_changes & 0x20) {
        fog->SetDesiredThickness(m_fog.m_thickness);
    }
    if (m_changes & 0x40) {
        fog->SetDesiredColor(reinterpret_cast<const color&>(m_fog.m_packedColor));
    }
}

extern "C" {
extern const CProperty lbl_8025FC10[2] = {
    {lbl_8025D5F4, 4, 44, 0},
    {0, 0, 0, 0},
};
extern const CProperty m_MemberProperties__24CLinkEventToProcessSound[4] = {
    {"C", 4, 44, 0},
    {lbl_8025DDEC, 13, 48, 0},
    {"Fnc", 1, 52, 0},
    {0, 0, 0, 0},
};
}

// 0x80069594 (372 bytes)
void CLinkEventToProcessSound::Apply(CActor*, CActor*, CActor* target) const {
    if (target == 0 || m_categories == 0) {
        return;
    }
    CLevel* level = target->m_level;
    if (level == 0) {
        return;
    }
    float value = m_volume.Get(target);
    if (m_categories & 2) {
        level->m_sounds->SetCategoryValue(CSounds::eCategoryIndex(1), 0, value);
    }
    if (m_categories & 4) {
        level->m_sounds->SetCategoryValue(CSounds::eCategoryIndex(2), 0, value);
    }
    if (m_categories & 8) {
        level->m_sounds->SetCategoryValue(CSounds::eCategoryIndex(3), 0, value);
    }
    if (m_categories & 1) {
        level->m_sounds->SetCategoryValue(CSounds::eCategoryIndex(0), 0, value);
    }
    if (m_categories & 0x10) {
        level->m_sounds->SetCategoryValue(CSounds::eCategoryIndex(4), 0, value);
    }
    if (m_categories & 0x20) {
        level->m_sounds->SetCategoryValue(CSounds::eCategoryIndex(5), 0, value);
    }
}

extern "C" {
extern const CProperty m_MemberProperties__33CLinkEventToChangeSoundProperties[4] = {
    {"Id", 4, 44, 0},
    {"Vr", 4, 48, 0},
    {"Vl", 4, 52, 0},
    {0, 0, 0, 0},
};
extern const char lbl_8025FCC0[] = "Cound not Change sound property: ID=%d; Var=%d; Val=%d (return code = %d)";
}

// 0x80069708 (348 bytes)

// CLinkEventToChangeKeySequence::Apply
void CLinkEventToChangeKeySequence::Apply(CActor* source, CActor*, CActor* target) const {
    CActorKeySequence* found;
    if (target->m_specialties.Get())
        found = static_cast<CActorKeySequence*>(target->m_specialties->m_keySequence);
    else
        found = 0;
    if (found == 0) {
        _g_Game->LogWarning("Target of 'Key sequence' event was not set up with a key sequence.");
        return;
    }
    _g_Game->NarrateLink(target, "Key sequence");
    int completed = 0;
    CActorKeySequence* keys;
    if (target->m_specialties.Get()) {
        found = static_cast<CActorKeySequence*>(target->m_specialties->m_keySequence);
        keys = found;
    } else {
        keys = 0;
    }
    if (m_changes & 2) {
        keys->SetSequence(0);
    }
    if (m_changes & 1) {
        completed = keys->AddToSequence(m_sequence.c_str());
    }
    if (m_changes & 4) {
        keys->SetSequence(m_sequence.c_str());
    }
    if (m_changes & 0x10) {
        keys->SetTriggerSequence(0);
    }
    if (m_changes & 8) {
        keys->AddToTriggerSequence(m_sequence.c_str());
    }
    if (m_changes & 0x20) {
        keys->SetTriggerSequence(m_sequence.c_str());
    }
    if (completed) {
        target->HandleCause(27, source, 0);
    }
}

extern "C" {
extern const CProperty m_MemberProperties__29CLinkEventToChangeKeySequence[3] = {
    {lbl_8025D5F4, 4, 44, 0},
    {lbl_8025DE68, 15, 48, 0},
    {0, 0, 0, 0},
};
extern const CProperty m_MemberProperties__33CLinkEventRegisterToSpringManager[4] = {
    {"Id", 1, 44, 0},
    {"Mass", 13, 48, 0},
    {"Damping", 13, 52, 0},
    {0, 0, 0, 0},
};
extern const char lbl_8025FDE0[] = "Spring manager";
}

// 0x80069864 (360 bytes)
extern CStreamingVideoManager* g_pStreamingVideoManager;
void fn_80084508(CStreamingVideoManager*);
void fn_80084544(CStreamingVideoManager*);

// CVideoStreamLinkEvent::Apply
void CVideoStreamLinkEvent::Apply(CActor*, CActor*, CActor* target) const {
    _g_Game->NarrateLink(target, "Video");
    CStreamingVideoManager* videos = g_pStreamingVideoManager;
    if (videos == 0) {
        return;
    }
    switch (m_action) {
    case 0: {
        float volume = m_volume.Get(target);
        if (m_fileName.empty()) {
            fn_80084544(videos);
        } else {
            videos->m_stream = _g_Game->m_files->OpenStream(_g_Game->m_videoStream, m_fileName.c_str());
            if (videos->Play(m_fileName.c_str(), volume)) {
                target->m_level->SetHandlerForEndOfVideoStream();
            } else {
                _g_Game->LogWarning("Could not play video: %s", m_fileName.c_str());
            }
        }
        break;
    }
    case 1:
        videos->Stop();
        break;
    case 2:
        fn_80084508(videos);
        break;
    }
}

extern "C" {
extern const CProperty m_MemberProperties__21CVideoStreamLinkEvent[5] = {
    {lbl_8025D5F4, 14, 44, 0},
    {"VN", 15, 48, 0},
    {lbl_8025DDEC, 13, 52, 0},
    {"Fnc", 1, 56, 0},
    {0, 0, 0, 0},
};
}

// 0x800699CC (368 bytes)

// CCalculatorLinkEvent::Apply
void CCalculatorLinkEvent::Apply(CActor*, CActor*, CActor* target) const {
    CCalculator* calculator = target->m_level->m_calculator;
    float input;
    switch (m_input) {
    case 1: {
        unsigned int history = m_item.m_id;
        if (history == 0) {
            history = HistoryOf(target);
        }
        if (history == 0) {
            input = 0.0f;
        } else {
            input = _g_Game->m_histories->Value(history);
        }
        break;
    }
    case 2: {
        int found;
        CCounters* counters;
        if (target->m_specialties.Get()) {
            found = reinterpret_cast<int>(target->m_specialties->m_counters);
            counters = reinterpret_cast<CCounters*>(found);
        } else {
            counters = 0;
        }
        if (counters == 0 || (found = m_counter, found > counters->m_counters.Size())) {
            _g_Game->LogWarning("Calculation uses non-existent counter %i", m_counter);
            input = 0.0f;
        } else {
            input = counters->At(found).m_value;
        }
        break;
    }
    case 3:
        input = CMachinePartFormula::ChannelValue(*target, CMachinePartFormula::InputChannelType(m_channel));
        break;
    case 0:
        input = 0.0f;
        break;
    default:
        input = 0.0f;
        break;
    }
    calculator->Calculate(m_calculation, input);
}

extern "C" {
extern const CProperty m_MemberProperties__20CCalculatorLinkEvent[4] = {
    {"x", 14, 52, 0},
    {"co", 4, 64, 0},
    {"ch", 14, 68, 0},
    {0, 0, 0, 0},
};
extern const char lbl_8025FEF4[] = "Cannot compile calculation: %s";
extern const char lbl_8025FF14[] = "hf";
extern const char lbl_8025FF18[] = "hi";
}

// 0x80069B3C (288 bytes)
int CCalculatorLinkEvent::ParseProperty(CTextFileParser& parser) {
    int parsed = 0;
    if (parser.GetProperty(this, m_MemberProperties__20CCalculatorLinkEvent)) {
        parsed = 1;
    } else if (parser == lbl_8025D550) {
        if (!m_calculation.AddOpcodesAndConstants(parser.Value())) {
            _g_Game->LogWarning(&lbl_8025FEF4[0], parser.Value());
        }
    } else if (m_item.ParseProperty(parser, &lbl_8025FF14[0], &lbl_8025FF18[0])) {
        parsed = 1;
    } else {
        parsed = CLinkEvent::ParseProperty(parser);
    }
    return parsed;
}

// 0x80069C5C (176 bytes)
CWidgetLinkEvent::CWidgetLinkEvent() {
    m_letterWidth = -1.0f;
    m_letterHeight = -1.0f;
    m_font = 0;
    m_alpha = -1.0f;
    SetColor(m_background, 0, 0, 0, 0);
    SetColor(m_color, 0, 0, 0, 0);
    SetColor(m_shadowColor, 0, 0, 0, 0);
}

// 0x80069D0C (704 bytes)
static inline bool IsUnset(color color) { return color.r == 0 && color.g == 0 && color.b == 0; }

void CWidgetLinkEvent::Apply(CActor*, CActor*, CActor* target) const {
    CWidget* widget = AsWidget(target);
    if (!widget) {
        _g_Game->LogWarning("Target of widget event was not a widget");
        return;
    }
    _g_Game->NarrateLink(target, "Widget");
    if (!m_text.empty())
        reinterpret_cast<x_std::string&>(widget->m_text) = m_text;
    if (m_textId.m_id)
        widget->m_textId = m_textId;
    if (m_letterWidth >= 0.0f) {
        CLetterSize* size = &LetterSizeOf(widget);
        size->Set(m_letterWidth, size->m_height);
    }
    if (m_letterHeight >= 0.0f)
        LetterSizeOf(widget).Set(LetterSizeOf(widget).m_width, m_letterHeight);
    if (m_font)
        widget->m_font = m_font;
    if (!IsUnset(m_color))
        widget->m_color = m_color;
    if (!IsUnset(m_shadowColor))
        widget->m_shadowColor = m_shadowColor;
    if (m_alpha >= 0.0f) {
        color background = widget->m_background;
        background.a = static_cast<int>(m_alpha * 255.999f);
        widget->m_background = background;
    }
    if (!IsUnset(m_background)) {
        color background = widget->m_background;
        background.r = m_background.r;
        background.g = m_background.g;
        background.b = m_background.b;
        widget->m_background = background;
    }
    if (!m_sprite.empty()) {
        _g_Game->NarrateLink(target, "Widget: use %s", m_sprite.c_str());
        if (x_stricmp(m_sprite.c_str(), "None") == 0)
            widget->SetSprite(0);
        else
            widget->SetSprite(m_sprite.c_str());
    }
}

extern "C" {
extern const CProperty m_MemberProperties__16CWidgetLinkEvent[6] = {
    {"w_t", 15, 44, 0},
    {"w_bm", 15, 84, 0},
    {"w_fsx", 13, 56, 0},
    {"w_fsy", 13, 60, 0},
    {"w_ba", 13, 68, 0},
    {0, 0, 0, 0},
};
extern const char lbl_8025FFF4[] = "w_tmf";
extern const char lbl_8025FFFC[] = "w_tmn";
}

// 0x80069FCC (820 bytes)
static inline void ReadColor(CTextFileParser& parser, color& value) {
    int packed;
    SetColor(value, 0, 0, 0, 0);
    parser.Get(&packed);
    value = color::FromNumber(packed);
}

// CWidgetLinkEvent::ParseProperty
int CWidgetLinkEvent::ParseProperty(CTextFileParser& parser) {
    int parsed = 0;
    if (parser.GetProperty(this, m_MemberProperties__16CWidgetLinkEvent)) {
        parsed = 1;
        if (parser == "w_t")
            CTextId::TranslateEscapeSequences(m_text);
    } else if (m_textId.ParseProperty(parser, &lbl_8025FFF4[0], &lbl_8025FFFC[0])) {
        parsed = 1;
    } else if (parser == "w_fon") {
        m_font = _g_Game->m_fonts->Add(parser.Value());
    } else if (parser == "w_fc") {
        ReadColor(parser, m_color);
        parsed = 1;
        if (!IsUnset(m_color))
            m_color.a = 255;
    } else if (parser == "w_fbc") {
        ReadColor(parser, m_shadowColor);
        parsed = 1;
        if (!IsUnset(m_color))
            m_shadowColor.a = 255;
    } else if (parser == "w_bc") {
        ReadColor(parser, m_background);
        parsed = 1;
    } else {
        parsed = CLinkEvent::ParseProperty(parser);
    }
    return parsed;
}

// 0x8006A300 (892 bytes)
// What the callback needs.
struct MemoryUnitCall {
    CLevel* level;
    int action;

    MemoryUnitCall() {
        level = 0;
        action = 0;
    }
};
void CMemoryUnitLinkEvent::Apply(CActor*, CActor*, CActor* target) const {
    if (_g_Game->m_memoryUnits->m_isReady) {
        int unit = 0;
        switch (m_source) {
        case 0:
            unit = m_unit;
            break;
        case 1: {
            unsigned int history = m_item.m_id;
            if (!history)
                history = HistoryOf(target);
            unit = _g_Game->m_histories->Value(history);
            break;
        }
        }
        CMemoryUnitData request;
        request.m_unit = unit;
        request.m_name = m_fileName;
        switch (m_action) {
        case 0: request.m_action = 1; break;
        case 1: request.m_action = 2; break;
        case 2: request.m_action = 3; break;
        case 3: request.m_action = 5; break;
        case 4: request.m_action = 4; break;
        case 5: request.m_action = 6; break;
        case 6: request.m_action = 7; break;
        case 7: request.m_action = 8; break;
        }
        _g_Game->AssignMemoryUnitData(request);
        MemoryUnitCall* call = new MemoryUnitCall;
        call->level = target ? target->m_level : 0;
        call->action = m_action;
        switch (m_action) {
        case 0: _g_Game->m_memoryUnits->SaveData(request, MemoryUnitCallback, call); break;
        case 1: _g_Game->m_memoryUnits->LoadData(request, MemoryUnitCallback, call); break;
        case 2: _g_Game->m_memoryUnits->DeleteData(request, MemoryUnitCallback, call); break;
        case 3: _g_Game->m_memoryUnits->CheckAvailableSpace(request, MemoryUnitCallback, call); break;
        case 4: _g_Game->m_memoryUnits->FormatUnit(request, MemoryUnitCallback, call); break;
        case 5: _g_Game->m_memoryUnits->Function5(request, MemoryUnitCallback, call); break;
        case 6: _g_Game->m_memoryUnits->Function6(request, MemoryUnitCallback, call); break;
        case 7: _g_Game->m_memoryUnits->Function7(request, MemoryUnitCallback, call); break;
        default: delete call; break;
        }
    }
}

// 0x8006A67C (520 bytes)
// What the actors get when a memory unit is done: one bit for the action and one for the error.
struct MemoryUnitMessage {
    int action;
    int error;
};
void __pp__Q210CActorTree18CConstDeepIteratorFv(CActor**);

// Walks over all actors of a level, children included.
struct ConstDeepIterator {
    CActor* actor;

    ConstDeepIterator(const CActorTree* actors) : actor(FirstOf(actors->m_actors)) {}
    bool HasMore() const {
        bool more = true;
        if (!actor)
            more = false;
        return more;
    }
    void operator++() { __pp__Q210CActorTree18CConstDeepIteratorFv(&actor); }
    CActor* operator->() const { return actor; }
};

void CMemoryUnitLinkEvent::MemoryUnitCallback(CMemoryUnitData& request, const void* context) {
    MemoryUnitCall* call = static_cast<MemoryUnitCall*>(const_cast<void*>(context));
    int error = 1 << (request.m_error + 2);
    int action = 1 << call->action;
    bool send = true;
    _g_Game->NarrateLink(0, "MemoryUnit: Action:%d  ErrorCode:%d", call->action, request.m_error);
    switch (call->action) {
    case 0:
        _g_Game->HandleSaveDataComplete(request);
        break;
    case 1:
        if (request.m_error == 0)
            _g_Game->HandleLoadDataComplete(request);
        else
            _g_Game->HandleLoadDataFailed(request);
        break;
    case 2:
        _g_Game->HandleDeleteDataComplete(request);
        break;
    case 3:
        _g_Game->HandleCheckSpaceComplete(request);
        break;
    case 4:
        _g_Game->HandleFormatUnitComplete(request);
        break;
    case 5:
        _g_Game->HandleFunction5Complete(request);
        break;
    case 6:
        send = false;
        break;
    case 7:
        send = false;
        break;
    }
    if (send && call->level) {
        MemoryUnitMessage message;
        message.action = action;
        message.error = error;
        for (ConstDeepIterator it(call->level->m_actors); it.HasMore(); ++it)
            it->HandleCause(29, 0, &message);
    }
    delete call;
}

extern "C" {
extern const CProperty m_MemberProperties__20CMemoryUnitLinkEvent[5] = {
    {"U", 4, 44, 0},
    {lbl_8025D5F4, 4, 48, 0},
    {lbl_8025DDEC, 4, 52, 0},
    {"FNam", 15, 64, 0},
    {0, 0, 0, 0},
};
extern const char lbl_802600A4[] = "Target of widget substitution event was not a widget";
extern const char lbl_802600DC[] = "Widget substitution";
extern const CProperty lbl_802600F0[2] = {
    {lbl_8025D5F4, 4, 44, 0},
    {0, 0, 0, 0},
};
extern const CProperty m_MemberProperties__25CLinkEventLightningStrike[16] = {
    {"shpn", 15, 44, 0},
    {"thpn", 15, 48, 0},
    {"pfn", 15, 52, 0},
    {"sws", 13, 56, 0},
    {"sv", 13, 60, 0},
    {"sl", 13, 64, 0},
    {"slv", 13, 68, 0},
    {"mbf", 1, 72, 0},
    {"lt", 1, 76, 0},
    {"minsbl", 1, 80, 0},
    {"maxsbl", 1, 84, 0},
    {"minsbns", 1, 88, 0},
    {"maxsbns", 1, 92, 0},
    {"sb", 8, 96, 0},
    {"turnon", 8, 100, 0},
    {0, 0, 0, 0},
};
}

// 0x8006A884 (524 bytes)
void CLinkEventLightningStrike::Apply(CActor*, CActor* source, CActor* target) const {
    if (source && target) {
        if (!m_starts) {
            CLightning::CList& instances = lbl_8030A060;
            CLightning::CList::iterator it = instances.begin();
            CLightning::CList::iterator end = instances.end();
            while (it != end) {
                CLightning* lightning = *it;
                if (target == lightning->m_from.Get()) {
                    CLightning::CList::iterator next = it;
                    ++next;
                    lightning->End();
                    it = next;
                } else {
                    ++it;
                }
            }
        } else {
            _g_Game->NarrateLink(target, "Lightning from %s to %s", source->m_name, target->m_name);
            int fromHotPoint = -1;
            int toHotPoint = -1;
            if (!m_sourceHotPoint.empty() && source->m_typeInfo)
                fromHotPoint = source->m_typeInfo->FindHotPointIndex(m_sourceHotPoint.c_str());
            if (!m_targetHotPoint.empty() && target->m_typeInfo)
                toHotPoint = target->m_typeInfo->FindHotPointIndex(m_targetHotPoint.c_str());
            CLightning* lightning = CLightning::Make("Lightning", "Lightning", 0);
            lightning->SetActors(source, target);
            lightning->m_fromHotPoint = fromHotPoint;
            lightning->m_toHotPoint = toHotPoint;
            lightning->m_swoosh = m_swoosh;
            lightning->m_waveHeight = m_waveHeight;
            lightning->m_spread = x_sin__Ff(m_spread * 0.017453293f);
            lightning->m_length = m_length;
            lightning->m_lengthSpread = m_lengthSpread;
            lightning->m_minimumSteps = m_minimumSteps;
            lightning->SetLifetime(m_lifetime);
            lightning->SetSpawnedBranchLifetimeRange(m_minimumLifetime, m_maximumLifetime);
            lightning->SetSpawnedBranchNumSegmentRange(m_minimumNodes, m_maximumNodes);
            lightning->m_hasBranches = m_hasBranches;
            source->m_level->SpawnActor(lightning, 0);
        }
    }
}

extern "C" {
extern const char lbl_80260290[] = "Language: %s";
extern const CProperty m_MemberProperties__18CLanguageLinkEvent[3] = {
    {lbl_8025D5F4, 4, 44, 0},
    {lbl_8025EE44, 14, 48, 0},
    {0, 0, 0, 0},
};
}

// 0x8006AA90 (312 bytes)
void CInstanceValueLinkEvent::Apply(CActor*, CActor*, CActor* target) const {
    CActorInstanceValues* values = _g_Game->m_instanceValues;
    int value = values->FindValue(*target);
    switch (m_action) {
    case 1:
        _g_Game->NarrateLink(target, "Instance value: set to %i", m_value);
        values->SetValue(*target, m_value);
        break;
    case 2:
        _g_Game->NarrateLink(target, "Instance value: add %i", m_value);
        values->SetValue(*target, value + m_value);
        break;
    case 3:
        _g_Game->NarrateLink(target, "Instance value: toggle");
        values->SetValue(*target, !value);
        break;
    case 4:
        break;
    case 5:
        _g_Game->NarrateLink(target, "Instance values: reset all");
        values->ResetValues();
        break;
    }
}

extern "C" {
extern const CProperty m_MemberProperties__23CInstanceValueLinkEvent[3] = {
    {lbl_8025D5F4, 14, 44, 0},
    {lbl_8025DDEC, 4, 48, 0},
    {0, 0, 0, 0},
};
extern const CProperty m_MemberProperties__24CLinkEventToSetSoundMode[4] = {
    {lbl_8025DE64, 4, 44, 0},
    {"Fnc", 1, 48, 0},
    {"HpA", 8, 52, 0},
    {0, 0, 0, 0},
};
extern const CProperty m_MemberProperties__25CLinkEventMorphExpression[3] = {
    {lbl_8025DDE8, 15, 48, 0},
    {lbl_8025DE64, 13, 60, 0},
    {0, 0, 0, 0},
};
}

// 0x8006ABC8 (508 bytes)
extern const char lbl_8025D5F4[];
extern const char lbl_8025DE68[];

// CMorphLinkEvent::ParseProperty
int CLinkEventMorphExpression::ParseProperty(CTextFileParser& parser) {
    int parsed = 0;
    if (parser.GetProperty(this, m_MemberProperties__25CLinkEventMorphExpression)) {
        parsed = 1;
    } else {
        int mode = 0;
        int frames;
        if (parser.Get("P", &mode)) {
            switch (mode) {
            case 0:
                m_morph.m_mode = 0;
                break;
            case 1:
                m_morph.m_mode = 1;
                break;
            case 2:
                m_morph.m_mode = 2;
                break;
            case 3:
                m_morph.m_mode = 3;
                break;
            case 4:
                m_morph.m_mode = 4;
                break;
            default:
                m_morph.m_mode = 1;
                break;
            }
            parsed = 1;
        } else if (parser.Get(lbl_8025D5F4, &frames)) {
            m_morph.m_times[0] = frames;
        } else if (parser.Get(lbl_8025DE68, &frames)) {
            m_morph.m_times[1] = frames;
        } else if (parser.Get("R", &frames)) {
            m_morph.m_times[2] = frames;
        } else {
            parsed = CLinkEvent::ParseProperty(parser);
        }
    }
    return parsed;
}

// 0x8006ADC4 (484 bytes)
void CLinkEventMorphExpression::Apply(CActor*, CActor*, CActor* target) const {
    if (target) {
        if (m_isPrepared) {
            if (!target->PlayMorph(m_morph))
                _g_Game->LogWarning("Attempted to change morph expression on Actor: '%s' to Mode: '%s' (index '%d'), but it failed.", target->m_name, m_name.c_str(), m_morph.m_morph);
        } else {
            int index = target->GetMorphIndex(m_name.c_str());
            if (index != -1) {
                m_morph.m_morph = index;
                int sampleRate = 30;
                if (target->Mesh()) {
                    sampleRate = target->Mesh()->GetMorphSampleRate(index);
                    if (sampleRate <= 0) {
                        sampleRate = 30;
                        _g_Game->LogWarning("Attempted to change morph expression on an Actor with an invalid sample rate: '%s' to Mode: '%s'; SampleRate: %d.", target->m_name, m_name.c_str(), sampleRate);
                    }
                } else {
                    _g_Game->LogWarning("Attempted to change morph expression on an Actor without a mesh: '%s' to Mode: '%s'.", target->m_name, m_name.c_str());
                }
                float seconds = lbl_80260620 / sampleRate;
                m_morph.m_times[0] *= seconds;
                m_morph.m_times[1] *= seconds;
                m_morph.m_times[2] *= seconds;
                m_isPrepared = 1;
                if (!target->PlayMorph(m_morph))
                    _g_Game->LogWarning("Attempted to change morph expression on Actor: '%s' to Mode: '%s', but it failed.", target->m_name, m_name.c_str());
            } else {
                _g_Game->LogWarning("Attempted to find morph expression on Actor: '%s' for Mode: '%s', but it failed.", target->m_name, m_name.c_str());
            }
        }
    } else {
        _g_Game->LogWarning("Attempted to change morph expression without a valid Target (morph mode name == '%s'", m_name.c_str());
    }
}
