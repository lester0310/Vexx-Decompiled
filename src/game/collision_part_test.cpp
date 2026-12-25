#include "game/Q_Collision.hpp"

#include "game/game_allocator.hpp"
#include "game/x_string_field.hpp"
#include "game/collision_part.hpp"

extern "C" {
extern const float lbl_8026E21C;  // 0.0f
extern const float lbl_8026E220;  // 0.0f
}

void CCollisionPart::Initialize() {
    m_isActive = 1;
    m_radius = lbl_8026E21C;
    m_isSolid = 1;
}

bool CCollisionPart::ContainsPoint(const vector3& point) const { return SignedDistanceToBoundary(point) <= lbl_8026E220; }

bool CCollisionPart::TestIntersectionWithSphere(const vector3& center, float radius) const {
    vector3 closest;
    return FindIntersectionWithSphere(closest, center, radius);
}
