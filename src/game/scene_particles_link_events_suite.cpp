// Vexx (GJXP51): scene_particles_link_events_suite
// Range: 0x80063790 - 0x8006AFA8 (30744 bytes, 44 functions). An empty body is a stub: that function is not written yet.
#include "game/particles_tail_types.hpp"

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
};

struct LinkColorValue {
    unsigned char r, g, b, a;
    LinkColorValue(int r_, int g_, int b_, int a_) {
        r = r_;
        g = g_;
        b = b_;
        a = a_;
    }
};

// Draws lines in debug builds.
struct DebugLines {
    int enabled;
    int unknown04;
    int ready;

    bool IsOn() const { return ready && enabled; }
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
    char unknown04C[0x7C];
    LinkVector3 startPosition;      // 0x0C8
    char unknown0D4[0xC];
    LinkVector3 startAngles;        // 0x0E0
    char unknown0EC[0xD8];
    virtual void reserved01(); virtual void reserved02(); virtual void reserved03(); virtual void reserved04();
    virtual void reserved05(); virtual void reserved06(); virtual void reserved07(); virtual void reserved08();
    virtual void reserved09(); virtual void reserved10(); virtual void reserved11(); virtual void reserved12();
    virtual void reserved13(); virtual void reserved14(); virtual void reserved15(); virtual void reserved16();
    virtual CActor* Owner();

    LinkVector3 Position() const { return position; }
};

// What hurts an actor.
class CDamageInfo {
public:
    float damage;
    int types;
    char unknown08[8];
    void* camera;                   // 0x10
    char unknown14[4];

    CDamageInfo(float damage, int types, CActor* source, CParticle* particle);
};

extern "C" {
extern CGame* _g_Game;
extern char* m_EmptyData__Q25x_std6string;
extern int lbl_803078F4[2];
extern DebugLines lbl_8030A908;
extern const LinkVector3 m_ZeroVector__6CActor;

void* __nw__FUi(unsigned int);
void __builtin_delete(void*);
void* __nw__19CGameClassAllocatorUi(unsigned int size);
void Delete__Q25x_std6stringFv(LinkString*);
void clear__Q25x_std6stringFv(LinkString*);
void __as__Q25x_std6stringFRCQ25x_std6string(LinkString*, const LinkString&);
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
int fn_800588B4(void* event, CTextFileParser*);                          // CLinkEvent::ParseProperty
void fn_80059CCC(void* event);                                           // CLinkEvent::CLinkEvent
const char* CActor_IdText(const CActor*);
const char* CShadowManager_IsCollectingShadows(CGame*);
CLevel* FindLevelByFileName__5CGameCFPCc(const CGame*, const char*);
int FindHotPointIndex__14CActorTypeInfoCFPCc(const void*, const char*);
LinkVector3 BuildAngles__15CSchizoRotationFRC10quaternion(const float* quaternion);
LinkVector3 UnscaledWorldDirection__6CActorCFRC7vector3(const CActor*, const LinkVector3&);
LinkVector3 UnscaledLocalDirection__6CActorCFRC7vector3(const CActor*, const LinkVector3&);
LinkVector3 WorldDirection__6CActorCFRC7vector3(const CActor*, const LinkVector3&);
void AddPhysics__6CActorFv(CActor*);
int fn_8004671C(void* histories, unsigned int id);                                        // CHistories::Value
CLevel* Level__9CParticle(const CParticle*);
CActor* __opP6CActor__Ct8safe_ptr1Z6CActor(const void*);
void link__t8safe_ptr1Z6CActorP6CActor(void* pointer, CActor*);
void fn_802256C0(CActor**);                                              // CActorTree::CDeepIterator::operator++
}

#define THE_GAME _g_Game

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
int dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(
    const CActorDynamicType*, const CActorDynamicType*);
}
inline bool IsOfType(const CActor* actor, const CActorDynamicType* wanted) {
    bool result = false;
    const CActorDynamicType* type = actor->DynamicType();
    if (wanted == type ||
        (type && dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(
                     wanted, type->parent)))
        result = true;
    return result;
}

