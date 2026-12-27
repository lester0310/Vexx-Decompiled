#ifndef GAME_ACTOR_HIERARCHY_BEHAVIOR_SUITE_TYPES_HPP
#define GAME_ACTOR_HIERARCHY_BEHAVIOR_SUITE_TYPES_HPP
// What the unit actor_hierarchy_behavior_suite needs besides the shared classes: classes of which it uses only a part, and small functions of
// CActor in the spelling of this part of the file. The class names are from the PS2 build. INFERRED: the names of the small functions.
#include "game/x_std_string.hpp"
#include "game/paired_matrix.hpp"
#include "game/actor.hpp"
#include "game/path_followers.hpp"
#include "game/collision_subspace.hpp"
#include "game/game_settings.hpp"
#include "game/property_parser.hpp"
#include "game/history_item.hpp"
#include "game/actor_accessors.hpp"
#include "game/actor_movement_math.hpp"
#include "game/actor_property_parts.hpp"

extern "C" {
float x_atan2__Fff(float, float);
float x_acos__Ff(float);
}

template <class T> inline T Max(T a, T b) { return a >= b ? a : b; }
struct vector2 {
    float x, y;
    vector2() {}
    vector2(float x_, float y_) : x(x_), y(y_) {}
};

class CRegion : public CActor {
public:
    int ContainsPoint(const vector3& point) const;
};
static inline CActorBuffer& ActorsOf(CCollisionSubspace& space) { return space.m_actors; }

struct CMaterialChange {
    int index;
    float value;
};
struct CMaterialChanges {
    int allocator;
    CMaterialChange* first;
    CMaterialChange* last;
    bool empty() const { return last <= first; }
};
// An emitter; the virtual table is at 452.
struct CEmitData { char unknown0[452]; };
class CEmit : public CEmitData {
public:
    virtual ~CEmit();
    virtual void Virtual2();
    virtual void SetRenderDisabled(int disabled);  // 3
};
struct ParticleNode {
    ParticleNode *next, *previous;
    CEmit* emitter;   // 8
};
struct ParticleIterator {
    ParticleNode* node;
    bool operator!=(const ParticleIterator& other) const { return node != other.node; }
    void operator++() { node = node->next; }
    ParticleNode* operator->() const { return node; }
};
struct RegionListIterator {
    void** node;
    bool operator!=(const RegionListIterator& other) const { return node != other.node; }
    void operator++() { node = static_cast<void**>(*node); }
};
extern "C" {
ParticleIterator beginParticles(CActor::FollowingParticles*, ...);
ParticleIterator endParticles(CActor::FollowingParticles*, ...);
RegionListIterator begin__Q25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor(ActorRefList*, ...);
RegionListIterator SetThickness__4CFogPc(ActorRefList*, ...);  // end; retail has one copy of equal functions
RegionListIterator begin__CQ25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor(const ActorRefList*, ...);
RegionListIterator end__CQ25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor(const ActorRefList*, ...);
CActor* Actor__20CActorList_7CRegion_FRCQ35x_std66list_17safe_ptr_6CActor__Q25x_std30allocator_17safe_ptr_6CActor___8iterator(const RegionListIterator&);
CActor* sym_regionActor(const RegionListIterator&);
void ENG_SetGlobalAlpha__Ff(float);
}
static inline RegionListIterator FirstRegion(ActorRefList& regions) { return begin__Q25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor(&regions); }
static inline RegionListIterator EndOfRegions(ActorRefList& regions) { return SetThickness__4CFogPc(&regions); }
static inline RegionListIterator FirstRegion(const ActorRefList& regions) { return begin__CQ25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor(&regions); }
static inline RegionListIterator EndOfRegions(const ActorRefList& regions) { return end__CQ25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor(&regions); }

struct CGameData {
    char unknown0[132];
    float m_timeStep;           // 132
    char unknown136[20];
    CGameSettings* m_settings;  // 156
    char unknown160[24];
    int m_renderFlags;          // 184
    float m_alpha;              // 188
    char unknown192[68];
};
class CGame : public CGameData {
public:
#define SLOT(n) virtual void Slot##n();
    SLOT(1) SLOT(2) SLOT(3) SLOT(4) SLOT(5) SLOT(6) SLOT(7) SLOT(8) SLOT(9) SLOT(10) SLOT(11) SLOT(12) SLOT(13)
    virtual int ShadowMaterial(int) const;       // 14
    virtual CGeometry* ShadowMesh(int) const;    // 15
    void SetAlpha(float value) {
        m_alpha = value;
        ENG_SetGlobalAlpha__Ff(m_alpha);
    }
    void LogWarning(const char* format, ...);
    void SetGlobalRenderFlags(unsigned int flags);
};
struct CMaterialManagerData { char unknown0[12620]; };
class CMaterialManager : public CMaterialManagerData {
public:
    SLOT(1) SLOT(2) SLOT(3) SLOT(4) SLOT(5) SLOT(6) SLOT(7) SLOT(8) SLOT(9)
    virtual void ActivateMaterial(int material, int stage, float time, const CAnimTimer* timer);  // 10
#undef SLOT
};
extern CGame* _g_Game;
extern CMaterialManager* _g_pMaterialManager;

// The movement of a collision goes on while it is blocked
static inline void SetBlocked(CCollisionResponse& response, int isBlocked) { response.m_isBlocked = isBlocked; }
static inline int HasVelocity(const CCollisionResponse& response) { return response.m_hasVelocity; }
static inline const vector3& VelocityOf(const CCollisionResponse& response) { return response.m_velocity; }
static inline void UseTry(CCollisionResponse& response) {
    if (response.m_isBlocked) {
        response.m_hasVelocity = 0;
        response.m_isBlocked = --response.m_mode > 0;
    }
}
static inline float StrideOf(const CGroundStepper& stepper) {
    const float usual = 0.5f;
    if (stepper.m_height == 0.0f) return usual;
    return stepper.m_height;
}

