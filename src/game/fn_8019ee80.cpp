extern const char lbl_80273C84[];

class CJinxedGame {
public:
    char pad[0xb0];
    void* m_histories;
};

extern "C" {
extern CJinxedGame* _g_JinxedGame;
int FindHistoryItem__10CHistoriesCFPCcUs(const void*, const char*, unsigned short);
void fn_80043B9C(void*, int, int, int, int, int, int);
void fn_8019EE80();
}

void fn_8019EE80() {
    CJinxedGame* game = _g_JinxedGame;
    int item = FindHistoryItem__10CHistoriesCFPCcUs(game->m_histories, lbl_80273C84, 0x15);
    fn_80043B9C(game, item, 0, 0, 0, 1, 0);
}