// Replaces the name "<finger>" by the level that was chosen before.
inline const char* LevelName(const char* text) {
    const char* name = text;
    if (x_stricmp__FPCcT0(name, "<finger>") == 0) {
        name = CShadowManager_IsCollectingShadows(_g_Game);
        if (!*name)
            LogWarning__5CGameFPCce(_g_Game, "Special level name %s was specified but there was no fingered level.", "<finger>");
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
void fn_80102740(AttachOptions*);
void fn_8010C30C(CActor*, CActor*, int sourceHotPoint, int targetHotPoint, int mode, const AttachOptions*);
CActor* fn_800D25C0(CActor*);                                            // the parent
int fn_800D4E6C(CActor* parent, CActor*);
void fn_800CD5C8(CActor*, int);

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
            fn_80102740(&options);
            fn_8010C30C(source, target, sourceIndex, targetIndex, mode, &options);
        }
        break;
    }
    case 1:
        NarrateLink__5CGameFP6CActorPCce(_g_Game, target, "Detach");
        if (target) {
            CActor* parent = fn_800D25C0(target);
            if (parent && fn_800D4E6C(parent, target))
                fn_800CD5C8(target, 0);
        }
        break;
    case 2:
    case 3:
        break;
    }
}
}

extern "C" {
// 0x80063A08 (552 bytes): fn_80063A08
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
ChannelBehaviour* fn_8010163C(void* memory, const CChannelChange*);
void AddBehaviour__6CActorFP10CBehaviouri(CActor*, ChannelBehaviour*, int);
void fn_8010831C(CActor*, int channel, float value);
void fn_80108FE8(CActor*, int channel, float value);
void fn_8010A25C(CActor*, int channel, float value, float minimum, float maximum);
float fn_80102B1C(const CActor*, int channel);

static inline float FromCalculator(const CLevel* level, float value, int channel) {
    if (channel)
        value *= level->calculator->Channel(channel);
    return value;
}

void fn_80063A08(const CChannelLinkEvent* self, CActor*, CActor*, CActor* target) {
    CLevel* level = target->level;
    float value = FromCalculator(level, self->change.value + (self->random != 0.0f ? x_frand__Fff(-self->random, self->random) : 0.0f), self->calculatorChannel);
    NarrateLink__5CGameFP6CActorPCce(_g_Game, target, "Channel change");
    if (!target)
        return;
    if (self->change.duration != 0.0f) {
        ChannelBehaviour* behaviour = fn_8010163C(__nw__19CGameClassAllocatorUi(sizeof(ChannelBehaviour)), &self->change);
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
        fn_8010831C(target, self->change.channel, limited);
        break;
    }
    case 1:
        if (self->change.minimum < self->change.maximum)
            fn_8010A25C(target, self->change.channel, value * scale, self->change.minimum, self->change.maximum);
        else
            fn_80108FE8(target, self->change.channel, value * scale);
        break;
    case 2: {
        float current = fn_80102B1C(target, self->change.channel);
        if (self->change.minimum < self->change.maximum)
            current = Clamp(current * value * scale, self->change.minimum, self->change.maximum);
        else
            current = current * value;
        fn_8010831C(target, self->change.channel, current);
        break;
    }
    }
}
}

extern "C" {
// 0x80063C30 (304 bytes): fn_80063C30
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
void fn_80063FB8(const CSpawnLinkEvent*, LinkVector3& angles, const CActor* source, const CActor* target);
void fn_80063D60(const CSpawnLinkEvent*, LinkVector3& velocity, const CActor* source, const CActor* target, const CActor* spawned);

// Turns a new actor and gives it its first velocity.
void fn_80063C30(const CSpawnLinkEvent* self, CActor* spawned, CActor* source, CActor* target) {
    {
        Vector angles(0.0f, 0.0f, 0.0f);
        fn_80063FB8(self, angles, source, target);
        EditAngles(spawned) = angles;
    }
    Vector velocity(0.0f, 0.0f, 0.0f);
    fn_80063D60(self, velocity, source, target, spawned);
    if (!spawned->physics)
        AddPhysics__6CActorFv(spawned);
    spawned->physics->velocity += velocity;
}
}

