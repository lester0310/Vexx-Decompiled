#include "game/player.hpp"

extern "C" {
extern void* _g_JinxedGame;
int HistoryItemValue__5CGameFUi(void*, int);
}

int CPlayerObject::HealthInHistory() {
    return HistoryItemValue__5CGameFUi(_g_JinxedGame, m_healthItem);
}
