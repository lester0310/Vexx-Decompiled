// CPlayerObject::PositionBetweenHandsOnPole (PositionBetweenHandsOnPole__13CPlayerObjectCFv, 380 B).
// Midpoint of the two hand positions, moved by the pole actor's position and
// the actor's world-space offset direction.
// Declaring `point` before `offset` gives retail's stack layout
// (point at 8(r1), offset at 24(r1), worldDir at 40(r1)).

#include "game/player.hpp"

extern "C" {
extern const float lbl_8027A600;
extern const vector3 vPLAYER_OFFSET_FROM_HAND_MIDPT_WHEN_ON_POLE;
}

vector3 CPlayerObject::PositionBetweenHandsOnPole() const {
    vector3 point;
    vector3 offset = unknown2712[1];
    offset -= unknown2712[0];
    offset *= lbl_8027A600; // 0.5f
    point = unknown2712[0];
    point += offset;
    vector3 worldDir = WorldDirection(vPLAYER_OFFSET_FROM_HAND_MIDPT_WHEN_ON_POLE);
    point += m_pole->m_position;
    point += worldDir;
    return point;
}
