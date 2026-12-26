#ifndef GAME_REGION_TYPES_HPP
#define GAME_REGION_TYPES_HPP
// Types of region.cpp. Class and method names come from the PS2 build's symbols, and the names of the effect fields
// from the property table; other member names are INFERRED from their use.

#include "game/actor.hpp"
#include "game/property_parser.hpp"

// The helpers are only used in place: the name keeps the compiler from writing separate copies.
#pragma interface "region_parts"

template <class T> inline T Max(T a, T b) { return a >= b ? a : b; }
inline vector3 Cross(const vector3& a, const vector3& b) {
    return vector3(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
}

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

struct RegionAllocator {
    RegionAllocator() {}
};
class CRegion;
struct RegionVector {
    RegionAllocator allocator;
    CRegion** first;
    CRegion** last;
    CRegion** capacity;

    // The functions of x_std::vector<CRegion*> are in region_inlines.cpp
    RegionVector(const RegionAllocator& source = RegionAllocator()) __asm__("__ct__Q25x_std48vector_P7CRegion_Q25x_std20allocator_P7CRegion__FRCQ25x_std20allocator_P7CRegion_");
    ~RegionVector();
    void push_back(CRegion* const& region) __asm__("push_back__Q25x_std48vector_P7CRegion_Q25x_std20allocator_P7CRegion__FRCP7CRegion");

    unsigned size() const { return last - first; }
    bool empty() const { return last <= first; }
    CRegion* const& operator[](unsigned index) const { return first[index]; }
};
template <class T> class CQuickVector {
public:
    T* first;
    T* last;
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
// What an effect does with its vector (byte 1 of an effect). Names INFERRED from ApplyTo.
enum RegionEffectType { EffectNone, EffectForce, EffectDragForce, EffectDelta, EffectVelocity };


// A place that changes the movement of the actors in it: gravity, drag, fields, damage. Region.cpp writes the class tables (Region_table).
#pragma interface
class CRegion : public CActor {
public:
    struct CRegionEffect {
        char field0;
        unsigned char type;      // 1
        unsigned char relative;  // 2
    };
    struct CRegionScalarEffect : CRegionEffect {
        CRegionScalarEffect();

        float field;  // 4
        float ramp;   // 8
    };
    struct CRegionSpatialEffect : CRegionEffect {
        CRegionSpatialEffect();

        vector3 field;  // 4
        vector3 ramp;   // 16
    };
    struct CRegionPathEffect : CRegionScalarEffect {
        CRegionPathEffect();

        CPath* path;       // 12
        float inField;     // 16
        float inRamp;      // 20
        int inHorizontal;  // 24
    };

    CRegion(const char* name, const char* className, const char* geometryFileName);
    virtual void SetupPath(const CPath* path);            // 27
    virtual int ParseProperty(CTextFileParser& parser);   // 46
    virtual void Setup();                                 // 49
    virtual void End();                                   // 55
    virtual float Strength() const;                       // 61
    virtual void SetStrength(float strength);             // 62
    virtual ~CRegion();                                   // 91
    virtual int Merge(CActor& actor, int isNegative);     // 98

    void Initialize();
    int ContainsPoint(const vector3& point) const;
    float SignedDistanceToBoundary(const vector3& point) const;
    int ApplyTo(CActor& actor, float seconds, vector3& gravity, float gravitySeconds);
    static CRegion* FirstFluidRegion(const CQuickVector<CRegion*>& regions);

    static const CProperty MemberProperties[];
    static RegionCount m_TotalCount;

    float m_drag;             // 616
    CRegion* m_mergedInto;    // 620
    unsigned m_appliesTo;     // 624: "r_at"
    int m_targetsItself;      // 628: "r_tt"
    int m_nudge;              // 632: "r_nk", for HandleNudge
    float m_nudgePower;       // 636: "r_np"
    RegionVector m_negative;  // 640: positive and negative merged regions
    RegionVector m_positive;  // 656
    vector3 m_gravityFactor;  // 672
    vector3 m_addGravity;     // 684
    CRegionSpatialEffect m_linear;    // 696
    CRegionScalarEffect m_point;      // 724
    CRegionSpatialEffect m_axial;     // 736
    CRegionSpatialEffect m_planar;    // 764
    CRegionSpatialEffect m_circular;  // 792
    CRegionPathEffect m_path;         // 820
    float m_strength;                 // 848
    int unknown852;
};

// A sphere or an ellipsoid
class CSphereRegion : public CRegion {
public:
    static CActor* Make(const char* name, const char* className, const char*);
    CSphereRegion(const char* name, const char* className);
    virtual void Setup();
    virtual ~CSphereRegion();
};

// A box
class CBoxRegion : public CRegion {
public:
    static CActor* Make(const char* name, const char* className, const char*);
    CBoxRegion(const char* name, const char* className);
    virtual void Setup();
    virtual ~CBoxRegion();
};

// A cylinder
class CCylinderRegion : public CRegion {
public:
    static CActor* Make(const char* name, const char* className, const char*);
    CCylinderRegion(const char* name, const char* className);
    virtual void Setup();
    virtual ~CCylinderRegion();
};

// The shape of a mesh
class CComplexRegion : public CRegion {
public:
    static CActor* Make(const char* name, const char* className, const char* geometryFileName);
    CComplexRegion(const char* name, const char* className, const char* geometryFileName);
    virtual void Setup();
    virtual ~CComplexRegion();
};

// INFERRED: that it is a box; its Setup is the one of CBoxRegion
class CSplitRegion : public CBoxRegion {
public:
    static CActor* Make(const char* name, const char* className, const char*);
    CSplitRegion(const char* name, const char* className);
    virtual void Setup();
    virtual ~CSplitRegion();
};

#pragma interface "region_parts"
inline CRegion::CRegion(const char* name, const char* className, const char* geometryFileName) : CActor(name, className, geometryFileName) {
    Initialize();
    m_TotalCount.Increment();
}
#pragma interface

#endif
