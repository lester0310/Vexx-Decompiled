

#include "game/player.hpp"

int CPlayerObject::IsFlinching() {
    CActorMode* s = m_mode.Get();
    int v = 0;
    int ret = 0;
    int b = (s == 0);
    if (!b) v = s->m_current;
    if (v == 0x69) goto yes;
    int v2;
    v2 = 0;
    if (!b) v2 = s->m_current;
    if (v2 == 0x6a) {
    yes:
        ret = 1;
    }
    return ret;
}
