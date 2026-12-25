

#include "game/player.hpp"

extern "C" {

static inline bool IsNull(const CPlayerObject* player) {
    return player->m_mode.Get() == 0;
}

static inline int GetMode(const CPlayerObject* player) {
    return IsNull(player) ? 0 : player->m_mode->m_current;
}

}

int CPlayerObject::PlayAnyModeAnimation() {
    if (GetMode(this) == 2 ||
        GetMode(this) == 3 ||
        GetMode(this) == 4 ||
        GetMode(this) == 5) {
        int bit_set = 1;
        if ((m_privateSettings & 0x00040000) == 0)
            bit_set = 0;
        if (bit_set == 0) {
            goto ret_one;
        }
    }
    return CActor::PlayAnyModeAnimation();
ret_one:
    return 1;
}

extern "C" {
}
