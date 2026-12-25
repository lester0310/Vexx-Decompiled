extern "C" {
void EndAttack__13CPlayerObject(void* self);
extern void* _g_JinxedGame;
int SetMode__6CActorFi(void*, int);
void Clear__20CRecentPlayerAttacks(void*);
int GetModeData__13CPlayerObjectCF13eMascotAIMode(void*, int);
void SetModeData__13CPlayerObjectFPC20PlayerModeDataStruct(void*, int);
void SetCollisionForMode__13CPlayerObjectFv(void*);
void fn_800CCCBC(void*, int);

int SetMode__13CPlayerObjectFi(void* player, int attackId) {
    char* p = (char*)player;
    EndAttack__13CPlayerObject(player);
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

    if (SetMode__6CActorFi(player, attackId)) {
        *(int*)(p + 0xA34) = 0;
        Clear__20CRecentPlayerAttacks(p + 0x7C8);
        int mode = GetModeData__13CPlayerObjectCF13eMascotAIMode(player, attackId);
        SetModeData__13CPlayerObjectFPC20PlayerModeDataStruct(player, mode);
        SetCollisionForMode__13CPlayerObjectFv(player);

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
