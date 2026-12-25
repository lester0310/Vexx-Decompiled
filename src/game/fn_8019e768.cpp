extern "C" {
extern void* _g_JinxedGame;
extern void* __vt__Q28MiniGame16CMiniGameReferee;
extern const char lbl_80273BF4[];

void* FindHistoryItem__10CHistoriesCFPCcUs(void* histories, const char* name, unsigned short id);
void SetHistoryItem__5CGameFUiiiiiP6CLevel(void* game, void* item, int, int, int, int, int);
void ResetHistoryToStartOfGame__Q28MiniGame16CMiniGameRefereeCFv(void* self);
void __dt__13CStateMachineFv(void* self, int flags);

void __dt__Q28MiniGame16CMiniGameRefereeFv(void* self, int flags) {
    void* vtable = &__vt__Q28MiniGame16CMiniGameReferee;
    void* game = _g_JinxedGame;
    *(void**)((char*)self + 0x260) = vtable;
    void* item = FindHistoryItem__10CHistoriesCFPCcUs(*(void**)((char*)game + 0xb0), lbl_80273BF4, 0x80);
    SetHistoryItem__5CGameFUiiiiiP6CLevel(game, item, 0, 0, 0, 1, 0);
    if (*(void**)((char*)self + 0x2C8) != 0) {
        *(void**)((char*)self + 0x2C8) = 0;
        ResetHistoryToStartOfGame__Q28MiniGame16CMiniGameRefereeCFv(self);
    }
    __dt__13CStateMachineFv(self, flags);
}
}
