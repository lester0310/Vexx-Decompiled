// Vexx (GJXP51) - CCylinderCollisionPart: an upright cylinder around the origin of the part
// INFERRED: the file name, from the class.
// Range: 0x801229DC - 0x80122B8C (432 bytes, 8 functions). Function names are from the PS2 build.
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
extern const float lbl_8026E30C, lbl_8026E310, lbl_8026E314, lbl_8026E318;
// Boundary tolerance (zero), origin (zero), and wireframe segments (12).
extern const float lbl_8026E31C, lbl_8026E320, lbl_8026E324;
void RenderCylinderWireFrame__9RenderingFRC7vector3RC7vector35colorf(const vector3& center, const vector3& size, const color& lines, float segments);
}

void CCylinderCollisionPart::SetRadius(float radius) { m_radius = radius; }

CCylinderCollisionPart::CCylinderCollisionPart() : CCollisionPart(KIND_CYLINDER) {}

void CCylinderCollisionPart::SetRadius() {
    const vector3& size = m_size;
    float width = size.X >= size.Z ? size.X : size.Z;
    float halfHeight = size.Y * lbl_8026E30C;
    float halfWidth = width * lbl_8026E30C;
    m_radius = x_sqrt(halfWidth * halfWidth + halfHeight * halfHeight);
}

bool CCylinderCollisionPart::FindCollision(CCollision&, const vector3&, const vector3&, float) const { return false; }

bool CCylinderCollisionPart::ContainsPoint(const vector3& point) const {
    const vector3& size = m_size;
    float x = point.X / (size.X * lbl_8026E310);
    float z = point.Z / (size.Z * lbl_8026E310);
    float top = point.Y - size.Y * lbl_8026E310;
    float bottom = size.Y * lbl_8026E314 - point.Y;
    return x * x + z * z <= lbl_8026E318 && top <= lbl_8026E31C && bottom <= lbl_8026E31C;
}

void CCylinderCollisionPart::Render(color lines) const {
    color copy(lines);  // the function below takes a color by value
    vector3 center;
    vector3& origin = center;
    origin.Set(lbl_8026E320, lbl_8026E320, lbl_8026E320);
    RenderCylinderWireFrame__9RenderingFRC7vector3RC7vector35colorf(origin, m_size, copy, lbl_8026E324);
}

bool CCylinderCollisionPart::TestIntersectionWithSphere(const vector3&, float) const { return false; }
bool CCylinderCollisionPart::FindIntersectionWithSphere(vector3&, const vector3&, float) const { return false; }
