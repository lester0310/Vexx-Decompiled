#ifndef GAME_OCTREE_COLLISION_PART_HPP
#define GAME_OCTREE_COLLISION_PART_HPP
// COctreeCollisionPart: the octree kind of CCollisionPart. Class and function names are from the PS2 build.

#pragma interface  // OctreeCollisionPart.cpp writes the method table

#include "game/collision_part.hpp"

class COctreeCollisionPart : public CCollisionPart {    // 60 bytes
public:
    const CCollisionOctree* m_octree;   // 56

    COctreeCollisionPart(const CCollisionOctree* octree);
    virtual ~COctreeCollisionPart();
    virtual void SetRadius();
    virtual bool FindCollision(CCollision& collision, const vector3& start, const vector3& movement, float radius) const;
    virtual float SignedDistanceToBoundary(const vector3& point) const;
    virtual bool ContainsPoint(const vector3& point) const;
    virtual bool TestIntersectionWithSphere(const vector3& center, float radius) const;
    virtual bool FindIntersectionWithSphere(vector3& closest, const vector3& center, float radius) const;
    virtual void Render(color lines) const;
};
#endif
