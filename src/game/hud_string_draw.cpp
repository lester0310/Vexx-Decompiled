extern const char lbl_80274FA8[];
extern const char lbl_80273C28[];

extern "C" {
extern void* _g_Game;
int x_stricmp__FPCcT0(const char*, const char*);
int FindHistoryItem__10CHistoriesCFPCcUs(void*, const char*, unsigned short);
int VideoSignal__9CHostInfoCFv(void*);
void SetHistoryItem__5CGameFUiiiiiP6CLevel(void*, int, int, int, int, int, int);
void HandleCause__6CActorFsP6CActorPCv(void*, int, void*, const char*);

void fn_80159BE0(void* arg1, int arg2, void* arg3, const char* arg4) {
    if (arg2 == 6) {
        if (arg4 != 0 && x_stricmp__FPCcT0(arg4, lbl_80274FA8) == 0) {
            void* histories = *(void**)((char*)_g_Game + 0xB0);
            int item = FindHistoryItem__10CHistoriesCFPCcUs(histories, lbl_80273C28, 9);
            void* p98 = *(void**)((char*)_g_Game + 0x98);
            if (VideoSignal__9CHostInfoCFv(p98) == 0) {
                SetHistoryItem__5CGameFUiiiiiP6CLevel(_g_Game, item, 0, 0, 0, 1, 0);
            } else if (*(int*)((char*)*(void**)((char*)_g_Game + 0x98) + 0x10) == 4) {
                SetHistoryItem__5CGameFUiiiiiP6CLevel(_g_Game, item, 2, 0, 0, 1, 0);
            } else {
                SetHistoryItem__5CGameFUiiiiiP6CLevel(_g_Game, item, 1, 0, 0, 1, 0);
            }
        }
        HandleCause__6CActorFsP6CActorPCv(arg1, arg2, arg3, arg4);
    } else {
        HandleCause__6CActorFsP6CActorPCv(arg1, arg2, arg3, arg4);
    }
}
}
