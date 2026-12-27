#ifndef GAME_ACTOR_ACCESSORS_HPP
#define GAME_ACTOR_ACCESSORS_HPP
// Small functions for the movement and the collisions of CActor. Include it after actor.hpp and path_followers.hpp.
//
// INFERRED: the names. Most of them are the small functions of the original class. They are no methods here, because the compiler tells the
// spellings apart, and several spellings of the same function were used.

// Settings and state
static inline int HasPublic(const CActor& actor, int setting) { return (actor.m_settings & setting) ? 1 : 0; }
static inline int HasPrivate(const CActor& actor, int setting) { return (actor.m_privateSettings & setting) ? 1 : 0; }
static inline int IsKind(const CActor& actor, int kind) { return (actor.m_kinds & kind) ? 1 : 0; }
static inline int IsHeld(const CActor& actor) { return actor.m_timers.IsSet() && actor.m_timers->m_hold != 0.0f; }
static inline int IsLive(const CActor& actor) { return !actor.HasPublicSettings(CActor::kNeverUpdates) && actor.m_isActive; }
// INFERRED: setting 0x8000 lets an actor turn.
static inline int CanTurn(const CActor& actor) { return !IsHeld(actor) && (actor.m_settings & 0x8000); }

// Place
static inline const vector3& PositionOf(const CActor& actor) { return actor.m_position; }
static inline void RefreshMatrices(const CActor& actor) {
    if (actor.m_oldParts) {
        actor.RecomputeMatrices(actor.m_parent ? actor.m_parent->Refresh() : 0);
        actor.m_oldParts = 0;
    }
}
static inline const matrix4& ObjectToWorld(const CActor& actor) {
    RefreshMatrices(actor);
    return actor.m_objectToWorld;
}
static inline const matrix4& WorldToObject(const CActor& actor) {
    RefreshMatrices(actor);
    return actor.m_worldToObject;
}
static inline void MoveTo(CActor& actor, const vector3& position) {
    actor.m_oldParts |= CActor::kMoved;
    actor.m_position = position;
    actor.SetGridPlacements();
}
namespace x_std {
const float& min(const float& a, const float& b) __asm__("min_f___5x_stdFRCfRCf");
const float& max(const float& a, const float& b) __asm__("max__H1Zf_5x_stdRCX01T1_RCX01");
}
static inline void ScaleTo(CActor& actor, const vector3& scale) {
    actor.m_scale.x = x_std::max(scale.x, 0.01f);
    actor.m_scale.y = x_std::max(scale.y, 0.01f);
    actor.m_scale.z = x_std::max(scale.z, 0.01f);
    actor.m_oldParts |= CActor::kScaled;
    actor.RefreshWorldSphere();
}
static inline vector3& EditMovement(CActor& actor) { return actor.m_movement; }

// Physics
// A larger mass means: cannot be moved
static inline float InfiniteMass() { return 1e30f; }
static inline int HasFiniteMass(const CBasicPhysics& physics) { return physics.m_mass > 0.0f && physics.m_mass < InfiniteMass(); }
static inline int HasMass(const CActor& actor) { return actor.m_physics && HasFiniteMass(*actor.m_physics); }
static inline float MassIn(const CBasicPhysics& physics) { return physics.m_mass; }
static inline float Mass(const CActor& actor) { return actor.m_physics ? MassIn(*actor.m_physics) : 0.0f; }
static inline float Friction(const CActor& actor) { return actor.m_physics ? actor.m_physics->m_friction : 0.0f; }
static inline float Elasticity(const CActor& actor) { return actor.m_physics ? actor.m_physics->m_elasticity : 0.0f; }
static inline float Weight(const CActor& actor) {
    if (HasMass(actor)) return Mass(actor) * actor.m_physics->m_gravity;
    return 0.0f;
}
static inline float Density(const CActor& actor) {
    if (actor.m_floatingPhysics.Get()) return actor.m_floatingPhysics->m_density;
    return 0.0f;
}
static inline const vector3& Velocity(const CActor& actor) { return actor.m_physics ? actor.m_physics->m_velocity : CActor::m_ZeroVector; }
static inline vector3& EditVelocity(CActor& actor) {
    if (!actor.m_physics) actor.AddPhysics();
    return actor.m_physics->m_velocity;
}
static inline void SetMass(CActor& actor, float mass) {
    if (!actor.m_physics) actor.AddPhysics();
    actor.m_physics->SetMass(mass);
}
static inline int Spins(const CActor& actor) { return actor.m_angularPhysics.IsSet(); }
static inline int IsImmovable(const CActor& actor) { return !actor.m_physics || actor.m_physics->m_inverseMass == 0.0f; }
static inline int IsMovable(const CActor& actor) { return !IsHeld(actor) && !IsImmovable(actor); }

