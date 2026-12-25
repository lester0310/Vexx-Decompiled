#include "game/player.hpp"

extern "C" {
extern void* _g_JinxedGame;
int VexxPowerIsOn__11CJinxedGameCFv(void*);

}

int CPlayerObject::AttemptToHandleFlareKick() {
    do {
        int arg = VexxPowerIsOn__11CJinxedGameCFv(_g_JinxedGame) ? 0xd3 : 0x5b;
        SetMode(arg);
    } while (0);
    return 1;
}
