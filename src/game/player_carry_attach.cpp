// 0x80183AE4: choose a carry/attachment animation id from the last history result
extern "C" {
extern const float lbl_8027C19C;
extern const float lbl_8027C1A0;
extern char lbl_80273BF4[];
extern char* _g_JinxedGame;

float x_frand(float lo, float hi) __asm__("x_frand__Fff");
void* FindHistoryItem(void* histories, const char* name, unsigned short id)
    __asm__("FindHistoryItem__10CHistoriesCFPCcUs");
int HistoryItemValue__5CGameFUi(void* game, void* item);

int GetRandomIdleTwitchAnimMode__13CPlayerObjectFv(void* selfv)
{
    char* self = static_cast<char*>(selfv);
    int result = 0xB1;
    int selected = 0;

    if (x_frand(lbl_8027C19C, lbl_8027C1A0) < *(float*)(self + 0x504))
        selected = 1;

    if (selected != 0) {
        char* game = _g_JinxedGame;
        void* histories = *(void**)(game + 0xB0);
        void* item = FindHistoryItem(histories, lbl_80273BF4, 52);
        switch (HistoryItemValue__5CGameFUi(game, item)) {
        case 1: result = 0xB2; break;
        case 2: result = 0xB3; break;
        case 3: result = 0xB4; break;
        case 4: result = 0xB5; break;
        case 5: result = 0xB6; break;
        case 6: result = 0xB7; break;
        default: result = 0xB1; break;
        }
    }

    return result;
}
}