extern "C" {
// 0x80063D60 (600 bytes): fn_80063D60

void fn_80063D60(const CSpawnLinkEvent* self, LinkVector3& velocity, const CActor* source, const CActor* target,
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
// 0x80063FB8 (460 bytes): fn_80063FB8
void fn_80063FB8(const CSpawnLinkEvent* self, LinkVector3& angles, const CActor* source, const CActor* target) {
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
// 0x80064184 (844 bytes): fn_80064184
struct ActorHotPoint {
    char unknown00[8];
    int bone;                       // 0x08
    LinkVector3 offset;             // 0x0C
};
struct ActorAssociates {
    char unknown00[0x30];
    char spawned[4];                // 0x30: a safe_ptr<CActor>
};
int fn_800DBE84(const void* typeInfo);                                   // whether the type has hot points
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
void fn_80064184(const CSpawnLinkEvent* self, CActor*, CActor* source, CActor* target) {
    CActor* place = target ? target : source;
    const char* name = SpawnedName(target, self->actor.data);
    if (!name || !*name)
        return;
    CLevel* level = place->level;
    LinkVector3 position = place->position;
    if (self->hotPoint >= 0 && fn_800DBE84(source->typeInfo)) {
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
        fn_80063C30(self, spawned, source, target);
        target->ActorSpawned(spawned);
        NarrateLink__5CGameFP6CActorPCce(_g_Game, target, "Actor spawn: %s", name);
    } else {
        link__t8safe_ptr1Z6CActorP6CActor(AddAssociatesIntermediate(target)->spawned, 0);
        LogWarning__5CGameFPCce(_g_Game, "Could not spawn actor %s", self->actor.data);
    }
}
}

extern "C" {
// 0x800644D0 (676 bytes): fn_800644D0
const void* fn_8009F55C(const CParticle*);
int fn_8009D2F8(const CParticle*, LinkVector3* normal);

static inline void SetAngles(CActor* actor, float x, float y, float z) {
    LinkVector3& angles = EditAngles(actor);
    angles.x = x;
    angles.y = y;
    angles.z = z;
}

// The spawn event for a particle
void fn_800644D0(const CSpawnLinkEvent* self, CParticle* particle) {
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
        position = self->offset;
        break;
    }
    CActor* spawned = SpawnActor__6CLevelFPCvPCcPCcRC7vector3P6CActor(level, fn_8009F55C(particle), nickname, name, position, 0);
    if (spawned) {
        fn_80063C30(self, spawned, 0, 0);
        if (self->options & 2) {
            LinkVector3 normal;
            if (fn_8009D2F8(particle, &normal)) {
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
// 0x80064774 (172 bytes): fn_80064774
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
extern const char lbl_802A9698[];

static inline void SetVector(LinkVector3& v, float x, float y, float z) {
    v.x = x;
    v.y = y;
    v.z = z;
}

static inline void Clear(LinkVector3& v) { v.x = v.y = v.z = 0.0f; }
void* fn_80064774(void* memory) {
    CParticleSpawnLinkEvent* self = static_cast<CParticleSpawnLinkEvent*>(memory);
    fn_80059CCC(self);
    char* empty = m_EmptyData__Q25x_std6string;
    self->vtable = lbl_802A9698;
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
// 0x80064820 (724 bytes): fn_80064820
void fn_80053ACC(void* particles, const void* type, const char* name, const LinkVector3* position);
CParticle* SpawnParticle__6CActorFPCcQ26CActor24ParticleRelationshipTypeiiiiRC7vector3RC7radian3iUi(
    CActor*, const char* name, int relationship, int, int, int, int, const LinkVector3& offset, const LinkVector3& angles, int hotPoint,
    unsigned int);
void fn_8008DB54(CParticle*, const LinkVector3& position, const LinkVector3& angles, float scale);
void fn_8009AB04(CParticle*, const LinkVector3& position, const LinkVector3& angles, float scale);
void fn_8008DB00(CParticle*, const LinkVector3& velocity);
void CParticle_AddVelocity(CParticle*, const LinkVector3& velocity);

// The particle event
void fn_80064820(CParticleSpawnLinkEvent* self, CActor*, CActor* source, CActor* target) {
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
        fn_80053ACC(level->particles, SpawnedType(target), self->particle.data, &position);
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
                    fn_8008DB54(particle, source->position, Angles(source), source->scaleFactor);
                else
                    fn_8009AB04(particle, source->position, Angles(source), source->scaleFactor);
            }
            if (self->addSourceVelocity) {
                if (IsLoose(particle))
                    fn_8008DB00(particle, Velocity(source));
                else
                    CParticle_AddVelocity(particle, Velocity(source));
            }
            if (!self->nickname.IsEmpty())
                target->ParticleSpawned(particle, self->nickname.data);
        }
    }
}
}

extern "C" {
// 0x80064AF4 (2932 bytes): fn_80064AF4
void fn_80064AF4() {
}
}

extern "C" {
// 0x80065668 (256 bytes): fn_80065668
void fn_80065668() {
}
}

// 0x80065768 (292 bytes): CLinkEventToActivateRumbles::Apply
extern "C" void CLinkEventToActivateRumbles_stub() {
}

extern "C" {
// 0x8006588C (960 bytes): fn_8006588C
void fn_8006588C() {
}
}

extern "C" {
// 0x80065C4C (924 bytes): fn_80065C4C
void fn_80065C4C() {
}
}

extern "C" {
// 0x80065FE8 (1448 bytes): fn_80065FE8
void fn_80065FE8() {
}
}

extern "C" {
// 0x80066590 (1004 bytes): fn_80066590
void fn_80066590() {
}
}

extern "C" {
// 0x8006697C (388 bytes): fn_8006697C
void fn_8006697C() {
}
}

extern "C" {
// 0x80066B00 (244 bytes): fn_80066B00
void fn_80066B00() {
}
}

extern "C" {
// 0x80066BF4 (496 bytes): fn_80066BF4
void fn_80066BF4() {
}
}

extern "C" {
// 0x80066DE4 (468 bytes): fn_80066DE4
void fn_80066DE4() {
}
}

extern "C" {
// 0x80066FB8 (196 bytes): fn_80066FB8
extern const char lbl_802A9368[];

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
CLinkEventToChangeCamera* fn_80066FB8(CLinkEventToChangeCamera* self) {
    fn_80059CCC(self);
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
    self->vtable = lbl_802A9368;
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
// 0x8006707C (1112 bytes): fn_8006707C
void fn_8006707C() {
}
}

extern "C" {
// 0x800674D4 (396 bytes): fn_800674D4
void fn_800674D4() {
}
}

extern "C" {
// 0x80067660 (3100 bytes): fn_80067660
void fn_80067660() {
}
}

extern "C" {
// 0x8006827C (292 bytes): fn_8006827C
void fn_8006827C() {
}
}

extern "C" {
// 0x800683A0 (1008 bytes): fn_800683A0
void fn_800683A0() {
}
}

extern "C" {
// 0x80068790 (1360 bytes): fn_80068790
void fn_80068790() {
}
}

extern "C" {
// 0x80068CE0 (316 bytes): fn_80068CE0
void fn_80068CE0() {
}
}

extern "C" {
// 0x80068E1C (1636 bytes): fn_80068E1C
void fn_80068E1C() {
}
}

extern "C" {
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
void fn_8012626C(CFogState*, float nearDistance, float farDistance); // CFog::SetDesiredDistances
void fn_80126250(CFogState*, float thickness);                       // CFog::SetDesiredThickness
void fn_801262D4(CFogState*, LinkColor color);                       // CFog::SetDesiredColor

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
        fn_8012626C(fog, nearDistance, fog->farDistance);
    }
    if (changes & 0x10) {
        fn_8012626C(fog, fog->nearDistance, farDistance);
    }
    if (changes & 0x20) {
        fn_80126250(fog, thickness);
    }
    if (changes & 0x40) {
        fn_801262D4(fog, color);
    }
}
}

extern "C" {
// 0x80069594 (372 bytes): fn_80069594
struct CLinkEventToProcessSound : CLinkEvent {
    unsigned int categories;
    LinkVolume volume;
};

struct SoundCategoryOptions {
    int value;
    SoundCategoryOptions(int v) : value(v) {}
};

void fn_80082360(void* sounds, int category, const SoundCategoryOptions&, float); // CSounds::SetCategoryValue

// CLinkEventToProcessSound::Apply
void fn_80069594(const CLinkEventToProcessSound* self, CActor*, CActor*, CActor* target) {
    if (target == 0 || self->categories == 0) {
        return;
    }
    CLevel* level = target->level;
    if (level == 0) {
        return;
    }
    float value = self->volume.Get(target);
    if (self->categories & 2) {
        fn_80082360(level->sounds, 1, 0, value);
    }
    if (self->categories & 4) {
        fn_80082360(level->sounds, 2, 0, value);
    }
    if (self->categories & 8) {
        fn_80082360(level->sounds, 3, 0, value);
    }
    if (self->categories & 1) {
        fn_80082360(level->sounds, 0, 0, value);
    }
    if (self->categories & 0x10) {
        fn_80082360(level->sounds, 4, 0, value);
    }
    if (self->categories & 0x20) {
        fn_80082360(level->sounds, 5, 0, value);
    }
}
}

extern "C" {
// 0x80069708 (348 bytes): fn_80069708
struct CLinkEventToChangeKeySequence : CLinkEvent {
    unsigned int changes;
    LinkString sequence;
};

int fn_800FE838(void* keys, const char*);  // CActorKeySequence::AddToSequence
void fn_800FEA58(void* keys, const char*); // CActorKeySequence::SetSequence
void fn_800FE914(void* keys, const char*); // CActorKeySequence::AddToTriggerSequence
void fn_800FE9C4(void* keys, const char*); // CActorKeySequence::SetTriggerSequence

// CLinkEventToChangeKeySequence::Apply
void fn_80069708(const CLinkEventToChangeKeySequence* self, CActor* source, CActor*, CActor* target) {
    if (target->KeySequence() == 0) {
        LogWarning__5CGameFPCce(_g_Game, "Target of 'Key sequence' event was not set up with a key sequence.");
        return;
    }
    NarrateLink__5CGameFP6CActorPCce(_g_Game, target, "Key sequence");
    int completed = 0;
    void* keys = target->KeySequence();
    if (self->changes & 2) {
        fn_800FEA58(keys, 0);
    }
    if (self->changes & 1) {
        completed = fn_800FE838(keys, self->sequence.data);
    }
    if (self->changes & 4) {
        fn_800FEA58(keys, self->sequence.data);
    }
    if (self->changes & 0x10) {
        fn_800FE9C4(keys, 0);
    }
    if (self->changes & 8) {
        fn_800FE914(keys, self->sequence.data);
    }
    if (self->changes & 0x20) {
        fn_800FE9C4(keys, self->sequence.data);
    }
    if (completed) {
        target->SendMessage(27, source, 0);
    }
}
}

extern "C" {
// 0x80069864 (360 bytes): fn_80069864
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

extern CStreamingVideoManager* lbl_802A4B48;
int fn_80084344(CStreamingVideoManager*, const char* name, float volume); // CStreamingVideoManager::Play
void fn_800843C0(CStreamingVideoManager*);                                // CStreamingVideoManager::Stop
void fn_80084508(CStreamingVideoManager*);
void fn_80084544(CStreamingVideoManager*);
void fn_800520A0(CLevel*); // CLevel::SetHandlerForEndOfVideoStream

// CVideoStreamLinkEvent::Apply
void fn_80069864(const CVideoStreamLinkEvent* self, CActor*, CActor*, CActor* target) {
    NarrateLink__5CGameFP6CActorPCce(_g_Game, target, "Video");
    CStreamingVideoManager* videos = lbl_802A4B48;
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
            if (fn_80084344(videos, self->fileName.data, volume)) {
                fn_800520A0(target->level);
            } else {
                LogWarning__5CGameFPCce(_g_Game, "Could not play video: %s", self->fileName.data);
            }
        }
        break;
    }
    case 1:
        fn_800843C0(videos);
        break;
    case 2:
        fn_80084508(videos);
        break;
    }
}
}

