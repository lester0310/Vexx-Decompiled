// Vexx (GJXP51): scene_particles_link_events_suite
// Range: 0x80063790 - 0x8006AFA8 (30744 bytes, 44 functions).
// Owns .rodata 0x8025DFB8-0x80260620. The property tables and strings that no function here uses belong to inline functions of the same
// original file, which are in link_events_tail.cpp and link_events_part2.cpp. The order of the retail file must stay.
#include "game/particles_tail_types.hpp"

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

class CProperty {
public:
    const char* name;
    int kind;
    int offset;
    const float* scale;
};

// The constants of the original file start before this unit and end after it, and those outside are read through their labels.
extern "C" {
extern const char lbl_8025D4E4[];   // "Special level name %s was specified but there was no fingered level."
extern const char lbl_8025D550[];   // "F"
extern const char lbl_8026073C[];   // "<finger>"
}

// --- types ---
class CShadowManager;

struct Vector : LinkVector3 {
    Vector() {}
    Vector(float x_, float y_, float z_) { x = x_; y = y_; z = z_; }
    Vector(const LinkVector3& v) : LinkVector3(v) {}
};

inline void operator+=(LinkVector3& a, const LinkVector3& b) {
    a.x += b.x;
    a.y += b.y;
    a.z += b.z;
}

// A matrix with the position in the last row.
struct LinkMatrix4 {
    float m[4][4];

    Vector Position() const { return Vector(m[3][0], m[3][1], m[3][2]); }
    void Identity() {
        m[0][1] = m[0][2] = m[0][3] = m[1][0] = m[1][2] = m[1][3] = m[2][0] = m[2][1] = m[2][3] = m[3][0] = m[3][1] =
            m[3][2] = 0.0f;
        m[0][0] = m[1][1] = m[2][2] = m[3][3] = 1.0f;
    }
    void SetTranslation(const LinkVector3& v) {
        m[3][0] = v.x;
        m[3][1] = v.y;
        m[3][2] = v.z;
    }
    void Translate(const LinkVector3& v) {
        m[3][0] += v.x;
        m[3][1] += v.y;
        m[3][2] += v.z;
    }
    void PreMultiply(const LinkMatrix4& other);
    void SetRotation(const LinkVector3& angles);
    void RotateX(float angle);
    void RotateY(float angle);
    void RotateZ(float angle);
};
extern "C" {
void x_sincos__FfRfRf(float angle, float& sine, float& cosine);
LinkMatrix4 fn_802213BC(const LinkMatrix4&, const LinkMatrix4&);         // the product
}

inline void LinkMatrix4::PreMultiply(const LinkMatrix4& other) { *this = fn_802213BC(other, *this); }
inline void LinkMatrix4::SetRotation(const LinkVector3& angles) {
    float sx, cx, sy, cy, sz, cz;
    x_sincos__FfRfRf(angles.x, sx, cx);
    x_sincos__FfRfRf(angles.y, sy, cy);
    x_sincos__FfRfRf(angles.z, sz, cz);
    float sxsz = sx * sz;
    float sxcz = sx * cz;
    m[0][0] = cy * cz + sy * sxsz;
    m[0][1] = cx * sz;
    m[0][2] = cy * sxsz - sy * cz;
    m[1][0] = sy * sxcz - sz * cy;
    m[1][1] = cx * cz;
    m[1][2] = sy * sz + sxcz * cy;
    m[2][0] = cx * sy;
    m[2][1] = -sx;
    m[2][2] = cx * cy;
    m[0][3] = m[1][3] = m[2][3] = m[3][0] = m[3][1] = m[3][2] = 0.0f;
    m[3][3] = 1.0f;
}
inline void LinkMatrix4::RotateX(float angle) {
    if (angle != 0.0f) {
        float s, c;
        x_sincos__FfRfRf(angle, s, c);
        LinkMatrix4 turn;
        turn.m[0][1] = turn.m[0][2] = turn.m[0][3] = turn.m[1][0] = turn.m[1][3] = turn.m[2][0] = turn.m[2][3] = turn.m[3][0] =
            turn.m[3][1] = turn.m[3][2] = 0.0f;
        turn.m[0][0] = turn.m[3][3] = 1.0f;
        turn.m[1][1] = c;
        turn.m[2][1] = -s;
        turn.m[1][2] = s;
        turn.m[2][2] = c;
        *this = fn_802213BC(turn, *this);
    }
}
inline void LinkMatrix4::RotateY(float angle) {
    if (angle != 0.0f) {
        float s, c;
        x_sincos__FfRfRf(angle, s, c);
        LinkMatrix4 turn;
        turn.m[0][1] = turn.m[0][3] = turn.m[1][0] = turn.m[1][2] = turn.m[1][3] = turn.m[2][1] = turn.m[2][3] = turn.m[3][0] =
            turn.m[3][1] = turn.m[3][2] = 0.0f;
        turn.m[1][1] = turn.m[3][3] = 1.0f;
        turn.m[0][0] = c;
        turn.m[2][0] = s;
        turn.m[0][2] = -s;
        turn.m[2][2] = c;
        *this = fn_802213BC(turn, *this);
    }
}
inline void LinkMatrix4::RotateZ(float angle) {
    if (angle != 0.0f) {
        float s, c;
        x_sincos__FfRfRf(angle, s, c);
        LinkMatrix4 turn;
        turn.m[0][2] = turn.m[0][3] = turn.m[1][2] = turn.m[1][3] = turn.m[2][0] = turn.m[2][1] = turn.m[2][3] = turn.m[3][0] =
            turn.m[3][1] = turn.m[3][2] = 0.0f;
        turn.m[2][2] = turn.m[3][3] = 1.0f;
        turn.m[0][0] = c;
        turn.m[1][0] = -s;
        turn.m[0][1] = s;
        turn.m[1][1] = c;
        *this = fn_802213BC(turn, *this);
    }
}

struct LinkColorValue {
    unsigned char r, g, b, a;
    LinkColorValue(int r_, int g_, int b_, int a_) {
        a = a_;
        r = r_;
        g = g_;
        b = b_;
    }
};

// Draws lines in debug builds.
struct DebugLines {
    int enabled;
    int unknown04;
    int ready;

    bool IsOn() const { return ready && enabled; }
};

class CParticle;
// The place of a particle in a list.
struct ParticleLinks {
    CParticle* previous;
    CParticle* next;
};

class CParticle {
public:
    char unknown000[8];
    unsigned int flags;             // 0x008: 1 for a particle that is not in its container yet
    char unknown00C[4];
    LinkVector3 position;           // 0x010
    char unknown01C[8];
    LinkVector3 velocity;           // 0x024
    char unknown030[8];
    float scaleFactor;              // 0x038
    char unknown03C[8];
    void* emitter;                  // 0x044
    CLevel* container;              // 0x048
    char unknown04C[0x2C];
    LinkMatrix4 matrix;             // 0x078
    char unknown0B8[4];
    int unknown0BC;                 // 0x0BC
    char unknown0C0[8];
    LinkVector3 startPosition;      // 0x0C8
    char unknown0D4[0xC];
    LinkVector3 startAngles;        // 0x0E0
    char unknown0EC[0xC8];
    ParticleLinks followers;        // 0x1B4
    char unknown1BC[8];
    virtual void reserved01(); virtual void reserved02(); virtual void reserved03(); virtual void reserved04();
    virtual void reserved05(); virtual void reserved06(); virtual void reserved07(); virtual void reserved08();
    virtual void reserved09(); virtual void reserved10(); virtual void reserved11(); virtual void reserved12();
    virtual void reserved13(); virtual void reserved14(); virtual void reserved15(); virtual void reserved16();
    virtual CActor* Owner();

    LinkVector3 Position() const { return position; }
    void UnlinkFollowers();
};
inline void CParticle::UnlinkFollowers() {
    if (followers.next)
        followers.next->followers.previous = followers.previous;
    if (followers.previous)
        followers.previous->followers.next = followers.next;
    followers.next = 0;
    followers.previous = 0;
}

// What hurts an actor.
class CDamageInfo {
public:
    float damage;
    int types;
    char unknown08[8];
    void* camera;                   // 0x10
    char unknown14[4];

    CDamageInfo(float damage, int types, CActor* source, CParticle* particle);

    void SetCamera(void* value) { camera = value; }
};

extern "C" {
extern CGame* _g_Game;
extern char* m_EmptyData__Q25x_std6string;
extern int m_TotalSoundEvents__21CLinkEventToPlaySound[2];
extern DebugLines lbl_8030A908;
extern const LinkVector3 m_ZeroVector__6CActor;

void* __nw__FUi(unsigned int);
void __builtin_delete(void*);
void* __nw__19CGameClassAllocatorUi(unsigned int size);
void Delete__Q25x_std6stringFv(LinkString*);
void clear__Q25x_std6stringFv(LinkString*);
LinkString& __as__Q25x_std6stringFRCQ25x_std6string(LinkString*, const LinkString&);
void __as__Q25x_std6stringFPCc(LinkString*, const char*);
int x_stricmp__FPCcT0(const char*, const char*);
float x_frand__Fff(float, float);
float x_sqrt__Ff(float);
float x_atan2__Fff(float, float);
float x_1oversqrt__Ff(float);
float x_sin__Ff(float);

void NarrateLink__5CGameFP6CActorPCce(CGame*, CActor*, const char*, ...);
void LogWarning__5CGameFPCce(CGame*, const char*, ...);
int GetProperty__15CTextFileParserFPvPC9CProperty(CTextFileParser*, void*, const CProperty*);
int ParseProperty__10CLinkEventFR15CTextFileParser(void* event, CTextFileParser*);                          // CLinkEvent::ParseProperty
void __ct__10CLinkEventFv(void* event);                                           // CLinkEvent::CLinkEvent
const char* CActor_IdText(const CActor*);
const char* FingeredLevelFileName__5CGameCFv(CGame*);
CLevel* FindLevelByFileName__5CGameCFPCc(const CGame*, const char*);
int FindHotPointIndex__14CActorTypeInfoCFPCc(const void*, const char*);
LinkVector3 BuildAngles__15CSchizoRotationFRC10quaternion(const float* quaternion);
LinkVector3 UnscaledWorldDirection__6CActorCFRC7vector3(const CActor*, const LinkVector3&);
LinkVector3 UnscaledLocalDirection__6CActorCFRC7vector3(const CActor*, const LinkVector3&);
LinkVector3 WorldDirection__6CActorCFRC7vector3(const CActor*, const LinkVector3&);
void AddPhysics__6CActorFv(CActor*);
int Value__10CHistoriesFUi(void* histories, unsigned int id);                                        // CHistories::Value
CLevel* Level__9CParticle(const CParticle*);
CActor* __opP6CActor__Ct8safe_ptr1Z6CActor(const void*);
void link__t8safe_ptr1Z6CActorP6CActor(void* pointer, CActor*);
void fn_802256C0(CActor**);                                              // CActorTree::CDeepIterator::operator++
}

inline bool HasAny(unsigned int bits, unsigned int mask) { return (bits & mask) != 0; }

inline LinkVector3 Angles(const CActor* actor) {
    if (actor->rotation.isQuaternion)
        return BuildAngles__15CSchizoRotationFRC10quaternion(actor->rotation.quaternion);
    return actor->rotation.angles;
}

// The angles of an actor, ready for a change.
inline LinkVector3& EditAngles(CActor* actor) {
    actor->changes |= 2;
    if (actor->rotation.isQuaternion) {
        actor->rotation.isQuaternion = 0;
        actor->rotation.angles = BuildAngles__15CSchizoRotationFRC10quaternion(actor->rotation.quaternion);
    }
    return actor->rotation.angles;
}

inline const LinkVector3& Velocity(const CActor* actor) {
    return actor->physics ? actor->physics->velocity : m_ZeroVector__6CActor;
}

inline bool IsLoose(const CParticle* particle) { return HasAny(particle->flags, 1); }

inline float Clamp(float value, float low, float high) {
    return value <= low ? low : value >= high ? high : value;
}
inline float ClampIfSet(float value, float low, float high) {
    return low < high ? Clamp(value, low, high) : value;
}

inline void* SpawnedType(const CActor* actor) { return actor->specialties.IsNull() ? 0 : actor->specialties->unknown54; }

extern "C" {
extern const CActorDynamicType lbl_802A6460;                             // CThirdPersonCamera
extern const CActorDynamicType lbl_802A6310;                             // CPortal
extern const CActorDynamicType m_dynamic_cast_info__7CWidget;                             // CTextWidget
int dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(
    const CActorDynamicType*, const CActorDynamicType*);
}
// Defines the test whether an actor is of a class, as the original wrote for each class.
#define DEFINE_TYPE_TEST(Name, wanted) \
    inline bool Name(const CActor* actor) { \
        bool result = false; \
        const CActorDynamicType* type = actor->DynamicType(); \
        const CActorDynamicType* target = &wanted; \
        if (target == type || (type && dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(target, type->parent))) \
            result = true; \
        return result; \
    }
DEFINE_TYPE_TEST(IsThirdPersonCamera, lbl_802A6460)
DEFINE_TYPE_TEST(IsPortal, lbl_802A6310)
DEFINE_TYPE_TEST(IsWidget, m_dynamic_cast_info__7CWidget)

// Replaces the name lbl_8026073C by the level that was chosen before.
inline const char* LevelName(const char* text) {
    const char* name = text;
    if (x_stricmp__FPCcT0(name, lbl_8026073C) == 0) {
        name = FingeredLevelFileName__5CGameCFv(_g_Game);
        if (!*name)
            LogWarning__5CGameFPCce(_g_Game, lbl_8025D4E4, lbl_8026073C);
    }
    return name;
}
// --- end of types ---

extern "C" {
// 0x80063790 (632 bytes): CLinkEventToAttach::Apply
struct CAttachLinkEvent : CLinkEvent {
    int mode;                       // 0x2C
    LinkString sourceHotPoint;      // 0x30
    LinkString targetHotPoint;      // 0x34
    unsigned int options;           // 0x38: 1 copies the angles
    int action;                     // 0x3C: 0 attach, 1 detach, 4 attach the other way round
};
struct AttachOptions {
    char unknown00[0x8C];
};
void __ct__19CMachinePartFormulaFv(AttachOptions*);
void ConnectMachineParts__18CMachineConnectionFR6CActorR6CActoriiQ218CMachineConnection14ConnectionTypeRC19CMachinePartFormula(CActor*, CActor*, int sourceHotPoint, int targetHotPoint, int mode, const AttachOptions*);
CActor* DrivingMachinePart__6CActorCFv(CActor*);                                            // the parent
int RemoveDrivenMachinePart__6CActorFP6CActor(CActor* parent, CActor*);
void SetDrivingMachinePart__6CActorFP6CActor(CActor*, int);

void CLinkEventToAttach_Apply(const CAttachLinkEvent* self, CActor*, CActor* source, CActor* target) {
    switch (self->action) {
    case 0:
    case 4: {
        CActor* oldSource = source;
        if (source && target) {
            const char* sourcePoint = self->sourceHotPoint.data;
            const char* oldPoint = sourcePoint;
            const char* targetPoint = self->targetHotPoint.data;
            if (self->action == 4) {
                source = target;
                sourcePoint = targetPoint;
                target = oldSource;
                targetPoint = oldPoint;
            }
            NarrateLink__5CGameFP6CActorPCce(_g_Game, target, "Attach %s to %s", target->name, source->name);
            int sourceIndex = -1;
            int targetIndex = -1;
            if (*targetPoint && target->typeInfo) {
                targetIndex = FindHotPointIndex__14CActorTypeInfoCFPCc(target->typeInfo, targetPoint);
                if (targetIndex < 0)
                    LogWarning__5CGameFPCce(_g_Game, "Attach event could not find target hot point '%s'", targetPoint);
            }
            if (self->options & 1)
                EditAngles(target) = Angles(source);
            if (*sourcePoint && source->typeInfo) {
                sourceIndex = FindHotPointIndex__14CActorTypeInfoCFPCc(source->typeInfo, sourcePoint);
                if (sourceIndex < 0)
                    LogWarning__5CGameFPCce(_g_Game, "Attach event could not find Source hot point '%s'", sourcePoint);
            }
            int mode = self->mode;
            AttachOptions options;
            __ct__19CMachinePartFormulaFv(&options);
            ConnectMachineParts__18CMachineConnectionFR6CActorR6CActoriiQ218CMachineConnection14ConnectionTypeRC19CMachinePartFormula(source, target, sourceIndex, targetIndex, mode, &options);
        }
        break;
    }
    case 1:
        NarrateLink__5CGameFP6CActorPCce(_g_Game, target, "Detach");
        if (target) {
            CActor* parent = DrivingMachinePart__6CActorCFv(target);
            if (parent && RemoveDrivenMachinePart__6CActorFP6CActor(parent, target))
                SetDrivingMachinePart__6CActorFP6CActor(target, 0);
        }
        break;
    case 2:
    case 3:
        break;
    }
}
}

