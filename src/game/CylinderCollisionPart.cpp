// Vexx (GJXP51) - CCylinderCollisionPart: an upright cylinder around the origin of the part
// INFERRED: the file name, from the class.
// Range: 0x801229DC - 0x80122B8C (432 bytes, 8 functions). Function names are from the PS2 build.
#pragma implementation "cylinder_collision_part.hpp"
#include "game/Q_Collision.hpp"
#include "game/game_allocator.hpp"
#include "game/x_string_field.hpp"

struct color {
    unsigned int rgba;
    color(const color& other) : rgba(other.rgba) {}
};

#include "game/collision_part_kinds.hpp"

extern "C" {
// Half scale, half scale, negative half scale, and unit radius.
// Boundary tolerance (zero), origin (zero), and wireframe segments (12).
void RenderCylinderWireFrame__9RenderingFRC7vector3RC7vector35colorf(const vector3& center, const vector3& size, const color& lines, float segments);
}

void CCylinderCollisionPart::SetRadius(float radius) { m_radius = radius; }

CCylinderCollisionPart::CCylinderCollisionPart() : CCollisionPart(KIND_CYLINDER) {}

void CCylinderCollisionPart::SetRadius() {
    const vector3& size = m_size;
    float width = size.X >= size.Z ? size.X : size.Z;
    float halfHeight = size.Y * 0.5f;
    float halfWidth = width * 0.5f;
    m_radius = x_sqrt(halfWidth * halfWidth + halfHeight * halfHeight);
}

bool CCylinderCollisionPart::FindCollision(CCollision&, const vector3&, const vector3&, float) const { return false; }

bool CCylinderCollisionPart::ContainsPoint(const vector3& point) const {
    const vector3& size = m_size;
    float x = point.X / (size.X * 0.5f);
    float z = point.Z / (size.Z * 0.5f);
    float top = point.Y - size.Y * 0.5f;
    float bottom = size.Y * -0.5f - point.Y;
    return x * x + z * z <= 1.0f && top <= 0.0f && bottom <= 0.0f;
}

void CCylinderCollisionPart::Render(color lines) const {
    color copy(lines);  // the function below takes a color by value
    vector3 center;
    vector3& origin = center;
    origin.Set(0.0f, 0.0f, 0.0f);
    RenderCylinderWireFrame__9RenderingFRC7vector3RC7vector35colorf(origin, m_size, copy, 12.0f);
}

bool CCylinderCollisionPart::TestIntersectionWithSphere(const vector3&, float) const { return false; }
bool CCylinderCollisionPart::FindIntersectionWithSphere(vector3&, const vector3&, float) const { return false; }