extern "C" {
// 0x800699CC (368 bytes): fn_800699CC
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

void fn_800AF228(CCalculator* calculator, const CCompiledCalculation*, float input); // CCalculator::Calculate
float fn_801045CC(const CActor*, int channel);                                 // CMachinePartFormula::ChannelValue

// CCalculatorLinkEvent::Apply
void fn_800699CC(const CCalculatorLinkEvent* self, CActor*, CActor*, CActor* target) {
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
            input = fn_8004671C(_g_Game->histories, history);
        }
        break;
    }
    case 2: {
        LinkTimerCounters* counters = target->Counters();
        int number = self->counter;
        if (counters == 0 || !counters->Has(number)) {
            LogWarning__5CGameFPCce(_g_Game, "Calculation uses non-existent counter %i", number);
            input = 0.0f;
        } else {
            input = counters->Value(number);
        }
        break;
    }
    case 3:
        input = fn_801045CC(target, self->machineChannel);
        break;
    case 0:
        input = 0.0f;
        break;
    default:
        input = 0.0f;
        break;
    }
    fn_800AF228(calculator, &self->calculation, input);
}
}

extern "C" {
// 0x80069B3C (288 bytes): fn_80069B3C
extern const CProperty lbl_8025FEB4;
int fn_80045EFC(void* item, CTextFileParser*, const char* fileKey, const char* itemKey); // CHistoryItem::ParseProperty
int AddOpcodesAndConstants(CCompiledCalculation*, const char* text);

// CCalculatorLinkEvent::ParseProperty
int fn_80069B3C(CCalculatorLinkEvent* self, CTextFileParser* parser) {
    int parsed = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_8025FEB4)) {
        parsed = 1;
    } else if (parser->IsProperty("F")) {
        if (!AddOpcodesAndConstants(&self->calculation, parser->Value())) {
            LogWarning__5CGameFPCce(_g_Game, "Cannot compile calculation: %s", parser->Value());
        }
    } else if (fn_80045EFC(&self->history, parser, "hf", "hi")) {
        parsed = 1;
    } else {
        parsed = fn_800588B4(self, parser);
    }
    return parsed;
}
}

extern "C" {
// 0x80069C5C (176 bytes): fn_80069C5C
void* fn_80069C5C(void* memory) {
    // Constructor body still unrecovered.
    return memory;
}
}

extern "C" {
// 0x80069D0C (704 bytes): fn_80069D0C
void fn_80069D0C() {
}
}

extern "C" {
// 0x80069FCC (820 bytes): fn_80069FCC
void fn_80069FCC() {
}
}

extern "C" {
// 0x8006A300 (892 bytes): fn_8006A300
void fn_8006A300() {
}
}

extern "C" {
// 0x8006A67C (520 bytes): fn_8006A67C
void fn_8006A67C() {
}
}

extern "C" {
// 0x8006A884 (524 bytes): fn_8006A884
void fn_8006A884() {
}
}

// 0x8006AA90 (312 bytes): CInstanceValueLinkEvent::Apply
extern "C" void CInstanceValueLinkEvent_stub() {
}

extern "C" {
// 0x8006ABC8 (508 bytes): fn_8006ABC8
void fn_8006ABC8() {
}
}

extern "C" {
// 0x8006ADC4 (484 bytes): fn_8006ADC4
void fn_8006ADC4() {
}
}