// Collision
static inline int IsSolid(const CActor& actor) {
    return HasPublic(actor, CActor::kCollides) && actor.m_isActive && actor.m_collision.IsSet();
}
static inline int CollidesWith(CActor& actor, CActor& other) {
    return IsSolid(actor) && IsSolid(other) && IsKind(other, actor.m_collidesWith) && !IsKind(actor, other.m_ignores | other.m_alsoIgnores) &&
           !IsKind(other, actor.m_ignores | actor.m_alsoIgnores) && (!HasPrivate(actor, 2) || actor.ShouldCollideWith(other)) &&
           (!HasPrivate(other, 2) || other.ShouldCollideWith(actor));
}
// More than five times as heavy as the other
static inline int Dominates(const CActor& actor, const CActor& other) {
    int result;
    if (HasMass(actor))
        result = HasMass(other) && HasPublic(actor, 512) && Mass(actor) >= Mass(other) * 5.0f;
    else
        result = HasMass(other);
    return result;
}

// Machines, passengers and regions
static inline CActor* Holder(const CActor& actor) { return actor.m_connections.Get() ? actor.m_connections->m_drivingMachinePart.Get() : 0; }
static inline CActor* LastCarrier(const CActor& actor) { return actor.m_associates.Get() ? actor.m_associates->m_lastCarrier.Get() : 0; }
static inline CActor* Carrier(const CActor& actor) { return actor.m_associates.Get() ? actor.m_associates->m_carrier.Get() : 0; }
static inline CActor* CheckedCarrier(const CActor& actor) { return !actor.m_associates.IsNull() ? actor.m_associates->m_carrier.Get() : 0; }
static inline CActor* FirstPassenger(const CActor& actor) { return actor.m_associates.Get() ? actor.m_associates->m_firstPassenger : 0; }
static inline CActor* NextPassenger(const CActor& actor) { return actor.m_associates.IsValid() ? actor.m_associates->m_nextPassenger : 0; }
static inline int RegionCount(const CActor& actor) { return actor.m_associates.Get() ? actor.m_associates->m_regions.size() : 0; }
static inline CActorAssociates& EditAssociates(CActor& actor) {
    if (!actor.m_associates.Get()) actor.AddAssociates();
    return *actor.m_associates;
}

// Animation
static inline CMesh* MeshIn(const CGeometry& geometry) { return geometry.m_mesh; }
static inline CMesh* MeshOf(const CActor& actor) { return actor.m_geometry ? MeshIn(*actor.m_geometry) : 0; }
static inline CModeProperties* CheckedModeDetails(const CActor& actor) { return actor.m_mode.IsNull() ? 0 : static_cast<CModeProperties*>(actor.m_mode->m_details); }
static inline int HasModeFlag(const CModeProperties* details, int flag) { return (details->m_flags & flag) ? 1 : 0; }
static inline int ModeHasFlag(const CActor& actor, int flag) { return CheckedModeDetails(actor) && HasModeFlag(CheckedModeDetails(actor), flag); }

// The optional parts, or 0. These test the pointer through IsNull.
#define PART(type, name, member) \
    static inline type* name(const CActor& actor) { return actor.m_specialties.IsNull() ? 0 : actor.m_specialties->member; }
PART(CPathFollower, CheckedPathFollower, m_pathFollower)
PART(CPathFollower, NestedCheckedPathFollower, PathFollower())
PART(CGroundStepper, CheckedStepper, m_stepper)
PART(CPlatformBehaviour, CheckedPlatform, m_platform)
PART(CBounceBehaviour, CheckedBouncer, m_bouncer)
PART(CDamageBehaviour, CheckedDamager, m_damager)
PART(vector3, CheckedSpinPeriods, m_spinPeriods)
PART(CTumblingPhysics, CheckedTumblingPhysics, m_tumblingPhysics)
PART(CActorShadow, CheckedShadow, m_shadow)
PART(CGroundInfo, CheckedGroundInfo, m_groundInfo)
#undef PART
// These test it through Get.
#define PART(type, name, member) \
    static inline type* name(const CActor& actor) { return actor.m_specialties.Get() ? actor.m_specialties->member : 0; }
PART(CPathFollower, PathFollower, PathFollower())
PART(CGroundStepper, Stepper, Stepper())
PART(CPlatformBehaviour, Platform, m_platform)
PART(CBounceBehaviour, Bouncer, m_bouncer)
PART(CDamageBehaviour, Damager, m_damager)
PART(CDamageBehaviour, NestedDamager, Damager())
PART(vector3, SpinPeriods, SpinPeriods())
PART(CGroundInfo, GroundInfo, GroundInfo())
PART(CAutoSpin, AutoSpin, AutoSpin())
#undef PART
// And these through a negated IsNull.
static inline CBounceBehaviour* NestedBouncer(const CActor& actor) { return !actor.m_specialties.IsNull() ? actor.m_specialties->Bouncer() : 0; }
static inline CGroundInfo* FindGroundInfo(const CActor& actor) { return !actor.m_specialties.IsNull() ? actor.m_specialties->GroundInfo() : 0; }
static inline int HasGroundInfo(const CActorSpecialties& parts) { return parts.m_groundInfo ? 1 : 0; }
static inline int IsOnGround(const CActor& actor) {
    return actor.m_specialties.IsSet() && HasGroundInfo(*actor.m_specialties) && actor.GroundInfoIsActive();
}

#endif