extern "C" {
extern "C" {
extern const CProperty m_MemberProperties__25CLinkEventToChangeChannel[3] = {
    {"RV", 13, 88, 0},
    {lbl_8025DE64, 4, 92, 0},
    {0, 0, 0, 0},
};
}

// 0x80063A08 (552 bytes): Apply__25CLinkEventToChangeChannelCFP6CActorP6CActorP6CActor
struct CChannelChange {
    int kind;                       // 0x00: 0 set, 1 add, 2 multiply
    int channel;                    // 0x04
    int perSecond;                  // 0x08
    float value;                    // 0x0C
    float minimum;                  // 0x10
    float maximum;                  // 0x14
    float duration;                 // 0x18
    char unknown1C[0x10];
};
struct CChannelLinkEvent : CLinkEvent {
    CChannelChange change;          // 0x2C
    float random;                   // 0x58
    int calculatorChannel;          // 0x5C
};
struct ChannelBehaviour {
    char unknown00[0x28];
    float value;                    // 0x28
    char unknown2C[0x20];
};
struct FrameGame {
    char unknown00[0x84];
    float frameSeconds;             // 0x84
};
ChannelBehaviour* __ct__23CChannelChangeBehaviourFRCQ223CChannelChangeBehaviour11CChangeInfo(void* memory, const CChannelChange*);
void AddBehaviour__6CActorFP10CBehaviouri(CActor*, ChannelBehaviour*, int);
void SetChannel__19CMachinePartFormulaFR6CActorQ219CMachinePartFormula17OutputChannelTypef(CActor*, int channel, float value);
void AddToChannel__19CMachinePartFormulaFR6CActorQ219CMachinePartFormula17OutputChannelTypef(CActor*, int channel, float value);
void AddToChannel__19CMachinePartFormulaFR6CActorQ219CMachinePartFormula17OutputChannelTypefff(CActor*, int channel, float value, float minimum, float maximum);
float ChannelValue__19CMachinePartFormulaFRC6CActorQ219CMachinePartFormula17OutputChannelType(const CActor*, int channel);

static inline float FromCalculator(const CLevel* level, float value, int channel) {
    if (channel)
        value *= level->calculator->Channel(channel);
    return value;
}

void Apply__25CLinkEventToChangeChannelCFP6CActorP6CActorP6CActor(const CChannelLinkEvent* self, CActor*, CActor*, CActor* target) {
    CLevel* level = target->level;
    float value = FromCalculator(level, self->change.value + (self->random != 0.0f ? x_frand__Fff(-self->random, self->random) : 0.0f), self->calculatorChannel);
    NarrateLink__5CGameFP6CActorPCce(_g_Game, target, "Channel change");
    if (!target)
        return;
    if (self->change.duration != 0.0f) {
        ChannelBehaviour* behaviour = __ct__23CChannelChangeBehaviourFRCQ223CChannelChangeBehaviour11CChangeInfo(__nw__19CGameClassAllocatorUi(sizeof(ChannelBehaviour)), &self->change);
        behaviour->value = value;
        AddBehaviour__6CActorFP10CBehaviouri(target, behaviour, 1);
        return;
    }
    float scale = self->change.perSecond ? reinterpret_cast<FrameGame*>(_g_Game)->frameSeconds : 1.0f;
    switch (self->change.kind) {
    case 0: {
        float limited = self->change.minimum < self->change.maximum
                            ? Clamp(value * scale, self->change.minimum, self->change.maximum)
                            : value;
        SetChannel__19CMachinePartFormulaFR6CActorQ219CMachinePartFormula17OutputChannelTypef(target, self->change.channel, limited);
        break;
    }
    case 1:
        if (self->change.minimum < self->change.maximum)
            AddToChannel__19CMachinePartFormulaFR6CActorQ219CMachinePartFormula17OutputChannelTypefff(target, self->change.channel, value * scale, self->change.minimum, self->change.maximum);
        else
            AddToChannel__19CMachinePartFormulaFR6CActorQ219CMachinePartFormula17OutputChannelTypef(target, self->change.channel, value * scale);
        break;
    case 2: {
        float current = ChannelValue__19CMachinePartFormulaFRC6CActorQ219CMachinePartFormula17OutputChannelType(target, self->change.channel);
        if (self->change.minimum < self->change.maximum)
            current = Clamp(current * value * scale, self->change.minimum, self->change.maximum);
        else
            current = current * value;
        SetChannel__19CMachinePartFormulaFR6CActorQ219CMachinePartFormula17OutputChannelTypef(target, self->change.channel, current);
        break;
    }
    }
}
}

extern "C" {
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

// 0x80063C30 (304 bytes): DoAdditionalSpawnedActorSetup__22CLinkEventToSpawnActorCFP6CActorPC6CActorPC6CActor
struct CSpawnLinkEvent : CLinkEvent {
    int offsetKind;                 // 0x2C: 0 add, 1 add in the space of the source, 2 absolute
    LinkVector3 offset;             // 0x30
    int angleKind;                  // 0x3C: 0 of the source, 1 none, 2 absolute, 3 of the target
    LinkVector3 angles;             // 0x40
    int velocityKind;               // 0x4C: 0 world, 1 source space, 2 own space, 3 and 4 from the target
    LinkVector3 velocity;           // 0x50
    LinkString nickname;            // 0x5C
    LinkString actor;               // 0x60
    unsigned int options;           // 0x64: 1 at the camera, 2 the angles of the particle surface
};
void ApplyRotation__22CLinkEventToSpawnActorCFR7radian3PC6CActorPC6CActor(const CSpawnLinkEvent*, LinkVector3& angles, const CActor* source, const CActor* target);
void ApplyVelocity__22CLinkEventToSpawnActorCFR7vector3PC6CActorPC6CActorPC6CActor(const CSpawnLinkEvent*, LinkVector3& velocity, const CActor* source, const CActor* target, const CActor* spawned);

// Turns a new actor and gives it its first velocity.
void DoAdditionalSpawnedActorSetup__22CLinkEventToSpawnActorCFP6CActorPC6CActorPC6CActor(const CSpawnLinkEvent* self, CActor* spawned, CActor* source, CActor* target) {
    {
        Vector angles(0.0f, 0.0f, 0.0f);
        ApplyRotation__22CLinkEventToSpawnActorCFR7radian3PC6CActorPC6CActor(self, angles, source, target);
        EditAngles(spawned) = angles;
    }
    Vector velocity(0.0f, 0.0f, 0.0f);
    ApplyVelocity__22CLinkEventToSpawnActorCFR7vector3PC6CActorPC6CActorPC6CActor(self, velocity, source, target, spawned);
    if (!spawned->physics)
        AddPhysics__6CActorFv(spawned);
    spawned->physics->velocity += velocity;
}
}

extern "C" {
// 0x80063D60 (600 bytes): ApplyVelocity__22CLinkEventToSpawnActorCFR7vector3PC6CActorPC6CActorPC6CActor

void ApplyVelocity__22CLinkEventToSpawnActorCFR7vector3PC6CActorPC6CActorPC6CActor(const CSpawnLinkEvent* self, LinkVector3& velocity, const CActor* source, const CActor* target,
                 const CActor* spawned) {
    switch (self->velocityKind) {
    case 0:
        velocity += self->velocity;
        break;
    case 1:
        if (source)
            velocity += UnscaledWorldDirection__6CActorCFRC7vector3(source, self->velocity);
        break;
    case 2:
        if (spawned)
            velocity += UnscaledWorldDirection__6CActorCFRC7vector3(spawned, self->velocity);
        break;
    case 3:
        if (target && spawned) {
            LinkVector3 other = Velocity(target);
            other.x *= self->velocity.x;
            other.y *= self->velocity.y;
            other.z *= self->velocity.z;
            velocity += other;
        }
        break;
    case 4:
        if (target && spawned) {
            LinkVector3 other = UnscaledLocalDirection__6CActorCFRC7vector3(target, Velocity(target));
            other.x *= self->velocity.x;
            other.y *= self->velocity.y;
            other.z *= self->velocity.z;
            velocity += UnscaledWorldDirection__6CActorCFRC7vector3(spawned, other);
        }
        break;
    }
}
}

extern "C" {
// 0x80063FB8 (460 bytes): ApplyRotation__22CLinkEventToSpawnActorCFR7radian3PC6CActorPC6CActor
void ApplyRotation__22CLinkEventToSpawnActorCFR7radian3PC6CActorPC6CActor(const CSpawnLinkEvent* self, LinkVector3& angles, const CActor* source, const CActor* target) {
    switch (self->angleKind) {
    case 0:
        if (source) {
            angles += Angles(source);
            angles += source->addedAngles;
            angles += self->angles;
        }
        break;
    case 1:
        break;
    case 3:
        if (target) {
            angles += Angles(target);
            angles += target->addedAngles;
            angles += self->angles;
        }
        break;
    case 2:
        angles = self->angles;
        break;
    }
}
}

extern "C" {
// 0x80064184 (844 bytes): Apply__22CLinkEventToSpawnActorCFP6CActorP6CActorP6CActor
struct ActorHotPoint {
    char unknown00[8];
    int bone;                       // 0x08
    LinkVector3 offset;             // 0x0C
};
struct ActorAssociates {
    char unknown00[0x30];
    char spawned[4];                // 0x30: a safe_ptr<CActor>
};
int HasHotPoints__14CActorTypeInfoCFv(const void* typeInfo);                                   // whether the type has hot points
const ActorHotPoint* HotPoint__14CActorTypeInfoCFi(const void* typeInfo, int);
CActor* SpawnActor__6CLevelFPCvPCcPCcRC7vector3P6CActor(CLevel*, const void* type, const char* nickname, const char* name,
                                                       const LinkVector3& position, CActor* parent);
ActorAssociates* AddAssociatesIntermediate(CActor*);

static inline LinkMatrix4 HotPointMatrix(const CActor* actor, int hotPoint) {
    LinkMatrix4 matrix;
    if (actor->skeleton)
        actor->skeleton->GetHotPoint(hotPoint, &matrix);
    return matrix;
}
static inline const char* SpawnNickname(const CSpawnLinkEvent* self) {
    return self->nickname.IsEmpty() ? "<spawned>" : self->nickname.data;
}

static inline const char* SpawnedName(CActor* target, const char* name) {
    return target ? target->ActorName(name) : name;
}

// The spawn event
void Apply__22CLinkEventToSpawnActorCFP6CActorP6CActorP6CActor(const CSpawnLinkEvent* self, CActor*, CActor* source, CActor* target) {
    CActor* place = target ? target : source;
    const char* name = SpawnedName(target, self->actor.data);
    if (!name || !*name)
        return;
    CLevel* level = place->level;
    LinkVector3 position = place->position;
    if (self->hotPoint >= 0 && HasHotPoints__14CActorTypeInfoCFv(source->typeInfo)) {
        const ActorHotPoint* hotPoint = HotPoint__14CActorTypeInfoCFi(source->typeInfo, self->hotPoint);
        if (hotPoint) {
            if (hotPoint->bone) {
                LinkMatrix4 matrix;
                if (source->skeleton)
                    source->skeleton->GetHotPoint(self->hotPoint, &matrix);
                position = matrix.Position();
            } else {
                position += WorldDirection__6CActorCFRC7vector3(source, hotPoint->offset);
            }
        }
    }
    switch (self->offsetKind) {
    case 0:
        position += self->offset;
        break;
    case 1:
        if (source)
            position += UnscaledWorldDirection__6CActorCFRC7vector3(source, self->offset);
        break;
    case 2:
        position = self->offset;
        break;
    }
    if (self->options & 1) {
        if (level->camera)
            position = level->camera->position;
    }
    const char* nickname = SpawnNickname(self);
    CActor* spawned =
        SpawnActor__6CLevelFPCvPCcPCcRC7vector3P6CActor(level, SpawnedType(target), nickname, self->actor.data, position, 0);
    if (spawned) {
        DoAdditionalSpawnedActorSetup__22CLinkEventToSpawnActorCFP6CActorPC6CActorPC6CActor(self, spawned, source, target);
        target->ActorSpawned(spawned);
        NarrateLink__5CGameFP6CActorPCce(_g_Game, target, "Actor spawn: %s", name);
    } else {
        link__t8safe_ptr1Z6CActorP6CActor(AddAssociatesIntermediate(target)->spawned, 0);
        LogWarning__5CGameFPCce(_g_Game, "Could not spawn actor %s", self->actor.data);
    }
}
}

extern "C" {
// 0x800644D0 (676 bytes): Apply__22CLinkEventToSpawnActorCFP9CParticle
const void* GetTrackingId__9CParticleCFv(const CParticle*);
int Direction__9CParticleFR7vector3(const CParticle*, LinkVector3* normal);

static inline void SetAngles(CActor* actor, float x, float y, float z) {
    LinkVector3& angles = EditAngles(actor);
    angles.x = x;
    angles.y = y;
    angles.z = z;
}

static inline void Assign(LinkVector3& a, const LinkVector3& b) { a = b; }
// The spawn event for a particle
void Apply__22CLinkEventToSpawnActorCFP9CParticle(const CSpawnLinkEvent* self, CParticle* particle) {
    LinkVector3 start = particle->Position();
    LinkVector3 position = start;
    CLevel* level = Level__9CParticle(particle);
    const char* name = self->actor.data;
    if (!name || !*name)
        return;
    const char* nickname = SpawnNickname(self);
    if (self->options & 1) {
        if (level->camera)
            position = level->camera->position;
    }
    switch (self->offsetKind) {
    case 0:
        position += self->offset;
        break;
    case 1:
        break;
    case 2:
        Assign(position, self->offset);
        break;
    }
    CActor* spawned = SpawnActor__6CLevelFPCvPCcPCcRC7vector3P6CActor(level, GetTrackingId__9CParticleCFv(particle), nickname, name, position, 0);
    if (spawned) {
        DoAdditionalSpawnedActorSetup__22CLinkEventToSpawnActorCFP6CActorPC6CActorPC6CActor(self, spawned, 0, 0);
        if (self->options & 2) {
            LinkVector3 normal;
            if (Direction__9CParticleFR7vector3(particle, &normal)) {
                float zero = 0.0f;
                float length = x_sqrt__Ff(normal.x * normal.x + normal.z * normal.z);
                float pitch = x_atan2__Fff(normal.y, length);
                float yaw = x_atan2__Fff(normal.x, normal.z) + 3.1415927f;
                SetAngles(spawned, pitch, yaw, zero);
            }
        }
        NarrateLink__5CGameFP6CActorPCce(_g_Game, 0, "Actor spawn(particle): %s", name);
    } else {
        LogWarning__5CGameFPCce(_g_Game, "Could not spawn actor %s", self->actor.data);
    }
}
}

extern "C" {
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

// 0x80064774 (172 bytes): __ct__25CLinkEventToSpawnParticleFv
struct CParticleSpawnLinkEvent : CLinkEvent {
    int unknown2C;                  // 0x2C
    int unknown30;                  // 0x30
    int useOffset;                  // 0x34
    int followActor;                // 0x38
    int mimicSource;                // 0x3C
    int addSourceVelocity;          // 0x40
    LinkVector3 offset;             // 0x44
    LinkVector3 angles;             // 0x50
    LinkString particle;            // 0x5C
    LinkString nickname;            // 0x60
    LinkString hotPointName;        // 0x64
    int killAfter;                  // 0x68
    unsigned int options;           // 0x6C: 1 in the container of the level, 2, 4 at the player
    int relationship;               // 0x70
};
extern const char __vt__25CLinkEventToSpawnParticle[];

static inline void SetVector(LinkVector3& v, float x, float y, float z) {
    v.x = x;
    v.y = y;
    v.z = z;
}

static inline void Clear(LinkVector3& v) { v.x = v.y = v.z = 0.0f; }
void* __ct__25CLinkEventToSpawnParticleFv(void* memory) {
    CParticleSpawnLinkEvent* self = static_cast<CParticleSpawnLinkEvent*>(memory);
    __ct__10CLinkEventFv(self);
    char* empty = m_EmptyData__Q25x_std6string;
    self->vtable = __vt__25CLinkEventToSpawnParticle;
    self->particle.data = empty;
    self->nickname.data = empty;
    self->hotPointName.data = empty;
    Clear(self->offset);
    self->unknown2C = 0;
    self->unknown30 = 0;
    self->useOffset = 0;
    self->followActor = 0;
    self->killAfter = 0;
    self->mimicSource = 0;
    self->addSourceVelocity = 0;
    self->options = 0;
    Clear(self->offset);
    SetVector(self->angles, 0.0f, 0.0f, 0.0f);
    self->relationship = 0;
    return self;
}
}

extern "C" {
// 0x80064820 (724 bytes): Apply__25CLinkEventToSpawnParticleCFP6CActorP6CActorP6CActor
void SpawnParticle__18CParticleContainerFPCvPCcRC7vector3(void* particles, const void* type, const char* name, const LinkVector3* position);
CParticle* SpawnParticle__6CActorFPCcQ26CActor24ParticleRelationshipTypeiiiiRC7vector3RC7radian3iUi(
    CActor*, const char* name, int relationship, int, int, int, int, const LinkVector3& offset, const LinkVector3& angles, int hotPoint,
    unsigned int);
void Place__5CEmitFRC7vector3RC7radian3f(CParticle*, const LinkVector3& position, const LinkVector3& angles, float scale);
void Place__9CParticleFRC7vector3RC7radian3f(CParticle*, const LinkVector3& position, const LinkVector3& angles, float scale);
void AddVelocity__5CEmitFRC7vector3(CParticle*, const LinkVector3& velocity);
void CParticle_AddVelocity(CParticle*, const LinkVector3& velocity);

// The particle event
void Apply__25CLinkEventToSpawnParticleCFP6CActorP6CActorP6CActor(CParticleSpawnLinkEvent* self, CActor*, CActor* source, CActor* target) {
    CActor* original = target;
    if (!target)
        target = source;
    const char* name = self->particle.data;
    if (original)
        name = original->ParticleName(name);
    if (!target || target->removed || !name || !*name)
        return;
    if (self->options & 1) {
        CLevel* level = source->level;
        const LinkCamera* camera = level->camera;
        if (!camera)
            return;
        LinkVector3 position = camera->position;
        SpawnParticle__18CParticleContainerFPCvPCcRC7vector3(level->particles, SpawnedType(target), self->particle.data, &position);
    } else {
        int second = (self->options & 2) != 0;
        if (self->hotPoint == -1 && !self->hotPointName.IsEmpty())
            self->hotPoint = FindHotPointIndex__14CActorTypeInfoCFPCc(target->typeInfo, self->hotPointName.data);
        const char* type = self->particle.data;
        unsigned int none = 0;
        int hotPoint = self->hotPoint;
        CParticle* particle = SpawnParticle__6CActorFPCcQ26CActor24ParticleRelationshipTypeiiiiRC7vector3RC7radian3iUi(
            target, type, self->relationship, self->unknown2C, second, self->unknown30, self->followActor, self->offset,
            self->angles, hotPoint, none);
        if (particle) {
            if (self->mimicSource) {
                if (IsLoose(particle))
                    Place__5CEmitFRC7vector3RC7radian3f(particle, source->position, Angles(source), source->scaleFactor);
                else
                    Place__9CParticleFRC7vector3RC7radian3f(particle, source->position, Angles(source), source->scaleFactor);
            }
            if (self->addSourceVelocity) {
                if (IsLoose(particle))
                    AddVelocity__5CEmitFRC7vector3(particle, Velocity(source));
                else
                    CParticle_AddVelocity(particle, Velocity(source));
            }
            if (!self->nickname.IsEmpty())
                target->ParticleSpawned(particle, self->nickname.data);
        }
    }
}
}

// A pointer that becomes 0 when the object goes away.
template <class T> class safe_ptr {
public:
    safe_ptr();
    ~safe_ptr();
    void link(T*);

private:
    T* target;
    void* links[2];
};
extern "C" void fn_80226AA8(void*);
// Where a new particle belongs.
struct SpawnParticleVars {
    int positionOnly;               // 0x00
    int unknown04;                  // 0x04
    safe_ptr<CActor> actor;         // 0x08
    int hotPoint;                   // 0x14
    const void* type;               // 0x18
    int unknown1C;                  // 0x1C

