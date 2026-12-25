#include "game/player.hpp"

struct ModeEntry {
    int id;
    int pad[3];
    float* pSpeed;
};

extern "C" {
extern ModeEntry lbl_8031D470[194];
extern void* _g_JinxedGame;
int VexxPowerIsOn__11CJinxedGameCFv(void* game);

static inline ModeEntry* FindModeEntry(int id) {
    for (int i = 0; i < 194; i++) {
        if (lbl_8031D470[i].id == id) {
            return &lbl_8031D470[i];
        }
    }
    return 0;
}

}

float CPlayerObject::CurrentRateOfDeceleration() const {
    CActorMode* pMode = m_mode.Get();
    int curId = pMode ? pMode->m_current : 0;
    float speed = *FindModeEntry(curId)->pSpeed;

    pMode = m_mode.Get();
    int isNull = (pMode == 0);
    int m = 0;
    if (!isNull)
        m = pMode->m_current;

    switch (m) {
    case 47:
    case 48:
    case 49:
        speed = m_parameters.fClimbLeapLeftRightInitialXVelocity;
        break;
    case 33:
    case 34:
    case 35:
        speed = m_parameters.fGlidingMaximumForwardSpeed;
        break;
    case 30:
        if (m_powerup == 2) {
            speed = m_parameters.fStoneMaxHVelocity;
        } else {
            int prevId = 0;
            if (!isNull)
                prevId = pMode->m_previous;
            speed = *FindModeEntry(prevId)->pSpeed;
        }
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 36:
        if (m_powerup == 2) {
            speed = m_parameters.fStoneMaxHVelocity;
        }
        if (VexxPowerIsOn__11CJinxedGameCFv(_g_JinxedGame) != 0) {
            speed *= m_parameters.unknown1224;
        }
        break;
    }
    return speed;
}
