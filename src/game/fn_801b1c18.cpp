extern const char lbl_80273BF4[];

extern "C" {
extern void* _g_JinxedGame;
int FindHistoryItem__10CHistoriesCFPCcUs(void*, const char*, unsigned short);
int HistoryItemValue__5CGameFUi(void*, int);
void SetHistoryItem__5CGameFUiiiiiP6CLevel(void*, int, int, int, int, int, int);

void EndRound__Q26Bosses5CSumoFii(void* arg1, int arg2, int arg3) {
    void** new_var;
    unsigned short id = 0x36;
    if (arg2 != 0) {
        id = 0x37;
    }
    void* game = _g_JinxedGame;
    void* histories = *(void**)((char*)game + 0xB0);
    int item = FindHistoryItem__10CHistoriesCFPCcUs(histories, lbl_80273BF4, id);
    int count = HistoryItemValue__5CGameFUi(game, item) + 1;
    game = _g_JinxedGame;
    histories = *(void**)((char*)game + 0xB0);
    int item2 = FindHistoryItem__10CHistoriesCFPCcUs(histories, lbl_80273BF4, id);
    new_var = &game;
    SetHistoryItem__5CGameFUiiiiiP6CLevel(game, item2, count, 0, 0, 1, 0);

    if (arg3 == 0) {
        game = _g_JinxedGame;
        histories = *(void**)((char*)(*new_var) + 0xB0);
        int item3 = FindHistoryItem__10CHistoriesCFPCcUs(histories, lbl_80273BF4, 0x35);
        int count2 = HistoryItemValue__5CGameFUi(*new_var, item3) + 1;
        game = _g_JinxedGame;
        histories = *(void**)((char*)game + 0xB0);
        int item4 = FindHistoryItem__10CHistoriesCFPCcUs(histories, lbl_80273BF4, 0x35);
        SetHistoryItem__5CGameFUiiiiiP6CLevel(*new_var, item4, count2, 0, 0, 1, 0);
    }
}
}
