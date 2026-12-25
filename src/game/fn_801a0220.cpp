extern "C" {
extern void* _g_JinxedGame;
extern const char lbl_80273C84[];

void fn_8019ED04(void*, void*, int);
void* fn_8019ECF0(void*, void*);
void* FindHistoryItem__10CHistoriesCFPCcUs(void*, const char*, unsigned short);
void SetHistoryItem__5CGameFUiiiiiP6CLevel(void*, void*, void*, int, int, int, int);

void HandleRingCollision__Q28MiniGame17CRingsGameRefereeFP13CPlayerObjectP6CActor(void* a, void* b, void* c) {
    int v = *(int*)((char*)b + 0x5bc);
    fn_8019ED04(a, b, 1);
    *(int*)((char*)a + 0x3cc) -= 1;
    void* res = fn_8019ECF0(a, b);
    void* game = _g_JinxedGame;
    void* item = FindHistoryItem__10CHistoriesCFPCcUs(*(void**)((char*)game + 0xb0), lbl_80273C84, (unsigned short)(v + 0x1e));
    SetHistoryItem__5CGameFUiiiiiP6CLevel(game, item, res, 0, 0, 1, 0);

    char* vtbl = *(char**)((char*)c + 0x260);
    short off = *(short*)(vtbl + 0x1b8);
    typedef void (*VFunc)(void*);
    VFunc fn = *(VFunc*)(vtbl + 0x1bc);
    fn((char*)c + off);
}
}

