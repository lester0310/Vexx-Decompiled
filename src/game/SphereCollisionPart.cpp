// Vexx (GJXP51) - CSphereCollisionPart: a sphere or an ellipsoid around the origin of the part
// Range: 0x801231F8 - 0x80123678 (1152 bytes, 10 functions). INFERRED: the file name, from the class.
// Built with -mps-float. Owns .rodata 0x8026E420-0x8026E48C.
#pragma implementation "sphere_collision_part.hpp"
#include "game/actor.hpp"
#include "game/color.hpp"
#include "game/collision_part_kinds.hpp"

// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_8026E420[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8026E44C[] = "OS HALTED in DebugHalt()\n";

namespace Intersection {
// The contact of a moving sphere and a segment
struct CSphereToSegmentContact : CContact {
    CSphereToSegmentContact() {}

    float m_position;    // 28
    int m_mayTouchEnds;  // 32
    int unknown36;
};
bool MovingPointCollidesWithSphere(CSphereToSegmentContact& contact, const vector3& start, const vector3& movement, const vector3& center, float radius);
}
namespace Rendering {
void RenderEllipsoidWireFrame(const vector3& center, const vector3& radii, color lines, float segments);
}

static inline float LargerOf(float a, float b) { return a >= b ? a : b; }
static inline float Dot(const vector3& a, const vector3& b) { return a.x * b.x + a.y * b.y + a.z * b.z; }

// Does the ray move into the sphere? A ray that does not move always counts.
static inline bool IsMovingInto(const vector3& start, const vector3& movement, const vector3& center) {
    bool isInto = true;
    const float limit = -0.0001f;
    if (movement.LengthSquared() > 0.0f) {
        float approach = Dot(movement, start - center);
        if (approach >= limit) isInto = false;
    }
    return isInto;
}

// 0x801231F8: collides a moving sphere with this sphere.
// The PS2 build has the second half as a function of its own, FinalizeRayCollisionWithSphere.
bool CSphereCollisionPart::FindCollision(CCollision& collision, const vector3& start, const vector3& movement, float radius) const {
    Intersection::CSphereToSegmentContact contactStorage;
    Intersection::CSphereToSegmentContact& contact = contactStorage;
    vector3 center(0.0f, 0.0f, 0.0f);
    bool isFound = Intersection::MovingPointCollidesWithSphere(contact, start, movement, center, m_radius + radius);
    if (isFound) {
        collision.Reset(&contact, 0);
        bool isInto = IsMovingInto(start, movement, center);
        if (isInto) collision.Reset(&collision.m_contact, 0);
        isFound = isInto;
    }
    return isFound;
}

CSphereCollisionPart::CSphereCollisionPart() : CCollisionPart(KIND_SPHERE) {
    m_isSphere = 1;
    m_radii.Set(1.0f, 1.0f, 1.0f);
}

void CSphereCollisionPart::SetRadius() {
    m_radius = LargerOf(m_radii.x, LargerOf(m_radii.y, m_radii.z));
    m_isSphere = m_radii.x == m_radii.y && m_radii.x == m_radii.z;
}

void CSphereCollisionPart::SetRadius(float radius) {
    m_radii.Set(radius, radius, radius);
    m_radius = radius;
}

void CSphereCollisionPart::SetRadius(const vector3& radii) {
    m_radii = radii;
    SetRadius();
}

float CSphereCollisionPart::SignedDistanceToBoundary(const vector3& point) const {
    float distance;
    if (m_isSphere)
        distance = point.Length() - m_radius;
    else
        distance = 0.0f;
    return distance;
}

bool CSphereCollisionPart::ContainsPoint(const vector3& point) const {
    bool isInside;
    if (m_isSphere) {
        isInside = point.LengthSquared() <= m_radius * m_radius;
    } else {
        float x = point.x / m_radii.x;
        float y = point.y / m_radii.y;
        float z = point.z / m_radii.z;
        isInside = x * x + y * y + z * z <= 1.0f;
    }
    return isInside;
}

void CSphereCollisionPart::Render(color lines) const {
    Rendering::RenderEllipsoidWireFrame(vector3(0.0f, 0.0f, 0.0f), m_radii, lines, 12.0f);
}

bool CSphereCollisionPart::TestIntersectionWithSphere(const vector3& center, float radius) const {
    float reach = radius + m_radius;
    return center.LengthSquared() <= reach * reach;
}

// 0x801235B0: the nearest point of the sphere within a distance
bool CSphereCollisionPart::FindIntersectionWithSphere(vector3& closest, const vector3& center, float radius) const {
    bool isFound = false;
    float squared = center.LengthSquared();
    float reach = radius + m_radius;
    if (squared <= reach * reach) {
        isFound = true;
        if (squared <= m_radius * m_radius) {
            closest.Set(0.0f, 0.0f, 0.0f);
        } else {
            float scale = m_radius / x_sqrt__Ff(squared);
            closest.x = center.x * scale;
            closest.y = center.y * scale;
            closest.z = center.z * scale;
        }
    }
    return isFound;
}

// No function here reads this constant: it belongs to a function that the original linker removed.
extern const float lbl_8026E488 = 0.0f;
