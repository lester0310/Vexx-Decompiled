// Vexx (GJXP51) - Span Area 1: fn_801b392c
// Address: 0x801B392C - 0x801B39F4 (size 0xC8)
// Symbol: AssignMovementAttributes__Q26Bosses5CSumoFv (AssignMovementAttributes__Q26Bosses5CSumoFv)

extern "C" {
extern void* _g_JinxedGame;
extern const char lbl_80273BF4[];
int FindHistoryItem__10CHistoriesCFPCcUs(void*, const char*, unsigned short);
int HistoryItemValue__5CGameFUi(void*, int);

void AssignMovementAttributes__Q26Bosses5CSumoFv(char* self) {
    char* game = (char*)_g_JinxedGame;
    int item = FindHistoryItem__10CHistoriesCFPCcUs(
        *(void**)(game + 0xB0), lbl_80273BF4, 54);
    int state = HistoryItemValue__5CGameFUi(game, item);

    switch (state) {
    case 0:
        *(float*)(self + 0x59C) = *(float*)(self + 0x590);
        *(float*)(self + 0x5AC) = *(float*)(self + 0x5A0);
        *(float*)(self + 0x5BC) = *(float*)(self + 0x5B0);
        *(int*)(self + 0x5C0) = 0;
        break;
    case 1:
        *(float*)(self + 0x59C) = *(float*)(self + 0x594);
        *(float*)(self + 0x5AC) = *(float*)(self + 0x5A4);
        *(float*)(self + 0x5BC) = *(float*)(self + 0x5B4);
        *(int*)(self + 0x5C0) = 5;
        break;
    case 2:
        *(float*)(self + 0x59C) = *(float*)(self + 0x598);
        *(float*)(self + 0x5AC) = *(float*)(self + 0x5A8);
        *(float*)(self + 0x5BC) = *(float*)(self + 0x5B8);
        *(int*)(self + 0x5C0) = 99;
        break;
    default:
        return;
    }
}
}
