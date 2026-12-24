#ifndef GAME_REGION_TYPES_HPP
#define GAME_REGION_TYPES_HPP
// Types of region.cpp. Class and method names come from the PS2 build's symbols, and the names of the effect fields
// from the property table; other member names are INFERRED from their use.

extern "C" float x_sqrt__Ff(float);
struct CActor;
extern "C" void AddPhysics__6CActorFv(CActor*);

struct vector3 {
    float x, y, z;
    vector3() {}
    vector3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    void Set(float x_, float y_, float z_) {
        x = x_;
        y = y_;
        z = z_;
    }
    void Clear() { x = y = z = 0.0f; }
    vector3& operator*=(float scale) {
        x *= scale;
        y *= scale;
        z *= scale;
        return *this;
    }
    vector3& operator+=(const vector3& v) {
        x += v.x;
        y += v.y;
        z += v.z;
        return *this;
    }
    float Dot(const vector3& v) const { return x * v.x + y * v.y + z * v.z; }
    float Length() const { return x_sqrt__Ff(x * x + y * y + z * z); }
};
inline vector3 operator+(const vector3& a, const vector3& b) { return vector3(a.x + b.x, a.y + b.y, a.z + b.z); }
inline vector3 operator-(const vector3& a, const vector3& b) { return vector3(a.x - b.x, a.y - b.y, a.z - b.z); }
inline vector3 operator*(const vector3& a, float s) { return vector3(a.x * s, a.y * s, a.z * s); }
template <class T> inline T Max(T a, T b) { return a >= b ? a : b; }
inline vector3 Cross(const vector3& a, const vector3& b) {
    return vector3(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
}

extern "C" const vector3 m_ZeroVector__6CActor;

struct CProperty {
    const char* name;
    int type;
    int offset;
    const float* scale;
};
struct CTextFileParser;
struct CCollisionGeometry;
struct CPathNode;
struct quaternion;
struct CDamageBehaviour;

struct CActorAssociates {
    char field0[48];
    CDamageBehaviour* damage;  // 48

    CDamageBehaviour* Damage() const { return damage; }
};

struct CActorPhysics {
    int field0;
    float mass;           // 4
    int field8;
    float gravityFactor;  // 12
    char field16[12];
    vector3 velocity;     // 28
    vector3 force;        // 40

    void AddForce(const vector3& change) { force += change; }
    bool HasFiniteMass() const { return mass > 0.0f && mass < 1e30f; }
};

struct CActorBody {
    int field0;
    float area;     // 4: INFERRED, scales the drag
    char field8[16];
    float density;  // 24
};

struct CActor {
    char field0[49];
    unsigned char collides;     // 49
    char field50[2];
    unsigned options;           // 52
    char field56[16];
    vector3 position;           // 72
    char field84[32];
    const char* name;           // 116
    char field120[28];
    vector3 size;               // 148
    int field160;
    CCollisionGeometry* collision;  // 164
    char field168[108];
    CActorPhysics* physics;     // 276
    CActorBody* body;           // 280
    vector3 delta;              // 284
    char field296[228];
    CActorAssociates* associates;  // 524
    char field528[12];
    int field540;
    int field544;
    char field548[60];
    const void* methods;        // 608

    const vector3& Position() const { return position; }
    const vector3& Size() const { return size; }
    bool HasOptions(unsigned mask) const { return (options & mask) != 0; }
    bool HasFiniteMass() const { return physics && physics->HasFiniteMass(); }
    float Mass() const { return physics ? physics->mass : 0.0f; }
    float GravityFactor() const { return physics ? physics->gravityFactor : 0.0f; }
    float Density() const { return body ? body->density : 0.0f; }
    float Area() const { return body ? body->area : 0.0f; }
    // INFERRED: two ways to read the same member. Retail tests the pointer differently at the two places.
    CDamageBehaviour* Damage() const { return associates ? associates->Damage() : 0; }
    CDamageBehaviour* DamageBehaviour() const {
        bool none = associates == 0;
        return none ? 0 : associates->damage;
    }
    const vector3& Velocity() const { return physics ? physics->velocity : m_ZeroVector__6CActor; }
    CActorPhysics* Physics() {
        if (!physics) AddPhysics__6CActorFv(this);
        return physics;
    }
    void AddForce(const vector3& force) { physics->force += force; }
    void AddDelta(const vector3& change) { delta += change; }
};

// The virtual table of CActor is at 608; only the entry that a region calls is named (INFERRED).
struct CActorMethods {
    char field0[608];
#define UNUSED4(n) virtual void n##0(); virtual void n##1(); virtual void n##2(); virtual void n##3();
#define UNUSED8(n) UNUSED4(n##a) UNUSED4(n##b)
    UNUSED8(a) UNUSED8(b) UNUSED8(c) UNUSED8(d) UNUSED8(e)
    virtual void ApplyRank(int rank, float power);
#undef UNUSED8
#undef UNUSED4
};

struct RegionAllocator {
    RegionAllocator() {}
};
struct CRegion;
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
struct CPath {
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

struct CRegion : CActor {
    int field612;
    float drag;             // 616
    CRegion* mergedInto;    // 620
    unsigned appliesTo;     // 624: "r_at"
    int targetsItself;      // 628: "r_tt"
    int rank;               // 632: "r_nk"
    float rankPower;        // 636: "r_np"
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
