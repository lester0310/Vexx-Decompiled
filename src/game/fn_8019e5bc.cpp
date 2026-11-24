extern "C" {
extern void* _g_JinxedGame;
extern const char lbl_80273C84[];
extern const char lbl_8027D8E0[];
extern const float lbl_8027D8EC;

void* FindHistoryItem__10CHistoriesCFPCcUs(void* histories, const char* name, unsigned short id);
int fn_80043CC8(void* game, void* item);
void* FirstActorByName__10CActorTreeCFPCc(void* outActor, void* tree, const char* name, ...);
void SetActive__6CActorFi(void* actor, int active);
void fn_80043B9C(void* game, void* item, int, int, int, int, int);
void fn_80154A58(void* game, int, int);

int fn_8019E5BC(void* unused, char* self) {
    if (*(int*)(self + 716) == 0)
        return 0;

    char* r11 = *(char**)(self + 668);
    if (r11 != 0 && r11 == *(char**)(self + 856)) {
        void* game = *(void**)&_g_JinxedGame;
        const char* name = lbl_80273C84;
        void* item = FindHistoryItem__10CHistoriesCFPCcUs(*(void**)((char*)game + 176), name, 21);
        if (fn_80043CC8(game, item) == 3) {
            void* tree = *(void**)(*(char**)(self + 88) + 172);
            void* found;
            FirstActorByName__10CActorTreeCFPCc(&found, tree, lbl_8027D8E0);
            SetActive__6CActorFi(found, 1);
            void* game2 = *(void**)&_g_JinxedGame;
            void* item2 = FindHistoryItem__10CHistoriesCFPCcUs(*(void**)((char*)game2 + 176), name, 21);
            fn_80043B9C(game2, item2, 0, 0, 0, 1, 0);
            return *(int*)(*(char**)(self + 632) + 8);
        } else {
            *(int*)(self + 712) = 0;
            fn_80154A58(*(void**)&_g_JinxedGame, 0, 0);
            return 0;
        }
    }

    char* p512 = *(char**)(self + 512);
    int flag = 1;
    if (p512 != 0) {
        if (*(float*)(p512 + 4) > lbl_8027D8EC) {
            flag = 0;
        }
    }

    if (flag == 0) {
        *(int*)(self + 712) = 0;
        fn_80154A58(*(void**)&_g_JinxedGame, 0, 0);
    }
    return 0;
}
}