    SpawnParticleVars() { fn_80226AA8(this); }
    void Clear() {
        positionOnly = 0;
        unknown04 = 0;
        actor.link(0);
        type = 0;
        unknown1C = 0;
    }
};
struct ParticleWorld {
    char unknown0000[0x4288];
    LinkVector3 surfaceNormal;      // 0x4288
    char unknown4294[0x80];
    CActor* player;                 // 0x4314
};
extern "C" {
// 0x80064AF4 (2932 bytes): Apply__25CLinkEventToSpawnParticleCFP9CParticle
void x_sincos__FfRfRf(float angle, float& sine, float& cosine);
CParticle* SpawnParticle__18CParticleContainerFPCciRC7matrix4PC18CSpawnParticleVars(void* particles, const char* name, int,
                                                                               const LinkMatrix4&, const SpawnParticleVars*);
int CParticle_ClipToCollisionSurface(CParticle*);
void SetIsAlive__9CParticleFi(CParticle*, int);

static inline const char* ParticleNameFor(CActor* actor, const char* name) { return actor ? actor->ParticleName(name) : name; }
static inline void GetAngles(const LinkVector3& way, float& x, float& y) {
    float distance = x_sqrt__Ff(way.x * way.x + way.z * way.z);
    float pitch = -x_atan2__Fff(way.y, distance);
    float yaw = x_atan2__Fff(way.x, way.z);
    x = pitch;
    y = yaw;
}
static inline void ScaleBy(LinkVector3& v, float scale) {
    v.x *= scale;
    v.y *= scale;
    v.z *= scale;
}
static inline Vector Way(const LinkVector3& to, const LinkVector3& from) { return Vector(to.x - from.x, to.y - from.y, to.z - from.z); }

// The particle event for a particle
void Apply__25CLinkEventToSpawnParticleCFP9CParticle(const CParticleSpawnLinkEvent* self, CParticle* particle) {
    CActor* owner = particle->Owner();
    const char* name = ParticleNameFor(owner, self->particle.data);
    if (!name || !*name)
        return;
    LinkMatrix4 matrix;
    if (self->followActor) {
        matrix = particle->matrix;
    } else {
        matrix.Identity();
        matrix.Translate(particle->Position());
    }
    if (self->unknown30) {
        matrix.Translate(self->offset);
        LinkMatrix4 rotation;
        rotation.SetRotation(self->angles);
        matrix.PreMultiply(rotation);
    }
    SpawnParticleVars vars;
    vars.Clear();
    if (self->relationship != 1)
        vars.actor.link(owner);
    vars.type = GetTrackingId__9CParticleCFv(particle);
    vars.unknown1C = particle->unknown0BC;
    CParticle* spawned;
    ParticleWorld* world;
    CActor* player;
    if ((self->options & 4) && (world = reinterpret_cast<ParticleWorld*>(particle->container), player = world->player)) {
        if (player->removed)
            return;
        LinkVector3 offset;
        LinkVector3 angles;
        offset = Way(particle->Position(), player->position);
        GetAngles(world->surfaceNormal, angles.x, angles.y);
        LinkVector3& turn = angles;
        turn.z = 0.0f;
        if (player == player->level->player) {
            int hotPoint = self->hotPoint;
            spawned = SpawnParticle__6CActorFPCcQ26CActor24ParticleRelationshipTypeiiiiRC7vector3RC7radian3iUi(
                player, self->particle.data, self->relationship, 0, (self->options & 2) != 0, 1, self->followActor, offset, turn,
                hotPoint, 0);
        } else {
            vars.actor.link(player);
            vars.unknown04 = 1;
            vars.hotPoint = -1;
            ScaleBy(offset, 1.0f / player->scale);
            matrix.Identity();
            matrix.SetRotation(angles);
            matrix.SetTranslation(offset);
            matrix.RotateY(-Angles(player).y);
            matrix.RotateX(-Angles(player).x);
            matrix.RotateZ(-Angles(player).z);
            spawned = SpawnParticle__18CParticleContainerFPCciRC7matrix4PC18CSpawnParticleVars(
                Level__9CParticle(particle)->particles, self->particle.data, 1, matrix, &vars);
        }
        if (spawned && CParticle_ClipToCollisionSurface(spawned))
            spawned->UnlinkFollowers();
    } else {
        spawned = SpawnParticle__18CParticleContainerFPCciRC7matrix4PC18CSpawnParticleVars(
            Level__9CParticle(particle)->particles, self->particle.data, 1, matrix, &vars);
    }
    if (spawned) {
        if (self->mimicSource) {
            if (IsLoose(spawned))
                Place__5CEmitFRC7vector3RC7radian3f(spawned, particle->startPosition, particle->startAngles, particle->scaleFactor);
            else
                Place__9CParticleFRC7vector3RC7radian3f(spawned, particle->startPosition, particle->startAngles, particle->scaleFactor);
        }
        if (self->addSourceVelocity) {
            if (IsLoose(spawned))
                AddVelocity__5CEmitFRC7vector3(spawned, particle->velocity);
            else
                CParticle_AddVelocity(spawned, particle->velocity);
        }
    }
    if (self->killAfter)
        SetIsAlive__9CParticleFi(particle, 0);
}
}

extern "C" {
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

// 0x80065668 (256 bytes): Apply__18CLinkEventToRumbleCFP9CParticle
struct CShakeLinkEvent : CLinkEvent {
    float magnitude;                // 0x2C
    float seconds;                  // 0x30
    float edgeMagnitude;            // 0x34
    float radius;                   // 0x38
    int who;                        // 0x3C: 0 everyone in the radius, 1 the first player, 2 one player
};
extern int m_LastControllerNumberThatTriggeredCause__26CControllerButtonLinkCause;
void ActivateRumble__6CLevelFffffRC7vector3(CLevel*, const LinkVector3& center, float seconds, float magnitude, float edgeMagnitude, float radius);
void fn_80051CC4(CLevel*, int player, float seconds, float magnitude);
void ActivateRumble__6CActorFff(CActor*, float seconds, float magnitude);

// The rumble event for a particle
void Apply__18CLinkEventToRumbleCFP9CParticle(const CShakeLinkEvent* self, CParticle* particle) {
    NarrateLink__5CGameFP6CActorPCce(_g_Game, 0, &lbl_8025E5E8[0]);
    if (!particle)
        return;
    switch (self->who) {
    case 0:
        ActivateRumble__6CLevelFffffRC7vector3(Level__9CParticle(particle), particle->Position(), self->seconds, self->magnitude, self->edgeMagnitude, self->radius);
        break;
    case 1: {
        CActor* player = reinterpret_cast<const ParticleWorld*>(particle->container)->player;
        if (player)
            ActivateRumble__6CActorFff(player, self->seconds, self->magnitude);
        break;
    }
    case 2: {
        int player = m_LastControllerNumberThatTriggeredCause__26CControllerButtonLinkCause;
        if (player > 0)
            fn_80051CC4(Level__9CParticle(particle), player - 1, self->seconds, self->magnitude);
        break;
    }
    }
}
}

extern "C" {
extern "C" {
extern const CProperty m_MemberProperties__27CLinkEventToActivateRumbles[2] = {
    {"Actn", 1, 44, 0},
    {0, 0, 0, 0},
};
}

// 0x80065768 (292 bytes): CLinkEventToActivateRumbles::Apply
struct CRumbleLinkEvent : CLinkEvent {
    int action;                     // 0x2C
};
struct ControllerGame {
    char unknown00[0xD4];
    void* controllers;              // 0xD4
};
void CGameControllers_EnableAllRumbles(void*);
void CGameControllers_DisableAllRumbles(void*);
void KillAllRumbles__16CGameControllersFv(void*);
void PauseAllRumbles__16CGameControllersFv(void*);
void ResumeAllRumbles__16CGameControllersFv(void*);

static inline void* Controllers() { return reinterpret_cast<ControllerGame*>(_g_Game)->controllers; }

void CLinkEventToActivateRumbles_Apply(const CRumbleLinkEvent* self, CActor*, CActor*, CActor* target) {
    switch (self->action) {
    case 0:
        NarrateLink__5CGameFP6CActorPCce(_g_Game, target, "Rumbles Activated");
        CGameControllers_EnableAllRumbles(Controllers());
        break;
    case 1:
        NarrateLink__5CGameFP6CActorPCce(_g_Game, target, "Rumbles Deactivated");
        CGameControllers_DisableAllRumbles(Controllers());
        break;
    case 2:
        NarrateLink__5CGameFP6CActorPCce(_g_Game, target, "Rumbles Killed");
        KillAllRumbles__16CGameControllersFv(Controllers());
        break;
    case 3:
        NarrateLink__5CGameFP6CActorPCce(_g_Game, target, "Rumbles Paused");
        PauseAllRumbles__16CGameControllersFv(Controllers());
        break;
    case 4:
        NarrateLink__5CGameFP6CActorPCce(_g_Game, target, "Rumbles Resumed");
        ResumeAllRumbles__16CGameControllersFv(Controllers());
        break;
    }
}
}

extern "C" {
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

// 0x8006588C (960 bytes): Apply__18CLinkEventToDamageCFP6CActorP6CActorP6CActor
struct CDamageLinkEvent : CLinkEvent {
    float damage;                   // 0x2C
    float edgeDamage;               // 0x30
    float radius;                   // 0x34
    float edgeMultiplier;           // 0x38
    int who;                        // 0x3C: see Apply
    int types;                      // 0x40
    LinkString hotPointName;        // 0x44
};
void DamageActorsWithinRadiusOfActor__6CLevelFPC6CActorRCfRCfRCfRCiiiiiPC6CActor(CLevel*, CActor* source, const float* radius, const float* damage, const float* edgeMultiplier, const float* edgeDamage,
                 int notSource, int notTarget, int hotPoint, int types, CActor* only);
void DamageActorsWithinRadiusOfParticle__6CLevelFPC9CParticleRCfRCfRCfRCiiiiPC6CActor(CLevel*, CParticle* source, const float* radius, const float* damage, const float* edgeMultiplier, const float* edgeDamage,
                 int notSource, int notTarget, int types, CActor* only);
void DamageActors__6CLevelFPC6CActorRCfRCiiiiPC6CActor(CLevel*, CActor* source, const float* damage, const float* edgeDamage, int notSource, int notTarget, int types,
                 CActor* only);

static inline bool CanBeDamaged(const CActor* actor) { return (actor->state & 0x2000) == 0; }
static inline bool IsActive(const CActor* actor) { return HasAny(actor->state, 2); }

// The damage event
void Apply__18CLinkEventToDamageCFP6CActorP6CActorP6CActor(const CDamageLinkEvent* self, CActor*, CActor* source, CActor* target) {
    CActor* attacker = source;
    if (!attacker)
        attacker = target;
    CActor* only = 0;
    NarrateLink__5CGameFP6CActorPCce(_g_Game, target, "Damage");
    if (!attacker || !IsActive(attacker))
        return;
    CLevel* level = source->level;
    if (self->who == 7) {
        if (target && CanBeDamaged(target)) {
            CDamageInfo info(self->damage, self->types, attacker, 0);
            target->Damage(&info, 1);
        }
    } else if (self->who == 6) {
        if (CanBeDamaged(attacker)) {
            CDamageInfo info(self->damage, self->types, attacker, 0);
            attacker->Damage(&info, 1);
        }
    } else {
        if (self->who >= 3 && self->who <= 5) {
            LinkCamera* camera = level->camera;
            CActor* player = 0;
            if (camera)
                player = camera->target;
            if (player == target) {
                player = 0;
                if (camera)
                    player = camera->secondTarget;
            }
            if (player && CanBeDamaged(player)) {
                CDamageInfo info(self->damage, self->types, source, 0);
                info.SetCamera(camera);
                player->Damage(&info, 1);
                // The original drew the damage here in debug builds.
                if (lbl_8030A908.IsOn())
                    LinkColorValue color(255, 255, 255, 255);
            }
            if (self->who == 4 || self->who == 5)
                only = player;
        }
        if (self->who == 3)
            return;
        if (self->who == 0)
            only = attacker;
        if (self->radius > 0.0f) {
            int index = -1;
            if (!self->hotPointName.IsEmpty()) {
                index = FindHotPointIndex__14CActorTypeInfoCFPCc(target->typeInfo, self->hotPointName.data);
                if (index == -1)
                    LogWarning__5CGameFPCce(_g_Game, "Damage event hotpoint '%s' on %s not found!", self->hotPointName.data,
                                            CActor_IdText(target));
            }
            int hotPoint = index == -1 ? self->hotPoint : index;
            DamageActorsWithinRadiusOfActor__6CLevelFPC6CActorRCfRCfRCfRCiiiiiPC6CActor(level, attacker, &self->radius, &self->damage, &self->edgeMultiplier, &self->edgeDamage, self->who != 1,
                        self->who != 0, hotPoint, self->types, only);
            if (lbl_8030A908.IsOn())
                LinkColorValue color(255, 255, 255, 255);
        } else {
            DamageActors__6CLevelFPC6CActorRCfRCiiiiPC6CActor(level, attacker, &self->damage, &self->edgeDamage, self->who != 1, self->who != 0, self->types, only);
            if (lbl_8030A908.IsOn())
                LinkColorValue color(255, 255, 255, 255);
        }
    }
}
}

extern "C" {
// 0x80065C4C (924 bytes): Apply__18CLinkEventToDamageCFP9CParticle
// The damage event for a particle
void Apply__18CLinkEventToDamageCFP9CParticle(const CDamageLinkEvent* self, CParticle* particle) {
    CActor* only = 0;
    NarrateLink__5CGameFP6CActorPCce(_g_Game, 0, "Damage (particle)");
    if (!particle)
        return;
    CLevel* level = Level__9CParticle(particle);
    CActor* owner = particle->Owner();
    if (owner)
        owner = owner->DamageOwner();
    if (self->who == 7) {
        CActor* player = 0;
        if (level->camera)
            player = level->camera->target;
        if (player && CanBeDamaged(player)) {
            CDamageInfo info(self->damage, self->types, owner, 0);
            player->Damage(&info, 1);
        }
    } else if (self->who == 6) {
        if (CanBeDamaged(owner)) {
            CDamageInfo info(self->damage, self->types, owner, 0);
            owner->Damage(&info, 1);
        }
    } else {
        if (self->who >= 3 && self->who <= 5) {
            LinkCamera* camera = level->camera;
            CActor* player = 0;
            if (camera)
                player = camera->target;
            if (player && CanBeDamaged(player)) {
                CDamageInfo info(self->damage, self->types, owner, particle);
                info.SetCamera(camera);
                player->Damage(&info, 1);
                if (lbl_8030A908.IsOn())
                    LinkColorValue color(255, 255, 255, 255);
            }
            if (self->who == 4 || self->who == 5)
                only = player;
        }
        if (self->who == 3)
            return;
        if (self->who == 0)
            only = owner;
        if (self->radius > 0.0f) {
            DamageActorsWithinRadiusOfParticle__6CLevelFPC9CParticleRCfRCfRCfRCiiiiPC6CActor(level, particle, &self->radius, &self->damage, &self->edgeMultiplier, &self->edgeDamage, self->who != 1,
                        self->who != 0, self->types, only);
            if (lbl_8030A908.IsOn()) {
                LinkVector3 center = particle->Position();
                LinkColorValue color(255, 255, 255, 255);
            }
        } else {
            DamageActors__6CLevelFPC6CActorRCfRCiiiiPC6CActor(level, owner, &self->damage, &self->edgeDamage, self->who != 1, self->who != 0, self->types, only);
            if (lbl_8030A908.IsOn()) {
                LinkVector3 center = particle->Position();
                LinkColorValue color(255, 255, 255, 255);
            }
        }
    }
}
}

