
// Vexx (GJXP51) - Span Area 1: fn_801b30c4
// Address: 0x801B30C4 - 0x801B3204 (size 0x140)
// Symbol: fn_801B30C4 (fn_801B30C4)

extern const char lbl_80273BF4[];

extern "C" {
extern void* _g_JinxedGame;
int FindHistoryItem__10CHistoriesCFPCcUs(void*, const char*, unsigned short);
int HistoryItemValue__5CGameFUi(void*, int);

static inline int GetHistoryState() {
    char* game = (char*)_g_JinxedGame;
    int item = FindHistoryItem__10CHistoriesCFPCcUs(
        *(void**)(game + 0xB0), lbl_80273BF4, 54);
    return HistoryItemValue__5CGameFUi(game, item);
}

void fn_801B30C4(char* self) {
    int state = GetHistoryState();
    if (state <= 2) {
        switch (GetHistoryState()) {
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
        }
switch(state) {case 0: *(int*)(self+0x5C0)=49; break; case 1: *(int*)(self+0x5C0)=99;break;}
    }
    else {

float x=*(float*)(self+0x650),y=*(float*)(self+0x654),z=*(float*)(self+0x658); *(float*)(self+0x59c)=x;*(float*)(self+0x5ac)=y;*(float*)(self+0x5bc)=z;*(int*)(self+0x5c0)=99;
        }

}

}
