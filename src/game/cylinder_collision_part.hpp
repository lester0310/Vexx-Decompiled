#ifndef GAME_CYLINDER_COLLISION_PART_HPP
#define GAME_CYLINDER_COLLISION_PART_HPP
// CCylinderCollisionPart: the cylinder kind of CCollisionPart. Class and function names are from the PS2 build.

#pragma interface  // CylinderCollisionPart.cpp writes the method table

#include "game/collision_part.hpp"

class CCylinderCollisionPart : public CCollisionPart {  // 68 bytes
public:
    vector3 m_size;                     // 56

    CCylinderCollisionPart();
    virtual ~CCylinderCollisionPart();
    virtual void SetRadius(float radius);
    virtual void SetRadius();
    virtual bool FindCollision(CCollision& collision, const vector3& start, const vector3& movement, float radius) const;
    virtual float SignedDistanceToBoundary(const vector3& point) const;
    virtual bool ContainsPoint(const vector3& point) const;
    virtual bool TestIntersectionWithSphere(const vector3& center, float radius) const;
    virtual bool FindIntersectionWithSphere(vector3& closest, const vector3& center, float radius) const;
    virtual void Render(color lines) const;
};
#endif