extern "C" {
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

// 0x80065FE8 (1448 bytes): Apply__24CLinkEventToForceImpulseCFP6CActorP6CLevelRC7vector3
struct CForceLinkEvent : CLinkEvent {
    float forward;                  // 0x2C: along the line from the center
    float up;                       // 0x30
    float side;                     // 0x34
    unsigned int flags;             // 0x38: 0 for every actor
    float radius;                   // 0x3C: 0 for no limit
    int kind;                       // 0x40
    float strength;                 // 0x44
    float edgeStrength;             // 0x48
    int direction;                  // 0x4C: 1 for a horizontal direction
    int nudge;                      // 0x50
    float nudgeStrength;            // 0x54
};
// Walks over all actors of a level, children included.
struct LinkActorIterator {
    CActor* actor;

    LinkActorIterator(const CLevel* level) {
        actor = level->actors->First();
    }
    bool HasMore() const { return actor != 0; }
    CActor* operator*() const { return actor; }
    void operator++() { fn_802256C0(&actor); }
};
const LinkVector3& YAxis__6CLevelFv();

static inline Vector operator-(const LinkVector3& a, const LinkVector3& b) { return Vector(a.x - b.x, a.y - b.y, a.z - b.z); }
static inline Vector operator+(const LinkVector3& a, const LinkVector3& b) { return Vector(a.x + b.x, a.y + b.y, a.z + b.z); }
static inline Vector operator*(const LinkVector3& a, float b) { return Vector(a.x * b, a.y * b, a.z * b); }
static inline void operator*=(LinkVector3& a, float b) {
    a.x *= b;
    a.y *= b;
    a.z *= b;
}
static inline Vector Cross(const LinkVector3& a, const LinkVector3& b) {
    return Vector(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
}
static inline float LengthSquared(const LinkVector3& v) { return v.x * v.x + v.y * v.y + v.z * v.z; }
static inline bool Normalize(LinkVector3& v) {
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
void Apply__24CLinkEventToForceImpulseCFP6CActorP6CLevelRC7vector3(const CForceLinkEvent* self, CActor* source, const CLevel* level, const LinkVector3& center) {
    float limit = self->radius * self->radius;
    for (LinkActorIterator it(level); it.HasMore(); ++it) {
        CActor* actor = *it;
        if (actor == source)
            continue;
        if (self->flags && !HasAny(actor->flags, self->flags))
            continue;
        if (!actor->affected || HasAny(actor->flags, 2) || HasAny(actor->flags, 0x80) || HasAny(actor->flags, 0x1000))
            continue;
        Vector distance = center - actor->position;
        float squared = LengthSquared(distance);
        if (self->radius != 0.0f && !(squared <= limit))
            continue;
        float strength = self->strength;
        if (self->radius != 0.0f && self->edgeStrength != strength) {
            if (self->edgeStrength < strength)
                strength = (strength - self->edgeStrength) * ((limit - squared) / limit) + self->edgeStrength;
            else
                strength = (self->edgeStrength - strength) * (squared / limit) + strength;
        }
        Vector forward = actor->position - center;
        if (self->direction == 1)
            forward.y = 0.0f;
        if (!Normalize(forward))
            SetVector(forward, 1.0f, 0.0f, 0.0f);
        LinkVector3 force, side, up;
        side = Cross(forward, YAxis__6CLevelFv());
        if (!Normalize(side))
            SetVector(side, 1.0f, 0.0f, 0.0f);
        up = Cross(side, forward);
        if (!Normalize(up))
            SetVector(up, 0.0f, 1.0f, 0.0f);
        force = forward * self->forward + up * self->up + side * self->side;
        force *= strength;
        if (self->kind == 2)
            force *= 100.0f;
        actor->AddForce(self->kind, source, force);
        if (self->nudge)
            actor->SetHealth(self->nudgeStrength, self->nudge);
    }
}
}

extern "C" {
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

// 0x80066590 (1004 bytes): Apply__29CLinkEventToChangeHistoryItemCFP6CActorP6CActorP6CActor
struct CHistoryLinkEvent : CLinkEvent {
    int action;                     // 0x2C: 0 set, 1 add, 2 clear, 3 to 12 copy, 13 set the default item, 14 reset
    LinkHistoryId history;          // 0x30: 0 for the item of the target
    int unknown34;
    int value;                      // 0x38
    unsigned char options;          // 0x3C: 1 silent, 2 in the level of the target
};
void SetHistoryItem__5CGameFUiiiiiP6CLevel(CGame*, unsigned int id, int value, int mode, int, int notify, CLevel*); // CGame::SetHistoryItem
void AddToHistoryItem__5CGameFUiiiP6CLevel(CGame*, unsigned int id, int value, int notify, CLevel*);                // CGame::AddToHistoryItem
const char* ItemName__10CHistoriesFUi(void* histories, unsigned int id);
void CActor_SetDefaultHistory(CActor*, unsigned int id);

static inline int RoundToInt(float value) { return static_cast<int>(value < 0.0f ? value - 0.5f : value + 0.5f); }

// The history event
void Apply__29CLinkEventToChangeHistoryItemCFP6CActorP6CActorP6CActor(const CHistoryLinkEvent* self, CActor*, CActor* source, CActor* target) {
    unsigned int id = self->history.value;
    if (id == 0)
        id = target->HistoryId();
    CLevel* level = 0;
    int notify = (self->options & 1) == 0;
    if (self->options & 2)
        level = target->level;
    switch (self->action) {
    case 0:
    case 2:
        if (id) {
            NarrateLink__5CGameFP6CActorPCce(_g_Game, target, "History: set #%i[%s] to %i", id & 0xFFFF,
                                             ItemName__10CHistoriesFUi(_g_Game->histories, id), self->value);
            SetHistoryItem__5CGameFUiiiiiP6CLevel(_g_Game, id, self->value, self->action == 2, 0, notify, level);
        } else if (self->action == 2) {
            NarrateLink__5CGameFP6CActorPCce(_g_Game, target, "History: clear");
            _g_Game->ResetHistories(0);
        } else {
            LogWarning__5CGameFPCce(_g_Game, "Set History event triggered by %s with no history file defined.", CActor_IdText(source));
        }
        break;
    case 1:
        if (id) {
            NarrateLink__5CGameFP6CActorPCce(_g_Game, target, "History: Add %i to item #%i [%s]", self->value, id & 0xFFFF,
                                             ItemName__10CHistoriesFUi(_g_Game->histories, id));
            AddToHistoryItem__5CGameFUiiiP6CLevel(_g_Game, id, self->value, notify, level);
        } else {
            LogWarning__5CGameFPCce(_g_Game, "Add to History event triggered by %s with no history file defined.", CActor_IdText(source));
        }
        break;
    case 3:
    case 4:
    case 5:
    case 6:
    case 7: {
        int channel = self->action - 2;
        if (id) {
            int value = Value__10CHistoriesFUi(_g_Game->histories, id);
            NarrateLink__5CGameFP6CActorPCce(_g_Game, target, "History: copy into M%i, value:%i", channel, value);
            target->level->calculator->channels[channel] = value;
        } else {
            LogWarning__5CGameFPCce(_g_Game, "History event (copy to calculator memory) with no history file defined");
        }
        break;
    }
    case 8:
    case 9:
    case 10:
    case 11:
    case 12: {
        int channel = self->action - 7;
        int value = RoundToInt(target->level->calculator->Channel(channel));
        if (id) {
            SetHistoryItem__5CGameFUiiiiiP6CLevel(_g_Game, id, value, 0, 0, notify, level);
            NarrateLink__5CGameFP6CActorPCce(_g_Game, target, "History: copy from M%i, new value:%i", channel, value);
        } else {
            LogWarning__5CGameFPCce(_g_Game, "History event (copy from calculator memory) with no history file defined");
        }
        break;
    }
    case 13:
        if (id) {
            NarrateLink__5CGameFP6CActorPCce(_g_Game, target, "History: change default for target to %08x", id);
            CActor_SetDefaultHistory(target, id);
        }
        break;
    case 14:
        NarrateLink__5CGameFP6CActorPCce(_g_Game, target, "History: reset excluding saved/persistent.");
        _g_Game->ResetHistories(1);
        break;
    }
}
}

extern "C" {
// 0x8006697C (388 bytes): fn_8006697C
struct ParticleEmitterName {
    int unknown00;
    LinkString name;                // 0x04
};
static inline LinkString EmitterName(const CParticle* particle) {
    return reinterpret_cast<const ParticleEmitterName*>(particle->emitter)->name;
}

// The history event for a particle
void fn_8006697C(const CHistoryLinkEvent* self, CParticle* particle) {
    unsigned int id = self->history.value;
    int notify = (self->options & 1) == 0;
    CLevel* level = self->options & 2 ? Level__9CParticle(particle) : 0;
    switch (self->action) {
    case 0:
    case 2:
        if (id)
            SetHistoryItem__5CGameFUiiiiiP6CLevel(_g_Game, id, self->value, self->action == 2, 0, notify, level);
        else if (self->action == 2)
            _g_Game->ResetHistories(0);
        else
            LogWarning__5CGameFPCce(_g_Game, "Set History event triggered by %s with no history file defined.", EmitterName(particle));
        break;
    case 1:
        if (id)
            AddToHistoryItem__5CGameFUiiiP6CLevel(_g_Game, id, self->value, notify, level);
        else
            LogWarning__5CGameFPCce(_g_Game, "Add to History event triggered by %s with no history file defined.", EmitterName(particle));
        break;
    case 14:
        _g_Game->ResetHistories(1);
        break;
    }
}
}

extern "C" {
extern "C" {
extern const char lbl_8025EC98[] = "HstF";
extern const char lbl_8025ECA0[] = "Itm";
extern const CProperty m_MemberProperties__21CCopyHistoryLinkEvent[2] = {
    {"S2", 1, 52, 0},
    {0, 0, 0, 0},
};
}

// 0x80066B00 (244 bytes): Apply__21CCopyHistoryLinkEventCFP6CActorP6CActorP6CActor
struct CHistoryCopyLinkEvent : CLinkEvent {
    LinkHistoryId first;            // 0x2C
    int unknown30;
    unsigned int last;              // 0x34: a number in the file of `first`
    LinkHistoryId to;               // 0x38
};

static inline unsigned short Next(unsigned short number) { return number + 1; }

// Copies a range of history items.
void Apply__21CCopyHistoryLinkEventCFP6CActorP6CActorP6CActor(const CHistoryCopyLinkEvent* self, CActor*, CActor*, CActor* target) {
    CGame* game = _g_Game;
    void* histories = game->histories;
    unsigned int first = self->first.value;
    if (first == 0)
        first = target->HistoryId();
    unsigned int last = self->last;
    unsigned int second = self->to.value;
    if (second == 0)
        second = target->HistoryId();
    NarrateLink__5CGameFP6CActorPCce(game, target, "History copy: [%i..%i] -> [%i]", first, last, second);
    LinkHistoryId from, to;
    from.value = first;
    to.value = second;
    while (from.part.number <= last) {
        SetHistoryItem__5CGameFUiiiiiP6CLevel(game, to.value, Value__10CHistoriesFUi(histories, from.value), 0, 0, 1, 0);
        from.part.number = Next(from.part.number);
        to.part.number = Next(to.part.number);
    }
}
}

extern "C" {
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

// 0x80066BF4 (496 bytes): Apply__18CLinkEventToFingerCFP6CActorP6CActorP6CActor
struct CFingerLinkEvent : CLinkEvent {
    int action;                     // 0x2C: 0 fingers the actor, 1 to 5 make it a special actor of the level
    unsigned int options;           // 0x30: 1 the other way round
    LinkString actor;               // 0x34
    LinkString level;               // 0x38
};
struct ActorTreeIterator {
    CActor* actor;
};
ActorTreeIterator FirstActorByName__10CActorTreeCFPCc(void* actors, const char* name, ...);
void SetFingeredActor__6CLevelFiP6CActor(CLevel*, int which, CActor*);

// Fingers an actor, also one of another level.
void Apply__18CLinkEventToFingerCFP6CActorP6CActorP6CActor(const CFingerLinkEvent* self, CActor*, CActor* source, CActor* target) {
    if (!self->actor.IsEmpty() || !self->level.IsEmpty()) {
        if (self->actor.IsEmpty())
            LogWarning__5CGameFPCce(_g_Game, "Finger (cross-level): missing actor name");
        if (self->level.IsEmpty())
            LogWarning__5CGameFPCce(_g_Game, "Finger (cross-level): missing level name");
        target = 0;
        const char* name = LevelName(self->level.data);
        CLevel* level = FindLevelByFileName__5CGameCFPCc(_g_Game, name);
        if (!level) {
            LogWarning__5CGameFPCce(_g_Game, "Finger (cross-level): Could not find level '%s'", name);
        } else {
            target = FirstActorByName__10CActorTreeCFPCc(level->actors, self->actor.data).actor;
            if (!target)
                LogWarning__5CGameFPCce(_g_Game, "Finger (cross-level): Could not find target actor '%s'", self->actor.data);
        }
    }
    if (!target)
        return;
    NarrateLink__5CGameFP6CActorPCce(_g_Game, target, "Finger");
    CLevel* level = target->level;
    switch (self->action) {
    case 0:
        if (self->options & 1)
            target->Finger(source);
        else
            source->Finger(target);
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        SetFingeredActor__6CLevelFiP6CActor(level, self->action, target);
        break;
    }
}
}

extern "C" {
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

// 0x80066DE4 (468 bytes): Apply__22CLinkEventToChangePathCFP6CActorP6CActorP6CActor
struct CPathLinkEvent : CLinkEvent {
    unsigned int actions;           // 0x2C: 2 changes the path, the rest moves the actor along it
    int node;                       // 0x30: -1 for the last one
    LinkString path;                // 0x34
};
void* PathWithName__6CPathsCFPCc(void* paths, const char* name);

// The path event
void Apply__22CLinkEventToChangePathCFP6CActorP6CActorP6CActor(const CPathLinkEvent* self, CActor*, CActor*, CActor* target) {
    NarrateLink__5CGameFP6CActorPCce(_g_Game, target, "Path");
    unsigned int actions = self->actions;
    CPathFollower* found;
    if (actions & 2) {
        if (target->PathFollower()) {
            CPathFollower* follower;
            if (!target->specialties.IsNull()) {
                found = target->specialties->pathFollower;
                follower = found;
            } else {
                follower = 0;
            }
            follower->SetPath(self->path.data, target->level);
            target->SetPathPoints(follower->path);
            follower->Attach(target);
        } else {
            void* path = PathWithName__6CPathsCFPCc(target->level->paths, self->path.data);
            if (!path)
                LogWarning__5CGameFPCce(_g_Game, "Change to path '%s': path not found", self->path.data);
            else
                target->SetPath(path);
        }
        actions &= ~6;
    }
    if (actions && target->PathFollower()) {
        CPathFollower* follower;
        if (!target->specialties.IsNull()) {
            found = target->specialties->pathFollower;
            follower = found;
        } else {
            follower = 0;
        }
        int point;
        if (self->node == -1 && follower->path)
            point = follower->path->Count() - 1;
        else
            point = self->node ? self->node - 1 : -1;
        follower->MoveToPoint(actions, point);
    }
}
}

extern "C" {
extern "C" {
extern const CProperty m_MemberProperties__22CLinkEventToChangePath[4] = {
    {"Do", 4, 44, 0},
    {"Node", 4, 48, 0},
    {lbl_8025DA9C, 15, 52, 0},
    {0, 0, 0, 0},
};
}

// 0x80066FB8 (196 bytes): __ct__24CLinkEventToChangeCameraFv
extern const char __vt__24CLinkEventToChangeCamera[];

struct CLinkEventToChangeCamera : CLinkEvent {
    int field2C;
    int field30;
    float field34;
    float field38;
    float field3C;
    float field40;
    float field44;
    float field48;
    float field4C;
    float field50;
    float field54;
    float field58;
    int field5C;
    float field60;
    float field64;
    int field68;
    float field6C;
    float field70;
    float field74;
    float field78;
    float field7C;
    float field80;
};

// CLinkEventToChangeCamera::CLinkEventToChangeCamera
CLinkEventToChangeCamera* __ct__24CLinkEventToChangeCameraFv(CLinkEventToChangeCamera* self) {
    __ct__10CLinkEventFv(self);
    self->field2C = 0;
    self->field30 = 0;
    self->field34 = 1.0f;
    self->field38 = -1.0f;
    self->field3C = -1.0f;
    self->field40 = -1.0f;
    self->field44 = -1.0f;
    self->field48 = -1.0f;
    self->field4C = -1.0f;
    self->field50 = -1.0f;
    self->field54 = 1.0f;
    self->field58 = 0.0f;
    self->field60 = 0.0f;
    self->field64 = 0.0f;
    self->field6C = 0.0f;
    self->vtable = __vt__24CLinkEventToChangeCamera;
    self->field5C = 0;
    self->field68 = 1;
    self->field70 = 0.0f;
    self->field74 = -1.0f;
    self->field78 = 0.1f;
    self->field80 = 1.0f;
    self->field7C = 90.0f;
    return self;
}
}

extern "C" {
extern "C" {
extern const char lbl_8025EF6C[] = "Radius 2 < Radius 1 in Camera(Set Follow Radius) Event.";
extern const char lbl_8025EFA4[] = "Radius 3 < Radius 2 in Camera(Set Follow Radius) Event.";
extern const char lbl_8025EFDC[] = "Radius 4 < Radius 3 in Camera(Set Follow Radius) Event.";
}

// 0x8006707C (1112 bytes): Apply__24CLinkEventToChangeCameraCFP6CActorP6CActorP6CActor
class CThirdPersonCamera : public CActor {
public:
    virtual void reserved91(); virtual void reserved92(); virtual void reserved93(); virtual void reserved94();
    virtual void reserved95(); virtual void reserved96(); virtual void reserved97(); virtual void reserved98();
    virtual void reserved99(); virtual void reserved100(); virtual void reserved101(); virtual void reserved102();
    virtual void reserved103(); virtual void Watch(CActor* target, int); virtual void Follow(CActor* target, int, int, int);
    virtual void StopFollowing(CActor* target); virtual void reserved107();
    virtual void SetFollowRadius(float radius1, float radius2, float radius3, float radius4); virtual void reserved109();
    virtual void SetFieldOfViewLimits(float lower, float upper); virtual void reserved111(); virtual void reserved112();
    virtual void SetSubject(CActor* target); virtual void LookFrom(LinkVector3 direction, float, float, float);
    virtual void StopLookingFrom();

    char unknown264[0x330];
    float turn;                     // 0x594
    char unknown598[0x16C];
    float height;                   // 0x704
    char unknown708[0xC];
    unsigned int options;           // 0x714
    char unknown718[0x34];
    CActor* second;                 // 0x74C
};
struct CCameraLinkEvent : CLinkEvent {
    unsigned int actions;           // 0x2C
    int unknown30;
    float unknown34;
    float radius1, radius2, radius3, radius4; // 0x38
    float lower, upper;             // 0x48
    float distance;                 // 0x50
    float distanceSeconds;          // 0x54
    float turn;                     // 0x58
    int turnKind;                   // 0x5C
    float turnSeconds;              // 0x60
    float height;                   // 0x64
    int priority;                   // 0x68
    LinkVector3 direction;          // 0x6C
    float values[3];                // 0x78
};
CActor* Camera__6CLevelCFi(const CLevel*, int);
void SetupXFOVChange__14CBlendedCameraFff(CThirdPersonCamera*, float distance, float seconds);
void SetupRoll__14CBlendedCameraFfQ214CBlendedCamera18eRollDirectionTypef(CThirdPersonCamera*, float angle, int kind, float seconds);

static inline CThirdPersonCamera* AsThirdPersonCamera(CActor* actor) {
    return actor && IsThirdPersonCamera(actor) ? static_cast<CThirdPersonCamera*>(actor) : 0;
}

// The camera event
void Apply__24CLinkEventToChangeCameraCFP6CActorP6CActorP6CActor(const CCameraLinkEvent* self, CActor*, CActor*, CActor* target) {
    NarrateLink__5CGameFP6CActorPCce(_g_Game, target, "Camera");
    CThirdPersonCamera* camera = AsThirdPersonCamera(Camera__6CLevelCFi(target->level, 0));
    if (!camera) {
        LogWarning__5CGameFPCce(_g_Game, "Camera event can only apply to CThirdPersonCamera");
        return;
    }
    if (self->actions & 1)
        camera->Follow(target, self->priority, 1, 0);
    else if (self->actions & 2)
        camera->StopFollowing(target);
    if (self->actions & 0x20)
        camera->Watch(target, 0);
    else if (self->actions & 0x40)
        camera->Watch(0, 0);
    if (self->actions & 4) {
        bool valid = true;
        float radius1 = self->radius1;
        float radius2 = self->radius2;
        float radius3 = self->radius3;
        float radius4 = self->radius4;
        if (radius2 < radius1) {
            LogWarning__5CGameFPCce(_g_Game, &lbl_8025EF6C[0]);
            valid = false;
        }
        if (radius3 < radius2) {
            LogWarning__5CGameFPCce(_g_Game, &lbl_8025EFA4[0]);
            valid = false;
        }
        if (radius4 < radius3) {
            LogWarning__5CGameFPCce(_g_Game, &lbl_8025EFDC[0]);
            valid = false;
        }
        if (valid)
            camera->SetFollowRadius(self->radius1, self->radius2, self->radius3, self->radius4);
    }
    if (self->actions & 8)
        camera->SetFieldOfViewLimits(self->lower, self->upper);
    if (self->actions & 0x10)
        SetupXFOVChange__14CBlendedCameraFff(camera, self->distance, self->distanceSeconds);
    if (self->actions & 0x100)
        camera->turn = 0.0f;
    else if (self->actions & 0x80)
        SetupRoll__14CBlendedCameraFfQ214CBlendedCamera18eRollDirectionTypef(camera, self->turn * 0.017453293f, self->turnKind, self->turnSeconds);
    if (self->actions & 0x200)
        camera->height = self->height;
    if (self->actions & 0x400)
        camera->second = target;
    else if (self->actions & 0x800)
        camera->second = 0;
    if (self->actions & 0x1000)
        camera->SetSubject(target);
    else if (self->actions & 0x2000)
        camera->SetSubject(0);
    if (self->actions & 0x4000)
        camera->options &= ~2;
    else if (self->actions & 0x8000)
        camera->options |= 2;
    if (self->actions & 0x10000) {
        Vector direction(self->direction.x, self->direction.y, self->direction.z);
        if (LengthSquared(direction) == 0.0f)
            direction.z = 4.0f;
        camera->LookFrom(direction, self->values[0], self->values[1], self->values[2]);
    } else if (self->actions & 0x20000) {
        camera->StopLookingFrom();
    }
}
}

extern "C" {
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

// 0x800674D4 (396 bytes): Apply__16CPortalLinkEventCFP6CActorP6CActorP6CActor
struct CPortalLinkEvent : CLinkEvent {
    unsigned int actions;           // 0x2C
};
class CPortal;
void AddCrossPortalActor__14CPortalManagerFP6CActor(void* portals, CActor*);
void RemoveCrossPortalActor__14CPortalManagerFP6CActor(void* portals, CActor*);
void fn_800E6308(CPortal*, CActor*, float);
void fn_800E77EC(CPortal*, CActor*);

static inline CPortal* AsPortal(CActor* actor) {
    return actor && IsPortal(actor) ? reinterpret_cast<CPortal*>(actor) : 0;
}

// The portal event
void Apply__16CPortalLinkEventCFP6CActorP6CActorP6CActor(const CPortalLinkEvent* self, CActor* actor, CActor*, CActor* target) {
    NarrateLink__5CGameFP6CActorPCce(_g_Game, target, "Portal");
    if (self->actions & 1)
        AddCrossPortalActor__14CPortalManagerFP6CActor(actor->level->portals, actor);
    else if (self->actions & 2)
        RemoveCrossPortalActor__14CPortalManagerFP6CActor(actor->level->portals, actor);
    if (self->actions & 4) {
        CPortal* portal = AsPortal(target);
        if (portal)
            fn_800E6308(portal, actor, 0.0f);
    } else if (self->actions & 8) {
        CPortal* portal = AsPortal(target);
        if (portal)
            fn_800E77EC(portal, actor);
    }
}
}

extern "C" {
// 0x80067660 (3100 bytes): Apply__23CLinkEventToChangeLevelCFP6CActorP6CActorP6CActor
struct CLevelLinkEvent : CLinkEvent {
    unsigned int actions;           // 0x2C
    LinkString level;               // 0x30
    LinkString entry;               // 0x34
    unsigned int options;           // 0x38
    int type;                       // 0x3C
    int subtype;                    // 0x40
};
// A text that frees its characters when it goes away.
typedef LinkString LinkText;
static inline void ReleaseP(LinkString* text) {
    if (text->data != m_EmptyData__Q25x_std6string)
        Delete__Q25x_std6stringFv(text);
}
static inline void Release(LinkString& text) {
    if (text.data != m_EmptyData__Q25x_std6string)
        Delete__Q25x_std6stringFv(&text);
}
// CGame::CLevelCreationInfo
struct LevelCreationInfo {
    LinkText level;                 // 0x00
    int hidden;                     // 0x04
    int paused;                     // 0x08
    int alone;                      // 0x0C
    int saves;                      // 0x10
    int unknown14;                  // 0x14
    int unknown18;                  // 0x18
    int unknown1C;                  // 0x1C
    int unknown20;                  // 0x20
    int unknown24;                  // 0x24
    LinkText entry;                 // 0x28

    LevelCreationInfo() __asm__("__ct__Q25CGame18CLevelCreationInfoFv");
    ~LevelCreationInfo() {
        Release(entry);
        Release(level);
    }
};
class LinkLevel : public CLevel {
public:
    char unknown268[0xF4];
    virtual void reserved01(); virtual void reserved02(); virtual void reserved03(); virtual void reserved04();
    virtual void reserved05(); virtual void reserved06(); virtual void PrepareForPlayer(int throughPortal);
};
void PushLevelSoon__5CGameFRCQ25CGame18CLevelCreationInfo(CGame*, const LevelCreationInfo&);
void SetFingeredLevelFileName__5CGameFPCc(CGame*, const char* level);
void CleanLevels__5CGameFv(CGame*);
void ClearPendingLevels__5CGameFv(CGame*);
void PushPendingLevel__5CGameFPCcii(CGame*, const char* level, int saves, int alone);
void PopLevels__5CGameFv(CGame*);
void CGame_PopLevel(CGame*);
void UsePendingLevel__5CGameFi(CGame*, int);
void AddChild__6CLevelFPCc(CLevel*, const char* level);
void PrepareStandbyLevel__5CGameFPCciiP6CActor(CGame*, const char* level, int, int, CActor*, unsigned int type);
void DeleteStandbyLevel__5CGameFPCc(CGame*, const char* level);
void DeleteStandbyLevels__5CGameFUiUi(CGame*, int type, int subtype);
void MoveLevelToStandby__5CGameFPCc(CGame*, const char* level);
void MoveLevelsToStandby__5CGameFUiUi(CGame*, int type, int subtype);
void CancelLevelLoad__5CGameFPCc(CGame*, const char* level);
void RemoveLevelsExcept__5CGameFP6CLevel(CGame*, CLevel* except);
void CLevel_SetDead(CLevel*, int);
void SetAllowsOthersToUpdate__6CLevelFi(CLevel*, int);
void CLevel_SetPendingReload(CLevel*, int);
void SetUpdated__6CLevelFi(CLevel*, int);
void CLevel_SetRendered(CLevel*, int);

// The level event
void Apply__23CLinkEventToChangeLevelCFP6CActorP6CActorP6CActor(const CLevelLinkEvent* self, CActor*, CActor*, CActor* target) {
    CGame* game = _g_Game;
    CLevel* current = target->level;
    int option2000 = (self->options & 0x2000) != 0;
    int alone = (self->options & 2) != 0;
    int option400 = (self->options & 0x400) != 0;
    int saves = (self->options & 1) != 0;
    int option200 = (self->options & 0x200) == 0;
    if (self->actions & 0x8000) {
        NarrateLink__5CGameFP6CActorPCce(game, target, "Level: finger %s", self->level.data);
        if (!self->level.IsEmpty())
            SetFingeredLevelFileName__5CGameFPCc(game, self->level.data);
        else
            SetFingeredLevelFileName__5CGameFPCc(game, current->fileName);
    }
    if (self->actions & 0x10000) {
        NarrateLink__5CGameFP6CActorPCce(game, target, "Level: clean", self->level.data);
        CleanLevels__5CGameFv(game);
    }
    if (self->actions & 8) {
        ClearPendingLevels__5CGameFv(game);
        NarrateLink__5CGameFP6CActorPCce(game, target, "Level: clear stack");
    }
    if (self->actions & 4) {
        PushPendingLevel__5CGameFPCcii(game, current->fileName, saves, alone);
        NarrateLink__5CGameFP6CActorPCce(game, target, "Level: push current");
    }
    if (self->actions & 2) {
        if (self->level.IsEmpty()) {
            PushPendingLevel__5CGameFPCcii(game, current->fileName, saves, alone);
            NarrateLink__5CGameFP6CActorPCce(game, target, "Level: push %s", current->fileName);
        } else {
            const char* name = LevelName(self->level.data);
            PushPendingLevel__5CGameFPCcii(game, name, saves, alone);
            NarrateLink__5CGameFP6CActorPCce(game, target, "Level: push %s", name);
        }
    }
    if (self->actions & 0x81) {
        if (self->actions & 0x80)
            PopLevels__5CGameFv(game);
        else
            CGame_PopLevel(game);
        if (self->level.IsEmpty()) {
            NarrateLink__5CGameFP6CActorPCce(game, target, "Level: change pending");
            UsePendingLevel__5CGameFi(game, option200);
        } else {
            const char* name = LevelName(self->level.data);
            NarrateLink__5CGameFP6CActorPCce(game, target, "Level: change %s", name);
            LevelCreationInfo info;
            __as__Q25x_std6stringFPCc(&info.level, name);
            info.saves = saves;
            info.alone = alone;
            __as__Q25x_std6stringFPCc(&info.entry, self->entry.data);
            info.unknown20 = option200;
            info.unknown24 = option2000;
            info.unknown14 = option400;
            PushLevelSoon__5CGameFRCQ25CGame18CLevelCreationInfo(game, info);
        }
    }
    if (self->actions & 0x10) {
        if (self->level.IsEmpty()) {
            NarrateLink__5CGameFP6CActorPCce(game, target, "Level: run empty");
            UsePendingLevel__5CGameFi(game, option200);
        } else {
            const char* name = LevelName(self->level.data);
            NarrateLink__5CGameFP6CActorPCce(game, target, "Level: run %s", name);
            LevelCreationInfo info;
            __as__Q25x_std6stringFPCc(&info.level, name);
            info.hidden = (self->options & 0x40) == 0;
            info.paused = (self->options & 0x80) == 0;
            info.alone = alone;
            info.saves = saves;
            info.unknown18 = (self->options & 0x100) != 0;
            info.unknown1C = (self->options & 0x800) != 0;
            __as__Q25x_std6stringFRCQ25x_std6string(&info.entry, self->entry);
            info.unknown14 = option400;
            info.unknown20 = option200;
            info.unknown24 = option2000;
            PushLevelSoon__5CGameFRCQ25CGame18CLevelCreationInfo(game, info);
        }
    }
    if ((self->actions & 0x20) && !self->level.IsEmpty()) {
        const char* name = LevelName(self->level.data);
        NarrateLink__5CGameFP6CActorPCce(game, target, "Level: add hud %s", name);
        AddChild__6CLevelFPCc(current, name);
    }
    if (self->actions & 0x100) {
        const char* name = LevelName(self->level.data);
        CLevel* level = *name ? FindLevelByFileName__5CGameCFPCc(game, name) : current;
        if (level) {
            NarrateLink__5CGameFP6CActorPCce(game, target, "Level: modify %s", name);
            if (self->options & 1)
                CLevel_SetDead(level, 1);
            if (self->options & 2)
                SetAllowsOthersToUpdate__6CLevelFi(level, 1);
            if (self->options & 4)
                CLevel_SetDead(level, 0);
            if (self->options & 8)
                SetAllowsOthersToUpdate__6CLevelFi(level, 0);
            if (self->options & 0x10)
                CLevel_SetPendingReload(level, 1);
            if (self->options & 0x20)
                SetUpdated__6CLevelFi(level, 1);
            if (self->options & 0x40)
                CLevel_SetPendingReload(level, 0);
            if (self->options & 0x80)
                SetUpdated__6CLevelFi(level, 0);
            if (option2000)
                CLevel_SetRendered(level, 1);
        } else {
            NarrateLink__5CGameFP6CActorPCce(game, target, "Level: modify [not found] %s", name);
        }
    }
    if (self->actions & 0x40) {
        const char* name = LevelName(self->level.data);
        NarrateLink__5CGameFP6CActorPCce(game, target, "Level: load stand-by %s", name);
        if (*name)
            PrepareStandbyLevel__5CGameFPCciiP6CActor(game, name, (self->options & 0x1000) != 0, option200, target, target->level->type);
        else
            LogWarning__5CGameFPCce(game, "Level: load stand-by with empty name.");
    }
    if (self->actions & 0x200) {
        if (!self->level.IsEmpty()) {
            const char* name = LevelName(self->level.data);
            NarrateLink__5CGameFP6CActorPCce(game, target, "Level: unload stand-by %s", name);
            DeleteStandbyLevel__5CGameFPCc(game, name);
        } else if (self->type || self->subtype) {
            NarrateLink__5CGameFP6CActorPCce(game, target, "Level: unload stand-by type=%x subtype=%x", self->type, self->subtype);
            DeleteStandbyLevels__5CGameFUiUi(game, self->type, self->subtype);
        } else {
            LogWarning__5CGameFPCce(game, "Unload stand-by levels: no level specified");
        }
    }
    if (self->actions & 0x400) {
        if (!self->level.IsEmpty()) {
            const char* name = LevelName(self->level.data);
            NarrateLink__5CGameFP6CActorPCce(game, target, "Level: move to stand-by %s", name);
            MoveLevelToStandby__5CGameFPCc(game, name);
        } else if (self->type || self->subtype) {
            NarrateLink__5CGameFP6CActorPCce(game, target, "Level: move to stand-by type=%x subtype=%x", self->type, self->subtype);
            MoveLevelsToStandby__5CGameFUiUi(game, self->type, self->subtype);
        } else {
            NarrateLink__5CGameFP6CActorPCce(game, target, "Level: move top level to stand-by");
            MoveLevelToStandby__5CGameFPCc(game, 0);
        }
    }
    if (self->actions & 0x800) {
        const char* name = LevelName(self->level.data);
        NarrateLink__5CGameFP6CActorPCce(game, target, "Level: cancel load %s", name);
        CancelLevelLoad__5CGameFPCc(game, name);
    }
    if (self->actions & 0x1000) {
        NarrateLink__5CGameFP6CActorPCce(game, target, "Level: delete others except current");
        RemoveLevelsExcept__5CGameFP6CLevel(game, current);
    }
    if (self->actions & 0x2000) {
        if (self->actions & ~0x2000) {
            LogWarning__5CGameFPCce(game, "Level event:PREPARE_FOR_PLAYER_ENTRY flag cannot be set with others.");
        } else {
            const char* name = LevelName(self->level.data);
            CLevel* level = *name ? FindLevelByFileName__5CGameCFPCc(game, name) : current;
            if (level) {
                NarrateLink__5CGameFP6CActorPCce(game, target, "Level: prepare for player entry %s", name);
                static_cast<LinkLevel*>(level)->PrepareForPlayer(0);
            } else {
                NarrateLink__5CGameFP6CActorPCce(game, target, "Level: prepare for player entry [not found] %s", name);
            }
        }
    }
    if (self->actions & 0x4000) {
        if (self->actions & ~0x4000) {
            LogWarning__5CGameFPCce(game, "Level event:PREPARE_FOR_PLAYER_ENTRY_THROUGH_PORTAL flag cannot be set with others.");
        } else {
            const char* name = LevelName(self->level.data);
            CLevel* level = *name ? FindLevelByFileName__5CGameCFPCc(game, name) : current;
            if (level) {
                NarrateLink__5CGameFP6CActorPCce(game, target, "Level: prepare for player entry %s", name);
                static_cast<LinkLevel*>(level)->PrepareForPlayer(1);
            } else {
                NarrateLink__5CGameFP6CActorPCce(game, target, "Level: prepare for player entry [not found] %s", name);
            }
        }
    }
}
}

extern "C" {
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

// 0x8006827C (292 bytes): Apply__20CActorGroupLinkEventCFP6CActorP6CActorP6CActor
struct CFragmentLinkEvent : CLinkEvent {
    unsigned int actions;           // 0x2C: 1 and 4 update, 2 and 8 stop, 1 and 16 show, 2 and 32 hide, 64, 128
    LinkString fragment;            // 0x30: the name of the target when empty
};
class CLevelFragment;
CLevelFragment* FindByNickName__15CLevelFragmentsFPCc(void* fragments, const char* name);
void SetUpdated__14CLevelFragmentFi(CLevelFragment*, int);
void SetRendered__14CLevelFragmentFi(CLevelFragment*, int);
void fn_80052A14(CLevelFragment*);
void Unload__14CLevelFragmentFv(CLevelFragment*);

void Apply__20CActorGroupLinkEventCFP6CActorP6CActorP6CActor(const CFragmentLinkEvent* self, CActor*, CActor*, CActor* target) {
    const char* name = self->fragment.data;
    CLevel* level = target->level;
    if (self->fragment.IsEmpty())
        name = target->name;
    CLevelFragment* fragment = FindByNickName__15CLevelFragmentsFPCc(level->fragments, name);
    NarrateLink__5CGameFP6CActorPCce(_g_Game, target, "Actor group");
    if (self->actions & 5) {
        if (fragment)
            SetUpdated__14CLevelFragmentFi(fragment, 1);
    } else if (self->actions & 10) {
        if (fragment)
            SetUpdated__14CLevelFragmentFi(fragment, 0);
    }
    if (self->actions & 17) {
        if (fragment)
            SetRendered__14CLevelFragmentFi(fragment, 1);
    } else if (self->actions & 34) {
        if (fragment)
            SetRendered__14CLevelFragmentFi(fragment, 0);
    }
    if (self->actions & 64) {
        if (fragment)
            fn_80052A14(fragment);
    }
    if (self->actions & 128) {
        if (fragment)
            Unload__14CLevelFragmentFv(fragment);
    }
}
}

extern "C" {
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

// 0x800683A0 (1008 bytes): Apply__28CLinkEventToChangeControllerCFP6CActorP6CActorP6CActor
struct CControllerLinkEvent : CLinkEvent {
    int action;                     // 0x2C
    int playerAction;               // 0x30
    int controller;                 // 0x34: 0 for the one of the player
};
extern int m_LastControllerNumberThatTriggeredCause__26CControllerButtonLinkCause;                                                 // the controller used last
CActor* Player__6CLevelCFi(const CLevel*, int);
int JoystickIsActive__6CActorCFv(const CActor*);                                          // listens to one controller
int JoysticksAreActive__6CActorCFv(const CActor*);                                          // listens to any controller
int InUseJoysticksAreActive__6CActorCFv(const CActor*);                                          // listens to the controllers in use
int LastJoystickId__6CActorCFv(const CActor*);                                          // the number of its controller, 8 for none
void fn_800D06F8(CActor*);                                               // listen to any controller
void fn_800D0878(CActor*);                                               // listen to the controllers in use
void SetJoystickNumber__6CActorFi(CActor*, int controller);                               // listen to one controller
void ReleaseJoystick__6CActorFv(CActor*);                                               // listen to none
void RestoreJoystick__6CActorFv(CActor*);                                               // listen to the one before
int FindController__16CGameControllersFUi(void* controllers);                                      // CGameControllers::FindController
void fn_800447DC(void* controllers, int number, int use);                // CGameControllers::SetUsed
void SetAllNotUsed__16CGameControllersFv(void* controllers);                                     // CGameControllers::SetAllNotUsed
void SetAllUsed__16CGameControllersFv(void* controllers);                                     // CGameControllers::SetAllUsed
void fn_80044830(void* controllers, int number, int disable);            // CGameControllers::Disable
void fn_80044868(void* controllers, int number, int enable);             // CGameControllers::Enable
void EnableAll__16CGameControllersFv(void* controllers);                                     // CGameControllers::EnableAll
void DisableAll__16CGameControllersFv(void* controllers);                                     // CGameControllers::DisableAll

static inline bool UsesOneController(const CActor* actor) {
    bool uses = false;
    if (actor->input && JoystickIsActive__6CActorCFv(actor))
        uses = true;
    return uses;
}

void Apply__28CLinkEventToChangeControllerCFP6CActorP6CActorP6CActor(const CControllerLinkEvent* self, CActor*, CActor*, CActor* target) {
    CGame* game = _g_Game;
    CActor* player = Player__6CLevelCFi(target->level, 0);
    int number;
    if (self->controller)
        number = self->controller;
    else if (player && UsesOneController(player))
        number = player->input->number + 1;
    else if (player && LastJoystickId__6CActorCFv(player) != 8)
        number = LastJoystickId__6CActorCFv(player) + 1;
    else {
        int found = FindController__16CGameControllersFUi(game->controllers);
        number = found != 8 ? found + 1 : 1;
    }
    switch (self->action) {
    case 0:
        break;
    case 1:
        NarrateLink__5CGameFP6CActorPCce(game, target, "Controller: use #%i", number);
        if (number < 0)
            fn_800D06F8(target);
        else
            SetJoystickNumber__6CActorFi(target, number);
        break;
    case 2:
        NarrateLink__5CGameFP6CActorPCce(game, target, "Controller: release");
        ReleaseJoystick__6CActorFv(target);
        break;
    case 3:
        NarrateLink__5CGameFP6CActorPCce(game, target, "Controller: restore");
        RestoreJoystick__6CActorFv(target);
        break;
    case 4:
        NarrateLink__5CGameFP6CActorPCce(game, target, "Controller: disable %i (-1 for all)", number);
        if (number > 0)
            fn_80044830(game->controllers, number - 1, 1);
        else if (number < 0)
            DisableAll__16CGameControllersFv(game->controllers);
        break;
    case 5:
        NarrateLink__5CGameFP6CActorPCce(game, target, "Controller: enable %i (-1 for all)", number);
        if (number > 0)
            fn_80044868(game->controllers, number - 1, 1);
        else if (number < 0)
            EnableAll__16CGameControllersFv(game->controllers);
        break;
    case 6:
        NarrateLink__5CGameFP6CActorPCce(game, target, "Controller: mark not-in-use %i (-1 for all)", number);
        if (number > 0)
            fn_800447DC(game->controllers, number - 1, 0);
        else if (number < 0)
            SetAllNotUsed__16CGameControllersFv(game->controllers);
        break;
    case 7:
        NarrateLink__5CGameFP6CActorPCce(game, target, "Controller: mark in-use %i (-1 for all)", number);
        if (number > 0)
            fn_800447DC(game->controllers, number - 1, 1);
        else if (number < 0)
            SetAllUsed__16CGameControllersFv(game->controllers);
        break;
    case 8: {
        int last = m_LastControllerNumberThatTriggeredCause__26CControllerButtonLinkCause;
        NarrateLink__5CGameFP6CActorPCce(game, target, "Controller: use last controller (%i)", last);
        if (last > 0)
            fn_800447DC(game->controllers, last - 1, 1);
        break;
    }
    case 9:
        NarrateLink__5CGameFP6CActorPCce(game, target, "Controller: use in-use");
        fn_800D0878(target);
        break;
    }
    if (player) {
        switch (self->playerAction) {
        case 0:
            break;
        case 1:
            NarrateLink__5CGameFP6CActorPCce(_g_Game, target, "Controller: player use #%i", number);
            SetJoystickNumber__6CActorFi(player, number);
            break;
        case 2:
            NarrateLink__5CGameFP6CActorPCce(_g_Game, target, "Controller: player release");
            ReleaseJoystick__6CActorFv(player);
            break;
        case 3:
            NarrateLink__5CGameFP6CActorPCce(_g_Game, target, "Controller: player restore");
            RestoreJoystick__6CActorFv(player);
            break;
        }
    }
}
}

extern "C" {
extern "C" {
extern const CProperty m_MemberProperties__15CFocusLinkEvent[5] = {
    {lbl_8025D5F4, 14, 44, 0},
    {lbl_8025D550, 4, 48, 0},
    {"mt", 13, 52, 0},
    {"CN", 4, 56, 0},
    {0, 0, 0, 0},
};
}

// 0x80068790 (1360 bytes): Apply__15CFocusLinkEventCFP6CActorP6CActorP6CActor
struct CFocusLinkEvent : CLinkEvent {
    int action;                     // 0x2C: 0 focus, 1 no focus, 2-5 above, below, left, right, 6 and 7 the state
    unsigned int options;           // 0x30: 1 keep the controller, 2 wrap, 4 a focus for each controller
    float tolerance;                // 0x34
    int controller;                 // 0x38
};
struct LinkTextId {
    int file, item;
};
struct WidgetColor {
    unsigned char r, g, b, a;

    void Set(int r_, int g_, int b_, int a_) {
        a = a_;
        r = r_;
        g = g_;
        b = b_;
    }
};
struct WidgetScale {
    float x, y;

    void Set(float x_, float y_) {
        x = x_;
        y = y_;
    }
};
class CWidget : public CActor {
public:
    char unknown264[0x14];
    unsigned int state;             // 0x278
    char unknown27C[0x2C];
    LinkString text;                // 0x2A8
    LinkTextId textId;              // 0x2AC
    char unknown2B4[0x1C];
    WidgetScale textScale;          // 0x2D0
    char unknown2D8[0x20];
    int font;                       // 0x2F8
    WidgetColor background;         // 0x2FC
    WidgetColor color;              // 0x300
    WidgetColor shade;              // 0x304
};
CWidget* FindFocusAbove__7CWidgetCFfii(CWidget*, float tolerance, int wrap, int controller); // CWidget::FindFocusAbove
CWidget* FindFocusBelow__7CWidgetCFfii(CWidget*, float tolerance, int wrap, int controller); // CWidget::FindFocusBelow
CWidget* FindFocusLeft__7CWidgetCFfii(CWidget*, float tolerance, int wrap, int controller); // CWidget::FindFocusLeft
CWidget* FindFocusRight__7CWidgetCFfii(CWidget*, float tolerance, int wrap, int controller); // CWidget::FindFocusRight
const LinkInput* Joystick__6CActorFv(const CActor*);
void SetFocus__6CLevelFP6CActori(CLevel*, CActor*, int notify);                          // CLevel::SetFocus
void SetFocus__6CLevelFiP6CActori(CLevel*, int controller, CActor*, int notify);          // CLevel::SetFocus for one controller

static inline bool UsesAnyController(const CActor* actor) {
    bool uses = false;
    if (actor->input && JoysticksAreActive__6CActorCFv(actor))
        uses = true;
    return uses;
}
static inline bool UsesControllersInUse(const CActor* actor) {
    bool uses = false;
    if (actor->input && InUseJoysticksAreActive__6CActorCFv(actor))
        uses = true;
    return uses;
}
static inline CWidget* AsWidget(CActor* actor) { return actor && IsWidget(actor) ? static_cast<CWidget*>(actor) : 0; }

void Apply__15CFocusLinkEventCFP6CActorP6CActorP6CActor(const CFocusLinkEvent* self, CActor*, CActor*, CActor* target) {
    CLevel* level = target->level;
    CActor* focus = __opP6CActor__Ct8safe_ptr1Z6CActor(&level->focus[0]);
    bool multiple = (self->options & 4) != 0;
    NarrateLink__5CGameFP6CActorPCce(_g_Game, target, "Focus");
    CActor* old = focus;
    switch (self->action) {
    case 0:
        focus = target;
        break;
    case 1:
        focus = 0;
        if (multiple) {
            if (self->controller)
                old = __opP6CActor__Ct8safe_ptr1Z6CActor(&level->focus[self->controller]);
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
            bool wrap = (self->options & 2) != 0;
            int controller;
            if (multiple) {
                if (UsesOneController(target))
                    controller = Joystick__6CActorFv(target)->unknown04 + 1;
                else
                    controller = 0;
                if (!controller)
                    LogWarning__5CGameFPCce(_g_Game, "Focus event with multifocus tried to move focus from widget without controller");
                else
                    old = __opP6CActor__Ct8safe_ptr1Z6CActor(&level->focus[controller]);
            } else {
                if (UsesOneController(target))
                    controller = Joystick__6CActorFv(target)->unknown04 + 1;
                else
                    controller = 0;
            }
            CWidget* found = 0;
            switch (self->action) {
            case 2:
                found = FindFocusAbove__7CWidgetCFfii(widget, self->tolerance, wrap, controller);
                break;
            case 3:
                found = FindFocusBelow__7CWidgetCFfii(widget, self->tolerance, wrap, controller);
                break;
            case 4:
                found = FindFocusLeft__7CWidgetCFfii(widget, self->tolerance, wrap, controller);
                break;
            case 5:
                found = FindFocusRight__7CWidgetCFfii(widget, self->tolerance, wrap, controller);
                break;
            }
            if (found)
                focus = found;
        } else {
            LogWarning__5CGameFPCce(_g_Game, "Target of event 'Focus' was not a widget.");
        }
        break;
    }
    case 6: {
        CWidget* widget = AsWidget(target);
        if (widget)
            widget->state |= 1;
        else
            LogWarning__5CGameFPCce(_g_Game, "Target of event 'Focus' was not a widget.");
        break;
    }
    case 7: {
        CWidget* widget = AsWidget(target);
        if (widget)
            widget->state &= ~1;
        else
            LogWarning__5CGameFPCce(_g_Game, "Target of event 'Focus' was not a widget.");
        break;
    }
    }
    if (old != focus) {
        int controller = self->controller;
        if (old && (self->options & 1) == 0) {
            if (UsesOneController(old)) {
                if (!controller)
                    controller = old->input->number + 1;
                ReleaseJoystick__6CActorFv(old);
            } else if (UsesAnyController(old)) {
                if (!controller)
                    controller = -1;
                ReleaseJoystick__6CActorFv(old);
            } else if (UsesControllersInUse(old)) {
                if (!controller)
                    controller = -2;
                ReleaseJoystick__6CActorFv(old);
            }
        }
        if (focus) {
            if (controller > 0)
                SetJoystickNumber__6CActorFi(focus, controller);
            else if (controller == -1)
                fn_800D06F8(focus);
            else if (controller == -2)
                fn_800D0878(focus);
        }
        if (multiple && controller)
            SetFocus__6CLevelFiP6CActori(level, controller, focus, 1);
        else
            SetFocus__6CLevelFP6CActori(level, focus, 1);
    }
}
}

extern "C" {
// 0x80068CE0 (316 bytes): Apply__16CLinkEventToMoveCFP6CActorP6CActorP6CActor
// Who moves, to what, and how.
struct CMoveInfo {
    char unknown00[0xC];
    float time;                     // 0x0C
    float speed;                    // 0x10
    char unknown14[0x14];
    const void* vtable;             // 0x28
};
struct CMoveLinkEvent : CLinkEvent {
    CMoveInfo move;                 // 0x2C
    LinkString targetHotPoint;      // 0x58
};
struct MoveBehaviour;
void GetActors__Q214CMoveBehaviour9CMoveInfoCFRP6CActorRP6CActorP6CActorP6CActorP6CActor(const CMoveInfo*, CActor** who, CActor** target, CActor* self, CActor* sender, CActor* receiver); // CMoveInfo::GetActors
LinkVector3 Destination__Q214CMoveBehaviour9CMoveInfoCFRC6CActorPC6CActori(const CMoveInfo*, const CActor* who, const CActor* target, int hotPoint);                 // CMoveInfo::PositionToMoveTo
ChannelBehaviour* __ct__14CMoveBehaviourFRCQ214CMoveBehaviour9CMoveInfoP6CActorP6CActori(void* memory, const CMoveInfo*, CActor* who, CActor* target, int hotPoint);         // CMoveBehaviour::CMoveBehaviour
void SetPosition__6CActorFRC7vector3(CActor*, const LinkVector3&);

void Apply__16CLinkEventToMoveCFP6CActorP6CActorP6CActor(const CMoveLinkEvent* self, CActor* actor, CActor* source, CActor* receiver) {
    NarrateLink__5CGameFP6CActorPCce(_g_Game, receiver, "Move");
    int hotPoint = -1;
    CActor* who;
    CActor* target;
    GetActors__Q214CMoveBehaviour9CMoveInfoCFRP6CActorRP6CActorP6CActorP6CActorP6CActor(&self->move, &who, &target, actor, source, receiver);
    if (!self->targetHotPoint.IsEmpty() && target && target->typeInfo) {
        hotPoint = FindHotPointIndex__14CActorTypeInfoCFPCc(target->typeInfo, self->targetHotPoint.data);
        if (hotPoint < 0)
            LogWarning__5CGameFPCce(_g_Game, "Move event could not find target hot point '%s'", self->targetHotPoint.data);
    }
    if (who) {
        if (self->move.time <= 0.0f && self->move.speed == 0.0f) {
            LinkVector3 position = Destination__Q214CMoveBehaviour9CMoveInfoCFRC6CActorPC6CActori(&self->move, who, target, hotPoint);
            SetPosition__6CActorFRC7vector3(who, position);
        } else {
            ChannelBehaviour* behaviour = __ct__14CMoveBehaviourFRCQ214CMoveBehaviour9CMoveInfoP6CActorP6CActori(__nw__19CGameClassAllocatorUi(0x90), &self->move, who, target, hotPoint);
            AddBehaviour__6CActorFP10CBehaviouri(who, behaviour, 1);
        }
    }
}
}

extern "C" {
extern "C" {
extern const CProperty m_MemberProperties__16CLinkEventToMove[2] = {
    {"HP", 15, 88, 0},
    {0, 0, 0, 0},
};
}

// 0x80068E1C (1636 bytes): Apply__18CVelocityLinkEventCFP6CActorP6CActorP6CActor
struct CVelocityLinkEvent : CLinkEvent {
    int who;                        // 0x2C: see SelectActor
    int target;                     // 0x30
    int kind;                       // 0x34: 0 straight, 1 an arc, 2 an arc with a time that follows from the distance
    float time;                     // 0x38
    float speed;                    // 0x3C
    int space;                      // 0x40: 0 level, 1 and 2 target
    LinkVector3 offset;             // 0x44
    unsigned int options;           // 0x50: 1 turns the actor
};
LinkVector3 UnscaledWorldPosition__6CActorCFRC7vector3(const CActor*, const LinkVector3&);
const LinkVector3& fn_800D22FC(const CActor*);                           // CActor::Velocity
LinkVector3 FindLaunchForTime__10TrajectoryFR7vector3RC7vector3ff(const LinkVector3& way, float time, float gravity); // the speed for an arc

static inline CActor* Owner(const CActor* actor) {
    return actor->associates ? __opP6CActor__Ct8safe_ptr1Z6CActor(&actor->associates->owner) : 0;
}
static inline CActor* SelectActor(int which, const CLevel* level, CActor* self, CActor* source, CActor* target) {
    CActor* actor;
    switch (which) {
    case 1:
        actor = source;
        break;
    case 2:
        actor = target;
        break;
    case 3:
        actor = self;
        break;
    case 4:
        actor = Owner(source);
        break;
    case 5:
        actor = Owner(target);
        break;
    case 6:
        actor = Player__6CLevelCFi(level, 0);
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
static inline float Length(const LinkVector3& v) { return x_sqrt__Ff(LengthSquared(v)); }
static inline float HorizontalDistance(const LinkVector3& a, const LinkVector3& b) {
    Vector way = a - b;
    return x_sqrt__Ff(way.x * way.x + way.z * way.z);
}
static inline LinkVector3& EditVelocity(CActor* actor) {
    if (!actor->physics)
        AddPhysics__6CActorFv(actor);
    return actor->physics->velocity;
}
static inline float GravityEffect(const CActor* actor) { return actor->physics ? actor->physics->gravityEffect : 0.0f; }
static inline const LinkVector3& Gravity(const CLevel* level) { return level->gravity; }

void Apply__18CVelocityLinkEventCFP6CActorP6CActorP6CActor(const CVelocityLinkEvent* self, CActor* actor, CActor* source, CActor* target) {
    CLevel* level = target->level;
    NarrateLink__5CGameFP6CActorPCce(_g_Game, target, "Velocity");
    CActor* who = SelectActor(self->who, level, actor, source, target);
    if (!who)
        return;
    CActor* to = SelectActor(self->target, level, actor, source, target);
    LinkVector3 position;
    SetVector(position, 0.0f, 0.0f, 0.0f);
    switch (self->space) {
    case 0:
        position = self->offset;
        break;
    case 1:
        if (to)
            position = UnscaledWorldPosition__6CActorCFRC7vector3(to, self->offset);
        break;
    case 2:
        if (to)
            position = UnscaledWorldPosition__6CActorCFRC7vector3(to, self->offset);
        break;
    }
    float speed = self->speed != 0.0f ? self->speed : self->time == 0.0f ? Length(fn_800D22FC(who)) : 0.0f;
    float time = self->speed == 0.0f ? self->time : 0.0f;
    if (speed < 0.001f)
        speed = 0.0f;
    if (time < 0.001f)
        time = 0.0f;
    Vector way = position - who->position;
    float length = Length(way);
    if (length <= 0.001f)
        return;
    way *= 1.0f / length;
    if (self->options & 1) {
        float angle = x_atan2__Fff(way.x, way.z) + 3.14159265f;
        EditAngles(who).y = angle;
    }
    if (speed == 0.0f && time == 0.0f) {
        LogWarning__5CGameFPCce(_g_Game, "Velocity event: speed and duration are both to small.");
        return;
    }
    if (self->kind == 0) {
        if (speed == 0.0f)
            speed = length / time;
        EditVelocity(who) = way;
        EditVelocity(who) *= speed;
    } else if (self->kind == 1) {
        float gravity = -Gravity(level).y * GravityEffect(who);
        if (gravity <= 0.0f) {
            LogWarning__5CGameFPCce(_g_Game, "Velocity event: actor has no gravity effect, can't move in parabolic arc.");
        } else if (time > 0.0f) {
            LinkVector3 velocity = FindLaunchForTime__10TrajectoryFR7vector3RC7vector3ff(position - who->position, time, gravity);
            EditVelocity(who) = velocity;
        }
    } else if (self->kind == 2) {
        float gravity = -Gravity(level).y * GravityEffect(who);
        if (gravity <= 0.0f) {
            LogWarning__5CGameFPCce(_g_Game, "Velocity event: actor has no gravity effect, can't move in parabolic arc.");
        } else if (time > 0.0f) {
            time = time * x_sqrt__Ff(HorizontalDistance(who->position, position)) * 0.2f;
            LinkVector3 velocity = FindLaunchForTime__10TrajectoryFR7vector3RC7vector3ff(position - who->position, time, gravity);
            EditVelocity(who) = velocity;
        }
    }
}
}

extern "C" {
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

// 0x80069480 (276 bytes): CLinkEventToChangeFog::Apply
class CLinkEventToChangeFog : public CLinkEvent {
    unsigned int changes;
    unsigned int flags;
    float thickness;
    float nearDistance;
    float farDistance;
    LinkColor color;

public:
    void Apply(CActor*, CActor*, CActor* target) const;
};

void SetFlags__4CFogFUi(CFogState*, unsigned int);
void SetDesiredDistances__4CFogFff(CFogState*, float nearDistance, float farDistance); // CFog::SetDesiredDistances
void SetDesiredThickness__4CFogFf(CFogState*, float thickness);                       // CFog::SetDesiredThickness
void SetDesiredColor__4CFogF5color(CFogState*, LinkColor color);                       // CFog::SetDesiredColor

// CLinkEventToChangeFog::Apply
void CLinkEventToChangeFog::Apply(CActor*, CActor*, CActor* target) const {
    CLevel* level = target->level;
    NarrateLink__5CGameFP6CActorPCce(_g_Game, target, "Fog");
    CFogState* fog = &level->fog;
    if (changes & 1) {
        SetFlags__4CFogFUi(fog, flags);
    }
    if (changes & 2) {
        SetFlags__4CFogFUi(fog, fog->flags | flags);
    }
    if (changes & 4) {
        SetFlags__4CFogFUi(fog, fog->flags & ~flags);
    }
    if (changes & 8) {
        SetDesiredDistances__4CFogFff(fog, nearDistance, fog->farDistance);
    }
    if (changes & 0x10) {
        SetDesiredDistances__4CFogFff(fog, fog->nearDistance, farDistance);
    }
    if (changes & 0x20) {
        SetDesiredThickness__4CFogFf(fog, thickness);
    }
    if (changes & 0x40) {
        SetDesiredColor__4CFogF5color(fog, color);
    }
}
}

extern "C" {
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

// 0x80069594 (372 bytes): Apply__24CLinkEventToProcessSoundCFP6CActorP6CActorP6CActor
struct CLinkEventToProcessSound : CLinkEvent {
    unsigned int categories;
    LinkVolume volume;
};

struct SoundCategoryOptions {
    int value;
    SoundCategoryOptions(int v) : value(v) {}
};

void SetCategoryValue__7CSoundsFQ27CSounds14eCategoryIndexRC13AAA_PARM_NAMEf(void* sounds, int category, const SoundCategoryOptions&, float); // CSounds::SetCategoryValue

// CLinkEventToProcessSound::Apply
void Apply__24CLinkEventToProcessSoundCFP6CActorP6CActorP6CActor(const CLinkEventToProcessSound* self, CActor*, CActor*, CActor* target) {
    if (target == 0 || self->categories == 0) {
        return;
    }
    CLevel* level = target->level;
    if (level == 0) {
        return;
    }
    float value = self->volume.Get(target);
    if (self->categories & 2) {
        SetCategoryValue__7CSoundsFQ27CSounds14eCategoryIndexRC13AAA_PARM_NAMEf(level->sounds, 1, 0, value);
    }
    if (self->categories & 4) {
        SetCategoryValue__7CSoundsFQ27CSounds14eCategoryIndexRC13AAA_PARM_NAMEf(level->sounds, 2, 0, value);
    }
    if (self->categories & 8) {
        SetCategoryValue__7CSoundsFQ27CSounds14eCategoryIndexRC13AAA_PARM_NAMEf(level->sounds, 3, 0, value);
    }
    if (self->categories & 1) {
        SetCategoryValue__7CSoundsFQ27CSounds14eCategoryIndexRC13AAA_PARM_NAMEf(level->sounds, 0, 0, value);
    }
    if (self->categories & 0x10) {
        SetCategoryValue__7CSoundsFQ27CSounds14eCategoryIndexRC13AAA_PARM_NAMEf(level->sounds, 4, 0, value);
    }
    if (self->categories & 0x20) {
        SetCategoryValue__7CSoundsFQ27CSounds14eCategoryIndexRC13AAA_PARM_NAMEf(level->sounds, 5, 0, value);
    }
}
}

extern "C" {
extern "C" {
extern const CProperty m_MemberProperties__33CLinkEventToChangeSoundProperties[4] = {
    {"Id", 4, 44, 0},
    {"Vr", 4, 48, 0},
    {"Vl", 4, 52, 0},
    {0, 0, 0, 0},
};
extern const char lbl_8025FCC0[] = "Cound not Change sound property: ID=%d; Var=%d; Val=%d (return code = %d)";
}

// 0x80069708 (348 bytes): Apply__29CLinkEventToChangeKeySequenceCFP6CActorP6CActorP6CActor
struct CLinkEventToChangeKeySequence : CLinkEvent {
    unsigned int changes;
    LinkString sequence;
};

int AddToSequence__17CActorKeySequenceFPCc(void* keys, const char*);  // CActorKeySequence::AddToSequence
void SetSequence__17CActorKeySequenceFPCc(void* keys, const char*); // CActorKeySequence::SetSequence
void AddToTriggerSequence__17CActorKeySequenceFPCc(void* keys, const char*); // CActorKeySequence::AddToTriggerSequence
void SetTriggerSequence__17CActorKeySequenceFPCc(void* keys, const char*); // CActorKeySequence::SetTriggerSequence

// CLinkEventToChangeKeySequence::Apply
void Apply__29CLinkEventToChangeKeySequenceCFP6CActorP6CActorP6CActor(const CLinkEventToChangeKeySequence* self, CActor* source, CActor*, CActor* target) {
    void* found;
    if (target->specialties.target)
        found = target->specialties->keySequence;
    else
        found = 0;
    if (found == 0) {
        LogWarning__5CGameFPCce(_g_Game, "Target of 'Key sequence' event was not set up with a key sequence.");
        return;
    }
    NarrateLink__5CGameFP6CActorPCce(_g_Game, target, "Key sequence");
    int completed = 0;
    void* keys;
    if (target->specialties.target) {
        found = target->specialties->keySequence;
        keys = found;
    } else {
        keys = 0;
    }
    if (self->changes & 2) {
        SetSequence__17CActorKeySequenceFPCc(keys, 0);
    }
    if (self->changes & 1) {
        completed = AddToSequence__17CActorKeySequenceFPCc(keys, self->sequence.data);
    }
    if (self->changes & 4) {
        SetSequence__17CActorKeySequenceFPCc(keys, self->sequence.data);
    }
    if (self->changes & 0x10) {
        SetTriggerSequence__17CActorKeySequenceFPCc(keys, 0);
    }
    if (self->changes & 8) {
        AddToTriggerSequence__17CActorKeySequenceFPCc(keys, self->sequence.data);
    }
    if (self->changes & 0x20) {
        SetTriggerSequence__17CActorKeySequenceFPCc(keys, self->sequence.data);
    }
    if (completed) {
        target->SendMessage(27, source, 0);
    }
}
}

extern "C" {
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

// 0x80069864 (360 bytes): Apply__21CVideoStreamLinkEventCFP6CActorP6CActorP6CActor
struct CVideoStreamLinkEvent : CLinkEvent {
    int action;
    LinkString fileName;
    LinkVolume volume;
};

class CStreamingFiles {
public:
    char unknown00[0x6C];
    virtual void reserved01();
    virtual int OpenStream(int stream, const char* name);
};

struct CStreamingVideoManager {
    char unknown00[0x124];
    int stream;
};

extern CStreamingVideoManager* g_pStreamingVideoManager;
int Play__22CStreamingVideoManagerFPCcf(CStreamingVideoManager*, const char* name, float volume); // CStreamingVideoManager::Play
void Stop__22CStreamingVideoManagerFv(CStreamingVideoManager*);                                // CStreamingVideoManager::Stop
void fn_80084508(CStreamingVideoManager*);
void fn_80084544(CStreamingVideoManager*);
void SetHandlerForEndOfVideoStream__6CLevelFv(CLevel*); // CLevel::SetHandlerForEndOfVideoStream

// CVideoStreamLinkEvent::Apply
void Apply__21CVideoStreamLinkEventCFP6CActorP6CActorP6CActor(const CVideoStreamLinkEvent* self, CActor*, CActor*, CActor* target) {
    NarrateLink__5CGameFP6CActorPCce(_g_Game, target, "Video");
    CStreamingVideoManager* videos = g_pStreamingVideoManager;
    if (videos == 0) {
        return;
    }
    switch (self->action) {
    case 0: {
        float volume = self->volume.Get(target);
        if (self->fileName.IsEmpty()) {
            fn_80084544(videos);
        } else {
            videos->stream = _g_Game->files->OpenStream(_g_Game->videoStream, self->fileName.data);
            if (Play__22CStreamingVideoManagerFPCcf(videos, self->fileName.data, volume)) {
                SetHandlerForEndOfVideoStream__6CLevelFv(target->level);
            } else {
                LogWarning__5CGameFPCce(_g_Game, "Could not play video: %s", self->fileName.data);
            }
        }
        break;
    }
    case 1:
        Stop__22CStreamingVideoManagerFv(videos);
        break;
    case 2:
        fn_80084508(videos);
        break;
    }
}
}

extern "C" {
extern "C" {
extern const CProperty m_MemberProperties__21CVideoStreamLinkEvent[5] = {
    {lbl_8025D5F4, 14, 44, 0},
    {"VN", 15, 48, 0},
    {lbl_8025DDEC, 13, 52, 0},
    {"Fnc", 1, 56, 0},
    {0, 0, 0, 0},
};
}

// 0x800699CC (368 bytes): Apply__20CCalculatorLinkEventCFP6CActorP6CActorP6CActor
struct CCompiledCalculation {
    char unknown00[8];
};

struct CCalculatorLinkEvent : CLinkEvent {
    CCompiledCalculation calculation;
    int input;
    unsigned int history;
    char unknown3C[4];
    int counter;
    int machineChannel;
};

void Calculate__11CCalculatorFRCQ211CCalculator20CCompiledCalculationf(CCalculator* calculator, const CCompiledCalculation*, float input); // CCalculator::Calculate
float ChannelValue__19CMachinePartFormulaFRC6CActorQ219CMachinePartFormula16InputChannelType(const CActor*, int channel);                                 // CMachinePartFormula::ChannelValue

// CCalculatorLinkEvent::Apply
void Apply__20CCalculatorLinkEventCFP6CActorP6CActorP6CActor(const CCalculatorLinkEvent* self, CActor*, CActor*, CActor* target) {
    CCalculator* calculator = target->level->calculator;
    float input;
    switch (self->input) {
    case 1: {
        unsigned int history = self->history;
        if (history == 0) {
            history = target->HistoryId();
        }
        if (history == 0) {
            input = 0.0f;
        } else {
            input = Value__10CHistoriesFUi(_g_Game->histories, history);
        }
        break;
    }
    case 2: {
        int found;
        LinkTimerCounters* counters;
        if (target->specialties.target) {
            found = reinterpret_cast<int>(target->specialties->counters);
            counters = reinterpret_cast<LinkTimerCounters*>(found);
        } else {
            counters = 0;
        }
        if (counters == 0 || (found = self->counter, !counters->Has(found))) {
            LogWarning__5CGameFPCce(_g_Game, "Calculation uses non-existent counter %i", self->counter);
            input = 0.0f;
        } else {
            input = counters->Value(found);
        }
        break;
    }
    case 3:
        input = ChannelValue__19CMachinePartFormulaFRC6CActorQ219CMachinePartFormula16InputChannelType(target, self->machineChannel);
        break;
    case 0:
        input = 0.0f;
        break;
    default:
        input = 0.0f;
        break;
    }
    Calculate__11CCalculatorFRCQ211CCalculator20CCompiledCalculationf(calculator, &self->calculation, input);
}
}

extern "C" {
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

// 0x80069B3C (288 bytes): ParseProperty__20CCalculatorLinkEventFR15CTextFileParser
int ParseProperty__12CHistoryItemFR15CTextFileParserPCcPCc(void* item, CTextFileParser*, const char* fileKey, const char* itemKey); // CHistoryItem::ParseProperty
int AddOpcodesAndConstants(CCompiledCalculation*, const char* text);

// CCalculatorLinkEvent::ParseProperty
int ParseProperty__20CCalculatorLinkEventFR15CTextFileParser(CCalculatorLinkEvent* self, CTextFileParser* parser) {
    int parsed = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, m_MemberProperties__20CCalculatorLinkEvent)) {
        parsed = 1;
    } else if (parser->IsProperty(lbl_8025D550)) {
        if (!AddOpcodesAndConstants(&self->calculation, parser->Value())) {
            LogWarning__5CGameFPCce(_g_Game, &lbl_8025FEF4[0], parser->Value());
        }
    } else if (ParseProperty__12CHistoryItemFR15CTextFileParserPCcPCc(&self->history, parser, &lbl_8025FF14[0], &lbl_8025FF18[0])) {
        parsed = 1;
    } else {
        parsed = ParseProperty__10CLinkEventFR15CTextFileParser(self, parser);
    }
    return parsed;
}
}

extern "C" {
// 0x80069C5C (176 bytes): __ct__16CWidgetLinkEventFv
struct CWidgetLinkEvent : CLinkEvent {
    LinkString text;                // 0x2C
    LinkTextId textId;              // 0x30
    float scaleX;                   // 0x38: -1 for no change
    float scaleY;                   // 0x3C
    int font;                       // 0x40
    float alpha;                    // 0x44: -1 for no change
    WidgetColor background;         // 0x48
    WidgetColor color;              // 0x4C
    WidgetColor shade;              // 0x50
    LinkString style;               // 0x54
};
extern const char __vt__16CWidgetLinkEvent[];
void* __ct__7CTextIdFv(LinkTextId*);

void* __ct__16CWidgetLinkEventFv(CWidgetLinkEvent* self) {
    __ct__10CLinkEventFv(self);
    self->vtable = __vt__16CWidgetLinkEvent;
    self->text.data = m_EmptyData__Q25x_std6string;
    __ct__7CTextIdFv(&self->textId);
    self->style.data = m_EmptyData__Q25x_std6string;
    self->scaleX = -1.0f;
    self->scaleY = -1.0f;
    self->font = 0;
    self->alpha = -1.0f;
    self->background.Set(0, 0, 0, 0);
    self->color.Set(0, 0, 0, 0);
    self->shade.Set(0, 0, 0, 0);
    return self;
}
}

extern "C" {
// 0x80069D0C (704 bytes): Apply__16CWidgetLinkEventCFP6CActorP6CActorP6CActor
void SetSprite__7CWidgetFPCc(CWidget*, const char* style);

static inline bool IsUnset(WidgetColor color) { return color.r == 0 && color.g == 0 && color.b == 0; }

void Apply__16CWidgetLinkEventCFP6CActorP6CActorP6CActor(const CWidgetLinkEvent* self, CActor*, CActor*, CActor* target) {
    CWidget* widget = AsWidget(target);
    if (!widget) {
        LogWarning__5CGameFPCce(_g_Game, "Target of widget event was not a widget");
        return;
    }
    NarrateLink__5CGameFP6CActorPCce(_g_Game, target, "Widget");
    if (!self->text.IsEmpty())
        __as__Q25x_std6stringFRCQ25x_std6string(&widget->text, self->text);
    if (self->textId.file)
        widget->textId = self->textId;
    if (self->scaleX >= 0.0f) {
        WidgetScale* scale = &widget->textScale;
        scale->Set(self->scaleX, scale->y);
    }
    if (self->scaleY >= 0.0f)
        widget->textScale.Set(widget->textScale.x, self->scaleY);
    if (self->font)
        widget->font = self->font;
    if (!IsUnset(self->color))
        widget->color = self->color;
    if (!IsUnset(self->shade))
        widget->shade = self->shade;
    if (self->alpha >= 0.0f) {
        WidgetColor color = widget->background;
        color.a = static_cast<int>(self->alpha * 255.999f);
        widget->background = color;
    }
    if (!IsUnset(self->background)) {
        WidgetColor color = widget->background;
        color.r = self->background.r;
        color.g = self->background.g;
        color.b = self->background.b;
        widget->background = color;
    }
    if (!self->style.IsEmpty()) {
        NarrateLink__5CGameFP6CActorPCce(_g_Game, target, "Widget: use %s", self->style.data);
        if (x_stricmp__FPCcT0(self->style.data, "None") == 0)
            SetSprite__7CWidgetFPCc(widget, 0);
        else
            SetSprite__7CWidgetFPCc(widget, self->style.data);
    }
}
}

extern "C" {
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

// 0x80069FCC (820 bytes): ParseProperty__16CWidgetLinkEventFR15CTextFileParser
void TranslateEscapeSequences__7CTextIdFRQ25x_std6string(LinkString*);
int ParseProperty__7CTextIdFR15CTextFileParserPCcPCc(LinkTextId*, CTextFileParser*, const char* fileKey, const char* itemKey);
int Add__6CFontsFPCc(void* fonts, const char* name);

// A color in one word, red in the low byte.
struct PackedColor : WidgetColor {
    PackedColor(unsigned int value) {
        unsigned char a_ = value >> 24, b_ = value >> 16, g_ = value >> 8, r_ = value;
        a = a_;
        b = b_;
        g = g_;
        r = r_;
    }
};
static inline void ReadColor(CTextFileParser* parser, WidgetColor& color) {
    unsigned int packed;
    color.Set(0, 0, 0, 0);
    parser->GetColor(&packed);
    color = PackedColor(packed);
}

// CWidgetLinkEvent::ParseProperty
int ParseProperty__16CWidgetLinkEventFR15CTextFileParser(CWidgetLinkEvent* self, CTextFileParser* parser) {
    int parsed = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, m_MemberProperties__16CWidgetLinkEvent)) {
        parsed = 1;
        if (parser->IsProperty("w_t"))
            TranslateEscapeSequences__7CTextIdFRQ25x_std6string(&self->text);
    } else if (ParseProperty__7CTextIdFR15CTextFileParserPCcPCc(&self->textId, parser, &lbl_8025FFF4[0], &lbl_8025FFFC[0])) {
        parsed = 1;
    } else if (parser->IsProperty("w_fon")) {
        self->font = Add__6CFontsFPCc(_g_Game->fonts, parser->Value());
    } else if (parser->IsProperty("w_fc")) {
        ReadColor(parser, self->color);
        parsed = 1;
        if (!IsUnset(self->color))
            self->color.a = 255;
    } else if (parser->IsProperty("w_fbc")) {
        ReadColor(parser, self->shade);
        parsed = 1;
        if (!IsUnset(self->color))
            self->shade.a = 255;
    } else if (parser->IsProperty("w_bc")) {
        ReadColor(parser, self->background);
        parsed = 1;
    } else {
        parsed = ParseProperty__10CLinkEventFR15CTextFileParser(self, parser);
    }
    return parsed;
}
}

