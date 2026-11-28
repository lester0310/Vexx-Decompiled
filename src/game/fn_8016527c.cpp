// Vexx (GJXP51) - Span Area 1: fn_8016527c
// Address: 0x8016527C - 0x80165618 (size 0x39C)

struct vector3 {
    float x, y, z;
};

extern "C" {
extern void* lbl_802A7D00;
int dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(void*, void*);
int HasRecentVictim__20CRecentPlayerAttacksP6CActor(void*, void*);
void AddRecentVictim__20CRecentPlayerAttacksP6CActor(void*, void*);
void fn_8011B008(void*, int, int);
void __11CDamageInfofi(void*, float, int);
extern void* _g_JinxedGame;
void* Next__6CActorCFv(void*);
void fn_801268A8(void*, void*, void*, int);
void CActorInstanceValues_SetValue(void*, void*, int);
void* __opP6CActor__Ct8safe_ptr1Z6CActor(void*);
void fn_80165884(void*, void*, void*, void*);
void fn_80165FB0(void*, void*, void*);

void fn_8016527C(void* r3, void* victim, void* r5, void* r6, void* player) {
    void* r28 = 0;
    if (victim != 0) {
        char* vtbl = *(char**)((char*)victim + 608);
        char* adj = (char*)victim + *(short*)(vtbl + 8);
        void* info = (*(void* (**)(void*))(vtbl + 12))(adj);
        int isHierarchy = 0;
        if (info == &lbl_802A7D00) {
            isHierarchy = 1;
        } else if (info != 0) {
            void* baseInfo = *(void**)info;
            if (dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(&lbl_802A7D00, baseInfo) != 0) {
                isHierarchy = 1;
            }
        }
        if (isHierarchy != 0) {
            r28 = victim;
        }
    }

    void* recentAttacks = (char*)player + 1992;
    int hasRecent = HasRecentVictim__20CRecentPlayerAttacksP6CActor(recentAttacks, victim);
    int cond = 0;
    if (hasRecent == 0) {
        if (r28 != 0) {
            if (*(int*)((char*)r28 + 1292) != *(int*)((char*)player + 1984)) {
                cond = 1;
            }
        } else {
            cond = 1;
        }
    }

    void* r9_512 = *(void**)((char*)victim + 512);
    float health = r9_512 ? *(float*)((char*)r9_512 + 4) : 0.0f;

    if (cond == 0) {
        return;
    }

    AddRecentVictim__20CRecentPlayerAttacksP6CActor(recentAttacks, victim);

    int r24 = (r28 != 0) ? 1 : 0;
    void* r26 = *(void**)((char*)player + 88);
    void* r21 = *(void**)((char*)r26 + 436);

    char buf[128];
    fn_8011B008(buf, 0, 0);

    *(void**)(buf + 100) = r6;
    *(void**)(buf + 52) = victim;
    *(void**)((char*)r26 + 436) = buf;

    char dmgInfo[64];
    __11CDamageInfofi(dmgInfo, *(float*)r3, 0);
    *(void**)(dmgInfo + 16) = player;
    *(void**)(dmgInfo + 24) = buf;

    char* vtbl_v = *(char**)((char*)victim + 608);
    char* adj_v = (char*)victim + *(short*)(vtbl_v + 472);
    (*(void (**)(void*, void*, int))(vtbl_v + 476))(adj_v, dmgInfo, 1);

    void* r9_after = *(void**)((char*)victim + 512);
    float h_after = r9_after ? *(float*)((char*)r9_after + 4) : 0.0f;

    int r22 = 0;
    if (h_after < health) {
        r22 = 1;
    } else if (r24 != 0) {
        void* p512 = *(void**)((char*)victim + 512);
        if (p512 == 0 || *(float*)((char*)p512 + 4) <= 0.0f) {
            r22 = 1;
        }
    } else {
        void* p512 = *(void**)((char*)victim + 512);
        if (p512 != 0 && *(float*)((char*)p512 + 4) > 0.0f) {
            r22 = 1;
        }
    }

    int r0_val = *(int*)((char*)r3 + 32);
    int msgBuf[4];
    msgBuf[0] = r0_val;
    msgBuf[1] = r22;
    msgBuf[2] = r24;
    msgBuf[3] = 0;

    char* vtbl_p = *(char**)((char*)player + 608);
    char* adj_p = (char*)player + *(short*)(vtbl_p + 104);
    (*(void (**)(void*, int, void*, void*))(vtbl_p + 108))(adj_p, 47, victim, msgBuf);

    char* vtbl_v2 = *(char**)((char*)victim + 608);
    char* adj_v2 = (char*)victim + *(short*)(vtbl_v2 + 104);
    (*(void (**)(void*, int, void*, void*))(vtbl_v2 + 108))(adj_v2, 47, player, msgBuf);

    if (h_after < health) {
        void* r11_v = *(void**)((char*)r28 + 512);
        if (r11_v == 0 || *(float*)((char*)r11_v + 4) <= 0.0f) {
            if (*(int*)((char*)r28 + 468) == 0) {
                void* game = *(void**)&_g_JinxedGame;
                void* mgr = *(void**)((char*)game + 160);
                void* next = Next__6CActorCFv(r28);
                fn_801268A8(mgr, next, r26, 1);
            } else {
                void* game = *(void**)&_g_JinxedGame;
                void* mgr = *(void**)((char*)game + 160);
                void (*setValue)(void*, void*, int) = (void (*)(void*, void*, int))&_g_JinxedGame; // CActorInstanceValues::SetValue
                (void)setValue;
            }
        }

        if (cond != 0) {
            void* sptr = (char*)player + 1400;
            if (*(void**)((char*)sptr + 8) != 0) {
                void* act = __opP6CActor__Ct8safe_ptr1Z6CActor(sptr);
                if (r28 == act) {
                    fn_80165884(r3, r28, player, r5);
                }
            } else {
                fn_80165884(r3, r28, player, r5);
            }

            if (r22 == 0) {
                fn_80165FB0(r3, player, r5);
            }
        }
    }

    *(void**)((char*)r26 + 436) = r21;
}
}
