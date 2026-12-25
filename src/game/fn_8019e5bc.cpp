extern "C" {
struct JGame {
    char pad[176];
    void* hist;
};

struct SelfState {
    char pad[712];
    int m712;
};

extern JGame* _g_JinxedGame;
extern const char lbl_80273C84[];
extern const char lbl_8027D8E0[];
extern const float lbl_8027D8EC;

void* FindHistoryItem__10CHistoriesCFPCcUs(void* histories, const char* name, unsigned short id);
int HistoryItemValue__5CGameFUi(void* game, void* item);
void* FirstActorByName__10CActorTreeCFPCc(void* outActor, void* tree, const char* name, ...);
void SetActive__6CActorFi(void* actor, int active);
void SetHistoryItem__5CGameFUiiiiiP6CLevel(void* game, void* item, int, int, int, int, int);
void RestartLevel__11CJinxedGameFPCcPCc(void* game, int, int);

int fn_8019E5BC(void* unused, char* self) {
    (void)unused;
    char* r11 = *(char**)(self + 668);
    if (*(int*)(self + 716) == 0) {
        return 0;
    }
    if (r11 != 0 && r11 == *(char**)(self + 856)) {
        void* game = *(void**)&_g_JinxedGame;
        const char* name = lbl_80273C84;
        void* item = FindHistoryItem__10CHistoriesCFPCcUs(*(void**)((char*)game + 176), name, 21);
        if (HistoryItemValue__5CGameFUi(game, item) == 3) {
            void* tree = *(void**)(*(char**)(self + 88) + 172);
            void* found;
            FirstActorByName__10CActorTreeCFPCc(&found, tree, lbl_8027D8E0);
            SetActive__6CActorFi(found, 1);
            void* game2 = *(void**)&_g_JinxedGame;
            void* item2 = FindHistoryItem__10CHistoriesCFPCcUs(*(void**)((char*)game2 + 176), name, 21);
            SetHistoryItem__5CGameFUiiiiiP6CLevel(game2, item2, 0, 0, 0, 1, 0);
            return *(int*)(*(char**)(self + 632) + 8);
        } else {
            void* g = *(void**)&_g_JinxedGame;
            *(int*)(self + 712) = 0;
            RestartLevel__11CJinxedGameFPCcPCc(g, 0, 0);
            return 0;
        }
    }

    char* p512 = *(char**)(*(char**)(self + 856) + 512);
    int flag = 0;
    if (p512 == 0 || *(float*)(p512 + 4) <= lbl_8027D8EC) {
        flag = 1;
    }

    if (flag == 0) {
        ((SelfState*)self)->m712 = flag;
        RestartLevel__11CJinxedGameFPCcPCc(_g_JinxedGame, 0, 0);
    }
    return 0;
}
}