extern "C" {
// 0x8006A300 (892 bytes): Apply__20CMemoryUnitLinkEventCFP6CActorP6CActorP6CActor
struct CMemoryUnitLinkEvent : CLinkEvent {
    int source;                     // 0x2C: 0 the unit below, 1 the value of a history
    int action;                     // 0x30
    int unit;                       // 0x34
    unsigned int history;           // 0x38: 0 for the one of the target
    char unknown3C[4];
    LinkString name;                // 0x40
};
struct SavedGameInfo {
    char unknown00[0x2C];
};
struct RequestString : LinkString {
    RequestString() { data = m_EmptyData__Q25x_std6string; }
};
struct CMemoryUnitRequest {
    int kind;                       // 0x00
    int slot;                       // 0x04
    int unit;                       // 0x08
    void* data;                     // 0x0C
    RequestString path;             // 0x10
    int unknown14;                  // 0x14
    RequestString name;             // 0x18
    int action;                     // 0x1C
    int error;                      // 0x20
    SavedGameInfo games[4];         // 0x24
    int unknownD4, unknownD8, unknownDC, unknownE0, unknownE4;

    CMemoryUnitRequest() {
        unit = 0;
        kind = 0;
        slot = 0;
        data = 0;
        clear__Q25x_std6stringFv(&path);
        unknown14 = 0;
        clear__Q25x_std6stringFv(&name);
        error = 24;
        action = 0;
        unknownD4 = 0;
        unknownD8 = 0;
        unknownDC = 0;
        unknownE0 = 0;
        unknownE4 = 0;
    }
    ~CMemoryUnitRequest() {
        Release(name);
        Release(path);
    }
};
// What the callback needs.
struct MemoryUnitCall {
    CLevel* level;
    int action;

    MemoryUnitCall() {
        level = 0;
        action = 0;
    }
};
struct LinkMemoryUnits {
    char unknown000[0x128];
    int isReady;                    // 0x128
};
typedef void (*MemoryUnitCallback)(CMemoryUnitRequest*, MemoryUnitCall*);
int SaveData__18CMemoryUnitManagerFR15CMemoryUnitDataPFR15CMemoryUnitDataPCv_vPCv(void* units, const CMemoryUnitRequest*, MemoryUnitCallback, MemoryUnitCall*);
int LoadData__18CMemoryUnitManagerFR15CMemoryUnitDataPFR15CMemoryUnitDataPCv_vPCv(void* units, const CMemoryUnitRequest*, MemoryUnitCallback, MemoryUnitCall*);
int DeleteData__18CMemoryUnitManagerFR15CMemoryUnitDataPFR15CMemoryUnitDataPCv_vPCv(void* units, const CMemoryUnitRequest*, MemoryUnitCallback, MemoryUnitCall*);
int CheckAvailableSpace__18CMemoryUnitManagerFR15CMemoryUnitDataPFR15CMemoryUnitDataPCv_vPCv(void* units, const CMemoryUnitRequest*, MemoryUnitCallback, MemoryUnitCall*);
int FormatUnit__18CMemoryUnitManagerFR15CMemoryUnitDataPFR15CMemoryUnitDataPCv_vPCv(void* units, const CMemoryUnitRequest*, MemoryUnitCallback, MemoryUnitCall*);
int fn_80085B8C(void* units, const CMemoryUnitRequest*, MemoryUnitCallback, MemoryUnitCall*);
int fn_80085C68(void* units, const CMemoryUnitRequest*, MemoryUnitCallback, MemoryUnitCall*);
int fn_80085D00(void* units, const CMemoryUnitRequest*, MemoryUnitCallback, MemoryUnitCall*);
void MemoryUnitCallback__20CMemoryUnitLinkEventFR15CMemoryUnitDataPCv(CMemoryUnitRequest*, MemoryUnitCall*);

void Apply__20CMemoryUnitLinkEventCFP6CActorP6CActorP6CActor(const CMemoryUnitLinkEvent* self, CActor*, CActor*, CActor* target) {
    if (reinterpret_cast<const LinkMemoryUnits*>(_g_Game->memoryUnits)->isReady) {
        int unit = 0;
        switch (self->source) {
        case 0:
            unit = self->unit;
            break;
        case 1: {
            unsigned int history = self->history;
            if (!history)
                history = target->HistoryId();
            unit = Value__10CHistoriesFUi(_g_Game->histories, history);
            break;
        }
        }
        CMemoryUnitRequest request;
        request.unit = unit;
        __as__Q25x_std6stringFRCQ25x_std6string(&request.name, self->name);
        switch (self->action) {
        case 0: request.action = 1; break;
        case 1: request.action = 2; break;
        case 2: request.action = 3; break;
        case 3: request.action = 5; break;
        case 4: request.action = 4; break;
        case 5: request.action = 6; break;
        case 6: request.action = 7; break;
        case 7: request.action = 8; break;
        }
        _g_Game->MemoryUnitStarted(&request);
        MemoryUnitCall* call = new MemoryUnitCall;
        call->level = target ? target->level : 0;
        call->action = self->action;
        switch (self->action) {
        case 0: SaveData__18CMemoryUnitManagerFR15CMemoryUnitDataPFR15CMemoryUnitDataPCv_vPCv(_g_Game->memoryUnits, &request, MemoryUnitCallback__20CMemoryUnitLinkEventFR15CMemoryUnitDataPCv, call); break;
        case 1: LoadData__18CMemoryUnitManagerFR15CMemoryUnitDataPFR15CMemoryUnitDataPCv_vPCv(_g_Game->memoryUnits, &request, MemoryUnitCallback__20CMemoryUnitLinkEventFR15CMemoryUnitDataPCv, call); break;
        case 2: DeleteData__18CMemoryUnitManagerFR15CMemoryUnitDataPFR15CMemoryUnitDataPCv_vPCv(_g_Game->memoryUnits, &request, MemoryUnitCallback__20CMemoryUnitLinkEventFR15CMemoryUnitDataPCv, call); break;
        case 3: CheckAvailableSpace__18CMemoryUnitManagerFR15CMemoryUnitDataPFR15CMemoryUnitDataPCv_vPCv(_g_Game->memoryUnits, &request, MemoryUnitCallback__20CMemoryUnitLinkEventFR15CMemoryUnitDataPCv, call); break;
        case 4: FormatUnit__18CMemoryUnitManagerFR15CMemoryUnitDataPFR15CMemoryUnitDataPCv_vPCv(_g_Game->memoryUnits, &request, MemoryUnitCallback__20CMemoryUnitLinkEventFR15CMemoryUnitDataPCv, call); break;
        case 5: fn_80085B8C(_g_Game->memoryUnits, &request, MemoryUnitCallback__20CMemoryUnitLinkEventFR15CMemoryUnitDataPCv, call); break;
        case 6: fn_80085C68(_g_Game->memoryUnits, &request, MemoryUnitCallback__20CMemoryUnitLinkEventFR15CMemoryUnitDataPCv, call); break;
        case 7: fn_80085D00(_g_Game->memoryUnits, &request, MemoryUnitCallback__20CMemoryUnitLinkEventFR15CMemoryUnitDataPCv, call); break;
        default: delete call; break;
        }
    }
}
}

