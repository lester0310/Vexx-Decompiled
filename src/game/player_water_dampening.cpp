

#include "game/player.hpp"

extern "C" {
void fn_80177D00(CPlayerObject*);
void FirstPersonOn__13CJinxedCameraFv(void*);

static inline bool IsNull(const CPlayerObject* player) {
    return player->m_mode.Get() == 0;
}

static inline int GetMode(const CPlayerObject* player) {
    return IsNull(player) ? 0 : player->m_mode->m_current;
}

}

void CPlayerObject::FirstPersonOn() {
    void* res = GetJinxedCamera();
    int arg = 0x1a;

    if (GetMode(this) == 0x34 || GetMode(this) == 0x35) {
        fn_80177D00(this);
    } else {
        if (GetMode(this) == 0x3f) {
            arg = 0xd7;
        }
        SetMode(arg);
    }

    FirstPersonOn__13CJinxedCameraFv(res);
}
