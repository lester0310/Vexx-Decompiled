extern const char lbl_80273C84[];

class CJinxedGame {
public:
    char pad[0xb0];
    void* m_histories;
};

extern "C" {
extern CJinxedGame* _g_JinxedGame;
void ResetHistoryToStartOfGame__Q28MiniGame16CMiniGameRefereeCFv();
int FindHistoryItem__10CHistoriesCFPCcUs(const void*, const char*, unsigned short);
void SetHistoryItem__5CGameFUiiiiiP6CLevel(void*, int, int, int, int, int, int);
void ResetHistoryToStartOfGame__Q28MiniGame17CRingsGameRefereeCFv();
}

void ResetHistoryToStartOfGame__Q28MiniGame17CRingsGameRefereeCFv() {
    ResetHistoryToStartOfGame__Q28MiniGame16CMiniGameRefereeCFv();
    CJinxedGame* game = _g_JinxedGame;
    int item = FindHistoryItem__10CHistoriesCFPCcUs(game->m_histories, lbl_80273C84, 0xc);
    SetHistoryItem__5CGameFUiiiiiP6CLevel(game, item, 3, 0, 0, 1, 0);
}