extern "C" {
// 0x8006A67C (520 bytes): MemoryUnitCallback__20CMemoryUnitLinkEventFR15CMemoryUnitDataPCv
// What the actors get when a memory unit is done: one bit for the action and one for the error.
struct MemoryUnitMessage {
    int action;
    int error;
};
void __pp__Q210CActorTree18CConstDeepIteratorFv(CActor**);

// Walks over all actors of a level, children included.
struct ConstDeepIterator {
    CActor* actor;

    ConstDeepIterator(const LinkActorTree* actors) : actor(actors->First()) {}
    bool HasMore() const {
        bool more = true;
        if (!actor)
            more = false;
        return more;
    }
    void operator++() { __pp__Q210CActorTree18CConstDeepIteratorFv(&actor); }
    CActor* operator->() const { return actor; }
};

void MemoryUnitCallback__20CMemoryUnitLinkEventFR15CMemoryUnitDataPCv(CMemoryUnitRequest* request, MemoryUnitCall* call) {
    int error = 1 << (request->error + 2);
    int action = 1 << call->action;
    bool send = true;
    NarrateLink__5CGameFP6CActorPCce(_g_Game, 0, "MemoryUnit: Action:%d  ErrorCode:%d", call->action, request->error);
    switch (call->action) {
    case 0:
        _g_Game->MemoryUnitAction0Done(request);
        break;
    case 1:
        if (request->error == 0)
            _g_Game->MemoryUnitAction1Done(request);
        else
            _g_Game->MemoryUnitAction1Failed(request);
        break;
    case 2:
        _g_Game->MemoryUnitAction2Done(request);
        break;
    case 3:
        _g_Game->MemoryUnitAction3Done(request);
        break;
    case 4:
        _g_Game->MemoryUnitAction4Done(request);
        break;
    case 5:
        _g_Game->MemoryUnitAction5Done(request);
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
        for (ConstDeepIterator it(call->level->actors); it.HasMore(); ++it)
            it->SendMessage(29, 0, &message);
    }
    __builtin_delete(call);
}
}

