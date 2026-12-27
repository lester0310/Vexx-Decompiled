#ifndef GAME_ACTOR_COLLISION_RESPONSE_HPP
#define GAME_ACTOR_COLLISION_RESPONSE_HPP
// What the unit actor_collision_response needs besides the shared classes: classes of which it uses only a part, and math in the spelling
// of this file. The class names are from the PS2 build. INFERRED: the names of the small functions.
#include "game/x_std_string.hpp"
#include "game/paired_matrix.hpp"
#include "game/actor.hpp"
#include "game/path_followers.hpp"
#include "game/collision_subspace.hpp"
#include "game/collision_part_kinds.hpp"
#include "game/game_settings.hpp"
#include "game/actor_accessors.hpp"
#include "game/actor_movement_math.hpp"
#include "game/actor_property_parts.hpp"

extern "C" {
void Zero__6sphereFv(vector3* center);  // a sphere: the position and the radius of an actor
CMachineConnection** sym_pop_back_connection(MachineConnections* connections);
}

// The parts of the classes that this file uses
class CPaths {
public:
    CPath* PathWithId(int id) const;
};
class CRegion {
public:
    void ApplyTo(CActor& actor, float time, vector3& gravity, float scale);
};
class CLinkCauseIterator {
public:
    CLinkCauseIterator() : m_links(0), m_current(0) {}

    const CLinks* m_links;  // 0
    short m_cause;          // 4
    int unknown8;
    const void* m_current;  // 12
};
class CPendingLinkEvents : public VectorOf<void*> {
public:
    ~CPendingLinkEvents();
    void Update(float time, CLevel& level, CActor* actor);
};
class CRechargingLinkCauses : public VectorOf<int> {
public:
    ~CRechargingLinkCauses();
    void Update(float time);
};
// What a geometry file has. Geometry.cpp has all of it.
class CGeometryResources {
public:
    CMeshResource* m_mesh;
    CCollisionOctree* m_collision;  // 4
};
class CGeometryResourceManager {
public:
    char unknown0[72];
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual CGeometryResources* Resource(int number);  // 4
};
class CControllers {
public:
    int IsActive(int player) const { return m_active & (1 << player); }

    char unknown0[8];
    int m_active;  // 8: one bit for each player
};
class CGame {
public:
    void LogWarning(const char* format, ...);

    char unknown0[132];
    float m_timeStep;            // 132
    char unknown136[20];
    CGameSettings* m_settings;   // 156
    char unknown160[52];
    CControllers* m_controllers; // 212
};
extern CGame* _g_Game;

// Parts of the actor
static inline unsigned int CountOf(const CActorSiblings& children) { return children.m_count; }
static inline CActor* FirstOf(const CActorSiblings& children) { return children.m_count ? children.m_first : 0; }
static inline CActor* NextSibling(const CActor& actor) { return static_cast<const CActorSiblingLinks&>(actor).m_next; }
static inline CActorTimers& EditTimers(CActor& actor) {
    if (actor.m_timers.IsNull()) actor.AddTimers();
    return *actor.m_timers;
}
// CActor::SetActive, where it is expanded
static inline void MakeActive(CActor& actor, int active) {
    int old = actor.m_isActive;
    actor.m_isActive = active;
    if (active != old) {
        if (active)
            actor.SuppressParticles(0);
        else
            actor.SuppressParticles(1);
    }
    if (actor.m_timers.IsSet()) EditTimers(actor).m_hide = !active ? -1.0f : 0.0f;
    actor.SetUpdateGridPlacement();
    actor.SetRenderGridPlacement();
}
static inline const CActorModeInfo* ModeInfoOf(const CActor& actor) { return actor.m_mode.Get() ? actor.m_mode->m_info : 0; }
static inline void RunAnimationLinks(CActor& actor, float from, float to) {
    CMesh* mesh = MeshOf(actor);
    actor.m_timeEvents->UpdateAnimationEvents(actor, mesh->GetCurrentAnimation(), from, to);
}
static inline int Falls(const CActor& actor) { return (actor.m_settings & 4) && (!MeshOf(actor) || !ModeHasFlag(actor, 2)); }
static inline int HasLoadedGeometry(const CActor& actor) { return actor.m_geometry ? actor.m_geometry->m_isLoaded : actor.GeometryFileName()[0] == 0; }
static inline int PathIdentifier(const CActor& actor) { return actor.m_specialties.IsNull() ? 0 : actor.m_specialties->m_pathId; }
static inline CGeometryResources* ResourcesOf(const CGeometry& geometry) { return geometry.m_file.m_manager->Resource(geometry.m_file.m_number); }
static inline void RemoveFollower(CActorSpecialties& parts) {
    delete parts.m_pathFollower;
    parts.m_pathFollower = 0;
}
static inline CCollisionGeometry* CollisionOf(const CActor& actor) { return actor.m_collision.Get(); }
static inline vector3& EditForce(CAngularPhysics& physics) { return physics.m_force; }
static inline int IsKind(const CActorMotion& motion, int kind) { return (motion.m_kind & kind) ? 1 : 0; }
static inline void Accelerate(CBasicPhysics& physics, float time) {
    physics.m_velocity.x += physics.m_force.x * time * physics.m_inverseMass;
    physics.m_velocity.y += physics.m_force.y * time * physics.m_inverseMass;
    physics.m_velocity.z += physics.m_force.z * time * physics.m_inverseMass;
    physics.m_lastForce = physics.m_force;
    physics.m_force.SetAll(0.0f);
}
static inline int IsReady(const CBounceBehaviour& bouncer) { return bouncer.m_timeLeft <= 0.0f; }
static inline int Targets(const CBounceBehaviour& bouncer, int kinds) { return (kinds & bouncer.m_targetKinds) ? 1 : 0; }
static inline int Sags(const CPlatformBehaviour& platform) { return platform.m_sag.m_type ? 1 : 0; }
static inline int TipsAroundX(const CPlatformBehaviour& platform) { return platform.m_tipX.m_type ? 1 : 0; }
static inline int TipsAroundZ(const CPlatformBehaviour& platform) { return platform.m_tipZ.m_type ? 1 : 0; }
static inline int Tips(const CPlatformBehaviour& platform) { return TipsAroundX(platform) || TipsAroundZ(platform); }
static inline float TipX(const CPlatformBehaviour& platform) { return platform.m_tipX.m_position; }
static inline float TipZ(const CPlatformBehaviour& platform) { return platform.m_tipZ.m_position; }

#endif
