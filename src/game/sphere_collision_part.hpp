#ifndef GAME_SPHERE_COLLISION_PART_HPP
#define GAME_SPHERE_COLLISION_PART_HPP
// CSphereCollisionPart: the sphere kind of CCollisionPart. Class and function names are from the PS2 build.

#pragma interface  // SphereCollisionPart.cpp writes the method table

#include "game/collision_part.hpp"

class CSphereCollisionPart : public CCollisionPart {    // or an ellipsoid; 72 bytes
public:
    int m_isSphere;                     // 56
    vector3 m_radii;                    // 60

    CSphereCollisionPart();
    virtual ~CSphereCollisionPart();
    virtual void SetRadius(float radius);
    void SetRadius(const vector3& radii);
    virtual void SetRadius();
    virtual bool FindCollision(CCollision& collision, const vector3& start, const vector3& movement, float radius) const;
    virtual float SignedDistanceToBoundary(const vector3& point) const;
    virtual bool ContainsPoint(const vector3& point) const;
    virtual bool TestIntersectionWithSphere(const vector3& center, float radius) const;
    virtual bool FindIntersectionWithSphere(vector3& closest, const vector3& center, float radius) const;
    virtual void Render(color lines) const;
};
#endif