extern "C" {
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

// 0x8006A884 (524 bytes): Apply__25CLinkEventLightningStrikeCFP6CActorP6CActorP6CActor
struct CLightningLinkEvent : CLinkEvent {
    LinkString sourceHotPoint;      // 0x2C
    LinkString targetHotPoint;      // 0x30
    LinkString swoosh;              // 0x34
    float waveHeight;               // 0x38
    float spread;                   // 0x3C: in degrees
    float length;                   // 0x40
    float lengthSpread;             // 0x44
    int minSteps;                   // 0x48
    int lifetime;                   // 0x4C
    int minLifetime, maxLifetime;   // 0x50
    int minNodes, maxNodes;         // 0x58
    int spawnBranches;              // 0x60
    int start;                      // 0x64: 0 stops it
};
struct LightningBranch {
    char unknown00[0x28];
    int lifetime;                   // 0x28
};
class CLightning : public CActor {
public:
    char unknown264[4];
    LinkString swooshName;          // 0x268
    char branches[0x14];            // 0x26C
    LinkSafePointer from;           // 0x280
    LinkSafePointer to;             // 0x28C
    int fromHotPoint;               // 0x298
    int toHotPoint;                 // 0x29C
    char unknown2A0[0x18];
    float waveHeight;               // 0x2B8
    float spread;                   // 0x2BC
    float length;                   // 0x2C0
    float lengthSpread;             // 0x2C4
    int minSteps;                   // 0x2C8
    char unknown2CC[0x14];
    int spawnBranches;              // 0x2E0

    void SetLifetime(int lifetime);
};
struct LightningNode {
    LightningNode* next;
    LightningNode* previous;
    CLightning* value;
};
struct LightningIterator {
    LightningNode* node;

    bool operator!=(const LightningIterator& other) const { return node != other.node; }
    CLightning* operator*() const { return node->value; }
    void operator++() { node = node->next; }
};
extern char lbl_8030A060[];                                              // CLightning::instances
void begin__Q25x_std54list_P10CLightning_Q25x_std24allocator_P10CLightning__Fv(LightningIterator*, ...);                               // x_std::list::begin
void end__Q25x_std54list_P10CLightning_Q25x_std24allocator_P10CLightning__Fv(LightningIterator*, ...);                               // x_std::list::end
CLightning* Make__10CLightningFPCcPCcPCc(const char* name, const char* type, const char* tag);
void SetActors__10CLightningFP6CActorP6CActor(CLightning*, CActor* from, CActor* to);                 // CLightning::SetActors
void SetSpawnedBranchLifetimeRange__10CLightningFii(CLightning*, int low, int high);                        // CLightning::SetSpawnedBranchLifetimeRange
void CLightning_SetSpawnedBranchNumSegmentRange(CLightning*, int low, int high);
LightningBranch* front__Q25x_std72list_Q210CLightning7CBranch_Q25x_std33allocator_Q210CLightning7CBranch__Fv(void* branches);                          // x_std::list::front
void SpawnActor__6CLevelFP6CActorP6CActor(CLevel*, CActor*, CActor*);

inline void CLightning::SetLifetime(int lifetime) { front__Q25x_std72list_Q210CLightning7CBranch_Q25x_std33allocator_Q210CLightning7CBranch__Fv(branches)->lifetime = lifetime; }

void Apply__25CLinkEventLightningStrikeCFP6CActorP6CActorP6CActor(const CLightningLinkEvent* self, CActor*, CActor* source, CActor* target) {
    if (source && target) {
        if (!self->start) {
            LightningIterator it, end;
            char* instances = lbl_8030A060;
            begin__Q25x_std54list_P10CLightning_Q25x_std24allocator_P10CLightning__Fv(&it, instances);
            end__Q25x_std54list_P10CLightning_Q25x_std24allocator_P10CLightning__Fv(&end, instances);
            while (it != end) {
                CLightning* lightning = *it;
                if (target == __opP6CActor__Ct8safe_ptr1Z6CActor(&lightning->from)) {
                    LightningIterator next = it;
                    ++next;
                    lightning->Remove();
                    it = next;
                } else {
                    ++it;
                }
            }
        } else {
            NarrateLink__5CGameFP6CActorPCce(_g_Game, target, "Lightning from %s to %s", source->name, target->name);
            int fromHotPoint = -1;
            int toHotPoint = -1;
            if (!self->sourceHotPoint.IsEmpty() && source->typeInfo)
                fromHotPoint = FindHotPointIndex__14CActorTypeInfoCFPCc(source->typeInfo, self->sourceHotPoint.data);
            if (!self->targetHotPoint.IsEmpty() && target->typeInfo)
                toHotPoint = FindHotPointIndex__14CActorTypeInfoCFPCc(target->typeInfo, self->targetHotPoint.data);
            CLightning* lightning = Make__10CLightningFPCcPCcPCc("Lightning", "Lightning", 0);
            SetActors__10CLightningFP6CActorP6CActor(lightning, source, target);
            lightning->fromHotPoint = fromHotPoint;
            lightning->toHotPoint = toHotPoint;
            __as__Q25x_std6stringFRCQ25x_std6string(&lightning->swooshName, self->swoosh);
            lightning->waveHeight = self->waveHeight;
            lightning->spread = x_sin__Ff(self->spread * 0.017453293f);
            lightning->length = self->length;
            lightning->lengthSpread = self->lengthSpread;
            lightning->minSteps = self->minSteps;
            lightning->SetLifetime(self->lifetime);
            SetSpawnedBranchLifetimeRange__10CLightningFii(lightning, self->minLifetime, self->maxLifetime);
            CLightning_SetSpawnedBranchNumSegmentRange(lightning, self->minNodes, self->maxNodes);
            lightning->spawnBranches = self->spawnBranches;
            SpawnActor__6CLevelFP6CActorP6CActor(source->level, lightning, 0);
        }
    }
}
}