// Parts of the actor. INFERRED: the names.
static inline bool IsEmpty(const CActorSiblings& children) { return children.m_count == 0; }
static inline CMesh* DirectMesh(const CActor& actor) { return actor.m_geometry ? actor.m_geometry->m_mesh : 0; }

static inline CMachineConnection** First(const MachineConnections& parts) { return parts.m_first; }
static inline CMachineConnection** Last(const MachineConnections& parts) { return parts.m_last; }
template <class T> static inline bool Has(const OwnedPtr<T>& part) { return part.Get() != 0; }
static inline bool IsShown(const CActor& actor) { return HasPublic(actor, 64) && actor.m_isActive; }
static inline void SetRotation(CActor& actor, const quaternion& q) {
    actor.m_rotation.Set(q);
    actor.m_oldParts |= CActor::kRotated;
}
static inline CSchizoRotation& EditRotation(CActor& actor) {
    actor.m_oldParts |= CActor::kRotated;
    return actor.m_rotation;
}
static inline void SetRotation(CActor& actor, const radian3& a) {
    actor.m_rotation.EditAngles() = a;
    actor.m_oldParts |= CActor::kRotated;
}
static inline void AddRotation(CActor& actor, const radian3& a) {
    if (actor.m_rotation.m_isQuaternion) {
        Assign(EditRotation(actor), quaternion(a) * EditQuaternion(EditRotation(actor)));
    } else {
        radian3& angles = EditRotation(actor).m_angles;
        angles.x += a.x;
        angles.y += a.y;
        angles.z += a.z;
    }
}
static inline const vector3& ScaleOf(const CActor& actor) { return actor.m_scale; }
static inline void ScaleTo(CActor& actor, float x, float y, float z) {
    actor.m_scale.x = x_std::max(x, 0.01f);
    actor.m_scale.y = x_std::max(y, 0.01f);
    actor.m_scale.z = x_std::max(z, 0.01f);
    actor.m_oldParts |= CActor::kScaled;
    actor.RefreshWorldSphere();
}
static inline CActorSpecialties* EditSpecialties(CActor& actor) {
    if (actor.m_specialties.IsNull()) actor.AddSpecialties();
    return actor.m_specialties;
}
static inline vector3* EditSpinPeriods(CActorSpecialties& parts) {
    if (!parts.m_spinPeriods) parts.AddSpinPeriods();
    return parts.m_spinPeriods;
}
static inline CGroundStepper* FindStepper(const CActor& actor) {
    if (!actor.m_specialties.IsNull()) return actor.m_specialties->Stepper();
    return 0;
}
static inline CPathFollower* FindPathFollower(const CActor& actor) {
    if (!actor.m_specialties.IsNull()) return actor.m_specialties->m_pathFollower;
    return 0;
}
static inline CGroundStepper* DirectStepper(const CActor& actor) { return actor.m_specialties.Get() ? actor.m_specialties->m_stepper : 0; }
static inline CGroundInfo* FindGround(const CActor& actor) {
    if (!actor.m_specialties.IsNull()) return actor.m_specialties->GroundInfo();
    return 0;
}
static inline CActorShadow* ShadowOf(const CActorSpecialties& parts) { return parts.m_shadow; }
static inline CActorKeySequence* KeysOf(const CActorSpecialties& parts) { return parts.m_keySequence; }
static inline CInterest* InterestOf(const CActorSpecialties& parts) { return parts.m_interest; }
static inline CActorShadow* NestedShadow(const CActor& actor) { return !actor.m_specialties.IsNull() ? ShadowOf(*actor.m_specialties) : 0; }
static inline CPlatformBehaviour* NestedPlatform(const CActor& actor) { return !actor.m_specialties.IsNull() ? actor.m_specialties->Platform() : 0; }
static inline CDamageBehaviour* FindDamager(const CActor& actor) { return !actor.m_specialties.IsNull() ? actor.m_specialties->Damager() : 0; }
static inline CActorKeySequence* CheckedKeySequence(const CActor& actor) { return actor.m_specialties.IsNull() ? 0 : actor.m_specialties->m_keySequence; }
static inline CActorKeySequence* NestedKeySequence(const CActor& actor) { return !actor.m_specialties.IsNull() ? KeysOf(*actor.m_specialties) : 0; }
static inline CInterest* CheckedInterest(const CActor& actor) { return actor.m_specialties.IsNull() ? 0 : actor.m_specialties->m_interest; }
static inline CInterest* NestedInterest(const CActor& actor) { return !actor.m_specialties.IsNull() ? InterestOf(*actor.m_specialties) : 0; }
static inline CActorShadow* ShadowOf(const CActor& actor) {
    CActorShadow* shadow = 0;
    if (actor.m_specialties.Get()) shadow = actor.m_specialties->m_shadow;
    return shadow;
}
static inline const ActorRefList* RegionsOf(const CActor& actor) { return actor.m_associates.Get() ? &actor.m_associates->m_regions : 0; }
// The step data, if the actor can climb steps now.
static inline CGroundStepper* ActiveStepper(const CActor& actor) {
    if (DirectStepper(actor) && (!MeshOf(actor) || !ModeHasFlag(actor, 2)) && CheckedStepper(actor)->m_isUsed
        && (!(CheckedGroundInfo(actor) && HasPrivate(actor, 8)) || (CheckedGroundInfo(actor)->unknown68 <= 1 && !(Velocity(actor).y >= 2.0f))))
        return DirectStepper(actor);
    return 0;
}
template <class T> static inline void Replace(T*& place, T* part) {
    delete place;
    place = part;
}
#endif
