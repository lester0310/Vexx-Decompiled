// Vexx (GJXP51) - CollisionOctree::CFace: the test of one face against a ray
// Range: 0x80120284 - 0x801213C0 (4412 bytes, 1 function). Owns .rodata 0x8026E0E4-0x8026E0F0.
//
// Member names are descriptive.

#include "game/collision_octree_face.hpp"

extern "C" {
extern int lbl_802A6488; // number of ray tests
extern int lbl_802A648C; // number of ray tests that ended at the plane

bool FindCollisionWithRay__Q215CollisionOctree5CFaceCFR10CCollisionRC7vector3RC7vector3(const Face* self, CCollision& collision, const vector3& start, const vector3& movement) {
    vector3 projected;
    bool found = false;
    float fraction = 0.0f;
    ++lbl_802A6488;
    vector3 vertex = *self->m_vertices[0];
    vector3 offset = start - vertex;
    float startDistance = offset.Dot(self->m_normal);
    float change = movement.Dot(self->m_normal);
    float endDistance = startDistance + change;
    if (endDistance >= 0.01f || change >= 0.0f) {
        ++lbl_802A648C;
        return false;
    }
    if (lbl_802A6478 && (self->m_flagBytes[Face::KINDS_BYTE] & lbl_802A6478))
        return false;

    bool isAtPlane = false;
    bool reachesFront = false;
    bool reachesPlane = false;
    if (startDistance >= 0.01f) {
        reachesFront = true;
        reachesPlane = endDistance < 0.0f;
    } else if (startDistance >= 0.0f) {
        isAtPlane = true;
        reachesPlane = endDistance < 0.0f;
    } else if (startDistance >= -0.01f) {
        isAtPlane = true;
    } else {
        ++lbl_802A648C;
        return false;
    }

    const vector3& a = *self->m_vertices[0];
    const vector3& b = *self->m_vertices[1];
    const vector3& c = *self->m_vertices[2];
    vector3 point(0.0f, 0.0f, 0.0f);
    if (!found && isAtPlane) {
        point = start;
        projected = point - self->m_normal * point.Dot(self->m_normal);
        if (self->IsInside(projected, a, b, c, 0.01f)) {
            found = true;
            fraction = 0.0f;
        }
    }
    if (!found && reachesFront) {
        fraction = (0.01f - startDistance) / change;
        point = movement * fraction + start;
        projected = point - self->m_normal * point.Dot(self->m_normal);
        if (self->IsInside(projected, a, b, c, 0.01f))
            found = true;
    }
    if (!found && reachesPlane) {
        fraction = -startDistance / change;
        point = movement * fraction + start;
        projected = point;
        if (self->IsInside(projected, a, b, c, 0.01f))
            found = true;
    }
    if (found) {
        Reset__10CCollisionFPCQ212Intersection8CContactPCQ210CCollision5CFace(&collision, 0, self);
        collision.m_contact.m_normal = self->m_normal;
        collision.m_contact.m_fraction = fraction;
        collision.m_contact.m_touchPoint = point;
    }
    return found;
}
}
