#ifndef GAME_COLLISION_PART_KINDS_HPP
#define GAME_COLLISION_PART_KINDS_HPP
// The four kinds of CCollisionPart. Class and function names are from the PS2 build.

// The method tables are linked from the retail data section, not emitted here.
#pragma interface

#include "game/collision_part.hpp"

#define COLLISION_PART_FUNCTIONS                                                                                        \
    virtual void SetRadius();                                                                                           \
    virtual bool FindCollision(CCollision& collision, const vector3& start, const vector3& movement, float radius) const; \
    virtual float SignedDistanceToBoundary(const vector3& point) const;                                                 \
    virtual bool ContainsPoint(const vector3& point) const;                                                             \
    virtual bool TestIntersectionWithSphere(const vector3& center, float radius) const;                                 \
    virtual bool FindIntersectionWithSphere(vector3& closest, const vector3& center, float radius) const;               \
    virtual void Render(color lines) const;

class CSphereCollisionPart : public CCollisionPart {    // or an ellipsoid; 72 bytes
public:
    int m_isSphere;                     // 56
    vector3 m_radii;                    // 60

    CSphereCollisionPart();
    virtual ~CSphereCollisionPart();
    virtual void SetRadius(float radius);
    void SetRadius(const vector3& radii);
    COLLISION_PART_FUNCTIONS
};
class CBoxCollisionPart : public CCollisionPart {       // 68 bytes
public:
    vector3 m_halfSize;                 // 56

    CBoxCollisionPart();
    virtual ~CBoxCollisionPart();
    COLLISION_PART_FUNCTIONS
};
class CCylinderCollisionPart : public CCollisionPart {  // 68 bytes
public:
    vector3 m_size;                     // 56

    CCylinderCollisionPart();
    virtual ~CCylinderCollisionPart();
    virtual void SetRadius(float radius);
    COLLISION_PART_FUNCTIONS
};
class COctreeCollisionPart : public CCollisionPart {    // 60 bytes
public:
    const CCollisionOctree* m_octree;   // 56

    COctreeCollisionPart(const CCollisionOctree* octree);
    virtual ~COctreeCollisionPart();
    COLLISION_PART_FUNCTIONS
};
#undef COLLISION_PART_FUNCTIONS
#endif
