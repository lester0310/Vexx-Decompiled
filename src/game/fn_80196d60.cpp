// MATCHING: 35/35 instructions (140 B). Exact match.

#include "game/player.hpp"

void CPlayerObject::TurnPlayerByRadians(float dt) {
    m_oldParts |= 2;
    m_rotation.EditAngles().y += dt;
}
