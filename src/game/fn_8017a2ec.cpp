class CPlayerObject {
public:
    void EndAttack();
};

extern "C" {
extern void* _g_JinxedGame;
int fn_800D4634(void*, int);
void Clear__20CRecentPlayerAttacks(void*);
int fn_80196EDC(void*, int);
void fn_80196F14(void*, int);
void fn_8017FA6C(void*);
void fn_800CCCBC(void*, int);

int fn_8017A2EC(void* player, int attackId) {
    char* p = (char*)player;
    ((CPlayerObject*)player)->EndAttack();
    *(int*)(p + 0xA3C) = 0;
    if (attackId == 0x81) {
        switch (*(int*)(p + 0x8AC)) {
        case 3:
            attackId = 0xCF;
            break;
        case 2:
            attackId = 0xD0;
            break;
        case 1:
            attackId = 0xCE;
            break;
        default:
            return 0;
        }
    }

    if (fn_800D4634(player, attackId)) {
        *(int*)(p + 0xA34) = 0;
        Clear__20CRecentPlayerAttacks(p + 0x7C8);
        int mode = fn_80196EDC(player, attackId);
        fn_80196F14(player, mode);
        fn_8017FA6C(player);

        char* game = *(char**)&_g_JinxedGame;
        if (*(int*)(game + 0x110) != 0) {
            char* actor = *(char**)(p + 0x144);
            int actorKind = 0;
            if (actor != 0) {
                actorKind = *(int*)actor;
            }
            fn_800CCCBC(player, actorKind);
        }
        return 1;
    }
    return 0;
}
}
