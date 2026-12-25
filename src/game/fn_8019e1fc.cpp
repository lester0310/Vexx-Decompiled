extern "C" {
extern const float lbl_8027D8C4;
extern const float lbl_8027D8C8;
extern const char lbl_80273C84[];
extern void* _g_JinxedGame;

int FindHistoryItem__10CHistoriesCFPCcUs(void*, const char*, unsigned short);
int HistoryItemValue__5CGameFUi(void*, int);
void SetHistoryItem__5CGameFUiiiiiP6CLevel(void*, int, int, int, int, int, int);

int fn_8019E1FC(void* dummy, char* actor) {
    char* r11 = *(char**)(actor + 0x58);
    int r10 = 0;
    char* r9 = *(char**)(r11 + 0x3ac);

    if (*(float*)(r9 + 0x298) > lbl_8027D8C4) {
        r10 = 1;
    } else {
        r9 = *(char**)(r9 + 0x358);
        int r0 = 0;
        char* p200 = *(char**)(r9 + 0x200);
        if (p200 == 0) {
            r0 = 1;
        } else if (*(float*)(p200 + 4) <= lbl_8027D8C8) {
            r0 = 1;
        }
        if (r0 != 0) {
            r10 = 1;
        }
    }

    if (r10 != 0) {
        void** new_var;
        void* game = _g_JinxedGame;
        const char* str = lbl_80273C84;
        void* histories = *(void**)((char*)game + 0xB0);
        int item = FindHistoryItem__10CHistoriesCFPCcUs(histories, str, 0x15);
        int count = HistoryItemValue__5CGameFUi(game, item) + 1;

        game = _g_JinxedGame;
        histories = *(void**)((char*)game + 0xB0);
        int item2 = FindHistoryItem__10CHistoriesCFPCcUs(histories, str, 0x15);
        new_var = &game;
        SetHistoryItem__5CGameFUiiiiiP6CLevel(*new_var, item2, count, 0, 0, 1, 0);

        char* p278 = *(char**)(actor + 0x278);
        return *(int*)(p278 + 4);
    }

    return 0;
}
}
