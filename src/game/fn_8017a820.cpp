#include "game/player.hpp"

extern "C" {
extern const float lbl_8027A654; // 3.0f
extern const float lbl_8027A658; // 0.0f

void fn_801979FC(CPlayerObject*);

}

void CPlayerObject::Fall(int arg1) {
    CActorMode* p144 = m_mode.Get();
    int mode = 0;
    if (p144 != 0) {
        mode = p144->m_current;
    }

    if (mode == 0x1e) {
        return;
    }

    int b = 0;
    if (m_powerup == 1 && GroundClearanceToGlide() != 0) {
        b = 1;
    }

    if (arg1 == 0) {
        float f13 = lbl_8027A654;
        const float* pf0 = &lbl_8027A658;
        CLevel* level = m_level;
        m_airControlLockoutTime = f13;
        m_airControl = *pf0;
        m_touchFrame = level->m_frame;
    }

    if (b != 0) {
        fn_801979FC(this);
        return;
    }

    int nextMode = 0x1e;
    bool d30 = m_carried != 0;
    if (d30) {
        nextMode = 0xb;
    } else if (mode == 0x1f) {
        nextMode = 0x20;
    }

    SetMode(nextMode);
}
