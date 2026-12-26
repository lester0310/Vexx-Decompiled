// Vexx (GJXP51) - COctreeCollisionPart: fixed geometry as a part of the collision geometry of an actor
// Range: 0x80122DA0 - 0x801231F8 (1112 bytes, 9 functions). INFERRED: the file name, from the class.
// Built with -mps-float. Owns .rodata 0x8026E3C4-0x8026E420.
#pragma implementation "octree_collision_part.hpp"
#include "game/actor.hpp"
#include "game/color.hpp"
#include "game/collision_part_kinds.hpp"

// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_8026E3C4[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8026E3F0[] = "OS HALTED in DebugHalt()\n";

class CSphereCast {
public:
    CSphereCast(const vector3& start, float radius, const vector3& movement) : m_start(start), m_radius(radius), m_movement(movement) {}

    vector3 m_start;
    float m_radius;      // 12
    vector3 m_movement;  // 16
};
// The members that this file uses. The class is in collision_octree.hpp, with another form of vector3.
class CCollisionOctree {
public:
    bool FindCollisionFromRay(CCollision& collision, const vector3& start, const vector3& movement) const;
    bool FindCollisionFromSphere(CCollision& collision, const CSphereCast& cast) const;
    void SetMaterial(CCollision& collision) const;
    float Radius() const;
    float SignedDistanceToBoundary(const vector3& point) const;
    void Render(color tint) const;

    char unknown0[40];
    vector3 m_low;   // 40
    vector3 m_high;  // 52
};

static inline float Absolute(float value) { return value < 0.0f ? -value : value; }
static inline bool IsBetween(float value, float low, float high) {
    bool isBetween = false;
    if (value >= low && value <= high) isBetween = true;
    return isBetween;
}

// 0x80122DA0: is the point between a floor and a ceiling of the octree?
bool COctreeCollisionPart::ContainsPoint(const vector3& point) const {
    const CCollisionOctree* octree = m_octree;
    bool isInside = false;
    const vector3& low = octree->m_low;
    const vector3& high = octree->m_high;
    if (IsBetween(point.x, low.x, high.x) && IsBetween(point.y, low.y, high.y) && IsBetween(point.z, low.z, high.z)) {
        float top = high.y + 1.0f;
        float drop = top - point.y;
        vector3 above(point.x, top, point.z);
        vector3 down(0.0f, -drop, 0.0f);
        CCollision collision;
        if (octree->FindCollisionFromRay(collision, above, down)) {
            float bottom = low.y - 1.0f;
            float rise = point.y - bottom;
            vector3 below(point.x, bottom, point.z);
            vector3 up(0.0f, rise, 0.0f);
            if (octree->FindCollisionFromRay(collision, below, up)) isInside = true;
        }
    }
    return isInside;
}

COctreeCollisionPart::COctreeCollisionPart(const CCollisionOctree* octree) : CCollisionPart(KIND_OCTREE), m_octree(octree) {}

COctreeCollisionPart::~COctreeCollisionPart() {}

// 0x80122FD8: collides a moving point or sphere with the octree
bool COctreeCollisionPart::FindCollision(CCollision& collision, const vector3& start, const vector3& movement, float radius) const {
    bool hit;
    if (radius == 0.0f) {
        hit = m_octree->FindCollisionFromRay(collision, start, movement);
    } else {
        hit = m_octree->FindCollisionFromSphere(collision, CSphereCast(start, radius, movement));
    }
    if (hit && collision.m_face) m_octree->SetMaterial(collision);
    return hit;
}

void COctreeCollisionPart::SetRadius() { m_radius = m_octree->Radius(); }

float COctreeCollisionPart::SignedDistanceToBoundary(const vector3& point) const { return m_octree->SignedDistanceToBoundary(point); }

void COctreeCollisionPart::Render(color lines) const { m_octree->Render(lines); }

bool COctreeCollisionPart::TestIntersectionWithSphere(const vector3& center, float radius) const {
    return m_octree->SignedDistanceToBoundary(center) < radius;
}

// 0x80123158: the nearest point of the octree within a distance
bool COctreeCollisionPart::FindIntersectionWithSphere(vector3& closest, const vector3& center, float radius) const {
    bool isFound = false;
    float boundary = m_octree->SignedDistanceToBoundary(center);
    if (boundary < radius) {
        if (radius > 1.0f || Absolute(boundary) <= 1.0f) {
            closest = center;
            isFound = true;
        }
    }
    return isFound;
}
