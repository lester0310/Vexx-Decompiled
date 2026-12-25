#include "game/player.hpp"

class CJinxedGame {
public:
    char unknown0[276];
    int unknown276;
};

extern "C" {
extern CJinxedGame* _g_JinxedGame;
int IsActive__17CVexxFireBallMode(void*);
void Activate__17CVexxFireBallModeFi(void*, int);
int fn_80180470(void*);
}

static inline int ModeOf(const CActor* actor) {
    int mode = 0;
    if (actor->m_mode.Get()) mode = actor->m_mode->m_current;
    return mode;
}

int CPlayerObject::AttemptToHandleMightyGauntlets() {
    if (ModeOf(this) != 27) {
        void* gauntlets = m_gauntlets;
        if (IsActive__17CVexxFireBallMode(gauntlets)) {
            Activate__17CVexxFireBallModeFi(gauntlets, 0);
        } else if (fn_80180470(this)) {
            if (ModeOf(this) == 24 && _g_JinxedGame->unknown276 != 0) {
                SetMode(242);
            } else {
                SetMode(240);
            }
        }
    }
    return 1;
}
