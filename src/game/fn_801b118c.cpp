extern const char lbl_80273BF4[];

extern "C" {
extern void* _g_JinxedGame;
void EndRound__Q26Bosses5CSumoFii(void*, int, int);
int FindHistoryItem__10CHistoriesCFPCcUs(void*, const char*, unsigned short);
void SetHistoryItem__5CGameFUiiiiiP6CLevel(void*, int, int, int, int, int, int);
void End__6CActorFv(void*);

static inline void ResetHist(unsigned short id) {
    void* game = _g_JinxedGame;
    int item = FindHistoryItem__10CHistoriesCFPCcUs(*(void**)((char*)game + 0xB0), lbl_80273BF4, id);
    SetHistoryItem__5CGameFUiiiiiP6CLevel(game, item, 0, 0, 0, 1, 0);
}

void End__Q26Bosses5CSumoFv(void* actor) {
    int type = 0;
    void* p = *(void**)((char*)actor + 0x144);
    if (p != 0) {
        type = *(int*)p;
    }
    if (type == 0x17) {
        EndRound__Q26Bosses5CSumoFii(actor, 0, 1);
    }

    ResetHist(0x35);
    ResetHist(0x36);
    ResetHist(0x37);

    End__6CActorFv(actor);
}
}
