#ifndef GAME_REGION_TYPES_HPP
#define GAME_REGION_TYPES_HPP
// Types of region.cpp. Class and method names come from the PS2 build's symbols, and the names of the effect fields
// from the property table; other member names are INFERRED from their use.

#include "game/actor.hpp"

template <class T> inline T Max(T a, T b) { return a >= b ? a : b; }
inline vector3 Cross(const vector3& a, const vector3& b) {
    return vector3(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
}

struct CProperty {
    const char* name;
    int type;
    int offset;
    const float* scale;
};
struct CPathNode;

// The parts of an actor that a region changes
static inline bool HasKinds(const CActor& actor, unsigned int kinds) { return (actor.m_kinds & kinds) != 0; }
static inline const vector3& PositionOf(const CActor* actor) { return actor->m_position; }
static inline const vector3& ScaleOf(const CActor* actor) { return actor->m_scale; }
static inline bool IsFinite(const CBasicPhysics* physics) { return physics->m_mass > 0.0f && physics->m_mass < 1e30f; }
static inline bool HasFiniteMass(const CActor* actor) { return actor->m_physics && IsFinite(actor->m_physics); }
static inline float MassOf(const CActor* actor) { return actor->m_physics ? actor->m_physics->m_mass : 0.0f; }
static inline float GravityFactorOf(const CActor* actor) { return actor->m_physics ? actor->m_physics->m_gravity : 0.0f; }
static inline float DensityOf(const CActor* actor) { return actor->m_floatingPhysics.Get() ? actor->m_floatingPhysics->m_density : 0.0f; }
static inline float AreaOf(const CActor* actor) { return actor->m_floatingPhysics.Get() ? actor->m_floatingPhysics->m_area : 0.0f; }
// INFERRED: two ways to read the same member. Retail tests the pointer differently at the two places.
static inline CDamageBehaviour* DamagerOf(const CActor* actor) { return actor->m_specialties.Get() ? actor->m_specialties->Damager() : 0; }
static inline CDamageBehaviour* CheckedDamagerOf(const CActor* actor) {
    bool none = actor->m_specialties.Get() == 0;
    return none ? 0 : actor->m_specialties->m_damager;
}
static inline const vector3& VelocityOf(const CActor* actor) { return actor->m_physics ? actor->m_physics->m_velocity : CActor::m_ZeroVector; }
static inline CBasicPhysics* PhysicsOf(CActor* actor) {
    if (!actor->m_physics) actor->AddPhysics();
    return actor->m_physics;
}
static inline void AddForce(CBasicPhysics* physics, const vector3& force) { physics->m_force += force; }
static inline void AddMovement(CActor* actor, const vector3& change) { actor->m_movement += change; }
static inline void Clear(vector3& v) { v.x = v.y = v.z = 0.0f; }
// The constructors set the method table by hand until the tables are placed in the source (step 5b): it is behind the last member.
static inline void SetMethodTable(CActor* actor, const void* table) {
    *reinterpret_cast<const void**>(actor->m_followingParticles + 5) = table;
}

struct RegionAllocator {
    RegionAllocator() {}
};
class CRegion;
struct RegionVector {
    RegionAllocator allocator;
    CRegion** first;
    CRegion** last;
    CRegion** capacity;

    unsigned size() const { return last - first; }
    bool empty() const { return last <= first; }
    CRegion* const& operator[](unsigned index) const { return first[index]; }
};
struct RegionQuickVector {
    CRegion** first;
    CRegion** last;
};

struct CPathNodes {
    int allocator;
    CPathNode** first;
    CPathNode** last;

    unsigned size() const { return last - first; }
    CPathNode* const& operator[](unsigned index) const { return first[index]; }
    CPathNode* const& back() const { return first[size() - 1]; }
};
class CPath {
public:
    int field0, field4;
    CPathNodes nodes;  // 8
};

// What an effect does with its vector (byte 1 of an effect). Names INFERRED from ApplyTo.
enum RegionEffectType { EffectNone, EffectForce, EffectDragForce, EffectDelta, EffectVelocity };

struct CRegionEffect {
    char field0;
    unsigned char type;      // 1
    unsigned char relative;  // 2
};
struct CRegionScalarEffect : CRegionEffect {
    float field;  // 4
    float ramp;   // 8
};
struct CRegionSpatialEffect : CRegionEffect {
    vector3 field;  // 4
    vector3 ramp;   // 16
};
struct CRegionPathEffect : CRegionScalarEffect {
    CPath* path;       // 12
    float inField;     // 16
    float inRamp;      // 20
    int inHorizontal;  // 24
};

class CRegion : public CActor {
public:
    float drag;             // 616
    CRegion* mergedInto;    // 620
    unsigned appliesTo;     // 624: "r_at"
    int targetsItself;      // 628: "r_tt"
    int nudge;              // 632: "r_nk", for HandleNudge
    float nudgePower;       // 636: "r_np"
    RegionVector negative;  // 640: positive and negative merged regions
    RegionVector positive;  // 656
    vector3 gravityFactor;  // 672
    vector3 addGravity;     // 684
    CRegionSpatialEffect linear;    // 696
    CRegionScalarEffect point;      // 724
    CRegionSpatialEffect axial;     // 736
    CRegionSpatialEffect planar;    // 764
    CRegionSpatialEffect circular;  // 792
    CRegionPathEffect path;         // 820
    float strength;                 // 848
    int field852;
};

// Number of living objects of a class and its highest value.
struct RegionCount {
    int count, peak;
    RegionCount() {
        count = 0;
        peak = 0;
    }
    void Increment() {
        if (++count > peak) peak = count;
    }
    void Decrement() { --count; }
};
struct RegionStatistics {
    int field0[6];
    int regionTests;  // 24
};
#endif
