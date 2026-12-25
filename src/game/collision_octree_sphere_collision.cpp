// Vexx (GJXP51) - CollisionOctree::CFace: the test of one face against a moving sphere
// Range: 0x801213C0 - 0x80121D98 (2520 bytes, 1 function). Built with -mps-float. Owns .rodata 0x8026E0FC-0x8026E108.
//
// Member names are descriptive.
#include "game/collision_octree_face.hpp"

struct SphereCast {
    vector3 m_start;    // 0
    float m_radius;     // 12
    vector3 m_movement; // 16
};
struct Contact {
    float m_fraction;     // 0
    vector3 m_touchPoint; // 4
    vector3 m_normal;     // 16

    Contact() {}
    float Fraction() const { return m_fraction; }
};
struct SegmentContact : Contact {
    float m_position;     // 28, along the segment: 0 at its start, 1 at its end
    int m_mayTouchEnds;   // 32

    SegmentContact() {}
};

extern "C" {
extern int lbl_802A6490; // number of sphere tests
extern int lbl_802A6494; // number of sphere tests that ended at the plane
extern int lbl_802A6498; // number of edge tests
extern int lbl_802A649C; // number of times that vertices were tested
// Intersection::MovingSphereCollidesWithLine
bool MovingSphereCollidesWithLine__12IntersectionFRQ212Intersection23CSphereToSegmentContactRC7vector3RC7vector3fRC7vector3RC7vector3(SegmentContact& contact, const vector3& start, const vector3& movement, float radius, const vector3& a, const vector3& b);
// Intersection::MovingSphereCollidesWithPoint
bool MovingSphereCollidesWithPoint__12IntersectionFRQ212Intersection8CContactRC7vector3RC7vector3fRC7vector3(Contact& contact, const vector3& start, const vector3& movement, float radius, const vector3& point);

bool FindCollisionFromSphere__Q215CollisionOctree5CFaceCFR10CCollisionRC11CSphereCast(const Face* self, CCollision& collision, const SphereCast& cast) {
    vector3 center;
    vector3 projected;
    float fraction = 0.0f;
    ++lbl_802A6490;
    vector3 offset = cast.m_start - *self->m_vertices[0];
    float startDistance = offset.Dot(self->m_normal);
    float radius = cast.m_radius;
    if (startDistance < 0.0f) {
        ++lbl_802A6494;
        return false;
    }
    float change = cast.m_movement.Dot(self->m_normal);
    if (change >= 0.0f || startDistance + change >= radius) {
        ++lbl_802A6494;
        return false;
    }
    if (lbl_802A6478 && (self->m_flagBytes[Face::KINDS_BYTE] & lbl_802A6478))
        return false;

    if (startDistance <= radius) {
        fraction = 0.0f;
        center = cast.m_start;
        projected = cast.m_start - self->m_normal * startDistance;
    } else {
        fraction = (radius - startDistance) / change;
        center = cast.m_movement * fraction + cast.m_start;
        projected = center - self->m_normal * radius;
    }

    bool testEdges = false;
    bool found = self->IsInside(projected, *self->m_vertices[0], *self->m_vertices[1], *self->m_vertices[2], 0.01f);
    if (found) {
        Reset__10CCollisionFPCQ212Intersection8CContactPCQ210CCollision5CFace(&collision, 0, self);
        collision.m_contact.m_normal = self->m_normal;
        collision.m_contact.m_fraction = fraction;
        collision.m_contact.m_touchPoint = projected;
    } else {
        testEdges = true;
    }

    bool testVertices = false;
    int testVertex[3];
    if (testEdges) {
        SegmentContact contacts[3];
        int closest = -1;
        int count = 0;
        for (int i = 0; i < 3; ++i) {
            ++lbl_802A6498;
            testVertex[i] = 0;
            const int next = (i + 1) % 3;
            if (self->m_flags & (0x40000000 >> i)) {
                testVertices = true;
                testVertex[i] = 1;
                testVertex[next] = 1;
            } else if (MovingSphereCollidesWithLine__12IntersectionFRQ212Intersection23CSphereToSegmentContactRC7vector3RC7vector3fRC7vector3RC7vector3(contacts[i], cast.m_start, cast.m_movement, radius, *self->m_vertices[i], *self->m_vertices[next])) {
                ++count;
                if (contacts[i].m_position < 0.0f) {
                    if (contacts[i].m_mayTouchEnds) {
                        testVertices = true;
                        testVertex[i] = 1;
                    }
                } else if (contacts[i].m_position > 1.0f) {
                    if (contacts[i].m_mayTouchEnds) {
                        testVertices = true;
                        testVertex[next] = 1;
                    }
                } else if (closest < 0 || contacts[i].Fraction() < contacts[closest].Fraction()) {
                    closest = i;
                }
            }
        }
        if (count && closest >= 0) {
            testVertices = false;
            found = true;
            Reset__10CCollisionFPCQ212Intersection8CContactPCQ210CCollision5CFace(&collision, &contacts[closest], self);
            collision.m_targetEdge = closest;
        }
    }
    if (!found && testVertices) {
        ++lbl_802A649C;
        Contact contacts[3];
        int closest = -1;
        for (int i = 0; i < 3; ++i) {
            if (testVertex[i] && !(self->m_flags & (0x08000000 >> i))) {
                if (MovingSphereCollidesWithPoint__12IntersectionFRQ212Intersection8CContactRC7vector3RC7vector3fRC7vector3(contacts[i], cast.m_start, cast.m_movement, radius, *self->m_vertices[i])) {
                    if (closest < 0 || contacts[i].Fraction() < contacts[closest].Fraction())
                        closest = i;
                }
            }
        }
        if (closest >= 0) {
            found = true;
            Reset__10CCollisionFPCQ212Intersection8CContactPCQ210CCollision5CFace(&collision, &contacts[closest], self);
            collision.m_targetVertex = closest;
        }
    }
    return found;
}
}
