// Vexx (GJXP51) - Span Area 1: fn_80197b68
// Address: 0x80197B68 - 0x80197C18 (size 0xB0)
// Symbol: CameraTrackingPosition__13CPlayerObjectFv (CameraTrackingPosition__13CPlayerObjectFv)

#include "game/player.hpp"

vector3 CPlayerObject::CameraTrackingPosition() {
    vector3 result = m_trackingOffset;
    vector3* pos = &m_position;
    CActorMode* phys = m_mode.Get();

    result += *pos;

    int type;
    if (phys != 0) {
        type = phys->m_current;
    } else {
        type = 0;
    }
    if (type == 27) {
        result.y = pos->y;
    } else {
        result.y = m_trackingY;
    }
    return result;
}