extern "C" {
extern "C" {
extern const char lbl_80260290[] = "Language: %s";
extern const CProperty m_MemberProperties__18CLanguageLinkEvent[3] = {
    {lbl_8025D5F4, 4, 44, 0},
    {lbl_8025EE44, 14, 48, 0},
    {0, 0, 0, 0},
};
}

// 0x8006AA90 (312 bytes): CInstanceValueLinkEvent::Apply
struct CInstanceValueEvent : CLinkEvent {
    int action;                     // 0x2C: 1 set, 2 add, 3 toggle, 4 nothing, 5 reset all
    int value;                      // 0x30
};
int FindValue__20CActorInstanceValuesCFRC6CActor(void* values, const CActor*);                            // CActorInstanceValues::Value
void CActorInstanceValues_SetValue(void* values, const CActor*, unsigned char value);
void CActorInstanceValues_ResetValues(void* values);

void CInstanceValueLinkEvent_Apply(const CInstanceValueEvent* self, CActor*, CActor*, CActor* target) {
    void* values = _g_Game->instanceValues;
    int value = FindValue__20CActorInstanceValuesCFRC6CActor(values, target);
    switch (self->action) {
    case 1:
        NarrateLink__5CGameFP6CActorPCce(_g_Game, target, "Instance value: set to %i", self->value);
        CActorInstanceValues_SetValue(values, target, self->value);
        break;
    case 2:
        NarrateLink__5CGameFP6CActorPCce(_g_Game, target, "Instance value: add %i", self->value);
        CActorInstanceValues_SetValue(values, target, value + self->value);
        break;
    case 3:
        NarrateLink__5CGameFP6CActorPCce(_g_Game, target, "Instance value: toggle");
        CActorInstanceValues_SetValue(values, target, !value);
        break;
    case 4:
        break;
    case 5:
        NarrateLink__5CGameFP6CActorPCce(_g_Game, target, "Instance values: reset all");
        CActorInstanceValues_ResetValues(values);
        break;
    }
}
}

extern "C" {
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

// 0x8006ABC8 (508 bytes): ParseProperty__25CLinkEventMorphExpressionFR15CTextFileParser
struct CMorphLinkEvent : CLinkEvent {
    int isPrepared;                 // 0x2C: the index is known and the times are in seconds
    LinkString morph;               // 0x30
    int index;                      // 0x34
    int mode;                       // 0x38
    int unknown3C;                  // 0x3C
    float times[3];                 // 0x40: in frames, later in seconds
};
extern const char lbl_8025D5F4[];
extern const char lbl_8025DE68[];

// CMorphLinkEvent::ParseProperty
int ParseProperty__25CLinkEventMorphExpressionFR15CTextFileParser(CMorphLinkEvent* self, CTextFileParser* parser) {
    int parsed = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, m_MemberProperties__25CLinkEventMorphExpression)) {
        parsed = 1;
    } else {
        int mode = 0;
        int frames;
        if (parser->GetInteger("P", &mode)) {
            switch (mode) {
            case 0:
                self->mode = 0;
                break;
            case 1:
                self->mode = 1;
                break;
            case 2:
                self->mode = 2;
                break;
            case 3:
                self->mode = 3;
                break;
            case 4:
                self->mode = 4;
                break;
            default:
                self->mode = 1;
                break;
            }
            parsed = 1;
        } else if (parser->GetInteger(lbl_8025D5F4, &frames)) {
            self->times[0] = frames;
        } else if (parser->GetInteger(lbl_8025DE68, &frames)) {
            self->times[1] = frames;
        } else if (parser->GetInteger("R", &frames)) {
            self->times[2] = frames;
        } else {
            parsed = ParseProperty__10CLinkEventFR15CTextFileParser(self, parser);
        }
    }
    return parsed;
}
}

extern "C" {
extern const float lbl_80260620;   // 1
// 0x8006ADC4 (484 bytes): Apply__25CLinkEventMorphExpressionCFP6CActorP6CActorP6CActor
int GetMorphIndex__6CActorCFPCc(const CActor*, const char* morph);                       // the index of a morph, or -1
int PlayMorph__6CActorFRC20CMorphExpressionData(CActor*, const int* morph);
CMesh* Mesh__6CActorCFv(const CActor*);

void Apply__25CLinkEventMorphExpressionCFP6CActorP6CActorP6CActor(CMorphLinkEvent* self, CActor*, CActor*, CActor* target) {
    if (target) {
        if (self->isPrepared) {
            if (!PlayMorph__6CActorFRC20CMorphExpressionData(target, &self->index))
                LogWarning__5CGameFPCce(_g_Game, "Attempted to change morph expression on Actor: '%s' to Mode: '%s' (index '%d'), but it failed.",
                                        target->name, self->morph.data, self->index);
        } else {
            int index = GetMorphIndex__6CActorCFPCc(target, self->morph.data);
            if (index != -1) {
                self->index = index;
                int sampleRate = 30;
                if (Mesh__6CActorCFv(target)) {
                    sampleRate = Mesh__6CActorCFv(target)->MorphSampleRate(index);
                    if (sampleRate <= 0) {
                        sampleRate = 30;
                        LogWarning__5CGameFPCce(_g_Game, "Attempted to change morph expression on an Actor with an invalid sample rate: '%s' to Mode: '%s'; SampleRate: %d.",
                                                target->name, self->morph.data, sampleRate);
                    }
                } else {
                    LogWarning__5CGameFPCce(_g_Game, "Attempted to change morph expression on an Actor without a mesh: '%s' to Mode: '%s'.",
                                            target->name, self->morph.data);
                }
                float seconds = lbl_80260620 / sampleRate;
                self->times[0] *= seconds;
                self->times[1] *= seconds;
                self->times[2] *= seconds;
                self->isPrepared = 1;
                if (!PlayMorph__6CActorFRC20CMorphExpressionData(target, &self->index))
                    LogWarning__5CGameFPCce(_g_Game, "Attempted to change morph expression on Actor: '%s' to Mode: '%s', but it failed.",
                                            target->name, self->morph.data);
            } else {
                LogWarning__5CGameFPCce(_g_Game, "Attempted to find morph expression on Actor: '%s' for Mode: '%s', but it failed.",
                                        target->name, self->morph.data);
            }
        }
    } else {
        LogWarning__5CGameFPCce(_g_Game, "Attempted to change morph expression without a valid Target (morph mode name == '%s'",
                                self->morph.data);
    }
}
}
