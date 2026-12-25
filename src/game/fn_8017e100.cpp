

#include "game/player.hpp"

int CPlayerObject::CanCarryActor(const CActor& r4) {
    vector3 v = r4.m_position;
    vector3* pv = &v;
    vector3* r3_pos = &m_position;
    v.x -= r3_pos->x;
    pv->y -= r3_pos->y;
    pv->z -= r3_pos->z;
    int b1 = 1;
    if ((r4.unknown56 & 1) == 0) b1 = 0;
    if (b1 != 0) {
        int b2 = 0;
        int b3 = 1;
        if ((m_settings & 128) == 0) b3 = 0;
        if (b3 != 0) {
            if (m_isActive != 0) {
                int b4 = 1;
                if (m_collision.Get() == 0) b4 = 0;
                if (b4 != 0) {
                    b2 = 1;
                }
            }
        }
        if (b2 != 0) {
            int b5 = 1;
            if ((r4.m_settings & 0x00100000) == 0) b5 = 0;
            if (b5 != 0) {
                if (ActorProximityAllowsActivation(r4) != 0) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
