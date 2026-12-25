extern "C" {
extern void* _g_JinxedGame;
extern const char lbl_80273C84[];

void fn_8019ED04(void*, void*, int);
void* fn_8019ECF0(void*, void*);
void* FindHistoryItem__10CHistoriesCFPCcUs(void*, const char*, unsigned short);
void SetHistoryItem__5CGameFUiiiiiP6CLevel(void*, void*, void*, int, int, int, int);
void SpawnRing__Q28MiniGame17CRingsGameRefereeFP6CActor(void*, void*);

void PlayerLosesRings__Q28MiniGame17CRingsGameRefereeFP13CPlayerObjecti(void* a, void* b, int count) {
    int v = *(int*)((char*)b + 0x5bc);
    fn_8019ED04(a, b, -count);
    void* res = fn_8019ECF0(a, b);
    void* game = _g_JinxedGame;
    void* item = FindHistoryItem__10CHistoriesCFPCcUs(*(void**)((char*)game + 0xb0), lbl_80273C84, (unsigned short)(v + 0x1e));
    SetHistoryItem__5CGameFUiiiiiP6CLevel(game, item, res, 0, 0, 1, 0);

    if (count > 0) {
        int i = count;
        do {
            SpawnRing__Q28MiniGame17CRingsGameRefereeFP6CActor(a, b);
        } while (--i);
    }
}
}

