#include "game/player.hpp"

int CPlayerObject::SetMode(const char* arg) {
    int res = 0;
    if (arg != 0) {
        const CActorModeInfo* p = ModeInfo(arg);
        if (p != 0) {
            res = SetMode(p->m_id);
        }
    }
    return res;
}
