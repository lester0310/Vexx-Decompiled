#include "game/player.hpp"

extern "C" {
extern void* _g_JinxedGame;
void SetHistoryItem__5CGameFUiiiiiP6CLevel(void*, int, int, int, int, int, int);
}

void CPlayerObject::SetLivesLeft(int val) {
    SetHistoryItem__5CGameFUiiiiiP6CLevel(_g_JinxedGame, m_livesItem, val, 0, 0, 1, 0);
}
