

#include "game/player.hpp"

extern const vector3 fPLAYER_POS_RELATIVE_TO_HAND_MIDPOINT_CLIMB_UP;

void CPlayerObject::ClimbLeapAnticipateSetup(CActor& actor) {
    CPlayerObject* player = static_cast<CPlayerObject*>(&actor);
    switch (player->m_climb.m_leapDirection) {
    case 0x40000:
    case 0x50000:
    case 0x60000:
        player->PlayAnyModeAnimationFrom(0xA3);
        break;
    case 0x10000:
    case 0x90000:
        player->PlayAnyModeAnimationFrom(0xA6);
        break;
    case 0x20000:
    case 0xA0000:
        player->PlayAnyModeAnimationFrom(0xA9);
        break;
    case 0x80000:
        player->PlayAnyModeAnimationFrom(0xA3);
        break;
    }
    player->unknown14304 = fPLAYER_POS_RELATIVE_TO_HAND_MIDPOINT_CLIMB_UP;
}
